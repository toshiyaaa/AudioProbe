// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/ImpulseResponse.h"

#include "dsp/Fft.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <numbers>
#include <random>

namespace ap::analysis {

std::vector<float> makeSweep(const SweepSpec &s)
{
    const auto n = static_cast<std::size_t>(std::max(1.0, std::round(s.seconds * s.sampleRate)));
    std::vector<float> out(n);
    const double t = s.seconds;
    const double k = std::log(s.endHz / s.startHz);
    const double l = t / k;
    const std::size_t fadeIn = std::min(n / 2, static_cast<std::size_t>(s.fadeInSeconds * s.sampleRate));
    const std::size_t fadeOut = std::min(n / 2, static_cast<std::size_t>(s.fadeOutSeconds * s.sampleRate));
    for (std::size_t i = 0; i < n; ++i) {
        const double time = static_cast<double>(i) / s.sampleRate;
        double v = std::sin(2.0 * std::numbers::pi * s.startHz * l * (std::exp(time / l) - 1.0));
        if (i < fadeIn)
            v *= 0.5 - 0.5 * std::cos(std::numbers::pi * static_cast<double>(i) / static_cast<double>(fadeIn));
        if (i + fadeOut >= n && fadeOut > 0)
            v *= 0.5 - 0.5 * std::cos(std::numbers::pi * static_cast<double>(n - 1 - i) / static_cast<double>(fadeOut));
        out[i] = static_cast<float>(v);
    }
    return out;
}

std::vector<float> makeNoise(const SweepSpec &s, unsigned seed)
{
    const auto n = static_cast<std::size_t>(std::max(2.0, std::round(s.seconds * s.sampleRate)));
    std::size_t nfft = 2;
    while (nfft < n)
        nfft <<= 1;
    const dsp::RealFft fft(nfft);
    std::vector<std::complex<float>> spec(fft.binCount());
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> phase(0.0, 2.0 * std::numbers::pi);
    const double binHz = s.sampleRate / static_cast<double>(nfft);
    for (std::size_t i = 1; i + 1 < spec.size(); ++i) {
        const double f = binHz * static_cast<double>(i);
        // Half an octave to fade in and out at both ends.
        const double below = std::log2(s.startHz / f), above = std::log2(f / s.endHz);
        const double edge = std::max(below, above);
        double w = 1;
        if (edge >= 0.5)
            w = 0;
        else if (edge > 0)
            w = 0.5 + 0.5 * std::cos(std::numbers::pi * edge / 0.5);
        spec[i] = std::polar(static_cast<float>(w / std::sqrt(f)), static_cast<float>(phase(rng)));
    }
    std::vector<float> t(nfft);
    fft.inverse(spec.data(), t.data());
    std::vector<float> out(t.begin(), t.begin() + static_cast<std::ptrdiff_t>(n));
    float peak = 0;
    for (float v : out)
        peak = std::max(peak, std::abs(v));
    const std::size_t fadeIn = std::min(n / 2, static_cast<std::size_t>(s.fadeInSeconds * s.sampleRate));
    const std::size_t fadeOut = std::min(n / 2, static_cast<std::size_t>(std::max(s.fadeOutSeconds, 0.05) * s.sampleRate));
    for (std::size_t i = 0; i < n; ++i) {
        double v = peak > 0 ? out[i] / peak : 0.0;
        if (i < fadeIn)
            v *= 0.5 - 0.5 * std::cos(std::numbers::pi * static_cast<double>(i) / static_cast<double>(fadeIn));
        if (i + fadeOut >= n && fadeOut > 0)
            v *= 0.5 - 0.5 * std::cos(std::numbers::pi * static_cast<double>(n - 1 - i) / static_cast<double>(fadeOut));
        out[i] = static_cast<float>(v);
    }
    return out;
}

std::vector<float> deconvolve(const std::vector<float> &played, const std::vector<float> &recorded,
                              double sampleRate, double startHz, double endHz, std::size_t length)
{
    std::size_t nfft = 1;
    while (nfft < std::max(played.size(), recorded.size()) + length)
        nfft <<= 1;
    const dsp::RealFft fft(nfft);
    std::vector<float> a(nfft, 0.0f), b(nfft, 0.0f);
    std::copy(played.begin(), played.end(), a.begin());
    std::copy(recorded.begin(), recorded.end(), b.begin());
    std::vector<std::complex<float>> x(fft.binCount()), y(fft.binCount());
    fft.forward(a.data(), x.data());
    fft.forward(b.data(), y.data());

    // Regularisation: tiny inside the sweep range, large outside, with half an
    // octave to change over at both ends.
    double maxPow = 0;
    for (const auto &c : x)
        maxPow = std::max(maxPow, static_cast<double>(std::norm(c)));
    const double binHz = sampleRate / static_cast<double>(nfft);
    const double inside = maxPow * 1e-8;   // -80 dB
    const double outside = maxPow * 1e-1;  // -10 dB
    std::vector<std::complex<float>> h(fft.binCount());
    for (std::size_t i = 0; i < x.size(); ++i) {
        const double f = std::max(binHz * static_cast<double>(i), binHz * 0.5);
        double w = 0;  // 0 = inside, 1 = outside
        const double below = std::log2(startHz / f), above = std::log2(f / endHz);
        const double edge = std::max(below, above);
        if (edge >= 0.5)
            w = 1;
        else if (edge > 0)
            w = 0.5 - 0.5 * std::cos(std::numbers::pi * edge / 0.5);
        const double eps = inside * std::pow(outside / inside, w);
        const std::complex<double> xd(x[i]), yd(y[i]);
        const std::complex<double> v = yd * std::conj(xd) / (std::norm(xd) + eps);
        h[i] = std::complex<float>(v);
    }
    std::vector<float> t(nfft);
    fft.inverse(h.data(), t.data());
    const float scale = 1.0f / static_cast<float>(nfft);
    std::vector<float> out(std::min(length, nfft));
    for (std::size_t i = 0; i < out.size(); ++i)
        out[i] = t[i] * scale;
    return out;
}

}  // namespace ap::analysis
