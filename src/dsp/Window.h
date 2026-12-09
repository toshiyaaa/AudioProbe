// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - FFT window functions.
#pragma once

#include <cstddef>
#include <vector>

namespace ap::dsp {

enum class WindowType : int {
    Hann = 0,            // good general choice
    BlackmanHarris = 1,  // low leakage (4-term, -92 dB side lobes)
    FlatTop = 2,         // accurate amplitude of tones
    Rectangular = 3,     // no window
};

// Periodic window of length n (suitable for spectral analysis).
std::vector<float> makeWindow(WindowType type, std::size_t n);
// Equivalent noise bandwidth of the window, in bins (Hann 1.5, rectangular 1).
double windowEnbwBins(WindowType type);

}  // namespace ap::dsp
