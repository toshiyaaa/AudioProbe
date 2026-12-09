// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/MicCorrection.h"

#include <algorithm>

namespace ap::dsp {

void MicCorrection::setPoints(std::vector<CorrectionPoint> points)
{
    points.erase(std::remove_if(points.begin(), points.end(),
                                [](const CorrectionPoint &p) {
                                    return !(p.hz > 0.0) || !std::isfinite(p.hz) || !std::isfinite(p.db);
                                }),
                 points.end());
    std::stable_sort(points.begin(), points.end(),
                     [](const CorrectionPoint &a, const CorrectionPoint &b) { return a.hz < b.hz; });
    // Same frequency twice: keep the first.
    points.erase(std::unique(points.begin(), points.end(),
                             [](const CorrectionPoint &a, const CorrectionPoint &b) { return a.hz == b.hz; }),
                 points.end());
    points_ = std::move(points);
    hasPhase_ = !points_.empty() && std::all_of(points_.begin(), points_.end(), [](const CorrectionPoint &p) {
        return std::isfinite(p.phaseDeg);
    });
}

double MicCorrection::interpolate(double hz, bool phase) const
{
    if (points_.empty() || (phase && !hasPhase_))
        return 0.0;
    auto value = [phase](const CorrectionPoint &p) { return phase ? p.phaseDeg : p.db; };
    if (!(hz > points_.front().hz))
        return value(points_.front());
    if (hz >= points_.back().hz)
        return value(points_.back());
    const auto it = std::upper_bound(points_.begin(), points_.end(), hz,
                                     [](double f, const CorrectionPoint &p) { return f < p.hz; });
    const CorrectionPoint &b = *it;
    const CorrectionPoint &a = *(it - 1);
    const double t = std::log(hz / a.hz) / std::log(b.hz / a.hz);
    return value(a) + t * (value(b) - value(a));
}

double MicCorrection::db(double hz) const
{
    return interpolate(hz, false);
}

double MicCorrection::phaseDeg(double hz) const
{
    return interpolate(hz, true);
}

}  // namespace ap::dsp
