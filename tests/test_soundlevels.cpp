// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/SoundLevels.h"
#include "check.h"

#include <cmath>
#include <vector>

using namespace ap::analysis;
using ap::dsp::Weighting;

namespace {
constexpr double kPi = 3.141592653589793;

// Two interleaved channels: channel 0 a 1 kHz sine of the given amplitude,
// channel 1 silence (or full-scale clicks).
struct Feeder {
    double rate;
    std::size_t t = 0;
    void run(SoundLevels &levels, double amplitude, double seconds, bool clip1 = false)
    {
        const std::size_t frames = static_cast<std::size_t>(seconds * rate);
        std::vector<float> buf(1024 * 2);
        std::size_t done = 0;
        while (done < frames) {
            const std::size_t n = std::min<std::size_t>(1024, frames - done);
            for (std::size_t i = 0; i < n; ++i, ++t) {
                buf[2 * i] = static_cast<float>(amplitude * std::sin(2.0 * kPi * 1000.0 * static_cast<double>(t) / rate));
                buf[2 * i + 1] = clip1 && t % 4800 == 0 ? 1.0f : 0.0f;
            }
            levels.push(buf.data(), n);
            done += n;
        }
    }
};

void levels(double rate)
{
    SoundLevels s;
    s.configure(rate, {0, 1}, 2);
    Feeder f{rate};
    f.run(s, 0.1, 10.0);  // 1 kHz at -20 dBFS (A, C and Z read the same at 1 kHz)
    for (Weighting w : {Weighting::A, Weighting::C, Weighting::Z}) {
        CHECK_NEAR(s.value(0, {LevelKind::Fast, w}), -20.0, 0.1);
        CHECK_NEAR(s.value(0, {LevelKind::Slow, w}), -20.0, 0.1);
        CHECK_NEAR(s.value(0, {LevelKind::Leq, w, 0}), -20.0, 0.1);
        CHECK_NEAR(s.value(0, {LevelKind::Peak, w}), -20.0 + 3.01, 0.1);
    }
    CHECK_NEAR(s.elapsedSeconds(), 10.0 - 0.5, 0.11);  // the first 0.5 s settle the meters
    CHECK(!s.overloadSinceReset(0));
    CHECK(!s.overloadSinceReset(1));

    f.run(s, 0.01, 10.0);  // then 10 s at -40 dBFS
    CHECK_NEAR(s.value(0, {LevelKind::Fast, Weighting::A}), -40.0, 0.1);
    CHECK_NEAR(s.value(0, {LevelKind::Leq, Weighting::A, 1}), -40.0, 0.1);
    CHECK_NEAR(s.value(0, {LevelKind::Leq, Weighting::A, 10}), -40.0, 0.2);
    // Since the reset: mean of the two mean squares (9.5 s and 10 s).
    const double expected = 10.0 * std::log10((9.5 * 0.01 + 10.0 * 0.0001) / 19.5);
    CHECK_NEAR(s.value(0, {LevelKind::Leq, Weighting::A, 0}), expected, 0.1);
    // A 20 s window holds both halves (10 s each).
    CHECK_NEAR(s.value(0, {LevelKind::Leq, Weighting::A, 20}), 10.0 * std::log10((0.01 + 0.0001) / 2.0), 0.1);
    CHECK_NEAR(s.value(0, {LevelKind::FastMax, Weighting::A}), -20.0, 0.1);
    CHECK_NEAR(s.value(0, {LevelKind::FastMin, Weighting::A}), -40.0, 0.1);
    CHECK_NEAR(s.history(0, Weighting::A, 0), -40.0, 0.1);
    CHECK_NEAR(s.history(0, Weighting::A, 150), -20.0, 0.1);  // 15 s ago
    CHECK(s.historySize() == 200);
    // The long history: one value per second.
    CHECK(s.longHistorySize() == 20);
    CHECK_NEAR(s.longLeq(0, Weighting::A, 0), -40.0, 0.1);
    CHECK_NEAR(s.longLeq(0, Weighting::A, 15), -20.0, 0.1);
    CHECK_NEAR(s.longMax(0, Weighting::A, 15), -20.0, 0.1);
    CHECK(std::isnan(s.longLeq(0, Weighting::A, 20)));

    // A new measurement: maxima and Leq start again.
    s.reset();
    CHECK(std::isnan(s.value(0, {LevelKind::Leq, Weighting::A, 0})));
    f.run(s, 0.01, 2.0);
    CHECK_NEAR(s.value(0, {LevelKind::Leq, Weighting::A, 0}), -40.0, 0.1);
    CHECK_NEAR(s.value(0, {LevelKind::FastMax, Weighting::A}), -40.0, 0.1);
    CHECK_NEAR(s.elapsedSeconds(), 2.0, 0.11);

    // Full-scale samples on channel 1 are reported as overload.
    f.run(s, 0.01, 1.0, true);
    CHECK(s.overloadSinceReset(1));
    CHECK(s.overloadRecently(1, 30));
    CHECK(!s.overloadSinceReset(0));
    f.run(s, 0.01, 4.0);
    CHECK(!s.overloadRecently(1, 30));
    CHECK(s.overloadSinceReset(1));
}
}  // namespace

int main()
{
    levels(48000.0);
    levels(44100.0);
    return testResult("test_soundlevels");
}
