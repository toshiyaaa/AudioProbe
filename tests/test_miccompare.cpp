// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/MicCompare.h"
#include "check.h"

#include <cmath>
#include <complex>
#include <vector>

using namespace ap::analysis;

namespace {
constexpr double kPi = 3.141592653589793;
using cd = std::complex<double>;

// A first-order high shelf: 0 dB in the lows, +4 dB in the highs.
cd shelf(double f)
{
    const cd s(0.0, 2.0 * kPi * f);
    const double w1 = 2.0 * kPi * 4000.0, w2 = w1 * std::pow(10.0, 4.0 / 20.0);
    return (s + w1) / (s + w2) * (w2 / w1);
}
double shelfDb(double f) { return 20.0 * std::log10(std::abs(shelf(f))); }

// Transfer function: direct sound after `delay` s, times the mic `mic`,
// plus (optionally) a reflection `echo` s later at half the level.
TransferTake take(bool targetMic, double echo, double gainDb = 0.0)
{
    TransferTake t;
    const std::size_t bins = 8193;
    t.binHz = 48000.0 / 16384.0;
    t.h.resize(bins);
    t.coherence.assign(bins, 0.99);
    const double g = std::pow(10.0, gainDb / 20.0);
    for (std::size_t k = 0; k < bins; ++k) {
        const double f = static_cast<double>(k) * t.binHz;
        const double w = 2.0 * kPi * f;
        cd h = std::polar(1.0, -w * 0.002);
        if (echo > 0)
            h += 0.5 * std::polar(1.0, -w * (0.002 + echo));
        if (targetMic)
            h *= shelf(f);
        t.h[k] = g * h;
    }
    return t;
}

std::vector<double> grid()
{
    std::vector<double> hz;
    for (double f = 20.0; f <= 20000.0; f *= std::pow(2.0, 1.0 / 12.0))
        hz.push_back(f);
    return hz;
}

void gate_removes_reflection()
{
    const auto hz = grid();
    // The target mic stood where a reflection arrives 8 ms after the direct sound.
    const auto r = compareMics({take(false, 0)}, {take(true, 0.008, -6.0)}, 0.005, hz, 12, nullptr);
    CHECK_NEAR(r.lowHz, 300.0, 1.0);
    const double ref1k = shelfDb(1000.0);
    double worst = 0;
    for (std::size_t i = 0; i < hz.size(); ++i)
        if (hz[i] >= 600 && hz[i] <= 16000)  // one octave above the gate's limit
            worst = std::max(worst, std::fabs(r.db[i] - (shelfDb(hz[i]) - ref1k)));
    CHECK(worst < 0.5);
    CHECK_NEAR(r.maxSpread, 0.0, 1e-9);  // one take each: no spread

    // Without the window the reflection shows as ripples of several dB.
    const auto full = compareMics({take(false, 0)}, {take(true, 0.008)}, 0.0, hz, 12, nullptr);
    double ripple = 0;
    for (std::size_t i = 0; i < hz.size(); ++i)
        if (hz[i] >= 600 && hz[i] <= 16000)
            ripple = std::max(ripple, std::fabs(full.db[i] - (shelfDb(hz[i]) - ref1k)));
    CHECK(ripple > 2.0);
}

void reference_response_and_takes()
{
    const auto hz = grid();
    // The reference itself falls 3 dB above 10 kHz (known from its calibration file):
    // the target's response is the difference plus the reference's response.
    auto refDb = [](double f) { return f > 10000.0 ? -3.0 : 0.0; };
    const auto r = compareMics({take(false, 0), take(false, 0)}, {take(true, 0), take(true, 0, 1.0)}, 0.005, hz,
                               12, refDb);
    for (std::size_t i = 0; i < hz.size(); ++i) {
        if (hz[i] < 600)
            continue;
        const double expect = shelfDb(hz[i]) - shelfDb(1000.0) + (hz[i] > 10000.0 ? -3.0 : 0.0);
        if (std::fabs(std::log2(hz[i] / 10000.0)) > 0.1)  // away from the step
            CHECK_NEAR(r.db[i], expect, 0.5);
    }
    // The second target take was 1 dB louder: a level, not a response difference.
    CHECK(r.maxSpread < 0.05);

    // A second target take with a reflection (moved closer to a wall) and no
    // time window: the takes differ, and the spread shows it.
    const auto s = compareMics({take(false, 0), take(false, 0)}, {take(true, 0), take(true, 0.004)}, 0.0, hz, 12,
                               nullptr);
    CHECK(s.maxSpread > 1.0);
}
}  // namespace

int main()
{
    gate_removes_reflection();
    reference_response_and_takes();
    return testResult("test_miccompare");
}
