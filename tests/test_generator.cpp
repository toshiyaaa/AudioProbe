// SPDX-License-Identifier: GPL-3.0-only
#include "check.h"
#include "dsp/Fft.h"
#include "dsp/Generator.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <vector>

using ap::dsp::Generator;
using ap::dsp::Signal;

namespace {
constexpr double kRate = 48000.0;
constexpr unsigned kBlock = 480;  // 10 ms

double dbToAmp(double db) { return std::pow(10.0, db / 20.0); }

// Runs the generator for `seconds` on `channels` channels, returns channel `ch`.
std::vector<float> run(Generator &g, double seconds, unsigned channels = 1, unsigned ch = 0)
{
    std::vector<float> out;
    std::vector<float> block(kBlock * channels);
    const auto blocks = static_cast<unsigned>(seconds * kRate / kBlock);
    for (unsigned b = 0; b < blocks; ++b) {
        g.process(block.data(), kBlock, channels);
        for (unsigned f = 0; f < kBlock; ++f)
            out.push_back(block[f * channels + ch]);
    }
    return out;
}

double rms(const std::vector<float> &v, size_t from = 0)
{
    double s = 0;
    for (size_t i = from; i < v.size(); ++i)
        s += double(v[i]) * v[i];
    return std::sqrt(s / double(v.size() - from));
}

float peak(const std::vector<float> &v, size_t from = 0, size_t to = SIZE_MAX)
{
    float p = 0;
    for (size_t i = from; i < std::min(to, v.size()); ++i)
        p = std::max(p, std::fabs(v[i]));
    return p;
}

// Average power per octave band around `centerHz` (Welch, Hann window).
double bandPower(const std::vector<float> &x, double centerHz)
{
    const size_t n = 8192;
    ap::dsp::RealFft fft(n);
    std::vector<float> frame(n);
    std::vector<std::complex<float>> spec(n / 2 + 1);
    std::vector<double> acc(n / 2 + 1, 0.0);
    int count = 0;
    for (size_t start = 0; start + n <= x.size(); start += n / 2, ++count) {
        for (size_t i = 0; i < n; ++i)
            frame[i] = x[start + i] * float(0.5 - 0.5 * std::cos(6.283185307179586 * i / n));
        fft.forward(frame.data(), spec.data());
        for (size_t k = 0; k < spec.size(); ++k)
            acc[k] += std::norm(spec[k]);
    }
    const double lo = centerHz / std::sqrt(2.0), hi = centerHz * std::sqrt(2.0);
    double sum = 0;
    for (size_t k = 0; k < acc.size(); ++k) {
        const double f = k * kRate / n;
        if (f >= lo && f < hi)
            sum += acc[k];
    }
    return sum / count;
}
}  // namespace

int main()
{
    // A new generator is stopped and silent.
    {
        Generator g;
        g.setSampleRate(kRate);
        CHECK(!g.isRunning());
        CHECK(g.levelDb() <= -30.0f);
        auto out = run(g, 0.5);
        CHECK(peak(out) == 0.0f);
        CHECK(g.isSilent());
    }

    // Sine level: 0 dBFS = full-scale sine. Fades in slowly, never overshoots.
    {
        Generator g;
        g.setSampleRate(kRate);
        g.setSignal(Signal::Sine);
        g.setFrequencyHz(1000.0f);
        g.setLevelDb(-20.0f);
        g.setRunning(true);
        auto out = run(g, 4.0);
        // After 0.25 s the fade-in has risen only ~10 dB from silence.
        CHECK(peak(out, 0, size_t(0.25 * kRate)) < dbToAmp(-70.0));
        // Never louder than the requested level.
        CHECK(peak(out) <= dbToAmp(-20.0) * 1.0001);
        // Settled: RMS of a sine with peak 0.1.
        const size_t settled = size_t(2.5 * kRate);
        CHECK_NEAR(20 * std::log10(peak(out, settled)), -20.0, 0.01);
        CHECK_NEAR(20 * std::log10(rms(out, settled)), -20.0 - 3.0103, 0.01);
        CHECK(!g.isSilent());

        // Stop: fades out and reports silent.
        g.setRunning(false);
        auto tail = run(g, 1.0);
        CHECK(peak(tail, tail.size() - kBlock) == 0.0f);
        CHECK(g.isSilent());
        // The first samples after stop are not louder than before (no jump).
        CHECK(peak(tail, 0, kBlock) <= dbToAmp(-20.0) * 1.0001);
    }

    // Noise RMS matches the sine RMS at the same level.
    for (Signal s : {Signal::WhiteNoise, Signal::PinkNoise}) {
        Generator g;
        g.setSampleRate(kRate);
        g.setSignal(s);
        g.setLevelDb(-20.0f);
        g.setRunning(true);
        auto out = run(g, 8.0);
        CHECK_NEAR(20 * std::log10(rms(out, size_t(3 * kRate))), -23.0103, 0.3);
    }

    // Noise at the highest level (and above it): its peaks stay below full scale.
    for (Signal s : {Signal::WhiteNoise, Signal::PinkNoise}) {
        Generator g;
        g.setSampleRate(kRate);
        g.setSignal(s);
        g.setLevelDb(0.0f);
        g.setRunning(true);
        auto out = run(g, 20.0);
        CHECK(peak(out, size_t(3 * kRate)) < 1.0f);
        const float top = s == Signal::PinkNoise ? Generator::kMaxPinkNoiseDb : Generator::kMaxWhiteNoiseDb;
        CHECK_NEAR(20 * std::log10(rms(out, size_t(3 * kRate))), top - 3.0103, 0.3);
    }

    // Spectrum: pink = equal power per octave, white = +3 dB per octave.
    {
        Generator pink, white;
        for (Generator *g : {&pink, &white}) {
            g->setSampleRate(kRate);
            g->setLevelDb(-10.0f);
            g->setRunning(true);
        }
        white.setSignal(Signal::WhiteNoise);
        auto p = run(pink, 22.0);
        auto w = run(white, 22.0);
        p.erase(p.begin(), p.begin() + size_t(2 * kRate));
        w.erase(w.begin(), w.begin() + size_t(2 * kRate));
        const double pinkDiff = 10 * std::log10(bandPower(p, 4000) / bandPower(p, 125));
        const double whiteDiff = 10 * std::log10(bandPower(w, 4000) / bandPower(w, 125));
        CHECK_NEAR(pinkDiff, 0.0, 1.0);
        CHECK_NEAR(whiteDiff, 15.05, 1.0);
    }

    // Channel mask: only the selected outputs carry the signal.
    {
        Generator g;
        g.setSampleRate(kRate);
        g.setChannelMask(0x2);  // second channel only
        g.setLevelDb(-20.0f);
        g.setRunning(true);
        auto c0 = run(g, 1.0, 3, 0);
        CHECK(peak(c0) == 0.0f);
        Generator g2;
        g2.setSampleRate(kRate);
        g2.setChannelMask(0x2);
        g2.setLevelDb(-20.0f);
        g2.setRunning(true);
        auto c1 = run(g2, 1.0, 3, 1);
        CHECK(peak(c1) > 0.0f);
    }

    // One-shot (measurement sweep): played once at the output level, exactly,
    // without the fade; then silence; the running signal is held meanwhile.
    {
        Generator g;
        g.setSampleRate(kRate);
        g.setLevelDb(-20.0f);
        std::vector<float> shot(5000);
        for (size_t i = 0; i < shot.size(); ++i)
            shot[i] = static_cast<float>(std::sin(0.01 * double(i)));
        CHECK(g.playOnce(shot.data(), shot.size()));
        CHECK(g.oneShotActive());
        CHECK(!g.playOnce(shot.data(), shot.size()));  // busy
        auto out = run(g, 0.5);
        double err = 0;
        for (size_t i = 0; i < shot.size(); ++i)
            err = std::max(err, std::abs(double(out[i]) - 0.1 * shot[i]));
        CHECK(err < 1e-5);
        CHECK(peak(out, shot.size()) == 0.0f);
        CHECK(!g.oneShotActive());

        // Cancel: fades out within 5 ms.
        std::vector<float> ones(48000, 1.0f);
        CHECK(g.playOnce(ones.data(), ones.size()));
        auto a = run(g, 0.1);
        g.cancelOneShot();
        auto b = run(g, 0.1);
        CHECK(peak(a, a.size() - kBlock) > 0.09f);
        CHECK(peak(b, size_t(0.006 * kRate) + kBlock) == 0.0f);
        CHECK(!g.oneShotActive());
    }

    // Level is clamped to the allowed range.
    {
        Generator g;
        g.setLevelDb(12.0f);
        CHECK(g.levelDb() == Generator::kMaxLevelDb);
    }

    return testResult("test_generator");
}
