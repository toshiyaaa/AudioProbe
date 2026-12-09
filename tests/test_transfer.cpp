// SPDX-License-Identifier: GPL-3.0-only
#include "check.h"
#include "dsp/DelayFinder.h"
#include "dsp/Fft.h"
#include "dsp/TransferFunction.h"

#include <cmath>
#include <complex>
#include <cstdint>
#include <vector>

using namespace ap::dsp;

namespace {
constexpr double kRate = 48000.0;
constexpr double kPi = 3.141592653589793;

std::vector<float> noise(std::size_t n, std::uint32_t seed)
{
    std::vector<float> v(n);
    std::uint32_t s = seed;
    for (auto &x : v) {
        s = s * 1664525u + 1013904223u;
        x = (static_cast<float>(s >> 8) / 16777216.0f - 0.5f) * 0.5f;
    }
    return v;
}

// y[n] = x[n - d]
std::vector<float> delayed(const std::vector<float> &x, std::size_t d)
{
    std::vector<float> y(x.size(), 0.0f);
    for (std::size_t i = d; i < x.size(); ++i)
        y[i] = x[i - d];
    return y;
}

TransferConfig config(AverageMode mode = AverageMode::Infinite)
{
    TransferConfig c;
    c.sampleRate = kRate;
    c.fftSize = 8192;
    c.hop = 2048;
    c.average = mode;
    return c;
}

float at(const TransferResult &r, const std::vector<float> &v, double hz)
{
    std::size_t best = 0;
    for (std::size_t i = 0; i < r.hz.size(); ++i)
        if (std::fabs(r.hz[i] - hz) < std::fabs(r.hz[best] - hz))
            best = i;
    return v[best];
}

TransferResult run(TransferAnalyzer &a, const std::vector<float> &x, const std::vector<float> &y, int fraction)
{
    a.push(x.data(), y.data(), x.size());
    CrossSpectra s;
    a.spectra(s);
    OctaveSmoother sm;
    sm.configure(a.binCount(), a.binHz(), logFrequencies(50.0, 16000.0, 48), fraction);
    TransferResult r;
    transferFromSpectra(s, sm, r);
    return r;
}

void testInverseFft()
{
    const RealFft fft(1024);
    auto x = noise(1024, 3);
    std::vector<std::complex<float>> X(fft.binCount());
    std::vector<float> back(1024);
    fft.forward(x.data(), X.data());
    fft.inverse(X.data(), back.data());
    double err = 0;
    for (std::size_t i = 0; i < x.size(); ++i)
        err = std::max(err, std::fabs(back[i] / 1024.0 - x[i]));
    CHECK(err < 1e-5);
}

void testGainAndPhase()
{
    // Half the level, no delay: -6.02 dB, 0 degrees, full coherence.
    auto x = noise(48000 * 3, 1);
    std::vector<float> y(x.size());
    for (std::size_t i = 0; i < x.size(); ++i)
        y[i] = 0.5f * x[i];
    TransferAnalyzer a(config());
    const auto r = run(a, x, y, 12);
    for (double hz : {100.0, 1000.0, 10000.0}) {
        CHECK_NEAR(at(r, r.magnitudeDb, hz), -6.0206, 0.01);
        CHECK_NEAR(at(r, r.phaseDeg, hz), 0.0, 0.1);
        CHECK(at(r, r.coherence, hz) > 0.999f);
    }
    // Inverted polarity: 180 degrees.
    for (auto &v : y)
        v = -v;
    TransferAnalyzer b(config());
    const auto r2 = run(b, x, y, 12);
    CHECK_NEAR(std::fabs(at(r2, r2.phaseDeg, 1000.0)), 180.0, 0.1);
}

void testKnownFilter()
{
    // y[n] = x[n] + x[n-1]: |H| = 2 cos(pi f / fs), phase = -pi f / fs.
    auto x = noise(48000 * 3, 2);
    std::vector<float> y(x.size());
    y[0] = x[0];
    for (std::size_t i = 1; i < x.size(); ++i)
        y[i] = x[i] + x[i - 1];
    TransferAnalyzer a(config());
    const auto r = run(a, x, y, 0);
    for (double hz : {200.0, 2000.0, 12000.0}) {
        const double f = at(r, r.hz, hz);
        CHECK_NEAR(at(r, r.magnitudeDb, hz), 20.0 * std::log10(2.0 * std::cos(kPi * f / kRate)), 0.05);
        CHECK_NEAR(at(r, r.phaseDeg, hz), -180.0 * f / kRate, 0.5);
    }
}

void testDelayCompensation()
{
    // The mic is 300 samples late. Uncompensated: phase turns fast. With the
    // delay set: flat phase.
    auto x = noise(48000 * 3, 4);
    const auto y = delayed(x, 300);
    TransferAnalyzer a(config());
    a.setDelay(300);
    const auto r = run(a, x, y, 12);
    for (double hz : {100.0, 1000.0, 10000.0}) {
        CHECK_NEAR(at(r, r.magnitudeDb, hz), 0.0, 0.05);
        CHECK_NEAR(at(r, r.phaseDeg, hz), 0.0, 0.5);
        CHECK(at(r, r.coherence, hz) > 0.99f);
    }
}

void testUnrelatedSignals()
{
    // Unrelated signals: coherence near 0.
    auto x = noise(48000 * 4, 5);
    auto y = noise(48000 * 4, 6);
    TransferAnalyzer a(config());
    const auto r = run(a, x, y, 3);
    CHECK(at(r, r.coherence, 1000.0) < 0.2f);
}

void testDelayFinder()
{
    auto x = noise(48000 * 2, 7);
    for (std::size_t d : {0u, 1u, 237u, 4800u}) {
        const auto y = delayed(x, d);
        DelayFinder f;
        f.configure(65536, 24000);
        f.push(x.data(), y.data(), x.size());
        const auto e = f.estimate();
        CHECK(e.found);
        CHECK_NEAR(e.samples, double(d), 0.5);
    }
    // Silence: nothing found.
    std::vector<float> z(70000, 0.0f);
    DelayFinder f;
    f.configure(65536, 24000);
    f.push(z.data(), z.data(), z.size());
    CHECK(!f.estimate().found);
    // Unrelated noise: nothing found.
    auto a = noise(70000, 8), b = noise(70000, 9);
    DelayFinder g;
    g.configure(65536, 24000);
    g.push(a.data(), b.data(), a.size());
    CHECK(!g.estimate().found);
}

void testSmoother()
{
    // A constant stays constant at every smoothing.
    std::vector<double> v(4097, 2.5);
    for (int fraction : {0, 3, 12, 48}) {
        OctaveSmoother sm;
        sm.configure(v.size(), kRate / 8192.0, logFrequencies(20.0, 20000.0, 24), fraction);
        std::vector<double> out(sm.hz().size());
        sm.apply(v.data(), out.data());
        for (double o : out)
            CHECK_NEAR(o, 2.5, 1e-9);
    }
    // 1/3 octave mean of a ramp v[k] = k equals the centre bin (symmetric in
    // bins only approximately, so allow 2 %).
    for (std::size_t k = 0; k < v.size(); ++k)
        v[k] = static_cast<double>(k);
    OctaveSmoother sm;
    std::vector<double> hz{1000.0};
    sm.configure(v.size(), kRate / 8192.0, hz, 3);
    double out = 0;
    sm.apply(v.data(), &out);
    const double lo = 1000.0 / std::pow(2.0, 1.0 / 6), hi = 1000.0 * std::pow(2.0, 1.0 / 6);
    CHECK_NEAR(out, (lo + hi) / 2 / (kRate / 8192.0), 0.02 * out);
}
void testReflectionSmoothing()
{
    // A noise-free linear system with one reflection (-3 dB, 5 ms):
    // H = 1 + 0.7 e^(-j w 5 ms). Its coherence is 1 at every smoothing, and a
    // stored trace (per-bin H) gives the same result as the live spectra.
    auto x = noise(48000 * 4, 21);
    std::vector<float> y(x.size());
    for (std::size_t i = 0; i < x.size(); ++i)
        y[i] = x[i] + (i >= 240 ? 0.7f * x[i - 240] : 0.0f);
    TransferAnalyzer a(config());
    a.push(x.data(), y.data(), x.size());
    CrossSpectra s;
    a.spectra(s);
    std::vector<std::complex<double>> h(s.gxy.size());
    std::vector<double> coh(s.gxy.size());
    for (std::size_t k = 0; k < h.size(); ++k) {
        h[k] = s.gxy[k] / s.gxx[k];
        coh[k] = std::norm(s.gxy[k]) / (s.gxx[k] * s.gyy[k]);
    }
    for (int fraction : {3, 6, 12}) {
        OctaveSmoother sm;
        sm.configure(a.binCount(), a.binHz(), logFrequencies(50.0, 16000.0, 48), fraction);
        TransferResult live, stored;
        transferFromSpectra(s, sm, live);
        transferFromBins(h, coh, sm, stored);
        for (double hz : {1000.0, 4000.0, 8000.0}) {
            CHECK(at(live, live.coherence, hz) > 0.97f);
            CHECK_NEAR(at(live, live.magnitudeDb, hz), at(stored, stored.magnitudeDb, hz), 0.01);
            CHECK_NEAR(at(live, live.coherence, hz), at(stored, stored.coherence, hz), 0.001);
        }
    }
    // 1/3 octave at 8 kHz spans many ripples: the power mean 1 + 0.7^2 (+1.73 dB).
    OctaveSmoother sm;
    sm.configure(a.binCount(), a.binHz(), logFrequencies(50.0, 16000.0, 48), 3);
    TransferResult r;
    transferFromSpectra(s, sm, r);
    CHECK_NEAR(at(r, r.magnitudeDb, 8000.0), 10.0 * std::log10(1.49), 0.3);
}

}  // namespace

int main()
{
    testReflectionSmoothing();
    testInverseFft();
    testGainAndPhase();
    testKnownFilter();
    testDelayCompensation();
    testUnrelatedSignals();
    testDelayFinder();
    testSmoother();
    return testResult("test_transfer");
}
