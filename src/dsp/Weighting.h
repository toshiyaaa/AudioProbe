// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - frequency weightings A, C and Z (IEC 61672-1 analytic form).
#pragma once

namespace ap::dsp {

enum class Weighting : int { Z = 0, A = 1, C = 2 };

// Gain of the weighting at frequency f (Hz), in dB. Z is 0 dB everywhere.
double weightingDb(Weighting w, double f);

}  // namespace ap::dsp
