// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/SplLog.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace ap::analysis {

namespace {
constexpr double kNan = std::numeric_limits<double>::quiet_NaN();
}  // namespace

void SplLog::start(const std::vector<SplLogChannel> &channels, int intervalSeconds, std::int64_t startMs)
{
    channels_ = channels;
    intervalSeconds_ = std::max(1, intervalSeconds);
    startMs_ = startMs;
    rowStartMs_ = startMs;
    pendingBlocks_ = 0;
    acc_.assign(channels.size(), Acc{});
    rows_.clear();
    fastA_.assign(channels.size(), {});
}

void SplLog::addBlock(const std::vector<const BlockResult *> &blocks, std::int64_t nowMs)
{
    if (blocks.size() != channels_.size() || blocks.empty() || !blocks.front()->settled)
        return;
    if (pendingBlocks_ == 0 && rows_.empty()) {
        // The log starts where its first block started; later rows follow on
        // at whole intervals (the audio clock does not drift like the timer).
        rowStartMs_ = nowMs - static_cast<std::int64_t>(std::lround(kBlockSeconds * 1000.0));
        startMs_ = rowStartMs_;
    }
    for (std::size_t c = 0; c < blocks.size(); ++c) {
        const BlockResult &b = *blocks[c];
        Acc &a = acc_[c];
        const bool first = a.samples == 0;
        for (std::size_t w = 0; w < static_cast<std::size_t>(kLogWeightings); ++w) {
            a.energy[w] += b.meanSquare[w] * static_cast<double>(b.samples);
            a.peak[w] = std::max(a.peak[w], b.peak[w]);
            a.maxFast[w] = first ? b.maxFast[w] : std::max(a.maxFast[w], b.maxFast[w]);
            a.minFast[w] = first ? b.minFast[w] : std::min(a.minFast[w], b.minFast[w]);
        }
        a.samples += static_cast<double>(b.samples);
        a.overload = a.overload || b.overload;
        fastA_[c].push_back(static_cast<float>(dsp::levelDb(b.fastEnd[static_cast<std::size_t>(dsp::Weighting::A)])));
    }
    if (++pendingBlocks_ >= static_cast<int>(std::lround(intervalSeconds_ / kBlockSeconds)))
        closeRow();
}

void SplLog::closeRow()
{
    if (pendingBlocks_ == 0)
        return;
    SplLogRow row;
    row.startMs = rowStartMs_;
    row.seconds = pendingBlocks_ * kBlockSeconds;
    row.channels.resize(acc_.size());
    for (std::size_t c = 0; c < acc_.size(); ++c) {
        const Acc &a = acc_[c];
        SplLogValues &v = row.channels[c];
        for (std::size_t w = 0; w < static_cast<std::size_t>(kLogWeightings); ++w) {
            v.leq[w] = a.samples > 0 ? dsp::levelDb(a.energy[w] / a.samples) : kNan;
            v.maxFast[w] = dsp::levelDb(a.maxFast[w]);
            v.minFast[w] = dsp::levelDb(a.minFast[w]);
            v.peak[w] = dsp::peakDb(a.peak[w]);
        }
        v.overload = a.overload;
    }
    rows_.push_back(std::move(row));
    std::fill(acc_.begin(), acc_.end(), Acc{});
    pendingBlocks_ = 0;
    rowStartMs_ += static_cast<std::int64_t>(intervalSeconds_) * 1000;
}

void SplLog::finish() { closeRow(); }

double SplLog::seconds() const
{
    double s = pendingBlocks_ * kBlockSeconds;
    for (const auto &r : rows_)
        s += r.seconds;
    return s;
}

SplLogSummary SplLog::summary(int channel) const
{
    SplLogSummary s;
    const auto c = static_cast<std::size_t>(channel);
    WeightedDb energy{};
    bool any = false;
    for (std::size_t w = 0; w < static_cast<std::size_t>(kLogWeightings); ++w) {
        s.maxFast[w] = s.minFast[w] = s.peak[w] = kNan;
    }
    for (const auto &r : rows_) {
        if (c >= r.channels.size())
            continue;
        const SplLogValues &v = r.channels[c];
        for (std::size_t w = 0; w < static_cast<std::size_t>(kLogWeightings); ++w) {
            if (std::isfinite(v.leq[w]))
                energy[w] += std::pow(10.0, v.leq[w] / 10.0) * r.seconds;
            auto keep = [](double &into, double x, bool higher) {
                if (!std::isfinite(x))
                    return;
                if (!std::isfinite(into) || (higher ? x > into : x < into))
                    into = x;
            };
            keep(s.maxFast[w], v.maxFast[w], true);
            keep(s.minFast[w], v.minFast[w], false);
            keep(s.peak[w], v.peak[w], true);
        }
        s.overload = s.overload || v.overload;
        s.seconds += r.seconds;
        any = true;
    }
    for (std::size_t w = 0; w < static_cast<std::size_t>(kLogWeightings); ++w)
        s.leq[w] = any && s.seconds > 0 && energy[w] > 0 ? 10.0 * std::log10(energy[w] / s.seconds) : kNan;
    if (c < fastA_.size()) {
        s.l10 = exceeded(fastA_[c], 10);
        s.l50 = exceeded(fastA_[c], 50);
        s.l90 = exceeded(fastA_[c], 90);
    } else {
        s.l10 = s.l50 = s.l90 = kNan;
    }
    return s;
}

std::vector<SplLogRow> SplLog::grouped(int seconds) const
{
    const int per = std::max(1, seconds / std::max(1, intervalSeconds_));
    if (per == 1)
        return rows_;
    std::vector<SplLogRow> out;
    for (std::size_t i = 0; i < rows_.size(); i += static_cast<std::size_t>(per)) {
        const std::size_t end = std::min(rows_.size(), i + static_cast<std::size_t>(per));
        SplLogRow g;
        g.startMs = rows_[i].startMs;
        g.channels.resize(channels_.size());
        std::vector<WeightedDb> energy(channels_.size(), WeightedDb{});
        for (std::size_t c = 0; c < channels_.size(); ++c)
            for (std::size_t w = 0; w < static_cast<std::size_t>(kLogWeightings); ++w)
                g.channels[c].maxFast[w] = g.channels[c].minFast[w] = g.channels[c].peak[w] = kNan;
        for (std::size_t r = i; r < end; ++r) {
            const SplLogRow &row = rows_[r];
            g.seconds += row.seconds;
            for (std::size_t c = 0; c < channels_.size() && c < row.channels.size(); ++c) {
                const SplLogValues &v = row.channels[c];
                SplLogValues &o = g.channels[c];
                for (std::size_t w = 0; w < static_cast<std::size_t>(kLogWeightings); ++w) {
                    if (std::isfinite(v.leq[w]))
                        energy[c][w] += std::pow(10.0, v.leq[w] / 10.0) * row.seconds;
                    if (std::isfinite(v.maxFast[w]) && !(v.maxFast[w] <= o.maxFast[w]))
                        o.maxFast[w] = v.maxFast[w];
                    if (std::isfinite(v.minFast[w]) && !(v.minFast[w] >= o.minFast[w]))
                        o.minFast[w] = v.minFast[w];
                    if (std::isfinite(v.peak[w]) && !(v.peak[w] <= o.peak[w]))
                        o.peak[w] = v.peak[w];
                }
                o.overload = o.overload || v.overload;
            }
        }
        for (std::size_t c = 0; c < channels_.size(); ++c)
            for (std::size_t w = 0; w < static_cast<std::size_t>(kLogWeightings); ++w)
                g.channels[c].leq[w] =
                    energy[c][w] > 0 && g.seconds > 0 ? 10.0 * std::log10(energy[c][w] / g.seconds) : kNan;
        out.push_back(std::move(g));
    }
    return out;
}

void SplLog::restore(const std::vector<SplLogChannel> &channels, int intervalSeconds, std::int64_t startMs,
                     std::vector<SplLogRow> rows, std::vector<std::vector<float>> fastA)
{
    start(channels, intervalSeconds, startMs);
    rows_ = std::move(rows);
    fastA.resize(channels.size());
    fastA_ = std::move(fastA);
}

double SplLog::exceeded(std::vector<float> levels, double percent)
{
    levels.erase(std::remove_if(levels.begin(), levels.end(), [](float x) { return !std::isfinite(x); }),
                 levels.end());
    if (levels.empty())
        return kNan;
    // Exceeded p % of the time = the (100 - p) percentile.
    std::sort(levels.begin(), levels.end());
    const double pos = (1.0 - percent / 100.0) * static_cast<double>(levels.size() - 1);
    const auto lo = static_cast<std::size_t>(std::floor(pos));
    const auto hi = std::min(lo + 1, levels.size() - 1);
    const double f = pos - static_cast<double>(lo);
    return levels[lo] + (levels[hi] - levels[lo]) * f;
}

}  // namespace ap::analysis
