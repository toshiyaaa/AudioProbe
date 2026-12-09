// SPDX-License-Identifier: GPL-3.0-only
#include "audio/LevelMeters.h"
#include "analysis/MultiSpectrum.h"
#include "audio/StreamProcessor.h"
#include "check.h"

#include <cmath>
#include <vector>

using ap::audio::LevelMeters;
using ap::audio::StreamProcessor;

int main()
{
    // Two channels: ch0 sine with peak 0.5, ch1 silent.
    {
        LevelMeters m;
        m.reset(2);
        const unsigned frames = 4800;
        std::vector<float> buf(frames * 2, 0.0f);
        for (unsigned f = 0; f < frames; ++f)
            buf[f * 2] = 0.5f * float(std::sin(6.283185307179586 * 1000.0 * f / 48000.0));
        m.update(buf.data(), frames, 2);
        auto r0 = m.take(0);
        auto r1 = m.take(1);
        CHECK_NEAR(r0.peak, 0.5, 1e-3);
        CHECK_NEAR(r0.rms, 0.5 / std::sqrt(2.0), 1e-3);
        CHECK(!r0.clipped);
        CHECK(r1.peak == 0.0f);
        // take() resets.
        auto again = m.take(0);
        CHECK(again.peak == 0.0f && again.rms == 0.0f);
    }

    // Full-scale samples are reported as clipping, once.
    {
        LevelMeters m;
        m.reset(1);
        std::vector<float> buf = {0.1f, -1.0f, 0.2f};
        m.update(buf.data(), 3, 1);
        CHECK(m.take(0).clipped);
        CHECK(!m.take(0).clipped);
    }

    // StreamProcessor: input goes to the meters, output comes from the generator.
    {
        StreamProcessor p;
        p.prepare(48000.0, 1, 2);
        std::vector<float> in(480, 0.25f), out(960, 1.0f);
        p.process(in.data(), out.data(), 480);
        CHECK_NEAR(p.inputMeters().take(0).peak, 0.25, 1e-6);
        // Generator is stopped by default: output is cleared to silence.
        bool silent = true;
        for (float v : out)
            silent = silent && v == 0.0f;
        CHECK(silent);
        // Null buffers are allowed (input-only or output-only streams).
        p.process(nullptr, out.data(), 480);
        p.process(in.data(), nullptr, 480);
    }

    // Input is handed to the analysis side; the right channel is analysed.
    {
        StreamProcessor p;
        p.prepare(48000.0, 2, 0);
        const unsigned frames = 480;
        std::vector<float> in(frames * 2);
        std::vector<float> got;
        std::vector<float> buf(4096 * 2);
        ap::analysis::MultiSpectrum ms;
        ap::dsp::SpectrumConfig c;
        c.fftSize = 4096;
        c.hop = 2048;
        c.average = ap::dsp::AverageMode::None;
        ms.configure(c, {1}, 2);  // analyse the second input only
        for (int block = 0; block < 40; ++block) {
            for (unsigned f = 0; f < frames; ++f) {
                const unsigned n = block * frames + f;
                in[f * 2] = 0.0f;
                in[f * 2 + 1] = 0.5f * float(std::sin(6.283185307179586 * 1500.0 * n / 48000.0));
            }
            p.process(in.data(), nullptr, frames);
            std::size_t n;
            while ((n = p.readInput(buf.data(), buf.size())) > 0) {
                got.insert(got.end(), buf.begin(), buf.begin() + long(n));
                ms.pushInterleaved(buf.data(), n / 2);
            }
        }
        CHECK(got.size() == 40u * frames * 2);
        CHECK(p.captureOverruns() == 0);
        const auto &a = ms.analyzer(0);
        const auto &pw = a.averagedPower();
        std::size_t peak = 0;
        for (std::size_t k = 1; k < pw.size(); ++k)
            if (pw[k] > pw[peak])
                peak = k;
        CHECK_NEAR(peak * a.binHz(), 1500.0, a.binHz());
        CHECK_NEAR(a.amplitudeDb(pw[peak]), 20 * std::log10(0.5), 1.5);  // Hann, off-bin
    }

    return testResult("test_meters");
}
