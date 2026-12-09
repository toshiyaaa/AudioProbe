// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/Assessment.h"
#include "analysis/RoomAcoustics.h"
#include "check.h"

#include <cmath>
#include <random>
#include <vector>

using namespace ap::analysis;

namespace {
constexpr double kFs = 48000.0;

// A transfer function on 1/48 octave points: level `db`, a pure delay
// `delayMs` (phase -360 f t), a polarity, and coherence `coh`.
std::vector<TransferPoint> line(int perOctave, double delayMs, double coh, double extraDeg = 0)
{
    std::vector<TransferPoint> v;
    for (double f = 20.0; f <= 20000.0; f *= std::pow(2.0, 1.0 / perOctave)) {
        TransferPoint p;
        p.hz = f;
        p.db = -10.0;
        double d = -360.0 * f * delayMs / 1000.0 + extraDeg;
        d = std::fmod(d + 180.0, 360.0);
        if (d < 0)
            d += 360.0;
        p.deg = d - 180.0;
        p.coherence = coh;
        v.push_back(p);
    }
    return v;
}

void transfer_delay()
{
    // Aligned.
    {
        const auto a = assessTransfer(line(48, 0.0, 0.95), line(3, 0.0, 0.95));
        CHECK(a.delayJudged);
        CHECK(a.delayAligned);
        CHECK(!a.polarityDoubt);
        CHECK_NEAR(a.residualDelayMs, 0.0, 0.002);
        CHECK_NEAR(a.coherence, 0.95, 1e-9);
        CHECK(a.usableLowHz < 25.0 && a.usableHighHz > 19000.0);
        CHECK(a.peaks.empty() && a.dips.empty());
        CHECK_NEAR(a.maxDeviationDb, 0.0, 1e-9);
    }
    // Delay set 0.1 ms too short: the measured sound arrives later.
    for (double ms : {0.1, -0.1, 0.3}) {
        const auto a = assessTransfer(line(48, ms, 0.95), line(3, ms, 0.95));
        CHECK(a.delayJudged);
        CHECK(!a.delayAligned);
        CHECK_NEAR(a.residualDelayMs, ms, 0.003);
    }
    // Inverted polarity.
    {
        const auto a = assessTransfer(line(48, 0.0, 0.95, 180.0), line(3, 0.0, 0.95, 180.0));
        CHECK(a.delayAligned);
        CHECK(a.polarityDoubt);
    }
    // High frequencies not reliable: no judgement of the delay.
    {
        auto fine = line(48, 0.0, 0.95);
        for (auto &p : fine)
            if (p.hz > 2500.0)
                p.coherence = 0.3;
        const auto a = assessTransfer(fine, line(3, 0.0, 0.95));
        CHECK(!a.delayJudged);
        CHECK(a.usableHighHz < 2600.0 && a.usableHighHz > 2300.0);
        CHECK(a.coherenceHigh < 0.5 && a.coherenceLow > 0.9);
    }
}

void transfer_peaks_dips()
{
    auto fine = line(48, 0.0, 0.9);
    auto thirds = line(3, 0.0, 0.9);
    for (auto &p : thirds) {
        if (std::abs(p.hz / 160.0 - 1.0) < 0.05)
            p.db += 8.0;  // a peak, coherence good
        if (std::abs(p.hz / 100.0 - 1.0) < 0.05) {
            p.db -= 9.0;  // a dip with the coherence falling: a cancellation
            p.coherence = 0.55;
        }
        if (std::abs(p.hz / 2000.0 - 1.0) < 0.05)
            p.db -= 7.0;  // a dip with good coherence
    }
    const auto a = assessTransfer(fine, thirds);
    CHECK(a.peaks.size() == 1);
    CHECK(a.dips.size() == 2);
    if (a.peaks.size() == 1)
        CHECK_NEAR(a.peaks[0].deviationDb, 8.0, 1e-9);
    if (a.dips.size() == 2) {
        CHECK(a.dips[0].hz < 110.0 && a.dips[0].lowCoherence);
        CHECK(a.dips[1].hz > 1900.0 && !a.dips[1].lowCoherence);
    }
    CHECK_NEAR(a.referenceDb, -10.0, 1e-9);
}

std::vector<float> roomIr(double t60, double seconds, double noiseDb, unsigned seed = 1)
{
    std::mt19937 rng(seed);
    std::normal_distribution<double> g(0.0, 1.0);
    std::vector<float> h(static_cast<std::size_t>(seconds * kFs));
    const double noise = std::pow(10.0, noiseDb / 20.0);
    const double at = 0.01;
    for (std::size_t i = 0; i < h.size(); ++i) {
        const double t = static_cast<double>(i) / kFs - at;
        double v = t >= 0 ? g(rng) * std::exp(-6.907755 * t / t60) : 0.0;
        h[i] = static_cast<float>(v + noise * g(rng));
    }
    h[static_cast<std::size_t>(at * kFs)] = 4.0f;
    return h;
}

void room()
{
    // A single exponential decay of 0.8 s with a low background.
    {
        const RoomResult r = analyseRoom(roomIr(0.8, 2.5, -90.0), kFs, 1);
        const RoomAssessment a = assessRoom(r);
        CHECK(a.rtFrom == RoomAssessment::RtFrom::MidT30);
        CHECK_NEAR(a.rtSeconds, 0.8, 0.06);
        CHECK(a.rtClass == RoomAssessment::RtClass::Short);
        CHECK(std::isfinite(a.bassRatio));
        CHECK_NEAR(a.bassRatio, 1.0, 0.12);
        CHECK(std::isfinite(a.curvaturePercent) && std::abs(a.curvaturePercent) < 10.0);
        CHECK(!a.broadbandBentByLows);
        CHECK(a.dynamicRangeDb > 45.0);
        CHECK(a.stiClass != RoomAssessment::StiClass::None);
    }
    // Classes and the bass ratio from given band values.
    {
        RoomResult r;
        auto band = [](double hz, double t20, double t30) {
            BandResult b;
            b.centerHz = hz;
            b.t20.seconds = t20;
            b.t20.valid = true;
            b.t30.seconds = t30;
            b.t30.valid = true;
            b.edt.seconds = t30 * 0.6;
            b.edt.valid = true;
            b.d50 = 0.9;
            return b;
        };
        r.bands = {band(63, 0.92, 1.04), band(125, 0.51, 0.54), band(250, 0.42, 0.40), band(500, 0.30, 0.30),
                   band(1000, 0.30, 0.28), band(2000, 0.29, 0.31)};
        r.broadband = band(0, 0.38, 0.48);
        r.broadband.peakToNoiseDb = 56;
        r.sti = 0.91;
        r.drr = 4.8;
        const RoomAssessment a = assessRoom(r);
        CHECK_NEAR(a.rtSeconds, 0.29, 1e-9);
        CHECK(a.rtClass == RoomAssessment::RtClass::Dry);
        CHECK_NEAR(a.bassRatio, (0.54 + 0.40) / (0.30 + 0.28), 1e-9);
        CHECK_NEAR(a.lowT, 1.04, 1e-9);
        CHECK(a.broadbandBentByLows);
        CHECK_NEAR(a.edtRatio, 0.6, 1e-9);
        CHECK(a.stiClass == RoomAssessment::StiClass::Excellent);
        CHECK_NEAR(a.d50, 0.9, 1e-9);
    }
}
}  // namespace

void spectrum()
{
    // Third octave centres 25 Hz..20 kHz.
    std::vector<double> centres;
    for (int i = -16; i <= 13; ++i)
        centres.push_back(1000.0 * std::pow(2.0, i / 3.0));
    // Pink noise through a flat system: flat bands.
    {
        std::vector<BandLevel> b;
        for (double f : centres)
            b.push_back({f, 70.0});
        const auto a = assessNoiseResponse(b, 0.0);
        CHECK_NEAR(a.referenceDb, 70.0, 1e-9);
        CHECK(a.peaks.empty() && a.dips.empty());
        CHECK(a.low6AtEdge && a.high6AtEdge);
    }
    // White noise: +3 dB per octave is its own slope, not the system's.
    {
        std::vector<BandLevel> b;
        for (double f : centres)
            b.push_back({f, 70.0 + 3.0 * std::log2(f / 1000.0)});
        const auto a = assessNoiseResponse(b, 3.0);
        CHECK_NEAR(a.maxDeviationDb, 0.0, 1e-9);
        CHECK_NEAR(a.minDeviationDb, 0.0, 1e-9);
    }
    // A loudspeaker falling below 100 Hz (12 dB/octave) with a peak at 2 kHz.
    {
        std::vector<BandLevel> b;
        for (double f : centres) {
            double l = 70.0;
            if (f < 100.0)
                l -= 12.0 * std::log2(100.0 / f);
            if (std::abs(f / 2000.0 - 1.0) < 0.05)
                l += 8.0;
            b.push_back({f, l});
        }
        const auto a = assessNoiseResponse(b, 0.0);
        CHECK(!a.low6AtEdge);
        CHECK(a.low6Hz > 60.0 && a.low6Hz < 80.0);  // -6 dB at 71 Hz
        CHECK(a.peaks.size() == 1 && a.dips.empty());
    }
    // Noise rating: bands exactly on the NR 30 curve.
    {
        const double a[] = {35.5, 22.0, 12.0, 4.8, 0.0, -3.5, -6.1, -8.0};
        const double bb[] = {0.790, 0.870, 0.930, 0.974, 1.0, 1.015, 1.025, 1.030};
        std::vector<BandLevel> o;
        for (int i = 0; i < 8; ++i)
            o.push_back({62.5 * std::pow(2.0, i) * (i == 0 ? 63.0 / 62.5 : 1.0), a[i] + bb[i] * 30.0});
        o[1].hz = 125;
        CHECK(noiseRating(o) == 30);
        o[4].db += 5.0;  // 1 kHz 5 dB higher: NR 35
        CHECK(noiseRating(o) == 35);
    }
    // A hum at 100 Hz: 20 dB above its neighbours.
    {
        std::vector<BandLevel> t, fine;
        for (double f : centres)
            t.push_back({f, std::abs(f / 100.0 - 1.0) < 0.05 ? 60.0 : 40.0});
        for (double f = 20.0; f < 20000.0; f += 0.5)
            fine.push_back({f, std::abs(f - 100.0) < 0.1 ? 60.0 : 20.0});
        const auto tones = tonalComponents(t, fine);
        CHECK(tones.size() == 1);
        if (tones.size() == 1) {
            CHECK_NEAR(tones[0].hz, 100.0, 0.01);
            CHECK(tones[0].mains);
            CHECK_NEAR(tones[0].prominenceDb, 20.0, 1e-9);
        }
        t[0].db = 40.0;
        for (auto &x : t)
            x.db = 40.0;
        CHECK(tonalComponents(t, fine).empty());
    }
    // Two seats: 4 dB louder overall, and 5 dB more at 250 Hz.
    {
        std::vector<BandLevel> m1, m2;
        for (double f : centres) {
            m1.push_back({f, 70.0});
            m2.push_back({f, 74.0 + (std::abs(f / 250.0 - 1.0) < 0.05 ? 5.0 : 0.0)});
        }
        const auto s = assessSpread({m1, m2});
        CHECK_NEAR(s.levelSpreadDb, 4.0, 1e-9);
        CHECK_NEAR(s.shapeMedianDb, 0.0, 1e-9);
        CHECK_NEAR(s.shapeMaxDb, 5.0, 1e-9);
        CHECK(std::abs(s.shapeMaxHz / 250.0 - 1.0) < 0.05);
    }
}

int main()
{
    spectrum();
    transfer_delay();
    transfer_peaks_dips();
    room();
    return testResult("test_assessment");
}
