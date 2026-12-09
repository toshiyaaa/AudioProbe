// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/OctaveBands.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace ap::dsp {

std::vector<Band> makeBands(int fraction, double minHz, double maxHz)
{
    const double b = fraction;
    const double G = std::pow(10.0, 0.3);
    std::vector<Band> bands;
    // Centre of band x: odd b: G^(x/b); even b: G^((2x+1)/(2b)), times 1 kHz.
    auto centre = [&](int x) {
        const double e = (fraction % 2 == 1) ? x / b : (2.0 * x + 1.0) / (2.0 * b);
        return 1000.0 * std::pow(G, e);
    };
    const double halfBand = std::pow(G, 1.0 / (2.0 * b));
    int x = static_cast<int>(std::floor(std::log(minHz / 1000.0) / std::log(G) * b)) - 2;
    for (;; ++x) {
        const double c = centre(x);
        if (c * halfBand < minHz)
            continue;
        if (c > maxHz)
            break;
        bands.push_back({c, c / halfBand, c * halfBand});
    }
    return bands;
}

std::string nominalLabel(double centerHz)
{
    // Preferred numbers for 1/3-octave centres (R10 series).
    static const double r10[] = {1.0, 1.25, 1.6, 2.0, 2.5, 3.15, 4.0, 5.0, 6.3, 8.0, 10.0};
    double decade = std::pow(10.0, std::floor(std::log10(centerHz)));
    const double m = centerHz / decade;
    double best = r10[0];
    for (double v : r10)
        if (std::fabs(std::log(v / m)) < std::fabs(std::log(best / m)))
            best = v;
    double nominal = best * decade;
    char buf[32];
    if (nominal >= 1000.0) {
        const double k = nominal / 1000.0;
        std::snprintf(buf, sizeof buf, k == std::floor(k) ? "%.0fk" : "%.3gk", k);
    } else {
        std::snprintf(buf, sizeof buf, nominal == std::floor(nominal) ? "%.0f" : "%.3g", nominal);
    }
    return buf;
}

double nominalHz(double centerHz)
{
    std::string s = nominalLabel(centerHz);
    double scale = 1.0;
    if (!s.empty() && s.back() == 'k') {
        s.pop_back();
        scale = 1000.0;
    }
    const double v = std::atof(s.c_str()) * scale;
    return v > 0 ? v : centerHz;
}

void BandMapper::setup(const std::vector<Band> &bands, std::size_t bins, double binHz, double enbwBins)
{
    bands_ = bands;
    parts_.assign(bands.size(), {});
    resolved_.assign(bands.size(), 1.0f);
    for (std::size_t i = 0; i < bands.size(); ++i) {
        if ((bands[i].highHz - bands[i].lowHz) / binHz < 1.25 * enbwBins)
            resolved_[i] = 0.0f;
        // Bin k covers [(k - 0.5) * binHz, (k + 0.5) * binHz].
        const double lo = bands[i].lowHz / binHz;
        const double hi = bands[i].highHz / binHz;
        const auto first = static_cast<std::size_t>(std::max(0.0, std::floor(lo + 0.5)));
        const auto last = static_cast<std::size_t>(std::max(0.0, std::floor(hi + 0.5)));
        for (std::size_t k = first; k <= last && k < bins; ++k) {
            const double a = std::max(lo, k - 0.5);
            const double b = std::min(hi, k + 0.5);
            if (b > a)
                parts_[i].push_back({k, static_cast<float>(b - a)});
        }
    }
}

void BandMapper::levelsDb(const std::vector<double> &power, std::vector<float> &out) const
{
    out.resize(parts_.size());
    for (std::size_t i = 0; i < parts_.size(); ++i) {
        double sum = 0.0;
        for (const Part &p : parts_[i])
            if (p.bin < power.size())
                sum += power[p.bin] * p.weight;
        // 0 dBFS = mean-square power of a full-scale sine (0.5).
        out[i] = sum > 1e-30 ? static_cast<float>(10.0 * std::log10(sum / 0.5)) : -300.0f;
    }
}

}  // namespace ap::dsp
