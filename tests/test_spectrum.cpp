// SPDX-License-Identifier: GPL-3.0-only
#include "check.h"
#include "dsp/Averager.h"
#include "dsp/Generator.h"
#include "dsp/OctaveBands.h"
#include "dsp/Window.h"
#include "dsp/SpectrumAnalyzer.h"
#include "dsp/Weighting.h"

#include <algorithm>
#include <cmath>
#include <vector>

using namespace ap::dsp;

namespace {
constexpr double kRate = 48000.0;
constexpr double kTwoPi = 6.283185307179586;

std::vector<float> sine(double hz, double amp, std::size_t n)
{
    std::vector<float> v(n);
    for (std::size_t i = 0; i < n; ++i)
        v[i] = static_cast<float>(amp * std::sin(kTwoPi * hz * i / kRate));
    return v;
}

std::vector<double> meanSquare(const SpectrumAnalyzer &a)
{
    const auto &p = a.averagedPower();
    std::vector<double> ms(p.size());
    for (std::size_t k = 0; k < p.size(); ++k)
        ms[k] = p[k] * a.powerScale(k);
    return ms;
}

std::size_t peakBin(const std::vector<float> &p)
{
    return static_cast<std::size_t>(std::max_element(p.begin(), p.end()) - p.begin());
}
}  // namespace

int main()
{
    // Weightings (IEC 61672-1 table values, rounded to 0.1 dB).
    CHECK_NEAR(weightingDb(Weighting::A, 1000), 0.0, 0.01);
    CHECK_NEAR(weightingDb(Weighting::A, 100), -19.1, 0.1);
    CHECK_NEAR(weightingDb(Weighting::A, 31.6228), -39.4, 0.1);
    CHECK_NEAR(weightingDb(Weighting::A, 10000), -2.5, 0.1);
    CHECK_NEAR(weightingDb(Weighting::C, 1000), 0.0, 0.01);
    CHECK_NEAR(weightingDb(Weighting::C, 31.6228), -3.0, 0.1);
    CHECK_NEAR(weightingDb(Weighting::C, 10000), -4.4, 0.1);
    CHECK(weightingDb(Weighting::Z, 50) == 0.0);

    // Averagers.
    {
        Averager a;
        a.configure(AverageMode::Fixed, 3, 0.02, 1);
        for (float v : {1.0f, 2.0f, 3.0f, 4.0f})
            a.add(&v);
        CHECK_NEAR(a.result()[0], 3.0, 1e-6);  // mean of 2, 3, 4
        a.configure(AverageMode::Infinite, 0, 0.02, 1);
        for (float v : {1.0f, 2.0f, 3.0f, 6.0f})
            a.add(&v);
        CHECK_NEAR(a.result()[0], 3.0, 1e-6);
        // Exponential: after one time constant ~63 % of a step.
        a.configure(AverageMode::Exponential, 1.0, 0.01, 1);
        float zero = 0.0f, one = 1.0f;
        a.add(&zero);
        for (int i = 0; i < 100; ++i)
            a.add(&one);
        CHECK_NEAR(a.result()[0], 1.0 - std::exp(-1.0), 0.01);
        a.configure(AverageMode::None, 0, 0.01, 1);
        a.add(&one);
        a.add(&zero);
        CHECK(a.result()[0] == 0.0f);
    }

    // A sine on a bin centre reads its amplitude (Hann, exact on-bin).
    {
        SpectrumConfig c;
        c.fftSize = 8192;
        c.hop = 4096;
        c.average = AverageMode::None;
        SpectrumAnalyzer a(c);
        const double hz = 160 * a.binHz();  // exactly on bin 160
        auto x = sine(hz, 0.5, 8192 * 2);
        CHECK(a.push(x.data(), x.size()) >= 1);
        const auto &p = a.averagedPower();
        CHECK(peakBin(p) == 160);
        CHECK_NEAR(a.binAmplitudeDb(p, 160), 20 * std::log10(0.5), 0.01);
    }

    // Off-bin sine with the flat-top window: amplitude within 0.05 dB.
    {
        SpectrumConfig c;
        c.fftSize = 8192;
        c.hop = 4096;
        c.window = WindowType::FlatTop;
        c.average = AverageMode::None;
        SpectrumAnalyzer a(c);
        auto x = sine(1000.0 + 0.37 * a.binHz(), 0.25, 8192 * 2);
        a.push(x.data(), x.size());
        const auto &p = a.averagedPower();
        CHECK_NEAR(a.binAmplitudeDb(p, peakBin(p)), 20 * std::log10(0.25), 0.05);
    }

    // Band centres: 1/3 octave contains 1 kHz and the base-10 neighbours.
    {
        auto bands = makeBands(3, 20, 20000);
        CHECK(bands.size() == 31);  // 20 Hz ... 20 kHz
        bool has1k = false;
        for (const auto &b : bands)
            has1k = has1k || std::fabs(b.centerHz - 1000.0) < 1e-6;
        CHECK(has1k);
        CHECK_NEAR(bands.front().centerHz, 19.95, 0.01);
        CHECK(nominalLabel(bands.front().centerHz) == "20");
        CHECK(nominalLabel(31.62) == "31.5");
        CHECK(nominalLabel(1258.9) == "1.25k");
        CHECK(nominalLabel(12589) == "12.5k");
        CHECK(makeBands(1, 20, 20000).size() == 11);  // 31.5 ... 16k
        CHECK(makeBands(6, 20, 20000).size() == 60);
    }

    // A sine in a 1/3-octave band reads its level; neighbours are far lower.
    {
        SpectrumConfig c;
        c.fftSize = 16384;
        c.hop = 8192;
        c.average = AverageMode::None;
        SpectrumAnalyzer a(c);
        auto x = sine(1000.0, 0.5, 16384 * 2);
        a.push(x.data(), x.size());
        BandMapper m;
        m.setup(makeBands(3, 20, 20000), a.bins(), a.binHz());
        std::vector<float> levels;
        m.levelsDb(meanSquare(a), levels);
        std::size_t i1k = 0;
        for (std::size_t i = 0; i < m.bands().size(); ++i)
            if (std::fabs(m.bands()[i].centerHz - 1000.0) < 1e-6)
                i1k = i;
        CHECK_NEAR(levels[i1k], 20 * std::log10(0.5), 0.1);
        CHECK(levels[i1k - 1] < levels[i1k] - 40);
        CHECK(levels[i1k + 1] < levels[i1k] - 40);
    }

    // Pink noise: 1/3-octave bands are flat; total power matches the RMS.
    {
        Generator g;
        g.setSampleRate(kRate);
        g.setLevelDb(-20.0f);
        g.setChannelMask(1);
        g.setRunning(true);
        std::vector<float> block(480);
        for (int i = 0; i < 400; ++i)  // let the fade-in finish
            g.process(block.data(), 480, 1);

        SpectrumConfig c;
        c.fftSize = 16384;
        c.hop = 8192;
        c.average = AverageMode::Infinite;
        SpectrumAnalyzer a(c);
        double sumSq = 0;
        std::size_t count = 0;
        for (int i = 0; i < 4000; ++i) {  // 40 s
            g.process(block.data(), 480, 1);
            a.push(block.data(), 480);
            for (float v : block)
                sumSq += double(v) * v;
            count += 480;
        }
        BandMapper m;
        m.setup(makeBands(3, 20, 20000), a.bins(), a.binHz());
        std::vector<float> levels;
        const auto ms = meanSquare(a);
        m.levelsDb(ms, levels);
        float lo = 1e9f, hi = -1e9f;
        for (std::size_t i = 0; i < m.bands().size(); ++i)
            if (m.bands()[i].centerHz > 90 && m.bands()[i].centerHz < 11000) {
                lo = std::min(lo, levels[i]);
                hi = std::max(hi, levels[i]);
            }
        CHECK(hi - lo < 1.5);
        double total = 0;
        for (double v : ms)
            total += v;
        CHECK_NEAR(10 * std::log10(total), 10 * std::log10(sumSq / count), 0.2);
    }

    // Bands narrower than the FFT resolution are marked. The ones not marked
    // read a tone within 0.5 dB at the band centre and 1.1 dB half way to the
    // edge; from 4 bins wide (50 Hz and up at 48 kHz) within 0.4 dB anywhere.
    for (double rate : {48000.0, 96000.0}) {
        SpectrumConfig c;
        c.sampleRate = rate;
        c.fftSize = 16384;
        c.hop = 8192;
        c.average = AverageMode::None;
        BandMapper m;
        SpectrumAnalyzer probe(c);
        m.setup(makeBands(3, 20, 20000), probe.bins(), probe.binHz(), windowEnbwBins(WindowType::Hann));
        CHECK(m.resolved().size() == m.bands().size());
        CHECK(m.resolved()[0] == 0.0f);  // 20 Hz: 4.6 Hz wide, under 2 bins
        if (rate == 48000.0)
            CHECK(m.resolved()[1] == 1.0f);  // 25 Hz
        for (std::size_t i = 0; i < m.bands().size(); ++i) {
            if (m.resolved()[i] == 0.0f || m.bands()[i].centerHz > 200)
                continue;
            for (double pos : {0.0, 0.25, -0.25}) {
                const double f = m.bands()[i].centerHz * std::pow(2.0, pos / 3.0);
                SpectrumAnalyzer a(c);
                std::vector<float> x(16384 * 2);
                for (std::size_t k = 0; k < x.size(); ++k)
                    x[k] = static_cast<float>(0.5 * std::sin(2.0 * 3.141592653589793 * f * static_cast<double>(k) / rate));
                a.push(x.data(), x.size());
                std::vector<float> levels;
                m.levelsDb(meanSquare(a), levels);
                const double bins = (m.bands()[i].highHz - m.bands()[i].lowHz) / probe.binHz();
                const double tol = bins >= 4.0 ? 0.4 : pos == 0.0 ? 0.5 : 1.1;
                CHECK_NEAR(levels[i], 20 * std::log10(0.5), tol);
            }
        }
    }

    return testResult("test_spectrum");
}
