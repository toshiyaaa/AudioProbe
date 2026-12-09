// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/SoundLevels.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace ap::analysis {

namespace {
constexpr double kNan = std::numeric_limits<double>::quiet_NaN();
// |x| at or above this counts as full scale (overload).
constexpr double kOverload = 0.9995;
}  // namespace

void SoundLevels::configure(double sampleRate, const std::vector<int> &channels, int totalChannels)
{
    sampleRate_ = sampleRate > 0 ? sampleRate : 48000.0;
    channels_ = channels;
    totalChannels_ = totalChannels;
    blockSize_ = std::max<std::size_t>(1, static_cast<std::size_t>(std::lround(sampleRate_ * kBlockSeconds)));
    inBlock_ = 0;
    blocksTotal_ = 0;
    secondsTotal_ = 0;
    slots_.assign(channels.size(), Slot{});
    for (auto &s : slots_) {
        s.meter.configure(sampleRate_);
        s.blockMs.assign(windowBlocks(), {});
        s.fastDb.assign(historyBlocks(), {});
        s.longLeq.assign(static_cast<std::size_t>(kLongHistorySeconds), {});
        s.longMax.assign(static_cast<std::size_t>(kLongHistorySeconds), {});
    }
    reset();
}

void SoundLevels::reset()
{
    blocksSinceReset_ = 0;
    for (auto &s : slots_) {
        s.energy = {};
        s.samples = 0;
        s.peak = {};
        s.fastMax = {};
        s.fastMin = {};
        s.haveMinMax = false;
        s.overload = false;
    }
}

std::size_t SoundLevels::push(const float *interleaved, std::size_t frames)
{
    if (slots_.empty() || totalChannels_ <= 0)
        return 0;
    for (auto &s : slots_)
        s.completed.clear();
    std::size_t done = 0;
    std::size_t pos = 0;
    const auto stride = static_cast<std::size_t>(totalChannels_);
    while (pos < frames) {
        const std::size_t n = std::min(frames - pos, blockSize_ - inBlock_);
        for (std::size_t i = 0; i < slots_.size(); ++i) {
            const int ch = channels_[i];
            if (ch < 0 || ch >= totalChannels_)
                continue;
            const float *p = interleaved + pos * stride + static_cast<std::size_t>(ch);
            slots_[i].meter.push(p, n, stride);
            for (std::size_t k = 0; k < n; ++k)
                if (std::fabs(p[k * stride]) >= kOverload) {
                    slots_[i].everOverloaded = true;
                    break;
                }
        }
        pos += n;
        inBlock_ += n;
        if (inBlock_ >= blockSize_) {
            finishBlock();
            inBlock_ = 0;
            ++done;
        }
    }
    return done;
}

void SoundLevels::finishBlock()
{
    const std::size_t wi = blocksTotal_ % windowBlocks();
    const std::size_t hi = blocksTotal_ % historyBlocks();
    const bool settled = blocksTotal_ >= static_cast<std::size_t>(kSettleBlocks);
    for (auto &s : slots_) {
        const auto iv = s.meter.takeInterval();
        const double n = static_cast<double>(std::max<std::size_t>(iv.samples, 1));
        for (int w = 0; w < W; ++w) {
            s.blockMs[wi][static_cast<std::size_t>(w)] = iv.sumSquares[static_cast<std::size_t>(w)] / n;
            s.fastDb[hi][static_cast<std::size_t>(w)] =
                static_cast<float>(dsp::levelDb(s.meter.fast(static_cast<dsp::Weighting>(w))));
        }
        const bool over = s.everOverloaded;
        s.everOverloaded = false;
        BlockResult b;
        b.samples = iv.samples;
        b.overload = over && settled;
        b.settled = settled;
        for (int w = 0; w < W; ++w) {
            const auto k = static_cast<std::size_t>(w);
            b.meanSquare[k] = iv.sumSquares[k] / n;
            b.peak[k] = iv.peak[k];
            b.maxFast[k] = iv.maxFast[k];
            b.minFast[k] = iv.minFast[k];
            b.fastEnd[k] = s.meter.fast(static_cast<dsp::Weighting>(w));
        }
        s.completed.push_back(b);
        if (!settled)
            continue;  // the meters are still rising from silence (and the stream starting)
        if (over) {
            s.overload = true;
            s.lastOverloadBlock = blocksTotal_ + 1;
        }
        for (int w = 0; w < W; ++w) {
            const auto k = static_cast<std::size_t>(w);
            s.energy[k] += iv.sumSquares[k];
            s.peak[k] = std::max(s.peak[k], iv.peak[k]);
            if (!s.haveMinMax) {
                s.fastMax[k] = iv.maxFast[k];
                s.fastMin[k] = iv.minFast[k];
            } else {
                s.fastMax[k] = std::max(s.fastMax[k], iv.maxFast[k]);
                s.fastMin[k] = std::min(s.fastMin[k], iv.minFast[k]);
            }
        }
        s.haveMinMax = true;
        s.samples += static_cast<double>(iv.samples);
    }
    // The long history: every 10 blocks, one second.
    const bool secondEnds = (blocksTotal_ + 1) % 10 == 0;
    for (auto &s : slots_) {
        const BlockResult &b = s.completed.back();
        for (int w = 0; w < W; ++w) {
            const auto k = static_cast<std::size_t>(w);
            s.secMs[k] += b.meanSquare[k] / 10.0;
            s.secMax[k] = std::max(s.secMax[k], b.maxFast[k]);
        }
        if (!secondEnds)
            continue;
        const std::size_t li = secondsTotal_ % static_cast<std::size_t>(kLongHistorySeconds);
        for (int w = 0; w < W; ++w) {
            const auto k = static_cast<std::size_t>(w);
            s.longLeq[li][k] = static_cast<float>(dsp::levelDb(s.secMs[k]));
            s.longMax[li][k] = static_cast<float>(dsp::levelDb(s.secMax[k]));
        }
        s.secMs = {};
        s.secMax = {};
    }
    if (secondEnds && settled)
        ++secondsTotal_;
    ++blocksTotal_;
    if (settled)
        ++blocksSinceReset_;
}

bool SoundLevels::overloadRecently(int slot, int blocks) const
{
    const auto &s = slots_[static_cast<std::size_t>(slot)];
    return s.lastOverloadBlock > 0 && blocksTotal_ + 1 - s.lastOverloadBlock < static_cast<std::size_t>(blocks);
}

double SoundLevels::value(int slot, const LevelSpec &spec) const
{
    if (slot < 0 || slot >= slotCount())
        return kNan;
    const auto &s = slots_[static_cast<std::size_t>(slot)];
    const auto w = static_cast<std::size_t>(spec.weighting);
    switch (spec.kind) {
    case LevelKind::Fast:
        return blocksTotal_ ? dsp::levelDb(s.meter.fast(spec.weighting)) : kNan;
    case LevelKind::Slow:
        return blocksTotal_ ? dsp::levelDb(s.meter.slow(spec.weighting)) : kNan;
    case LevelKind::Peak:
        return s.haveMinMax ? dsp::peakDb(s.peak[w]) : kNan;
    case LevelKind::FastMax:
        return s.haveMinMax ? dsp::levelDb(s.fastMax[w]) : kNan;
    case LevelKind::FastMin:
        return s.haveMinMax ? dsp::levelDb(s.fastMin[w]) : kNan;
    case LevelKind::Leq:
        if (spec.seconds <= 0)
            return s.samples > 0 ? dsp::levelDb(s.energy[w] / s.samples) : kNan;
        {
            // Moving window: the newest blocks (fewer while the window is not full yet).
            const std::size_t want = std::min<std::size_t>(static_cast<std::size_t>(spec.seconds) * 10, windowBlocks());
            const std::size_t have = std::min(want, blocksTotal_);
            if (have == 0)
                return kNan;
            double sum = 0;
            for (std::size_t a = 0; a < have; ++a)
                sum += s.blockMs[(blocksTotal_ - 1 - a) % windowBlocks()][w];
            return dsp::levelDb(sum / static_cast<double>(have));
        }
    }
    return kNan;
}

float SoundLevels::history(int slot, dsp::Weighting w, std::size_t age) const
{
    if (slot < 0 || slot >= slotCount() || age >= historySize())
        return std::numeric_limits<float>::quiet_NaN();
    return slots_[static_cast<std::size_t>(slot)].fastDb[(blocksTotal_ - 1 - age) % historyBlocks()]
                                                        [static_cast<std::size_t>(w)];
}

float SoundLevels::longLeq(int slot, dsp::Weighting w, std::size_t age) const
{
    if (slot < 0 || slot >= slotCount() || age >= longHistorySize())
        return std::numeric_limits<float>::quiet_NaN();
    return slots_[static_cast<std::size_t>(slot)].longLeq[(secondsTotal_ - 1 - age) % static_cast<std::size_t>(kLongHistorySeconds)]
                                                         [static_cast<std::size_t>(w)];
}

float SoundLevels::longMax(int slot, dsp::Weighting w, std::size_t age) const
{
    if (slot < 0 || slot >= slotCount() || age >= longHistorySize())
        return std::numeric_limits<float>::quiet_NaN();
    return slots_[static_cast<std::size_t>(slot)].longMax[(secondsTotal_ - 1 - age) % static_cast<std::size_t>(kLongHistorySeconds)]
                                                         [static_cast<std::size_t>(w)];
}

}  // namespace ap::analysis
