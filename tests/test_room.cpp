// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/ImpulseResponse.h"
#include "analysis/RoomAcoustics.h"
#include "analysis/Waterfall.h"
#include "check.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>

using namespace ap::analysis;

namespace {
constexpr double kPi = 3.141592653589793;
constexpr double kFs = 48000.0;

// Exponentially decaying noise: reverberation time t60, starting at `at`
// seconds, plus a steady background noise `noiseDb` below the start.
std::vector<float> roomIr(double t60, double seconds, double at, double noiseDb, unsigned seed = 1)
{
    std::mt19937 rng(seed);
    std::normal_distribution<double> g(0.0, 1.0);
    std::vector<float> h(static_cast<std::size_t>(seconds * kFs));
    const double noise = std::pow(10.0, noiseDb / 20.0);
    for (std::size_t i = 0; i < h.size(); ++i) {
        const double t = static_cast<double>(i) / kFs - at;
        double v = t >= 0 ? g(rng) * std::exp(-6.907755 * t / t60) : 0.0;
        v += noise * g(rng);
        h[i] = static_cast<float>(v);
    }
    // A clear first arrival.
    h[static_cast<std::size_t>(at * kFs)] = 4.0f;
    return h;
}

double expectedSti(double t60)
{
    const double freqs[14] = {0.63, 0.8, 1.0, 1.25, 1.6, 2.0, 2.5, 3.15, 4.0, 5.0, 6.3, 8.0, 10.0, 12.5};
    double mti = 0;
    for (double f : freqs) {
        const double m = 1.0 / std::sqrt(1.0 + std::pow(2.0 * kPi * f * t60 / 13.8155, 2.0));
        const double snr = std::clamp(10.0 * std::log10(m / (1.0 - m)), -15.0, 15.0);
        mti += (snr + 15.0) / 30.0;
    }
    mti /= 14.0;
    // Same MTI in all bands: the weights add up to 1.381 - 0.381 = 1.
    return mti;
}

void sweep_deconvolution()
{
    SweepSpec s;
    s.seconds = 2.0;
    const std::vector<float> x = makeSweep(s);
    CHECK(x.size() == 96000);
    // Room: direct sound after 100 samples, a reflection at half level after 2000.
    std::vector<float> y(x.size() + 48000, 0.0f);
    for (std::size_t i = 0; i < x.size(); ++i) {
        y[i + 100] += x[i];
        y[i + 2000] += 0.5f * x[i];
    }
    const std::vector<float> h = deconvolve(x, y, kFs, s.startHz, s.endHz, 24000);
    CHECK(h.size() == 24000);
    // A band-limited impulse: the peak is the share of the band (20 Hz..20 kHz
    // of 24 kHz), the reflection keeps its half level.
    CHECK_NEAR(h[100], 0.84, 0.03);
    CHECK_NEAR(h[2000] / h[100], 0.5, 0.01);
    double rest = 0;
    for (std::size_t i = 0; i < h.size(); ++i)
        if ((i < 60 || i > 140) && (i < 1960 || i > 2040))
            rest = std::max(rest, static_cast<double>(std::abs(h[i])));
    CHECK(rest < 0.02);
}

void noise_deconvolution()
{
    SweepSpec s;
    s.seconds = 3.0;
    const std::vector<float> x = makeNoise(s, 4);
    CHECK(x.size() == 144000);
    double peak = 0;
    for (float v : x)
        peak = std::max(peak, static_cast<double>(std::abs(v)));
    CHECK_NEAR(peak, 1.0, 0.05);
    std::vector<float> y(x.size() + 48000, 0.0f);
    for (std::size_t i = 0; i < x.size(); ++i) {
        y[i + 100] += x[i];
        y[i + 2000] += 0.5f * x[i];
    }
    const std::vector<float> h = deconvolve(x, y, kFs, s.startHz, s.endHz, 24000);
    // The noise keeps a little more of the top octave than the sweep.
    CHECK(h[100] > 0.8 && h[100] < 1.02);
    CHECK_NEAR(h[2000] / h[100], 0.5, 0.01);
    double rest = 0;
    for (std::size_t i = 0; i < h.size(); ++i)
        if ((i < 60 || i > 140) && (i < 1960 || i > 2040))
            rest = std::max(rest, static_cast<double>(std::abs(h[i])));
    CHECK(rest < 0.02);
}

void custom_bands()
{
    const double t60 = 0.9;
    const RoomResult r = analyseRoom(roomIr(t60, 3.0, 0.05, -80.0, 9), kFs, {{100.0, 400.0}, {400.0, 1600.0}, {1600.0, 6400.0}});
    CHECK(r.bands.size() == 3);
    CHECK_NEAR(r.bands[0].lowHz, 100.0, 1e-9);
    CHECK_NEAR(r.bands[2].centerHz, 3200.0, 1e-6);
    for (const BandResult &b : r.bands)
        CHECK_NEAR(b.t30.seconds, t60, t60 * 0.05);
}

void band_filter()
{
    std::vector<float> sine(48000);
    for (std::size_t i = 0; i < sine.size(); ++i)
        sine[i] = static_cast<float>(std::sin(2.0 * kPi * 1000.0 * static_cast<double>(i) / kFs));
    auto rms = [](const std::vector<float> &v) {
        double s = 0;
        for (std::size_t i = 12000; i < 36000; ++i)
            s += static_cast<double>(v[i]) * v[i];
        return std::sqrt(s / 24000.0);
    };
    CHECK_NEAR(rms(bandFilter(sine, kFs, 1000.0, 1)), std::sqrt(0.5), 0.01);
    CHECK(rms(bandFilter(sine, kFs, 2000.0, 1)) < 0.01);
    CHECK(rms(bandFilter(sine, kFs, 500.0, 3)) < 0.01);
}

void reverberation_and_clarity()
{
    const double t60 = 1.2;
    const RoomResult r = analyseRoom(roomIr(t60, 3.0, 0.05, -75.0), kFs, 1);
    CHECK(r.bands.size() == 8);
    CHECK_NEAR(r.broadband.t20.seconds, t60, t60 * 0.03);
    CHECK_NEAR(r.broadband.t30.seconds, t60, t60 * 0.03);
    CHECK_NEAR(r.broadband.edt.seconds, t60, t60 * 0.08);
    CHECK(r.broadband.t30.valid);
    for (const BandResult &b : r.bands)
        if (b.centerHz >= 240 && b.centerHz <= 4100)
            CHECK_NEAR(b.t30.seconds, t60, t60 * 0.06);
    const double late80 = std::exp(-13.8155 * 0.08 / t60), late50 = std::exp(-13.8155 * 0.05 / t60);
    CHECK_NEAR(r.broadband.c80, 10.0 * std::log10((1.0 - late80) / late80), 0.7);
    CHECK_NEAR(r.broadband.d50, 1.0 - late50, 0.04);
    CHECK(r.drr < 0.0);  // a reverberant room: more reverberant than direct energy
}

void noise_is_truncated()
{
    // Background noise only 45 dB below: without truncation the decay curve
    // would bend and T20 come out too long.
    const double t60 = 0.8;
    const RoomResult r = analyseRoom(roomIr(t60, 4.0, 0.05, -45.0, 7), kFs, 1);
    CHECK_NEAR(r.broadband.t20.seconds, t60, t60 * 0.06);
    CHECK(r.broadband.peakToNoiseDb > 30.0 && r.broadband.peakToNoiseDb < 60.0);
}

void speech_transmission()
{
    // A single impulse: perfect transmission.
    std::vector<float> delta(48000, 0.0f);
    delta[1000] = 1.0f;
    const RoomResult d = analyseRoom(delta, kFs, 1);
    CHECK(d.sti > 0.97);
    // Exponential decay: compare with the modulation transfer function of an
    // ideal exponential decay.
    for (double t60 : {0.5, 1.5}) {
        const RoomResult r = analyseRoom(roomIr(t60, 3.0 + t60, 0.05, -90.0, 3), kFs, 1);
        CHECK_NEAR(r.sti, expectedSti(t60), 0.04);
        CHECK(r.stipa > 0.0);
        CHECK_NEAR(r.stipa, r.sti, 0.06);
        CHECK(r.stiMti.size() == 7);
    }
}

void waterfall()
{
    // Lows decay slowly (T 1.6 s), highs fast (T 0.4 s): a low band (125 Hz)
    // plus a high band (4 kHz) of the same decaying noise.
    const std::vector<float> slow = bandFilter(roomIr(1.6, 2.0, 0.0, -120.0, 5), kFs, 125.0, 1);
    const std::vector<float> fast = bandFilter(roomIr(0.4, 2.0, 0.0, -120.0, 6), kFs, 4000.0, 1);
    std::vector<float> h(slow.size());
    for (std::size_t i = 0; i < h.size(); ++i)
        h[i] = slow[i] + fast[i];
    const Waterfall w = makeWaterfall(h, kFs, 0, 0.4, 5, 0.1, 6);
    CHECK(w.db.size() == 5 && w.seconds.size() == 5);
    CHECK_NEAR(w.seconds[4], 0.4, 1e-9);
    auto at = [&](std::size_t slice, double hz) {
        std::size_t j = 0;
        while (j + 1 < w.hz.size() && w.hz[j] < hz)
            ++j;
        return static_cast<double>(w.db[slice][j]);
    };
    // Drop in 0.3 s (slices 1 -> 4): 60 * 0.3 / T dB.
    CHECK_NEAR(at(1, 125.0) - at(4, 125.0), 60.0 * 0.3 / 1.6, 3.0);
    CHECK_NEAR(at(1, 4000.0) - at(4, 4000.0), 60.0 * 0.3 / 0.4, 4.0);
}

void band_filter_limits()
{
    // A single click (no room at all): in the low third-octave bands the band
    // filter's own ringing would read as a reverberation time; it must be marked
    // as not dependable.
    std::vector<float> click(144000, 0.0f);
    click[2400] = 1.0f;
    const RoomResult d = analyseRoom(click, kFs, 3);
    for (const BandResult &b : d.bands)
        if (b.centerHz < 200 && b.t30.seconds > 0) {
            CHECK(!b.t30.valid);
            CHECK(b.t30.filterLimited);
        }
    // A real decay well above the filter's own: not limited.
    const RoomResult r = analyseRoom(roomIr(1.2, 3.0, 0.05, -90.0, 4), kFs, 3);
    for (const BandResult &b : r.bands)
        CHECK(!b.t30.filterLimited);
}

void band_clarity_keeps_direct_sound()
{
    // Strong direct sound plus a decay: band C80 must count the part of the
    // direct sound that the zero-phase band filter moves before the onset.
    std::mt19937 rng(3);
    std::normal_distribution<double> g(0.0, 1.0);
    std::vector<float> h(static_cast<std::size_t>(3.5 * kFs));
    const std::size_t at = 480;  // 10 ms, as stored after a measurement
    for (std::size_t i = at; i < h.size(); ++i)
        h[i] = static_cast<float>(g(rng) * std::exp(-6.907755 * (static_cast<double>(i - at) / kFs)));
    h[at] += 40.0f;
    std::vector<float> padded(24000 + h.size(), 0.0f);
    std::copy(h.begin(), h.end(), padded.begin() + 24000);
    for (int frac : {1, 3}) {
        const RoomResult r = analyseRoom(h, kFs, frac);
        for (const BandResult &b : r.bands) {
            if (b.centerHz > 300)
                continue;
            const std::vector<float> f = bandFilterRange(padded, kFs, b.lowHz, b.highHz);
            double early = 0, late = 0;
            for (std::size_t k = 0; k < f.size(); ++k)
                (k < 24000 + at + 3840 ? early : late) += static_cast<double>(f[k]) * f[k];
            CHECK_NEAR(b.c80, 10.0 * std::log10(early / late), 0.1);
        }
    }
}

void exact_millisecond_time_base()
{
    // A smooth exponential decay at 44.1 kHz (1 ms is not a whole number of
    // samples): T30 must come out exactly.
    const double fs = 44100.0, t60 = 1.0;
    std::vector<float> h(static_cast<std::size_t>(2.5 * fs), 0.0f);
    for (std::size_t i = 441; i < h.size(); ++i)
        h[i] = static_cast<float>(std::exp(-6.907755 * (static_cast<double>(i - 441) / fs) / t60) * ((i & 1) ? 1.0 : -1.0));
    const RoomResult r = analyseRoom(h, fs, 1);
    CHECK_NEAR(r.broadband.t30.seconds, t60, t60 * 0.001);
}

}  // namespace

int main()
{
    sweep_deconvolution();
    noise_deconvolution();
    custom_bands();
    band_filter();
    reverberation_and_clarity();
    noise_is_truncated();
    speech_transmission();
    waterfall();
    band_filter_limits();
    band_clarity_keeps_direct_sound();
    exact_millisecond_time_base();
    return testResult("test_room");
}
