// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/DelayFinder.h"

#include <algorithm>
#include <cmath>

namespace ap::dsp {

void DelayFinder::configure(std::size_t window, std::size_t maxDelay)
{
    std::size_t w = 1024;
    while (w < window)
        w *= 2;
    window_ = w;
    maxDelay_ = std::min(maxDelay, w - 1);
    ref_.assign(w, 0.0f);
    mic_.assign(w, 0.0f);
    reset();
}

void DelayFinder::reset()
{
    pos_ = 0;
    filled_ = 0;
}

void DelayFinder::push(const float *reference, const float *mic, std::size_t n)
{
    if (window_ == 0)
        return;
    for (std::size_t i = 0; i < n; ++i) {
        ref_[pos_] = reference[i];
        mic_[pos_] = mic[i];
        pos_ = (pos_ + 1) % window_;
    }
    filled_ = std::min(window_, filled_ + n);
}

DelayEstimate DelayFinder::estimate() const
{
    DelayEstimate result;
    if (!ready())
        return result;
    // Unroll the rings (oldest first) and zero-pad to twice the length so the
    // correlation is not circular.
    const std::size_t n = window_ * 2;
    std::vector<float> x(n, 0.0f), y(n, 0.0f);
    double ex = 0.0, ey = 0.0;
    for (std::size_t i = 0; i < window_; ++i) {
        const std::size_t j = (pos_ + i) % window_;
        x[i] = ref_[j];
        y[i] = mic_[j];
        ex += double(ref_[j]) * ref_[j];
        ey += double(mic_[j]) * mic_[j];
    }
    // Both signals must carry sound (above about -80 dBFS RMS).
    const double floor = 1e-8 * static_cast<double>(window_);
    if (ex < floor || ey < floor)
        return result;

    const RealFft fft(n);
    std::vector<std::complex<float>> X(fft.binCount()), Y(fft.binCount()), G(fft.binCount());
    fft.forward(x.data(), X.data());
    fft.forward(y.data(), Y.data());
    for (std::size_t k = 0; k < G.size(); ++k) {
        const std::complex<float> c = std::conj(X[k]) * Y[k];
        const float m = std::abs(c);
        G[k] = m > 1e-20f ? c / m : std::complex<float>{};
    }
    std::vector<float> r(n);
    fft.inverse(G.data(), r.data());

    // r[d] = correlation at lag d (mic later than reference by d samples).
    std::size_t best = 0;
    double sum2 = 0.0;
    for (std::size_t d = 0; d <= maxDelay_; ++d) {
        sum2 += double(r[d]) * r[d];
        if (r[d] > r[best])
            best = d;
    }
    const double rms = std::sqrt(sum2 / static_cast<double>(maxDelay_ + 1));
    if (rms <= 0.0 || r[best] <= 0.0f)
        return result;
    result.confidence = r[best] / rms;
    // Parabolic interpolation around the peak.
    double offset = 0.0;
    if (best > 0 && best < maxDelay_) {
        const double a = r[best - 1], b = r[best], c = r[best + 1];
        const double den = a - 2.0 * b + c;
        if (den < 0.0)
            offset = std::clamp(0.5 * (a - c) / den, -0.5, 0.5);
    }
    result.samples = static_cast<double>(best) + offset;
    result.found = result.confidence >= kMinConfidence;
    return result;
}

}  // namespace ap::dsp
