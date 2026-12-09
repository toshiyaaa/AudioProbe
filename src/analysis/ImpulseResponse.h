// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - impulse response measurement with an exponential (logarithmic)
// sine sweep: the sweep signal, and the deconvolution of a recording into the
// impulse response.
#pragma once

#include <vector>

namespace ap::analysis {

struct SweepSpec {
    double sampleRate = 48000.0;
    double startHz = 20.0;
    double endHz = 20000.0;
    double seconds = 5.0;
    double fadeInSeconds = 0.05;   // raised-cosine fade at both ends
    double fadeOutSeconds = 0.01;
};

// The sweep, peak amplitude 1 (sweep only; the caller adds the silence after
// it in which the room decays).
std::vector<float> makeSweep(const SweepSpec &spec);

// Pseudo-random pink noise for the same measurement: a pink magnitude
// spectrum (equal energy per octave) between startHz and endHz with random
// phases, so that no frequency is missing (unlike ordinary noise). Peak
// amplitude 1, with the fades of the spec. Same seed = same noise.
std::vector<float> makeNoise(const SweepSpec &spec, unsigned seed = 1);

// Impulse response from a recording: H = Y / X with a regularisation that
// keeps the result quiet outside the sweep's frequency range.
// played: the signal as played (the generated sweep or, better, the recorded
// loopback of the output). recorded: the microphone, same start, any length
// (longer than played by at least the decay time).
// Returns `length` samples; the harmonic distortion products land at the end
// of the circular result and are cut off when length is shorter than the
// recording.
std::vector<float> deconvolve(const std::vector<float> &played, const std::vector<float> &recorded,
                              double sampleRate, double startHz, double endHz, std::size_t length);

}  // namespace ap::analysis
