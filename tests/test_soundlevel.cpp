// SPDX-License-Identifier: GPL-3.0-only
#include "check.h"
#include "dsp/MicCorrection.h"
#include "dsp/SoundLevel.h"
#include "dsp/Weighting.h"

#include <cmath>
#include <cstdio>
#include <vector>

using namespace ap::dsp;

namespace {
constexpr double kPi = 3.141592653589793;

std::vector<float> sine(double hz, double amplitude, double seconds, double rate)
{
    std::vector<float> v(static_cast<std::size_t>(seconds * rate));
    for (std::size_t i = 0; i < v.size(); ++i)
        v[i] = static_cast<float>(amplitude * std::sin(2.0 * kPi * hz * static_cast<double>(i) / rate));
    return v;
}

// The digital weighting filters follow the standard curve closely up to
// 8 kHz and stay inside the class 1 limits above.
void weightingFilters(double rate)
{
    for (Weighting w : {Weighting::A, Weighting::C}) {
        WeightingFilter f;
        f.configure(w, rate);
        for (double hz : {20.0, 31.5, 63.0, 125.0, 250.0, 500.0, 1000.0, 2000.0, 4000.0})
            CHECK_NEAR(f.responseDb(hz), weightingDb(w, hz), 0.1);
        CHECK_NEAR(f.responseDb(8000.0), weightingDb(w, 8000.0), 0.3);  // class 1: +1.5/-2.5
        // IEC 61672-1 class 1 limits: 10 kHz +2.0/-3.0, 12.5 kHz +3.0/-6.0, 16 kHz +3.5/-17.
        const double e10 = f.responseDb(10000.0) - weightingDb(w, 10000.0);
        const double e12 = f.responseDb(12500.0) - weightingDb(w, 12500.0);
        const double e16 = f.responseDb(16000.0) - weightingDb(w, 16000.0);
        std::printf("rate %g weighting %d: error 10k %.2f, 12.5k %.2f, 16k %.2f dB\n", rate, static_cast<int>(w),
                    e10, e12, e16);
        CHECK(e10 <= 2.0 && e10 >= -3.0);
        CHECK(e12 <= 3.0 && e12 >= -6.0);
        CHECK(e16 <= 3.5 && e16 >= -17.0);
        CHECK(std::abs(e10) < 0.5 && std::abs(e12) < 0.5);  // in practice much closer
    }
}

void sineLevels()
{
    const double rate = 48000.0;
    SoundLevelMeter m;
    m.configure(rate);
    const auto s = sine(1000.0, 0.5, 8.0, rate);  // -6.02 dBFS
    m.push(s.data(), s.size() / 2);  // settle first (filters, Slow)
    m.takeInterval();
    m.push(s.data() + s.size() / 2, s.size() / 2);
    const auto iv = m.takeInterval();
    for (Weighting w : {Weighting::Z, Weighting::A, Weighting::C}) {
        const int i = static_cast<int>(w);
        CHECK_NEAR(levelDb(m.fast(w)), -6.02, 0.1);
        CHECK_NEAR(levelDb(m.slow(w)), -6.02, 0.1);
        CHECK_NEAR(levelDb(iv.sumSquares[i] / static_cast<double>(iv.samples)), -6.02, 0.05);
        CHECK_NEAR(peakDb(iv.peak[i]), -6.02 + 3.01, 0.1);  // a sine's peak level is 3 dB higher
    }
    // A-weighting of 100 Hz is -19.1 dB.
    SoundLevelMeter m2;
    m2.configure(rate);
    const auto low = sine(100.0, 1.0, 8.0, rate);
    m2.push(low.data(), low.size());
    CHECK_NEAR(levelDb(m2.slow(Weighting::A)), -19.1, 0.2);
    CHECK_NEAR(levelDb(m2.slow(Weighting::Z)), 0.0, 0.1);
}

// Fast: 0.125 s time constant; after the sound stops the level falls by
// 34.7 dB per second (Slow: 4.3 dB per second).
void timeWeighting()
{
    const double rate = 48000.0;
    SoundLevelMeter m;
    m.configure(rate);
    auto on = sine(1000.0, 1.0, 0.125, rate);
    m.push(on.data(), on.size());
    CHECK_NEAR(levelDb(m.fast(Weighting::Z)), 10.0 * std::log10(1.0 - std::exp(-1.0)), 0.15);
    on = sine(1000.0, 1.0, 5.0, rate);
    m.push(on.data(), on.size());
    const double fast0 = levelDb(m.fast(Weighting::Z)), slow0 = levelDb(m.slow(Weighting::Z));
    std::vector<float> silence(static_cast<std::size_t>(rate), 0.0f);
    m.push(silence.data(), silence.size());
    CHECK_NEAR(fast0 - levelDb(m.fast(Weighting::Z)), 34.7, 0.3);
    CHECK_NEAR(slow0 - levelDb(m.slow(Weighting::Z)), 4.34, 0.1);
}

void micCorrection()
{
    MicCorrection c({{1000.0, 0.0}, {100.0, -2.0}, {10000.0, 3.0}, {-5.0, 9.0}});
    CHECK(c.points().size() == 3);
    CHECK_NEAR(c.db(100.0), -2.0, 1e-9);
    CHECK_NEAR(c.db(10.0), -2.0, 1e-9);        // below the first point: first value
    CHECK_NEAR(c.db(20000.0), 3.0, 1e-9);      // above the last point: last value
    CHECK_NEAR(c.db(std::sqrt(100.0 * 1000.0)), -1.0, 1e-9);  // halfway on a log axis
    CHECK_NEAR(c.db(std::sqrt(1000.0 * 10000.0)), 1.5, 1e-9);
    CHECK(!c.hasPhase());
    CHECK_NEAR(c.phaseDeg(500.0), 0.0, 1e-12);
    MicCorrection p({{100.0, 0.0, -10.0}, {1000.0, 0.0, 10.0}});
    CHECK(p.hasPhase());
    CHECK_NEAR(p.phaseDeg(std::sqrt(100.0 * 1000.0)), 0.0, 1e-9);
    CHECK(MicCorrection().db(1000.0) == 0.0);
}
}  // namespace

void peakBetweenSamples()
{
    // High tones whose samples miss the crest (a plain sample peak would read
    // up to 6 dB low at 16 kHz): the peak must be within 0.5 dB.
    const double rate = 48000.0;
    for (double hz : {8000.0, 10000.0, 16000.0})
        for (double phase : {0.0, 0.3, 0.7}) {
            SoundLevelMeter m;
            m.configure(rate);
            std::vector<float> x(48000);
            for (std::size_t i = 0; i < x.size(); ++i)
                x[i] = static_cast<float>(0.5 * std::sin(2.0 * 3.141592653589793 * hz * static_cast<double>(i) / rate + phase));
            m.push(x.data(), x.size());
            const auto iv = m.takeInterval();
            CHECK_NEAR(peakDb(iv.peak[static_cast<int>(Weighting::Z)]), -6.02 + 3.01, 0.5);
        }
}

int main()
{
    peakBetweenSamples();
    weightingFilters(48000.0);
    weightingFilters(44100.0);
    weightingFilters(96000.0);
    sineLevels();
    timeWeighting();
    micCorrection();
    return testResult("test_soundlevel");
}
