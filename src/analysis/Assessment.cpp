// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/Assessment.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace ap::analysis {

namespace {

double median(std::vector<double> v)
{
    v.erase(std::remove_if(v.begin(), v.end(), [](double x) { return !std::isfinite(x); }), v.end());
    if (v.empty())
        return NAN;
    const auto mid = v.begin() + static_cast<std::ptrdiff_t>(v.size() / 2);
    std::nth_element(v.begin(), mid, v.end());
    if (v.size() % 2 == 1)
        return *mid;
    const double upper = *mid;
    const double lower = *std::max_element(v.begin(), mid);
    return (lower + upper) / 2.0;
}

double medianCoherence(const std::vector<TransferPoint> &pts, double lo, double hi)
{
    std::vector<double> c;
    for (const TransferPoint &p : pts)
        if (p.hz >= lo && p.hz <= hi)
            c.push_back(p.coherence);
    return median(c);
}

double wrapDeg(double d)
{
    d = std::fmod(d + 180.0, 360.0);
    if (d < 0)
        d += 360.0;
    return d - 180.0;
}

}  // namespace

TransferAssessment assessTransfer(const std::vector<TransferPoint> &fine, const std::vector<TransferPoint> &thirds)
{
    TransferAssessment a;
    if (fine.empty())
        return a;
    a.coherence = medianCoherence(fine, 100.0, 10000.0);
    a.coherenceLow = medianCoherence(fine, 100.0, 1000.0);
    a.coherenceHigh = medianCoherence(fine, 2000.0, 10000.0);

    // The usable range: the longest stretch with enough coherence, bridging
    // gaps narrower than a third of an octave (a single notch does not split it).
    {
        double bestLo = 0, bestHi = 0, runLo = 0, runHi = 0, lastGood = 0;
        bool inRun = false;
        for (const TransferPoint &p : fine) {
            if (p.hz < 20.0 || p.hz > 20000.0)
                continue;
            const bool good = std::isfinite(p.coherence) && p.coherence >= kUsableCoherence;
            if (good) {
                if (!inRun || p.hz > lastGood * std::pow(2.0, 1.0 / 3.0)) {
                    runLo = p.hz;
                    inRun = true;
                }
                runHi = p.hz;
                lastGood = p.hz;
                if (std::log2(runHi / runLo) > std::log2(std::max(bestHi, 1e-9) / std::max(bestLo, 1e-9)) ||
                    bestLo == 0) {
                    bestLo = runLo;
                    bestHi = runHi;
                }
            }
        }
        if (bestLo > 0 && bestHi > bestLo) {
            a.usableLowHz = bestLo;
            a.usableHighHz = bestHi;
        }
    }

    // Delay: the phase of the top octave of the usable range, from 4 kHz up.
    // A loudspeaker's own phase is nearly flat there (above its crossovers);
    // a straight slope is a delay: phase = -360 f t.
    if (a.usableHighHz >= 8000.0) {
        const double hi = std::min(a.usableHighHz, 16000.0);
        const double lo = std::max(4000.0, hi / 2.0);
        if (hi >= lo * 1.9) {
            std::vector<double> f, ph, w;
            double prev = NAN, offset = 0;
            for (const TransferPoint &p : fine) {
                if (p.hz < lo || p.hz > hi || !std::isfinite(p.deg) || !std::isfinite(p.coherence) ||
                    p.coherence < kUsableCoherence)
                    continue;
                double d = p.deg;
                if (std::isfinite(prev)) {
                    // Unwrap: the step from the previous point taken as the shortest turn.
                    const double raw = d + offset;
                    offset += -360.0 * std::round((raw - prev) / 360.0);
                }
                d += offset;
                prev = d;
                f.push_back(p.hz);
                ph.push_back(d);
                w.push_back(p.coherence);
            }
            if (f.size() >= 8) {
                double sw = 0, sx = 0, sy = 0;
                for (std::size_t i = 0; i < f.size(); ++i) {
                    sw += w[i];
                    sx += w[i] * f[i];
                    sy += w[i] * ph[i];
                }
                const double mx = sx / sw, my = sy / sw;
                double sxx = 0, sxy = 0;
                for (std::size_t i = 0; i < f.size(); ++i) {
                    sxx += w[i] * (f[i] - mx) * (f[i] - mx);
                    sxy += w[i] * (f[i] - mx) * (ph[i] - my);
                }
                if (sxx > 0) {
                    const double slope = sxy / sxx;  // degrees per Hz
                    double rss = 0;
                    for (std::size_t i = 0; i < f.size(); ++i) {
                        const double e = ph[i] - (my + slope * (f[i] - mx));
                        rss += w[i] * e * e;
                    }
                    // An irregular phase (reflections, noise) gives no delay.
                    if (std::sqrt(rss / sw) <= 45.0) {
                        a.delayJudged = true;
                        a.fitLowHz = f.front();
                        a.fitHighHz = f.back();
                        a.residualDelayMs = -slope / 360.0 * 1000.0;
                        a.phaseChangeDeg = slope * (a.fitHighHz - a.fitLowHz);
                        double s = 0, c = 0;
                        for (std::size_t i = 0; i < f.size(); ++i) {
                            s += w[i] * std::sin(ph[i] * std::numbers::pi / 180.0);
                            c += w[i] * std::cos(ph[i] * std::numbers::pi / 180.0);
                        }
                        a.meanPhaseDeg = std::atan2(s, c) * 180.0 / std::numbers::pi;
                        a.delayAligned = std::abs(a.phaseChangeDeg) <= kFlatPhaseDeg;
                        a.polarityDoubt = a.delayAligned && std::abs(wrapDeg(a.meanPhaseDeg)) > 135.0;
                    }
                }
            }
        }
    }

    // Magnitude in 1/3 octave bands inside the usable range.
    if (a.usableLowHz > 0) {
        const double lo = std::max(a.usableLowHz, 31.0), hi = std::min(a.usableHighHz, 16500.0);
        std::vector<const TransferPoint *> bands;
        for (const TransferPoint &p : thirds)
            if (p.hz >= lo && p.hz <= hi && std::isfinite(p.db))
                bands.push_back(&p);
        std::vector<double> mid, all;
        for (const TransferPoint *p : bands) {
            if (p->coherence >= kUsableCoherence) {
                all.push_back(p->db);
                if (p->hz >= 500.0 && p->hz <= 4000.0)
                    mid.push_back(p->db);
            }
        }
        a.referenceDb = mid.size() >= 3 ? median(mid) : median(all);
        if (std::isfinite(a.referenceDb) && bands.size() >= 3) {
            a.rangeLowHz = bands.front()->hz;
            a.rangeHighHz = bands.back()->hz;
            double mx = -1e9, mn = 1e9;
            for (const TransferPoint *p : bands)
                if (p->coherence >= kUsableCoherence) {
                    mx = std::max(mx, p->db - a.referenceDb);
                    mn = std::min(mn, p->db - a.referenceDb);
                }
            if (mx > -1e9) {
                a.maxDeviationDb = mx;
                a.minDeviationDb = mn;
            }
            std::vector<TransferAssessment::Feature> peaks, dips;
            for (std::size_t i = 0; i < bands.size(); ++i) {
                const double dev = bands[i]->db - a.referenceDb;
                const double left = i > 0 ? bands[i - 1]->db : -1e9, right = i + 1 < bands.size() ? bands[i + 1]->db : -1e9;
                const double leftD = i > 0 ? bands[i - 1]->db : 1e9, rightD = i + 1 < bands.size() ? bands[i + 1]->db : 1e9;
                TransferAssessment::Feature f;
                f.hz = bands[i]->hz;
                f.deviationDb = dev;
                f.coherence = bands[i]->coherence;
                if (dev >= kFeatureDb && bands[i]->db >= left && bands[i]->db >= right &&
                    bands[i]->coherence >= kUsableCoherence)
                    peaks.push_back(f);
                if (dev <= -kFeatureDb && bands[i]->db <= leftD && bands[i]->db <= rightD) {
                    // The coherence falls with the level: sound cancelled by a
                    // reflection (or another source), not missing from the loudspeaker.
                    f.lowCoherence = !(bands[i]->coherence >= 0.6) ||
                                     (std::isfinite(a.coherence) && bands[i]->coherence < a.coherence - 0.15);
                    dips.push_back(f);
                }
            }
            auto keep = [](std::vector<TransferAssessment::Feature> v) {
                std::sort(v.begin(), v.end(),
                          [](const auto &x, const auto &y) { return std::abs(x.deviationDb) > std::abs(y.deviationDb); });
                if (v.size() > 3)
                    v.resize(3);
                std::sort(v.begin(), v.end(), [](const auto &x, const auto &y) { return x.hz < y.hz; });
                return v;
            };
            a.peaks = keep(peaks);
            a.dips = keep(dips);
        }
    }
    return a;
}

// ------------------------------------------------------------ spectrum

NoiseResponseAssessment assessNoiseResponse(const std::vector<BandLevel> &thirds, double slope)
{
    NoiseResponseAssessment a;
    std::vector<BandLevel> b;
    for (const BandLevel &x : thirds)
        if (x.hz >= 39.0 && x.hz <= 16500.0 && std::isfinite(x.db) && x.db > -250.0)
            b.push_back({x.hz, x.db - slope * std::log2(x.hz / 1000.0)});
    if (b.size() < 5)
        return a;
    std::vector<double> mid, all;
    for (const BandLevel &x : b) {
        all.push_back(x.db);
        if (x.hz >= 500.0 && x.hz <= 4000.0)
            mid.push_back(x.db);
    }
    a.referenceDb = mid.size() >= 3 ? median(mid) : median(all);
    a.rangeLowHz = b.front().hz;
    a.rangeHighHz = b.back().hz;
    double mx = -1e9, mn = 1e9;
    for (const BandLevel &x : b) {
        mx = std::max(mx, x.db - a.referenceDb);
        mn = std::min(mn, x.db - a.referenceDb);
    }
    a.maxDeviationDb = mx;
    a.minDeviationDb = mn;
    // -6 dB points: walk out from 1 kHz.
    std::size_t k1 = 0;
    for (std::size_t i = 0; i < b.size(); ++i)
        if (std::abs(std::log2(b[i].hz / 1000.0)) < std::abs(std::log2(b[k1].hz / 1000.0)))
            k1 = i;
    {
        std::size_t i = k1;
        while (i > 0 && b[i - 1].db - a.referenceDb > -6.0)
            --i;
        a.low6Hz = b[i].hz;
        a.low6AtEdge = i == 0;
        std::size_t j = k1;
        while (j + 1 < b.size() && b[j + 1].db - a.referenceDb > -6.0)
            ++j;
        a.high6Hz = b[j].hz;
        a.high6AtEdge = j + 1 == b.size();
    }
    std::vector<NoiseResponseAssessment::Feature> peaks, dips;
    for (std::size_t i = 0; i < b.size(); ++i) {
        const double dev = b[i].db - a.referenceDb;
        const double l = i > 0 ? b[i - 1].db : NAN, r = i + 1 < b.size() ? b[i + 1].db : NAN;
        const bool max = !(b[i].db < l) && !(b[i].db < r), min = !(b[i].db > l) && !(b[i].db > r);
        // Only inside the -6 dB range: the slopes at the ends are not dips.
        if (b[i].hz < a.low6Hz || b[i].hz > a.high6Hz)
            continue;
        if (dev >= kFeatureDb && max)
            peaks.push_back({b[i].hz, dev});
        if (dev <= -kFeatureDb && min)
            dips.push_back({b[i].hz, dev});
    }
    auto keep = [](std::vector<NoiseResponseAssessment::Feature> v) {
        std::sort(v.begin(), v.end(),
                  [](const auto &x, const auto &y) { return std::abs(x.deviationDb) > std::abs(y.deviationDb); });
        if (v.size() > 3)
            v.resize(3);
        std::sort(v.begin(), v.end(), [](const auto &x, const auto &y) { return x.hz < y.hz; });
        return v;
    };
    a.peaks = keep(peaks);
    a.dips = keep(dips);
    return a;
}

int noiseRating(const std::vector<BandLevel> &octaves)
{
    // NR curves: L = a + b NR per octave band.
    struct Curve {
        double hz, a, b;
    };
    static constexpr Curve curves[] = {{63, 35.5, 0.790},   {125, 22.0, 0.870}, {250, 12.0, 0.930},
                                       {500, 4.8, 0.974},   {1000, 0.0, 1.000}, {2000, -3.5, 1.015},
                                       {4000, -6.1, 1.025}, {8000, -8.0, 1.030}};
    double nr = -1e9;
    int n = 0;
    for (const Curve &c : curves)
        for (const BandLevel &o : octaves)
            if (std::abs(o.hz / c.hz - 1.0) < 0.03 && std::isfinite(o.db) && o.db > -250.0) {
                nr = std::max(nr, (o.db - c.a) / c.b);
                ++n;
            }
    if (n < 5)
        return -1;
    return std::max(0, static_cast<int>(std::ceil(nr - 1e-9)));
}

std::vector<TonalComponent> tonalComponents(const std::vector<BandLevel> &thirds, const std::vector<BandLevel> &fine)
{
    std::vector<TonalComponent> out;
    for (std::size_t i = 1; i + 1 < thirds.size(); ++i) {
        const double f = thirds[i].hz;
        double need = 0;
        if (f >= 24.0 && f <= 130.0)
            need = 15.0;
        else if (f > 130.0 && f <= 420.0)
            need = 8.0;
        else if (f > 420.0 && f <= 10500.0)
            need = 5.0;
        else
            continue;
        const double l = thirds[i].db, a = thirds[i - 1].db, b = thirds[i + 1].db;
        if (!std::isfinite(l) || !std::isfinite(a) || !std::isfinite(b) || l < -250.0)
            continue;
        const double prom = l - std::max(a, b);
        if (prom < need)
            continue;
        TonalComponent t;
        t.bandHz = f;
        t.prominenceDb = prom;
        t.hz = f;
        // The strongest line inside the band (edges at a sixth of an octave).
        const double lo = f / std::pow(2.0, 1.0 / 6.0), hi = f * std::pow(2.0, 1.0 / 6.0);
        double best = -1e9;
        for (const BandLevel &p : fine)
            if (p.hz >= lo && p.hz < hi && p.db > best) {
                best = p.db;
                t.hz = p.hz;
            }
        for (double mains : {50.0, 60.0})
            for (int k = 1; k <= 6; ++k)
                if (std::abs(t.hz / (mains * k) - 1.0) < 0.01)
                    t.mains = true;
        out.push_back(t);
    }
    return out;
}

SpreadAssessment assessSpread(const std::vector<std::vector<BandLevel>> &mics)
{
    SpreadAssessment a;
    if (mics.size() < 2)
        return a;
    // The bands present in every mic, 125 Hz..8 kHz.
    std::vector<std::vector<double>> lv;  // [mic][band]
    std::vector<double> hz;
    for (std::size_t i = 0; i < mics.front().size(); ++i) {
        const double f = mics.front()[i].hz;
        if (f < 120.0 || f > 8500.0)
            continue;
        bool ok = true;
        for (const auto &m : mics)
            ok = ok && i < m.size() && std::isfinite(m[i].db) && m[i].db > -250.0;
        if (ok)
            hz.push_back(f);
    }
    if (hz.size() < 5)
        return a;
    std::vector<double> overall;
    for (const auto &m : mics) {
        std::vector<double> v;
        for (const BandLevel &x : m)
            for (double f : hz)
                if (x.hz == f)
                    v.push_back(x.db);
        lv.push_back(v);
        overall.push_back(median(v));
    }
    a.levelSpreadDb = *std::max_element(overall.begin(), overall.end()) - *std::min_element(overall.begin(), overall.end());
    std::vector<double> spread;
    a.shapeMaxDb = -1;
    for (std::size_t b = 0; b < hz.size(); ++b) {
        double mx = -1e9, mn = 1e9;
        for (std::size_t m = 0; m < lv.size(); ++m) {
            const double v = lv[m][b] - overall[m];
            mx = std::max(mx, v);
            mn = std::min(mn, v);
        }
        spread.push_back(mx - mn);
        if (mx - mn > a.shapeMaxDb) {
            a.shapeMaxDb = mx - mn;
            a.shapeMaxHz = hz[b];
        }
    }
    a.shapeMedianDb = median(spread);
    return a;
}

// ---------------------------------------------------------------- room

namespace {

const BandResult *bandAt(const RoomResult &room, double hz)
{
    for (const BandResult &b : room.bands)
        if (b.centerHz > 0 && std::abs(b.centerHz / hz - 1.0) < 0.03)
            return &b;
    return nullptr;
}

// T30 if reliable, else T20 (seconds, 0 = none).
double bestT(const BandResult *b)
{
    if (!b)
        return 0;
    if (b->t30.valid)
        return b->t30.seconds;
    if (b->t20.valid)
        return b->t20.seconds;
    return 0;
}

}  // namespace

RoomAssessment assessRoom(const RoomResult &room)
{
    RoomAssessment a;
    const BandResult &bb = room.broadband;
    a.dynamicRangeDb = bb.peakToNoiseDb;
    for (const BandResult &b : room.bands) {
        for (const ReverbTime *t : {&b.edt, &b.t20, &b.t30})
            if (t->seconds > 0 && !t->valid)
                ++a.unreliableValues;
        if (b.t20.filterLimited || b.t30.filterLimited || b.edt.filterLimited)
            ++a.filterLimitedBands;
    }

    const BandResult *b125 = bandAt(room, 125), *b250 = bandAt(room, 250), *b500 = bandAt(room, 500),
                     *b1k = bandAt(room, 1000), *b2k = bandAt(room, 2000);
    if (b500 && b1k && b500->t30.valid && b1k->t30.valid) {
        a.rtFrom = RoomAssessment::RtFrom::MidT30;
        a.rtSeconds = (b500->t30.seconds + b1k->t30.seconds) / 2.0;
    } else if (b500 && b1k && b500->t20.valid && b1k->t20.valid) {
        a.rtFrom = RoomAssessment::RtFrom::MidT20;
        a.rtSeconds = (b500->t20.seconds + b1k->t20.seconds) / 2.0;
    } else if (bb.t30.valid) {
        a.rtFrom = RoomAssessment::RtFrom::BroadT30;
        a.rtSeconds = bb.t30.seconds;
    } else if (bb.t20.valid) {
        a.rtFrom = RoomAssessment::RtFrom::BroadT20;
        a.rtSeconds = bb.t20.seconds;
    }
    if (a.rtSeconds > 0) {
        using C = RoomAssessment::RtClass;
        a.rtClass = a.rtSeconds < 0.6 ? C::Dry : a.rtSeconds < 1.0 ? C::Short : a.rtSeconds < 1.6 ? C::Medium
                  : a.rtSeconds < 2.4 ? C::Long : C::VeryLong;
    }

    // Bass ratio.
    {
        const double t125 = bestT(b125), t250 = bestT(b250), t500 = bestT(b500), t1k = bestT(b1k);
        if (t125 > 0 && t250 > 0 && t500 > 0 && t1k > 0)
            a.bassRatio = (t125 + t250) / (t500 + t1k);
        for (const BandResult &b : room.bands)
            if (b.centerHz > 0 && b.centerHz <= 260.0) {
                const double t = bestT(&b);
                if (t > 0 && !(t <= a.lowT)) {
                    a.lowT = t;
                    a.lowTHz = b.centerHz;
                }
            }
    }

    // Curvature of the decay in the middle bands (both T20 and T30 reliable).
    for (const BandResult *b : {b500, b1k, b2k}) {
        if (!b || !b->t20.valid || !b->t30.valid || b->t20.seconds <= 0)
            continue;
        const double c = 100.0 * (b->t30.seconds / b->t20.seconds - 1.0);
        if (!(std::abs(c) <= std::abs(a.curvaturePercent))) {
            a.curvaturePercent = c;
            a.curvatureHz = b->centerHz;
        }
    }
    if (bb.t20.valid && bb.t30.valid && bb.t20.seconds > 0) {
        a.broadbandCurvaturePercent = 100.0 * (bb.t30.seconds / bb.t20.seconds - 1.0);
        // Bent by the lows: the middle bands decay straight (or are not known
        // to bend), and the lows ring clearly longer than the middle.
        const bool midStraight = !std::isfinite(a.curvaturePercent) || a.curvaturePercent <= 10.0;
        a.broadbandBentByLows = a.broadbandCurvaturePercent > 10.0 && midStraight && a.rtSeconds > 0 &&
                                (a.rtFrom == RoomAssessment::RtFrom::MidT30 || a.rtFrom == RoomAssessment::RtFrom::MidT20) &&
                                std::isfinite(a.lowT) && a.lowT > 1.3 * a.rtSeconds;
    }

    // EDT / T30 in the middle.
    if (b500 && b1k && b500->edt.valid && b1k->edt.valid && bestT(b500) > 0 && bestT(b1k) > 0)
        a.edtRatio = (b500->edt.seconds + b1k->edt.seconds) / (bestT(b500) + bestT(b1k));
    else if (bb.edt.valid && bestT(&bb) > 0)
        a.edtRatio = bb.edt.seconds / bestT(&bb);

    a.drrDb = std::isfinite(room.drr) ? room.drr : NAN;
    a.sti = room.sti;
    if (a.sti >= 0) {
        using S = RoomAssessment::StiClass;
        a.stiClass = a.sti < 0.30 ? S::Bad : a.sti < 0.45 ? S::Poor : a.sti < 0.60 ? S::Fair : a.sti < 0.75 ? S::Good
                   : S::Excellent;
    }
    if (b500 && b1k)
        a.d50 = (b500->d50 + b1k->d50) / 2.0;
    else
        a.d50 = bb.d50;
    return a;
}

}  // namespace ap::analysis
