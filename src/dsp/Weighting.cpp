// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/Weighting.h"

#include <cmath>

namespace ap::dsp {
namespace {
// Pole frequencies of IEC 61672-1 (Hz).
constexpr double f1 = 20.598997;
constexpr double f2 = 107.65265;
constexpr double f3 = 737.86223;
constexpr double f4 = 12194.217;

double cRaw(double f)
{
    const double f2s = f * f;
    return (f4 * f4 * f2s) / ((f2s + f1 * f1) * (f2s + f4 * f4));
}

double aRaw(double f)
{
    const double f2s = f * f;
    return (f4 * f4 * f2s * f2s) /
           ((f2s + f1 * f1) * std::sqrt((f2s + f2 * f2) * (f2s + f3 * f3)) * (f2s + f4 * f4));
}
}  // namespace

double weightingDb(Weighting w, double f)
{
    if (w == Weighting::Z)
        return 0.0;
    if (f <= 0.0)
        return -200.0;
    // Normalised to 0 dB at 1 kHz.
    if (w == Weighting::A)
        return 20.0 * std::log10(aRaw(f) / aRaw(1000.0));
    return 20.0 * std::log10(cRaw(f) / cRaw(1000.0));
}

}  // namespace ap::dsp
