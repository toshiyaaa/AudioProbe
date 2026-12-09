// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - frequency response of a measurement microphone.
//
// The points describe the microphone's own response (how much louder or
// quieter it hears each frequency, in dB). To correct a measurement, the
// value at that frequency is subtracted. Between points the value is
// interpolated on a logarithmic frequency axis; outside the points the
// nearest end value is used.
#pragma once

#include <cmath>
#include <vector>

namespace ap::dsp {

struct CorrectionPoint {
    double hz = 0.0;
    double db = 0.0;
    double phaseDeg = NAN;  // NaN = no phase given
};

class MicCorrection {
public:
    MicCorrection() = default;
    explicit MicCorrection(std::vector<CorrectionPoint> points) { setPoints(std::move(points)); }

    // Points are sorted by frequency; points with hz <= 0 or non-finite dB are dropped.
    void setPoints(std::vector<CorrectionPoint> points);
    const std::vector<CorrectionPoint> &points() const { return points_; }
    bool empty() const { return points_.empty(); }
    bool hasPhase() const { return hasPhase_; }

    // Response of the microphone at f (dB, degrees). 0 when there are no points.
    double db(double hz) const;
    double phaseDeg(double hz) const;

private:
    double interpolate(double hz, bool phase) const;
    std::vector<CorrectionPoint> points_;
    bool hasPhase_ = false;
};

}  // namespace ap::dsp
