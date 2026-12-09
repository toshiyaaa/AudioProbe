// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - waterfall (decay spectra) of an impulse response: the spectrum
// of successive time slices, smoothed in fractions of an octave, to see which
// frequencies die away slowly.
#pragma once

#include <vector>

namespace ap::analysis {

struct Waterfall {
    std::vector<double> hz;               // frequencies (logarithmic spacing)
    std::vector<double> seconds;          // start of each slice after the start of the response
    std::vector<std::vector<float>> db;   // [slice][frequency], 0 dB = highest level of the first slice
};

// start: first sample of the response (findStart). duration: time covered by
// the slices. window: length of each slice (seconds, a falling half-Hann after
// a 1 ms rise). fraction: smoothing (6 = 1/6 octave).
Waterfall makeWaterfall(const std::vector<float> &ir, double sampleRate, std::size_t start, double duration,
                        int slices, double window, int fraction, double lowHz = 20.0, double highHz = 20000.0);

}  // namespace ap::analysis
