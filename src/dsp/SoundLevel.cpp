// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/SoundLevel.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <limits>
#include <numbers>

namespace ap::dsp {
namespace {
// IEC 61672-1 pole frequencies (Hz).
constexpr double kF1 = 20.598997;
constexpr double kF2 = 107.65265;
constexpr double kF3 = 737.86223;
constexpr double kF4 = 12194.217;
constexpr double kTwoPi = 2.0 * std::numbers::pi;
}  // namespace

double levelDb(double meanSquare)
{
    return meanSquare > 1e-30 ? 10.0 * std::log10(meanSquare / 0.5) : -300.0;
}

double peakDb(double peak)
{
    return peak > 1e-15 ? 20.0 * std::log10(peak) + 10.0 * std::log10(2.0) : -300.0;
}

void WeightingFilter::configure(Weighting w, double sampleRate)
{
    sampleRate_ = sampleRate;
    sections_ = 0;
    gain_ = 1.0;
    if (w == Weighting::Z)
        return;
    const double k = 2.0 * sampleRate;
    // Bilinear transform of an analog section (b2 s^2 + b1 s + b0) / (s^2 + a1 s + a0).
    auto add = [&](double b2, double b1, double b0, double a1, double a0) {
        const double k2 = k * k;
        const double d0 = k2 + a1 * k + a0;
        Biquad q;
        q.b0 = (b2 * k2 + b1 * k + b0) / d0;
        q.b1 = (-2.0 * b2 * k2 + 2.0 * b0) / d0;
        q.b2 = (b2 * k2 - b1 * k + b0) / d0;
        q.a1 = (-2.0 * k2 + 2.0 * a0) / d0;
        q.a2 = (k2 - a1 * k + a0) / d0;
        s_[sections_++] = q;
    };
    const double w1 = kTwoPi * kF1;
    add(1, 0, 0, 2 * w1, w1 * w1);  // s^2 / (s + w1)^2
    if (w == Weighting::A) {
        const double w2 = kTwoPi * kF2, w3 = kTwoPi * kF3;
        add(1, 0, 0, w2 + w3, w2 * w3);  // s^2 / ((s + w2)(s + w3))
    }
    // The high double pole 1 / (s + w4)^2: the bilinear transform would bend
    // it towards half the sample rate. The pole is mapped directly
    // (p = e^(-w4 / fs)) and a double zero at -q makes the slope above
    // 4 kHz match the standard curve; q is fitted here.
    const double p = std::exp(-kTwoPi * kF4 / sampleRate);
    Biquad lp;
    lp.a1 = -2.0 * p;
    lp.a2 = p * p;
    s_[sections_++] = lp;
    const double top = std::min(16000.0, 0.4 * sampleRate);
    double bestQ = 0.0, bestErr = 1e9;
    for (double q = 0.0; q <= 0.6; q += 0.0025) {
        Biquad &t = s_[sections_ - 1];
        t.b0 = 1.0;
        t.b1 = 2.0 * q;
        t.b2 = q * q;
        double err = 0.0;
        const double ref = rawResponse(1000.0);
        for (double hz = 2000.0; hz <= top; hz *= 1.12)
            err = std::max(err, std::abs(rawResponse(hz) - ref - weightingDb(w, hz)));
        if (err < bestErr) {
            bestErr = err;
            bestQ = q;
        }
    }
    s_[sections_ - 1].b0 = 1.0;
    s_[sections_ - 1].b1 = 2.0 * bestQ;
    s_[sections_ - 1].b2 = bestQ * bestQ;
    gain_ = 1.0 / std::pow(10.0, rawResponse(1000.0) / 20.0);  // 0 dB at 1 kHz
    reset();
}

void WeightingFilter::reset()
{
    for (auto &q : s_)
        q.z1 = q.z2 = 0.0;
}

double WeightingFilter::rawResponse(double hz) const
{
    const std::complex<double> z1 = std::polar(1.0, -kTwoPi * hz / sampleRate_);  // z^-1
    std::complex<double> h = 1.0;
    for (int i = 0; i < sections_; ++i) {
        const Biquad &q = s_[i];
        h *= (q.b0 + q.b1 * z1 + q.b2 * z1 * z1) / (1.0 + q.a1 * z1 + q.a2 * z1 * z1);
    }
    return 20.0 * std::log10(std::abs(h));
}

double WeightingFilter::responseDb(double hz) const
{
    return rawResponse(hz) + 20.0 * std::log10(gain_);
}

void SoundLevelMeter::configure(double sampleRate)
{
    sampleRate_ = sampleRate;
    alphaFast_ = 1.0 - std::exp(-1.0 / (0.125 * sampleRate));
    alphaSlow_ = 1.0 - std::exp(-1.0 / (1.0 * sampleRate));
    for (int w = 0; w < kWeightings; ++w)
        filters_[w].configure(static_cast<Weighting>(w), sampleRate);
    reset();
}

void SoundLevelMeter::reset()
{
    for (auto &f : filters_)
        f.reset();
    fast_.fill(0.0);
    slow_.fill(0.0);
    for (auto &h : history_)
        h.fill(0.0);
    clearInterval();
}

void SoundLevelMeter::clearInterval()
{
    interval_ = Interval{};
    interval_.minFast.fill(std::numeric_limits<double>::max());
    interval_.minSlow.fill(std::numeric_limits<double>::max());
}

namespace {
// Windowed-sinc interpolation at 1/4, 2/4 and 3/4 of the way between the two
// middle samples of 12: the peak between samples (a sample peak can miss up
// to 6 dB at 16 kHz with 48 kHz sampling).
struct PeakInterpolator {
    std::array<std::array<double, 12>, 3> h{};
    double sumAbs = 0;
    PeakInterpolator()
    {
        constexpr double pi = 3.141592653589793;
        for (int p = 0; p < 3; ++p) {
            const double d = (p + 1) / 4.0;
            double s = 0;
            for (int k = 0; k < 12; ++k) {
                const double x = (k - 5) - d;  // sample k is at -5..+6 around the gap
                const double sinc = std::abs(x) < 1e-12 ? 1.0 : std::sin(pi * x) / (pi * x);
                const double win = 0.5 + 0.5 * std::cos(pi * x / 6.5);  // Hann over +-6.5 samples
                h[p][k] = sinc * win;
                s += h[p][k];
            }
            double a = 0;
            for (int k = 0; k < 12; ++k) {
                h[p][k] /= s;  // 0 dB at low frequencies
                a += std::abs(h[p][k]);
            }
            sumAbs = std::max(sumAbs, a);
        }
    }
};
const PeakInterpolator kPeak;
}  // namespace

void SoundLevelMeter::push(const float *samples, std::size_t n, std::size_t stride)
{
    const int start = historyAt_;
    for (int w = 0; w < kWeightings; ++w) {
        auto &hist = history_[w];
        int at = start;
        double histMax = 0;
        for (double v : hist)
            histMax = std::max(histMax, std::abs(v));
        WeightingFilter &f = filters_[w];
        double fast = fast_[w], slow = slow_[w];
        double sum = 0.0, peak = interval_.peak[w];
        double maxF = interval_.maxFast[w], maxS = interval_.maxSlow[w];
        double minF = interval_.minFast[w], minS = interval_.minSlow[w];
        for (std::size_t i = 0; i < n; ++i) {
            const double y = f.process(samples[i * stride]);
            const double sq = y * y;
            sum += sq;
            peak = std::max(peak, std::abs(y));
            hist[static_cast<std::size_t>(at)] = y;
            at = (at + 1) % kPeakTaps;
            histMax = std::max(histMax, std::abs(y));
            if (histMax * kPeak.sumAbs > peak) {
                // Between the two middle samples of the last 12 (6 samples ago).
                for (const auto &h : kPeak.h) {
                    double v = 0;
                    for (int k = 0; k < kPeakTaps; ++k)
                        v += h[static_cast<std::size_t>(k)] * hist[static_cast<std::size_t>((at + k) % kPeakTaps)];
                    peak = std::max(peak, std::abs(v));
                }
                histMax = 0;
                for (double v : hist)
                    histMax = std::max(histMax, std::abs(v));
            }
            fast += (sq - fast) * alphaFast_;
            slow += (sq - slow) * alphaSlow_;
            maxF = std::max(maxF, fast);
            maxS = std::max(maxS, slow);
            minF = std::min(minF, fast);
            minS = std::min(minS, slow);
        }
        fast_[w] = fast;
        slow_[w] = slow;
        interval_.sumSquares[w] += sum;
        interval_.peak[w] = peak;
        interval_.maxFast[w] = maxF;
        interval_.maxSlow[w] = maxS;
        interval_.minFast[w] = minF;
        interval_.minSlow[w] = minS;
    }
    historyAt_ = static_cast<int>((static_cast<std::size_t>(start) + n) % kPeakTaps);
    interval_.samples += n;
}

SoundLevelMeter::Interval SoundLevelMeter::takeInterval()
{
    Interval r = interval_;
    clearInterval();
    return r;
}

}  // namespace ap::dsp
