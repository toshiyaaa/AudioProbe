// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/RoomAcoustics.h"

#include "dsp/Fft.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <numbers>
#include <numeric>

namespace ap::analysis {

namespace {

constexpr double kTiny = 1e-30;

double db(double power) { return 10.0 * std::log10(std::max(power, kTiny)); }

struct Line {
    double slope = 0;      // dB per second
    double intercept = 0;  // dB at t = 0
    double r = 0;          // correlation
};

// Least squares line through (x, y).
Line fit(const std::vector<double> &x, const std::vector<double> &y)
{
    Line l;
    const double n = static_cast<double>(x.size());
    if (x.size() < 2)
        return l;
    const double mx = std::accumulate(x.begin(), x.end(), 0.0) / n;
    const double my = std::accumulate(y.begin(), y.end(), 0.0) / n;
    double sxx = 0, sxy = 0, syy = 0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        sxx += (x[i] - mx) * (x[i] - mx);
        sxy += (x[i] - mx) * (y[i] - my);
        syy += (y[i] - my) * (y[i] - my);
    }
    if (sxx <= 0)
        return l;
    l.slope = sxy / sxx;
    l.intercept = my - l.slope * mx;
    l.r = syy > 0 ? std::abs(sxy) / std::sqrt(sxx * syy) : 1.0;
    return l;
}

// The weight of a band at frequency f: smooth edges a quarter of the band wide
// (in octaves) centred on the band edges, complementary between neighbours.
double bandWeight(double f, double low, double high)
{
    if (f <= 0)
        return 0;
    const double tw = 0.25 * std::log2(high / low);
    auto rise = [&](double edge) {
        const double x = std::log2(f / edge) / tw;
        if (x <= -1)
            return 0.0;
        if (x >= 1)
            return 1.0;
        const double s = std::sin(std::numbers::pi / 4.0 * (x + 1.0));
        return s * s;
    };
    return rise(low) * (1.0 - rise(high));
}

const double kStiFreqs[14] = {0.63, 0.8, 1.0, 1.25, 1.6, 2.0, 2.5, 3.15, 4.0, 5.0, 6.3, 8.0, 10.0, 12.5};
const double kStipaFreqs[7][2] = {{1.6, 8.0}, {1.0, 5.0}, {0.63, 3.15}, {2.0, 10.0},
                                  {1.25, 6.25}, {0.8, 4.0}, {2.5, 12.5}};
// Male speech weights, octave bands 125 Hz..8 kHz.
const double kAlpha[7] = {0.085, 0.127, 0.230, 0.233, 0.309, 0.224, 0.173};
const double kBeta[6] = {0.085, 0.078, 0.065, 0.011, 0.047, 0.095};

}  // namespace

std::vector<float> bandFilter(const std::vector<float> &ir, double sampleRate, double centerHz, int fraction)
{
    const double b = static_cast<double>(fraction);
    return bandFilterRange(ir, sampleRate, centerHz * std::pow(2.0, -0.5 / b), centerHz * std::pow(2.0, 0.5 / b));
}

std::vector<float> bandFilterRange(const std::vector<float> &ir, double sampleRate, double lowHz, double highHz)
{
    std::size_t nfft = 2;
    while (nfft < ir.size() * 2)
        nfft <<= 1;
    const dsp::RealFft fft(nfft);
    std::vector<float> buf(nfft, 0.0f);
    std::copy(ir.begin(), ir.end(), buf.begin());
    std::vector<std::complex<float>> spec(fft.binCount());
    fft.forward(buf.data(), spec.data());
    const double binHz = sampleRate / static_cast<double>(nfft);
    for (std::size_t i = 0; i < spec.size(); ++i)
        spec[i] *= static_cast<float>(bandWeight(binHz * static_cast<double>(i), lowHz, highHz));
    fft.inverse(spec.data(), buf.data());
    const float scale = 1.0f / static_cast<float>(nfft);
    std::vector<float> out(ir.size());
    for (std::size_t i = 0; i < out.size(); ++i)
        out[i] = buf[i] * scale;
    return out;
}

std::size_t findStart(const std::vector<float> &ir)
{
    double peak = 0;
    for (float v : ir)
        peak = std::max(peak, static_cast<double>(v) * v);
    for (std::size_t i = 0; i < ir.size(); ++i)
        if (static_cast<double>(ir[i]) * ir[i] >= peak * 0.01)
            return i;
    return 0;
}

Decay decayCurve(const std::vector<float> &ir, double sampleRate, std::size_t start)
{
    Decay d;
    d.sampleRate = sampleRate;
    d.start = std::min(start, ir.size());
    const std::size_t n = ir.size() - d.start;
    // Blocks of exactly 1 ms on average (44 or 45 samples at 44.1 kHz).
    auto edge = [&](std::size_t b) { return static_cast<std::size_t>(std::floor(static_cast<double>(b) * sampleRate / 1000.0)); };
    std::size_t blocks = static_cast<std::size_t>(std::floor(static_cast<double>(n) * 1000.0 / sampleRate));
    while (blocks > 0 && edge(blocks) > n)
        --blocks;
    if (blocks < 20) {
        d.truncation = ir.size();
        return d;
    }
    std::vector<double> e(n);
    for (std::size_t i = 0; i < n; ++i)
        e[i] = static_cast<double>(ir[d.start + i]) * ir[d.start + i];

    // Envelope: mean energy per 1 ms and per 10 ms.
    std::vector<double> env1(blocks);
    for (std::size_t b = 0; b < blocks; ++b) {
        const std::size_t a0 = edge(b), a1 = std::max(edge(b + 1), a0 + 1);
        env1[b] = std::accumulate(e.begin() + static_cast<std::ptrdiff_t>(a0), e.begin() + static_cast<std::ptrdiff_t>(a1), 0.0) /
                  static_cast<double>(a1 - a0);
    }
    const std::size_t tens = blocks / 10;
    std::vector<double> env10(tens);
    for (std::size_t b = 0; b < tens; ++b)
        env10[b] = std::accumulate(env1.begin() + static_cast<std::ptrdiff_t>(b * 10), env1.begin() + static_cast<std::ptrdiff_t>(b * 10 + 10), 0.0) / 10.0;
    const double peak = *std::max_element(env10.begin(), env10.end());
    const auto peakAt = static_cast<std::size_t>(std::max_element(env10.begin(), env10.end()) - env10.begin());

    // Background noise and the crossing point of the decay with it (iterated:
    // the noise is taken after the crossing, the decay above the noise).
    auto meanFrom = [&](std::size_t from10) {
        from10 = std::min(from10, tens - std::max<std::size_t>(1, tens / 10));
        double s = 0;
        for (std::size_t b = from10; b < tens; ++b)
            s += env10[b];
        return s / static_cast<double>(tens - from10);
    };
    double noise = meanFrom(tens - std::max<std::size_t>(1, tens / 10));
    double cross = static_cast<double>(tens) * 0.01;  // seconds
    Line line;
    bool haveLine = false;
    for (int it = 0; it < 6; ++it) {
        const double noiseDb = db(noise / peak);
        std::vector<double> x, y;
        for (std::size_t b = peakAt; b < tens; ++b) {
            const double l = db(env10[b] / peak);
            if (l < noiseDb + 10.0)
                break;
            x.push_back((static_cast<double>(b) + 0.5) * 0.01);
            y.push_back(l);
        }
        if (x.size() < 3)
            break;
        line = fit(x, y);
        if (line.slope >= 0)
            break;
        haveLine = true;
        const double newCross = std::clamp((noiseDb - line.intercept) / line.slope, 0.0, static_cast<double>(tens) * 0.01);
        // Noise: from 10 dB of decay after the crossing to the end.
        const double after = newCross + (-10.0 / line.slope);
        noise = meanFrom(static_cast<std::size_t>(after / 0.01));
        const bool settled = std::abs(newCross - cross) < 0.001;
        cross = newCross;
        if (settled)
            break;
    }
    if (!haveLine)
        cross = static_cast<double>(n) / sampleRate;
    d.noiseDb = db(noise / peak);
    d.peakToNoiseDb = -d.noiseDb;
    const auto endSample = std::min(n, static_cast<std::size_t>(cross * sampleRate));
    d.truncation = d.start + endSample;

    // Backward integration to the crossing, plus the energy the decay would
    // still have had after it (the straight line continued).
    double tail = 0;
    if (haveLine) {
        const double k = -line.slope * std::numbers::ln10 / 10.0;  // per second
        tail = peak * sampleRate * std::pow(10.0, (line.intercept + line.slope * cross) / 10.0) / k;
    }
    std::vector<double> edc(endSample + 1, 0.0);
    edc[endSample] = tail;
    for (std::size_t i = endSample; i-- > 0;)
        edc[i] = edc[i + 1] + e[i];
    const double total = std::max(edc[0], kTiny);
    d.energy = edc[0];
    std::size_t edcMs = static_cast<std::size_t>(std::floor(static_cast<double>(endSample) * 1000.0 / sampleRate));
    while (edcMs > 0 && edge(edcMs - 1) >= endSample)
        --edcMs;
    d.edcDb.resize(edcMs);
    for (std::size_t b = 0; b < edcMs; ++b)
        d.edcDb[b] = static_cast<float>(db(edc[edge(b)] / total));
    d.envelopeDb.resize(blocks);
    double peak1 = *std::max_element(env1.begin(), env1.end());
    for (std::size_t b = 0; b < blocks; ++b)
        d.envelopeDb[b] = static_cast<float>(db(env1[b] / peak1));
    return d;
}

ReverbTime reverbTime(const Decay &d, double fromDb, double toDb)
{
    ReverbTime r;
    std::size_t a = d.edcDb.size(), b = d.edcDb.size();
    for (std::size_t i = 0; i < d.edcDb.size(); ++i) {
        if (a == d.edcDb.size() && d.edcDb[i] <= fromDb)
            a = i;
        if (d.edcDb[i] <= toDb) {
            b = i;
            break;
        }
    }
    if (a >= d.edcDb.size() || b >= d.edcDb.size() || b <= a + 1)
        return r;
    std::vector<double> x, y;
    for (std::size_t i = a; i <= b; ++i) {
        x.push_back(static_cast<double>(i) * 0.001);
        y.push_back(d.edcDb[i]);
    }
    const Line l = fit(x, y);
    if (l.slope >= 0)
        return r;
    r.seconds = -60.0 / l.slope;
    r.correlation = l.r;
    r.valid = d.peakToNoiseDb >= -toDb + 10.0 && l.r >= 0.95;
    return r;
}

double speechTransmissionIndex(const std::vector<std::vector<float>> &octaveIrs, double sampleRate,
                               const std::vector<std::size_t> &starts, const std::vector<std::size_t> &ends,
                               bool stipa, std::vector<double> *mti)
{
    if (octaveIrs.size() != 7 || starts.size() != 7 || ends.size() != 7)
        return -1;
    std::vector<double> m(7);
    for (int k = 0; k < 7; ++k) {
        const auto &h = octaveIrs[static_cast<std::size_t>(k)];
        const std::size_t s = std::min(starts[static_cast<std::size_t>(k)], h.size());
        const std::size_t e = std::clamp(ends[static_cast<std::size_t>(k)], s, h.size());
        // Energy per millisecond: the modulation frequencies are at most
        // 12.5 Hz, so this keeps the result and makes it much faster.
        const auto blk = static_cast<std::size_t>(std::max(1.0, std::round(sampleRate / 1000.0)));
        std::vector<double> en((e - s) / blk + 1, 0.0);
        double den = 0;
        for (std::size_t i = s; i < e; ++i) {
            const double v = static_cast<double>(h[i]) * h[i];
            en[(i - s) / blk] += v;
            den += v;
        }
        if (den <= 0)
            return -1;
        auto ti = [&](double fm) {
            std::complex<double> num = 0;
            const double w = 2.0 * std::numbers::pi * fm * static_cast<double>(blk) / sampleRate;
            for (std::size_t j = 0; j < en.size(); ++j)
                num += en[j] * std::polar(1.0, -w * (static_cast<double>(j) + 0.5));
            const double mod = std::min(std::abs(num) / den, 0.999999);
            const double snr = std::clamp(10.0 * std::log10(mod / (1.0 - mod)), -15.0, 15.0);
            return (snr + 15.0) / 30.0;
        };
        double sum = 0;
        if (stipa) {
            sum = ti(kStipaFreqs[k][0]) + ti(kStipaFreqs[k][1]);
            m[static_cast<std::size_t>(k)] = sum / 2.0;
        } else {
            for (double f : kStiFreqs)
                sum += ti(f);
            m[static_cast<std::size_t>(k)] = sum / 14.0;
        }
    }
    double sti = 0;
    for (int k = 0; k < 7; ++k)
        sti += kAlpha[k] * m[static_cast<std::size_t>(k)];
    for (int k = 0; k < 6; ++k)
        sti -= kBeta[k] * std::sqrt(m[static_cast<std::size_t>(k)] * m[static_cast<std::size_t>(k + 1)]);
    if (mti)
        *mti = m;
    return std::clamp(sti, 0.0, 1.0);
}

namespace {

// preEnergy: energy of the band-filtered direct sound that the zero-phase
// filter spreads to before `start`; it belongs to the early sound.
BandResult analyseBand(const std::vector<float> &h, double sampleRate, std::size_t start, double centerHz,
                       double preEnergy = 0.0)
{
    BandResult b;
    b.centerHz = centerHz;
    b.decay = decayCurve(h, sampleRate, start);
    b.peakToNoiseDb = b.decay.peakToNoiseDb;
    b.edt = reverbTime(b.decay, 0.0, -10.0);
    // EDT needs only 10 dB of decay above a little margin.
    b.edt.valid = b.edt.seconds > 0 && b.decay.peakToNoiseDb >= 20.0 && b.edt.correlation >= 0.9;
    b.t20 = reverbTime(b.decay, -5.0, -25.0);
    b.t30 = reverbTime(b.decay, -5.0, -35.0);
    auto late = [&](std::size_t ms) {
        if (b.decay.edcDb.empty())
            return 1.0;
        if (ms < b.decay.edcDb.size())
            return std::pow(10.0, b.decay.edcDb[ms] / 10.0);
        return std::pow(10.0, b.decay.edcDb.back() / 10.0) * 1e-3;
    };
    const double l50 = late(50), l80 = late(80);
    const double pre = b.decay.energy > 0 ? preEnergy / b.decay.energy : 0.0;
    b.c50 = db((1.0 - l50 + pre) / std::max(l50, kTiny));
    b.c80 = db((1.0 - l80 + pre) / std::max(l80, kTiny));
    b.d50 = (1.0 - l50 + pre) / (1.0 + pre);
    return b;
}

// What a band filter does to a single click: how long its own decay is
// (a room decay shorter than about twice this cannot be measured in the band),
// and how far before the click it starts to ring (zero-phase filter).
struct FilterLimits {
    double edt = 0, t20 = 0, t30 = 0;
    std::size_t preRing = 0;  // samples
};

FilterLimits filterLimits(double sampleRate, double lowHz, double highHz)
{
    FilterLimits f;
    const auto lead = static_cast<std::size_t>(0.5 * sampleRate);
    std::vector<float> click(lead + static_cast<std::size_t>(1.5 * sampleRate), 0.0f);
    click[lead] = 1.0f;
    const std::vector<float> h = bandFilterRange(click, sampleRate, lowHz, highHz);
    const Decay d = decayCurve(h, sampleRate, lead);
    f.edt = reverbTime(d, 0.0, -10.0).seconds;
    f.t20 = reverbTime(d, -5.0, -25.0).seconds;
    f.t30 = reverbTime(d, -5.0, -35.0).seconds;
    double before = 0;
    for (std::size_t i = 0; i < lead; ++i)
        before += static_cast<double>(h[i]) * h[i];
    double acc = 0;
    f.preRing = 0;
    for (std::size_t k = 1; k <= lead; ++k) {
        acc += static_cast<double>(h[lead - k]) * h[lead - k];
        f.preRing = k;
        if (acc >= before * 0.999)
            break;
    }
    return f;
}

// A value shorter than twice the filter's own value is mostly the filter.
void limitByFilter(ReverbTime &t, double filterSeconds)
{
    if (t.seconds > 0 && filterSeconds > 0 && t.seconds < 2.0 * filterSeconds) {
        t.valid = false;
        t.filterLimited = true;
    }
}

}  // namespace

RoomResult analyseRoom(const std::vector<float> &ir, double sampleRate, int fraction)
{
    std::vector<double> centers;
    if (fraction == 3)
        for (int k = -13; k <= 10; ++k)
            centers.push_back(1000.0 * std::pow(2.0, k / 3.0));
    else
        for (int k = -4; k <= 3; ++k)
            centers.push_back(1000.0 * std::pow(2.0, k));
    std::vector<std::pair<double, double>> bands;
    const double b = static_cast<double>(fraction == 3 ? 3 : 1);
    for (double c : centers)
        bands.emplace_back(c * std::pow(2.0, -0.5 / b), c * std::pow(2.0, 0.5 / b));
    RoomResult r = analyseRoom(ir, sampleRate, bands);
    for (std::size_t i = 0; i < r.bands.size(); ++i)
        r.bands[i].centerHz = std::sqrt(r.bands[i].lowHz * r.bands[i].highHz);
    return r;
}

RoomResult analyseRoom(const std::vector<float> &ir, double sampleRate,
                       const std::vector<std::pair<double, double>> &bands)
{
    RoomResult r;
    if (ir.empty())
        return r;
    const std::size_t start = findStart(ir);
    const double nyquistLimit = sampleRate / 2.0 * 0.95;
    // Silence in front, so that the band filters can ring before the direct
    // sound without losing that energy (the stored response starts just before it).
    const auto pad = static_cast<std::size_t>(0.5 * sampleRate);
    std::vector<float> padded(pad + ir.size(), 0.0f);
    std::copy(ir.begin(), ir.end(), padded.begin() + static_cast<std::ptrdiff_t>(pad));
    const std::size_t startP = pad + start;
    auto preEnergy = [&](const std::vector<float> &h, std::size_t ring) {
        double e = 0;
        for (std::size_t i = startP - std::min(ring, startP); i < startP; ++i)
            e += static_cast<double>(h[i]) * h[i];
        return e;
    };
    auto unpad = [&](BandResult &b) {
        b.decay.start -= pad;
        b.decay.truncation = b.decay.truncation > pad ? b.decay.truncation - pad : 0;
    };
    for (const auto &[lo, hi] : bands) {
        if (hi <= lo || lo <= 0 || hi > nyquistLimit)
            continue;
        const FilterLimits fl = filterLimits(sampleRate, lo, hi);
        const std::vector<float> h = bandFilterRange(padded, sampleRate, lo, hi);
        BandResult b = analyseBand(h, sampleRate, startP, std::sqrt(lo * hi), preEnergy(h, fl.preRing));
        limitByFilter(b.edt, fl.edt);
        limitByFilter(b.t20, fl.t20);
        limitByFilter(b.t30, fl.t30);
        unpad(b);
        b.lowHz = lo;
        b.highHz = hi;
        r.bands.push_back(std::move(b));
    }
    r.broadband = analyseBand(ir, sampleRate, start, 0.0);

    // Direct sound: 2.5 ms either side of the peak.
    std::size_t peakAt = 0;
    for (std::size_t i = 0; i < ir.size(); ++i)
        if (std::abs(ir[i]) > std::abs(ir[peakAt]))
            peakAt = i;
    const auto w = static_cast<std::size_t>(0.0025 * sampleRate);
    const std::size_t d0 = peakAt > w ? peakAt - w : 0, d1 = std::min(ir.size(), peakAt + w + 1);
    double direct = 0, rest = 0;
    const std::size_t end = std::max(r.broadband.decay.truncation, d1);
    for (std::size_t i = start; i < end && i < ir.size(); ++i) {
        const double e = static_cast<double>(ir[i]) * ir[i];
        (i >= d0 && i < d1 ? direct : rest) += e;
    }
    r.drr = db(direct / std::max(rest, kTiny));

    // STI: octave bands 125 Hz..8 kHz.
    if (sampleRate >= 8000.0 * 2.0 * std::sqrt(2.0)) {
        std::vector<std::vector<float>> oct;
        std::vector<std::size_t> starts, ends;
        for (int k = -3; k <= 3; ++k) {
            const double c = 1000.0 * std::pow(2.0, k);
            oct.push_back(bandFilter(padded, sampleRate, c, 1));
            const Decay d = decayCurve(oct.back(), sampleRate, startP);
            const FilterLimits fl = filterLimits(sampleRate, c * std::sqrt(0.5), c * std::sqrt(2.0));
            starts.push_back(startP - std::min(fl.preRing, startP));
            ends.push_back(d.truncation);
        }
        r.sti = speechTransmissionIndex(oct, sampleRate, starts, ends, false, &r.stiMti);
        r.stipa = speechTransmissionIndex(oct, sampleRate, starts, ends, true);
    }
    return r;
}

}  // namespace ap::analysis
