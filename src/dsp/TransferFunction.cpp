// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/TransferFunction.h"

#include <algorithm>
#include <cmath>

namespace ap::dsp {
namespace {
constexpr double kTiny = 1e-30;
constexpr double kRadToDeg = 57.29577951308232;
}  // namespace

// ------------------------------------------------------------ TransferAnalyzer

TransferAnalyzer::TransferAnalyzer(const TransferConfig &config) : fft_(config.fftSize)
{
    configure(config);
}

void TransferAnalyzer::configure(const TransferConfig &config)
{
    config_ = config;
    if (config_.hop == 0)
        config_.hop = config_.fftSize / 4;
    fft_ = RealFft(config_.fftSize);
    window_ = makeWindow(config_.window, config_.fftSize);
    const std::size_t bins = binCount();
    averager_.configure(config_.average, config_.averageAmount,
                        static_cast<double>(config_.hop) / config_.sampleRate, bins * 4);
    frameX_.assign(config_.fftSize, 0.0f);
    frameY_.assign(config_.fftSize, 0.0f);
    specX_.assign(bins, {});
    specY_.assign(bins, {});
    packed_.assign(bins * 4, 0.0f);
    clearBuffers();
}

void TransferAnalyzer::clearBuffers()
{
    ref_.assign(delay_, 0.0f);
    mic_.clear();
}

void TransferAnalyzer::setDelay(std::size_t samples)
{
    if (samples == delay_)
        return;
    delay_ = samples;
    clearBuffers();
    averager_.reset();
}

void TransferAnalyzer::resetAverage()
{
    averager_.reset();
}

std::size_t TransferAnalyzer::push(const float *reference, const float *mic, std::size_t n)
{
    ref_.insert(ref_.end(), reference, reference + n);
    mic_.insert(mic_.end(), mic, mic + n);
    const std::size_t size = config_.fftSize;
    const std::size_t bins = binCount();
    std::size_t produced = 0;
    std::size_t start = 0;
    while (mic_.size() - start >= size && ref_.size() - start >= size) {
        for (std::size_t i = 0; i < size; ++i) {
            frameX_[i] = ref_[start + i] * window_[i];
            frameY_[i] = mic_[start + i] * window_[i];
        }
        fft_.forward(frameX_.data(), specX_.data());
        fft_.forward(frameY_.data(), specY_.data());
        for (std::size_t k = 0; k < bins; ++k) {
            const std::complex<float> x = specX_[k], y = specY_[k];
            const std::complex<float> xy = std::conj(x) * y;
            packed_[k] = std::norm(x);
            packed_[bins + k] = std::norm(y);
            packed_[2 * bins + k] = xy.real();
            packed_[3 * bins + k] = xy.imag();
        }
        averager_.add(packed_.data());
        start += config_.hop;
        ++produced;
    }
    if (start > 0) {
        ref_.erase(ref_.begin(), ref_.begin() + static_cast<std::ptrdiff_t>(std::min(start, ref_.size())));
        mic_.erase(mic_.begin(), mic_.begin() + static_cast<std::ptrdiff_t>(std::min(start, mic_.size())));
    }
    return produced;
}

void TransferAnalyzer::spectra(CrossSpectra &out) const
{
    const std::size_t bins = binCount();
    const auto &r = averager_.result();
    out.binHz = binHz();
    out.frames = averager_.frames();
    out.gxx.resize(bins);
    out.gyy.resize(bins);
    out.gxy.resize(bins);
    if (r.size() < bins * 4) {
        std::fill(out.gxx.begin(), out.gxx.end(), 0.0);
        std::fill(out.gyy.begin(), out.gyy.end(), 0.0);
        std::fill(out.gxy.begin(), out.gxy.end(), std::complex<double>{});
        return;
    }
    for (std::size_t k = 0; k < bins; ++k) {
        out.gxx[k] = r[k];
        out.gyy[k] = r[bins + k];
        out.gxy[k] = {r[2 * bins + k], r[3 * bins + k]};
    }
}

// --------------------------------------------------------------- OctaveSmoother

std::vector<double> logFrequencies(double lowHz, double highHz, int perOctave)
{
    std::vector<double> hz;
    if (lowHz <= 0 || highHz <= lowHz || perOctave <= 0)
        return hz;
    const int n = static_cast<int>(std::floor(std::log2(highHz / lowHz) * perOctave)) + 1;
    hz.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i)
        hz.push_back(lowHz * std::pow(2.0, static_cast<double>(i) / perOctave));
    return hz;
}

void OctaveSmoother::configure(std::size_t bins, double binHz, const std::vector<double> &hz, int fraction)
{
    bins_ = bins;
    hz_ = hz;
    spans_.assign(hz.size(), {});
    prefix_.assign(bins + 1, 0.0);
    const double half = fraction > 0 ? std::pow(2.0, 0.5 / fraction) : 1.0;
    for (std::size_t i = 0; i < hz.size(); ++i) {
        Span &s = spans_[i];
        s.lo = hz[i] / half / binHz;
        s.hi = hz[i] * half / binHz;
        // Narrower than one bin: interpolate between the two nearest bins.
        s.interpolate = fraction <= 0 || (s.hi - s.lo) < 1.0;
        if (s.interpolate)
            s.lo = s.hi = hz[i] / binHz;
    }
}

void OctaveSmoother::apply(const double *in, double *out) const
{
    if (bins_ == 0)
        return;
    // prefix_[k] = sum of in[0..k-1]; bin j covers [j - 0.5, j + 0.5).
    for (std::size_t k = 0; k < bins_; ++k)
        prefix_[k + 1] = prefix_[k] + in[k];
    const double last = static_cast<double>(bins_) - 0.5;
    auto integral = [&](double x) {  // integral of the step function from -0.5 to x
        x = std::clamp(x, -0.5, last);
        const double u = x + 0.5;
        const auto j = static_cast<std::size_t>(std::floor(u));
        const double frac = u - static_cast<double>(j);
        return prefix_[j] + (j < bins_ ? frac * in[j] : 0.0);
    };
    for (std::size_t i = 0; i < spans_.size(); ++i) {
        const Span &s = spans_[i];
        if (s.interpolate) {
            const double x = std::clamp(s.lo, 0.0, static_cast<double>(bins_ - 1));
            const auto j = static_cast<std::size_t>(std::floor(x));
            const double f = x - static_cast<double>(j);
            out[i] = j + 1 < bins_ ? in[j] * (1.0 - f) + in[j + 1] * f : in[j];
        } else {
            const double lo = std::max(s.lo, -0.5), hi = std::min(s.hi, last);
            out[i] = hi > lo ? (integral(hi) - integral(lo)) / (hi - lo) : 0.0;
        }
    }
}

// --------------------------------------------------------------------- results

void transferFromSpectra(const CrossSpectra &s, const OctaveSmoother &smoother, TransferResult &out)
{
    // Per bin first (H1 = Gxy / Gxx, coherence = |Gxy|^2 / (Gxx Gyy)), then
    // smoothed exactly like a stored trace: the smoothing setting changes the
    // display only, never the coherence of one frequency.
    const std::size_t bins = s.gxy.size();
    std::vector<std::complex<double>> h(bins);
    std::vector<double> coh(bins);
    for (std::size_t k = 0; k < bins; ++k) {
        const double gxx = k < s.gxx.size() ? s.gxx[k] : 0.0, gyy = k < s.gyy.size() ? s.gyy[k] : 0.0;
        h[k] = s.gxy[k] / (gxx + kTiny);
        coh[k] = std::norm(s.gxy[k]) / (gxx * gyy + kTiny);
    }
    transferFromBins(h, coh, smoother, out);
}

void transferFromBins(const std::vector<std::complex<double>> &h, const std::vector<double> &coherence,
                      const OctaveSmoother &smoother, TransferResult &out)
{
    // Magnitude: mean power within the smoothing width (the level one hears);
    // phase: direction of the complex mean; coherence: mean of the bins.
    const std::size_t n = smoother.hz().size();
    std::vector<double> re(h.size()), im(h.size()), pw(h.size());
    for (std::size_t k = 0; k < h.size(); ++k) {
        re[k] = h[k].real();
        im[k] = h[k].imag();
        pw[k] = std::norm(h[k]);
    }
    std::vector<double> hr(n), hi(n), mag2(n), coh(n);
    smoother.apply(re.data(), hr.data());
    smoother.apply(im.data(), hi.data());
    smoother.apply(pw.data(), mag2.data());
    smoother.apply(coherence.data(), coh.data());
    out.hz.resize(n);
    out.magnitudeDb.resize(n);
    out.phaseDeg.resize(n);
    out.coherence.resize(n);
    for (std::size_t i = 0; i < n; ++i) {
        out.hz[i] = static_cast<float>(smoother.hz()[i]);
        out.magnitudeDb[i] = static_cast<float>(10.0 * std::log10(mag2[i] + kTiny));
        out.phaseDeg[i] = static_cast<float>(std::atan2(hi[i], hr[i]) * kRadToDeg);
        out.coherence[i] = static_cast<float>(std::clamp(coh[i], 0.0, 1.0));
    }
}

}  // namespace ap::dsp
