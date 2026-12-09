// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - sound level meter (time domain).
//
// Frequency weighting A, C and Z (IEC 61672-1 pole frequencies, bilinear
// transform), time weighting Fast (0.125 s) and Slow (1 s), peak values and
// energy sums for equivalent levels (Leq).
//
// Levels are in dBFS on the same scale as the spectrum: a full-scale sine
// reads 0 dB (mean square 0.5). A peak level is the level of a sine with
// that peak value plus 3.01 dB, so a sine's peak level is 3.01 dB above its
// level, as on a sound level meter. Adding the calibration offset of an
// input (dB SPL at 0 dBFS) gives dB SPL.
#pragma once

#include "dsp/Weighting.h"

#include <array>
#include <cstddef>

namespace ap::dsp {

// mean square -> dB on the 0 dBFS = full-scale sine scale.
double levelDb(double meanSquare);
// peak |x| -> peak level (dB) on the same scale.
double peakDb(double peak);

class WeightingFilter {
public:
    void configure(Weighting w, double sampleRate);
    void reset();
    double process(double x)
    {
        for (int i = 0; i < sections_; ++i)
            x = s_[i].process(x);
        return x * gain_;
    }
    // Magnitude of the digital filter at f (dB), for tests.
    double responseDb(double hz) const;

private:
    struct Biquad {
        double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
        double z1 = 0, z2 = 0;
        double process(double x)
        {
            const double y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return y;
        }
    };
    double rawResponse(double hz) const;
    std::array<Biquad, 3> s_{};
    int sections_ = 0;
    double gain_ = 1.0;
    double sampleRate_ = 48000.0;
};

class SoundLevelMeter {
public:
    static constexpr int kWeightings = 3;  // index = static_cast<int>(Weighting)

    // What happened since the last takeInterval().
    struct Interval {
        std::size_t samples = 0;
        std::array<double, kWeightings> sumSquares{};  // for Leq
        std::array<double, kWeightings> peak{};        // max |x| after weighting, between samples too (4x)
        std::array<double, kWeightings> maxFast{}, maxSlow{};  // max of the time-weighted mean square
        std::array<double, kWeightings> minFast{}, minSlow{};
    };

    void configure(double sampleRate);
    void reset();
    // Samples of one channel; stride = distance between samples (interleaved input).
    void push(const float *samples, std::size_t n, std::size_t stride = 1);

    // Current time-weighted mean square.
    double fast(Weighting w) const { return fast_[static_cast<int>(w)]; }
    double slow(Weighting w) const { return slow_[static_cast<int>(w)]; }

    Interval takeInterval();

private:
    double sampleRate_ = 48000.0;
    double alphaFast_ = 0.0, alphaSlow_ = 0.0;
    std::array<WeightingFilter, kWeightings> filters_{};
    std::array<double, kWeightings> fast_{}, slow_{};
    // The last samples after weighting, for the peak between samples.
    static constexpr int kPeakTaps = 12;
    std::array<std::array<double, kPeakTaps>, kWeightings> history_{};
    int historyAt_ = 0;
    Interval interval_;
    void clearInterval();
};

}  // namespace ap::dsp
