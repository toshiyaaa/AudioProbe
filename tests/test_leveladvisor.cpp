// SPDX-License-Identifier: GPL-3.0-only
// Input gain advice from known levels.
#include "analysis/LevelAdvisor.h"
#include "check.h"

#include <cmath>
#include <cstdint>

using ap::analysis::LevelAdvisor;
using Advice = LevelAdvisor::Advice;

namespace {
float lin(float db)
{
    return std::pow(10.0f, db / 20.0f);
}

// Feeds a steady level (rms; peak 6 dB above) every 33 ms for the given time.
std::int64_t run(LevelAdvisor &a, std::int64_t t, std::int64_t ms, float rmsDb, bool gen, bool cal = false)
{
    for (std::int64_t end = t + ms; t < end; t += 33)
        a.feed(lin(rmsDb + 6.0f), lin(rmsDb), gen, cal, t);
    return t;
}
}  // namespace

int main()
{
    {  // good level: no advice
        LevelAdvisor a;
        std::int64_t t = run(a, 0, 5000, -70.0f, false);
        t = run(a, t, 5000, -24.0f, true);
        CHECK(a.advice(t) == Advice::None);
        CHECK_NEAR(a.playingDb(), -24.0 + 3.01, 0.1);  // dBFS: 0 = the RMS of a full-scale sine
        CHECK_NEAR(a.backgroundDb(), -70.0 + 3.01, 0.1);
    }
    {  // near clipping, then it goes away after 2 s
        LevelAdvisor a;
        std::int64_t t = run(a, 0, 1000, -4.0f, false);  // peak -4+6 = +2 -> above -3 dBFS
        CHECK(a.advice(t) == Advice::NearClip);
        t = run(a, t, 3000, -30.0f, false);
        CHECK(a.advice(t) == Advice::None);
    }
    {  // too low while the generator plays
        LevelAdvisor a;
        std::int64_t t = run(a, 0, 5000, -80.0f, false);
        t = run(a, t, 4000, -55.0f, true);
        CHECK(a.advice(t) == Advice::TooLow);
        // Not judged in the first 2 s after the generator starts.
        LevelAdvisor b;
        std::int64_t u = run(b, 0, 1500, -55.0f, true);
        CHECK(b.advice(u) == Advice::None);
    }
    {  // buried in the background noise
        LevelAdvisor a;
        std::int64_t t = run(a, 0, 5000, -40.0f, false);
        t = run(a, t, 4000, -30.0f, true);
        CHECK(a.advice(t) == Advice::Buried);
        t = run(a, t, 4000, -40.0f, false);  // generator stopped: no advice about it
        CHECK(a.advice(t) == Advice::None);
    }
    {  // gain turned up by 10 dB on a calibrated input
        LevelAdvisor a;
        std::int64_t t = run(a, 0, 15000, -70.0f, false, true);
        CHECK(a.advice(t) == Advice::None);
        t = run(a, t, 8000, -60.0f, false, true);
        CHECK(a.advice(t) == Advice::None);  // not yet: the floor must stay moved
        t = run(a, t, 15000, -60.0f, false, true);
        CHECK(a.advice(t) == Advice::GainChanged);
        t = run(a, t, 16000, -60.0f, false, true);
        CHECK(a.advice(t) == Advice::None);  // shown for a while, the new floor is the reference
    }
    {  // short loud sounds do not look like a gain change
        LevelAdvisor a;
        std::int64_t t = run(a, 0, 15000, -70.0f, false, true);
        for (int i = 0; i < 10; ++i) {
            t = run(a, t, 2000, -40.0f, false, true);
            t = run(a, t, 1100, -70.0f, false, true);
        }
        CHECK(a.advice(t) == Advice::None);
    }
    {  // not calibrated: no gain-change advice
        LevelAdvisor a;
        std::int64_t t = run(a, 0, 15000, -70.0f, false);
        t = run(a, t, 30000, -55.0f, false);
        CHECK(a.advice(t) == Advice::None);
    }
    return testResult("test_leveladvisor");
}
