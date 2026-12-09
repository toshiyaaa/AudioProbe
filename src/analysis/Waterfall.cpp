// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/Waterfall.h"

#include "dsp/Fft.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <numbers>

namespace ap::analysis {

Waterfall makeWaterfall(const std::vector<float> &ir, double sampleRate, std::size_t start, double duration,
                        int slices, double window, int fraction, double lowHz, double highHz)
{
    Waterfall w;
    if (ir.empty() || slices < 1 || window <= 0)
        return w;
    highHz = std::min(highHz, sampleRate * 0.45);
    const auto len = static_cast<std::size_t>(std::max(16.0, window * sampleRate));
    std::size_t nfft = 16;
    while (nfft < len * 2)
        nfft <<= 1;
    // At least 4 bins per smoothing band at the lowest frequency.
    while (sampleRate / static_cast<double>(nfft) > lowHz * (std::pow(2.0, 1.0 / fraction) - 1.0) / 4.0 && nfft < (1u << 20))
        nfft <<= 1;
    const dsp::RealFft fft(nfft);
    const double binHz = sampleRate / static_cast<double>(nfft);

    // Output frequencies: 48 per octave.
    for (double f = lowHz; f <= highHz * 1.0001; f *= std::pow(2.0, 1.0 / 48.0))
        w.hz.push_back(f);
    const double half = std::pow(2.0, 0.5 / fraction);

    // Window: 1 ms rise, then a falling half-Hann.
    const auto rise = std::min<std::size_t>(len / 4, static_cast<std::size_t>(0.001 * sampleRate) + 1);
    std::vector<float> win(len);
    for (std::size_t i = 0; i < len; ++i) {
        double v = i < rise ? 0.5 - 0.5 * std::cos(std::numbers::pi * static_cast<double>(i) / static_cast<double>(rise))
                            : 0.5 + 0.5 * std::cos(std::numbers::pi * static_cast<double>(i - rise) / static_cast<double>(len - rise));
        win[i] = static_cast<float>(v);
    }

    std::vector<float> buf(nfft);
    std::vector<std::complex<float>> spec(fft.binCount());
    std::vector<double> power(fft.binCount()), cum(fft.binCount() + 1);
    double ref = 0;
    for (int k = 0; k < slices; ++k) {
        const double t = slices > 1 ? duration * k / (slices - 1) : 0.0;
        const std::size_t from = start + static_cast<std::size_t>(t * sampleRate);
        std::fill(buf.begin(), buf.end(), 0.0f);
        for (std::size_t i = 0; i < len && from + i < ir.size(); ++i)
            buf[i] = ir[from + i] * win[i];
        fft.forward(buf.data(), spec.data());
        for (std::size_t i = 0; i < spec.size(); ++i)
            power[i] = std::norm(spec[i]);
        cum[0] = 0;
        for (std::size_t i = 0; i < power.size(); ++i)
            cum[i + 1] = cum[i] + power[i];
        std::vector<float> row(w.hz.size());
        std::vector<double> lin(w.hz.size());
        for (std::size_t j = 0; j < w.hz.size(); ++j) {
            const double lo = w.hz[j] / half, hi = w.hz[j] * half;
            auto a = static_cast<std::size_t>(std::ceil(lo / binHz));
            auto b = static_cast<std::size_t>(std::floor(hi / binHz));
            a = std::min(a, power.size() - 1);
            b = std::clamp(b, a, power.size() - 1);
            lin[j] = (cum[b + 1] - cum[a]) / static_cast<double>(b - a + 1);
        }
        if (k == 0)
            ref = std::max(1e-30, *std::max_element(lin.begin(), lin.end()));
        for (std::size_t j = 0; j < lin.size(); ++j)
            row[j] = static_cast<float>(10.0 * std::log10(std::max(lin[j] / ref, 1e-15)));
        w.seconds.push_back(t);
        w.db.push_back(std::move(row));
    }
    return w;
}

}  // namespace ap::analysis
