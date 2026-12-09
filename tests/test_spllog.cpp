// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/SplLog.h"
#include "check.h"

#include <cmath>
#include <vector>

using namespace ap::analysis;
using ap::dsp::Weighting;

namespace {
constexpr double kPi = 3.141592653589793;
constexpr auto A = static_cast<std::size_t>(Weighting::A);

// One channel: a 1 kHz sine; every completed block goes into the log.
struct Run {
    double rate = 48000.0;
    std::size_t t = 0;
    std::int64_t nowMs = 1'000'000;
    void feed(SoundLevels &levels, SplLog &log, double amplitude, double seconds)
    {
        const auto frames = static_cast<std::size_t>(seconds * rate);
        std::vector<float> buf(960);
        for (std::size_t done = 0; done < frames;) {
            const std::size_t n = std::min<std::size_t>(buf.size(), frames - done);
            for (std::size_t i = 0; i < n; ++i, ++t)
                buf[i] = static_cast<float>(amplitude * std::sin(2.0 * kPi * 1000.0 * static_cast<double>(t) / rate));
            const std::size_t blocks = levels.push(buf.data(), n);
            for (std::size_t b = 0; b < blocks; ++b) {
                nowMs += 100;
                log.addBlock({&levels.block(0, b)}, nowMs);
            }
            done += n;
        }
    }
};

void rows()
{
    SoundLevels levels;
    levels.configure(48000.0, {0}, 1);
    SplLog log;
    log.start({{"Input 1", "Mic", "Maker", 120.0}}, 1, 0);
    Run r;
    r.feed(levels, log, 0.1, 5.5);   // -20 dBFS; the first 0.5 s settle the meters
    r.feed(levels, log, 0.01, 5.0);  // -40 dBFS
    log.finish();
    // 10 s logged (5 + 5), 1 s rows.
    CHECK(log.rows().size() == 10);
    CHECK_NEAR(log.seconds(), 10.0, 0.05);
    CHECK_NEAR(log.rows()[1].channels[0].leq[A], -20.0, 0.1);
    CHECK_NEAR(log.rows()[8].channels[0].leq[A], -40.0, 0.1);
    CHECK_NEAR(log.rows()[8].channels[0].peak[A], -40.0 + 3.01, 0.1);
    CHECK(log.rows()[1].startMs - log.rows()[0].startMs == 1000);
    CHECK(!log.rows()[3].channels[0].overload);

    const SplLogSummary s = log.summary(0);
    CHECK_NEAR(s.seconds, 10.0, 0.05);
    CHECK_NEAR(s.leq[A], 10.0 * std::log10((0.01 + 0.0001) / 2.0), 0.1);
    CHECK_NEAR(s.maxFast[A], -20.0, 0.2);
    CHECK_NEAR(s.minFast[A], -40.0, 0.3);
    // Half the time at -20, half at -40: L10 near -20, L90 near -40.
    CHECK_NEAR(s.l10, -20.0, 0.3);
    CHECK_NEAR(s.l90, -40.0, 0.3);

    // Combined into 5 s rows: the first all at -20 dBFS, the second at -40.
    const auto g = log.grouped(5);
    CHECK(g.size() == 2);
    CHECK_NEAR(g[0].seconds, 5.0, 0.05);
    CHECK_NEAR(g[0].channels[0].leq[A], -20.0, 0.1);
    CHECK_NEAR(g[1].channels[0].leq[A], -40.0, 0.1);
    CHECK_NEAR(g[0].channels[0].maxFast[A], -20.0, 0.2);
    // Into one row: the same as the summary.
    const auto one = log.grouped(10);
    CHECK(one.size() == 1);
    CHECK_NEAR(one[0].channels[0].leq[A], s.leq[A], 0.01);
}

void longer_interval()
{
    SoundLevels levels;
    levels.configure(48000.0, {0}, 1);
    SplLog log;
    log.start({{"Input 1", "", "", std::nan("")}}, 10, 0);
    Run r;
    r.feed(levels, log, 0.1, 25.5);
    CHECK(log.rows().size() == 2);  // 25 s: two full 10 s rows, 5 s waiting
    log.finish();
    CHECK(log.rows().size() == 3);
    CHECK_NEAR(log.rows()[2].seconds, 5.0, 0.05);
    CHECK_NEAR(log.rows()[2].channels[0].leq[A], -20.0, 0.1);
}

void exceeded()
{
    std::vector<float> v;
    for (int i = 1; i <= 100; ++i)
        v.push_back(static_cast<float>(i));
    CHECK_NEAR(SplLog::exceeded(v, 10), 90.1, 0.01);
    CHECK_NEAR(SplLog::exceeded(v, 50), 50.5, 0.01);
    CHECK_NEAR(SplLog::exceeded(v, 90), 10.9, 0.01);
    CHECK(std::isnan(SplLog::exceeded({}, 50)));
}
}  // namespace

int main()
{
    rows();
    longer_interval();
    exceeded();
    return testResult("test_spllog");
}
