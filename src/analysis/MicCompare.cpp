// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/MicCompare.h"

#include "dsp/Fft.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace ap::analysis {

namespace {
constexpr double kPi = 3.141592653589793;
constexpr double kNan = std::numeric_limits<double>::quiet_NaN();
constexpr double kPreSeconds = 0.001;  // window starts this long before the peak

double powerDb(double p) { return 10.0 * std::log10(std::max(p, 1e-30)); }
}  // namespace

double gateLowHz(double gateSeconds) { return gateSeconds > 0 ? 1.5 / gateSeconds : 0.0; }

std::vector<double> takeMagnitudeDb(const TransferTake &take, double gateSeconds)
{
    const std::size_t bins = take.h.size();
    std::vector<double> out(bins, kNan);
    if (bins < 3)
        return out;
    if (gateSeconds <= 0) {
        for (std::size_t k = 0; k < bins; ++k)
            out[k] = powerDb(std::norm(take.h[k]));
        return out;
    }
    const std::size_t n = 2 * (bins - 1);
    const double rate = take.binHz * static_cast<double>(n);
    dsp::RealFft fft(n);
    std::vector<std::complex<float>> spec(bins);
    for (std::size_t k = 0; k < bins; ++k)
        spec[k] = std::complex<float>(take.h[k]);
    std::vector<float> ir(n);
    fft.inverse(spec.data(), ir.data());
    // Peak of the impulse response = the direct sound.
    std::size_t peak = 0;
    for (std::size_t i = 1; i < n; ++i)
        if (std::fabs(ir[i]) > std::fabs(ir[peak]))
            peak = i;
    const auto pre = static_cast<std::size_t>(std::lround(kPreSeconds * rate));
    const auto len = std::min(n, static_cast<std::size_t>(std::lround(gateSeconds * rate)) + pre);
    const std::size_t fall = std::max<std::size_t>(1, len / 4);  // soft end: the last quarter
    std::vector<float> gated(n, 0.0f);
    const std::size_t start = (peak + n - pre) % n;
    for (std::size_t i = 0; i < len; ++i) {
        double w = 1.0;
        if (i < pre)
            w = 0.5 - 0.5 * std::cos(kPi * static_cast<double>(i) / static_cast<double>(pre));
        else if (i >= len - fall)
            w = 0.5 + 0.5 * std::cos(kPi * static_cast<double>(i - (len - fall)) / static_cast<double>(fall));
        gated[i] = static_cast<float>(ir[(start + i) % n] * w / static_cast<double>(n));
    }
    fft.forward(gated.data(), spec.data());
    for (std::size_t k = 0; k < bins; ++k)
        out[k] = powerDb(std::norm(std::complex<double>(spec[k])));
    return out;
}

std::vector<double> smoothDb(const std::vector<double> &binDb, double binHz, const std::vector<double> &hz,
                             int fraction)
{
    std::vector<double> out(hz.size(), kNan);
    if (binDb.size() < 2 || binHz <= 0)
        return out;
    const double half = std::pow(2.0, 0.5 / std::max(1, fraction));
    for (std::size_t i = 0; i < hz.size(); ++i) {
        const double lo = hz[i] / half / binHz, hi = hz[i] * half / binHz;
        auto k0 = static_cast<std::size_t>(std::max(1.0, std::ceil(lo)));
        auto k1 = static_cast<std::size_t>(std::min(static_cast<double>(binDb.size() - 1), std::floor(hi)));
        if (k1 < k0)  // narrower than one bin: the nearest bin
            k0 = k1 = std::min(binDb.size() - 1, static_cast<std::size_t>(std::lround(hz[i] / binHz)));
        double sum = 0;
        int count = 0;
        for (std::size_t k = k0; k <= k1; ++k)
            if (std::isfinite(binDb[k])) {
                sum += std::pow(10.0, binDb[k] / 10.0);
                ++count;
            }
        if (count > 0)
            out[i] = powerDb(sum / count);
    }
    return out;
}

namespace {
// One take on the frequencies: gated above the gate's lowest frequency, full below.
std::vector<double> takeOnGrid(const TransferTake &t, double gate, const std::vector<double> &hz, int fraction,
                               std::vector<double> *coherence)
{
    const auto full = smoothDb(takeMagnitudeDb(t, 0), t.binHz, hz, fraction);
    std::vector<double> out = full;
    if (gate > 0) {
        const auto gated = smoothDb(takeMagnitudeDb(t, gate), t.binHz, hz, fraction);
        const double fLow = gateLowHz(gate);
        for (std::size_t i = 0; i < hz.size(); ++i) {
            // A smooth hand-over over one octave above the limit.
            const double x = std::clamp(std::log2(hz[i] / fLow), 0.0, 1.0);
            if (std::isfinite(gated[i]) && std::isfinite(full[i]))
                out[i] = full[i] * (1.0 - x) + gated[i] * x;
        }
    }
    if (coherence) {
        coherence->assign(hz.size(), 1.0);
        if (!t.coherence.empty()) {
            std::vector<double> c(t.coherence.size());
            for (std::size_t k = 0; k < c.size(); ++k)
                c[k] = 10.0 * std::log10(std::max(t.coherence[k], 1e-9));
            const auto s = smoothDb(c, t.binHz, hz, fraction);
            for (std::size_t i = 0; i < hz.size(); ++i)
                (*coherence)[i] = std::isfinite(s[i]) ? std::pow(10.0, s[i] / 10.0) : 0.0;
        }
    }
    return out;
}

double meanOf(const std::vector<double> &v)
{
    double s = 0;
    for (double x : v)
        s += x;
    return v.empty() ? kNan : s / static_cast<double>(v.size());
}
double varOf(const std::vector<double> &v)
{
    if (v.size() < 2)
        return 0.0;
    const double m = meanOf(v);
    double s = 0;
    for (double x : v)
        s += (x - m) * (x - m);
    return s / static_cast<double>(v.size() - 1);
}
}  // namespace

CompareResult compareMics(const std::vector<TransferTake> &refTakes, const std::vector<TransferTake> &targetTakes,
                          double gateSeconds, const std::vector<double> &hz, int fraction,
                          const std::function<double(double)> &referenceDb)
{
    CompareResult r;
    r.hz = hz;
    r.lowHz = gateLowHz(gateSeconds);
    const std::size_t n = hz.size();
    r.db.assign(n, kNan);
    r.spread.assign(n, 0.0);
    r.reliable.assign(n, true);
    if (refTakes.empty() || targetTakes.empty() || n == 0)
        return r;
    std::vector<std::vector<double>> ref, tgt;
    std::vector<double> minCoh(n, 1.0);
    for (const auto *set : {&refTakes, &targetTakes})
        for (const auto &t : *set) {
            std::vector<double> coh;
            (set == &refTakes ? ref : tgt).push_back(takeOnGrid(t, gateSeconds, hz, fraction, &coh));
            for (std::size_t i = 0; i < n; ++i)
                minCoh[i] = std::min(minCoh[i], coh[i]);
        }
    // Each take at 0 dB at 1 kHz: a level difference between takes (distance,
    // generator level) is not a difference in the response.
    std::size_t i1k = 0;
    for (std::size_t i = 1; i < n; ++i)
        if (std::fabs(std::log2(hz[i] / 1000.0)) < std::fabs(std::log2(hz[i1k] / 1000.0)))
            i1k = i;
    for (auto *set : {&ref, &tgt})
        for (auto &v : *set) {
            const double at = v[i1k];
            if (std::isfinite(at))
                for (double &x : v)
                    x -= at;
        }
    const bool paired = ref.size() == tgt.size();
    for (std::size_t i = 0; i < n; ++i) {
        std::vector<double> a, b, d;
        for (const auto &v : ref)
            if (std::isfinite(v[i]))
                a.push_back(v[i]);
        for (const auto &v : tgt)
            if (std::isfinite(v[i]))
                b.push_back(v[i]);
        if (a.empty() || b.empty())
            continue;
        if (paired && a.size() == b.size()) {
            for (std::size_t j = 0; j < a.size(); ++j)
                d.push_back(b[j] - a[j]);
            r.db[i] = meanOf(d);
            r.spread[i] = std::sqrt(varOf(d));
        } else {
            r.db[i] = meanOf(b) - meanOf(a);
            r.spread[i] = std::sqrt(varOf(a) + varOf(b));
        }
        if (referenceDb)
            r.db[i] += referenceDb(hz[i]);
        r.reliable[i] = minCoh[i] >= 0.6;
    }
    // 0 dB at 1 kHz: the response describes the shape; the level belongs to the sensitivity.
    double at1k = kNan, best = 1e9;
    for (std::size_t i = 0; i < n; ++i)
        if (std::isfinite(r.db[i]) && std::fabs(std::log2(hz[i] / 1000.0)) < best) {
            best = std::fabs(std::log2(hz[i] / 1000.0));
            at1k = r.db[i];
        }
    if (std::isfinite(at1k))
        for (double &v : r.db)
            if (std::isfinite(v))
                v -= at1k;
    for (std::size_t i = 0; i < n; ++i)
        if (hz[i] >= 100 && hz[i] <= 10000 && r.reliable[i])
            r.maxSpread = std::max(r.maxSpread, r.spread[i]);
    return r;
}

}  // namespace ap::analysis
