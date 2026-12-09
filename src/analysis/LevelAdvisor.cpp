// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/LevelAdvisor.h"

#include "dsp/SoundLevel.h"

#include <algorithm>
#include <cmath>

namespace ap::analysis {
namespace {
constexpr std::int64_t kBlockMs = 1000;
constexpr std::int64_t kSettleMs = 2000;          // ignore the first 2 s after the generator starts or stops
constexpr std::int64_t kNearClipShowMs = 2000;
constexpr std::int64_t kGainChangedShowMs = 15000;
constexpr std::int64_t kGainMovedForMs = 10000;   // the floor must stay moved this long
constexpr std::int64_t kBackgroundValidMs = 10 * 60 * 1000;
const float kNearClipLinear = std::pow(10.0f, LevelAdvisor::kNearClipDb / 20.0f);
}  // namespace

void LevelAdvisor::reset()
{
    *this = LevelAdvisor{};
}

void LevelAdvisor::feed(float peak, float rms, bool generatorOn, bool calibrated, std::int64_t nowMs)
{
    if (peak > kNearClipLinear)
        nearClipMs_ = nowMs;

    if (stateSinceMs_ < 0 || generatorOn != generatorOn_) {
        generatorOn_ = generatorOn;
        stateSinceMs_ = nowMs;
        blockStartMs_ = -1;  // a block never mixes both states
    }
    if (blockStartMs_ < 0) {
        blockStartMs_ = nowMs;
        blockSum_ = 0.0;
        blockCount_ = 0;
        blockGenerator_ = generatorOn;
        blockSettled_ = nowMs - stateSinceMs_ >= kSettleMs;
    }
    blockSum_ += static_cast<double>(rms) * rms;
    ++blockCount_;
    if (nowMs - blockStartMs_ >= kBlockMs) {
        closeSecond(nowMs, calibrated);
        blockStartMs_ = -1;
    }
}

void LevelAdvisor::closeSecond(std::int64_t nowMs, bool calibrated)
{
    if (!calibrated) {
        referenceFloorDb_ = -200.0f;
        movedSinceMs_ = -1;
    }
    if (!blockSettled_ || blockCount_ == 0)
        return;
    const double meanSquare = blockSum_ / blockCount_;
    // dBFS as everywhere in the app: 0 dBFS = the RMS of a full-scale sine.
    const float db = meanSquare > 1e-20 ? static_cast<float>(dsp::levelDb(meanSquare)) : -200.0f;
    if (blockGenerator_) {
        playingDb_ = db;
        playingMs_ = nowMs;
        return;
    }

    quiet_[static_cast<std::size_t>(quietNext_)] = db;
    quietNext_ = (quietNext_ + 1) % static_cast<int>(quiet_.size());
    quietCount_ = std::min(quietCount_ + 1, static_cast<int>(quiet_.size()));
    backgroundDb_ = *std::min_element(quiet_.begin(), quiet_.begin() + quietCount_);
    backgroundMs_ = nowMs;

    if (!calibrated || quietCount_ < static_cast<int>(quiet_.size()))
        return;
    if (referenceFloorDb_ <= -199.0f) {
        referenceFloorDb_ = backgroundDb_;
    } else if (std::fabs(backgroundDb_ - referenceFloorDb_) > kGainStepDb) {
        if (movedSinceMs_ < 0) {
            movedSinceMs_ = nowMs;
        } else if (nowMs - movedSinceMs_ >= kGainMovedForMs) {
            gainChangedMs_ = nowMs;
            referenceFloorDb_ = backgroundDb_;
            movedSinceMs_ = -1;
        }
    } else {
        movedSinceMs_ = -1;
    }
}

LevelAdvisor::Advice LevelAdvisor::advice(std::int64_t nowMs) const
{
    if (nearClipMs_ >= 0 && nowMs - nearClipMs_ < kNearClipShowMs)
        return Advice::NearClip;
    // A full second measured in this run of the generator.
    if (generatorOn_ && playingMs_ > stateSinceMs_ && nowMs - playingMs_ < 2 * kBlockMs) {
        if (playingDb_ < kTooLowDb)
            return Advice::TooLow;
        if (backgroundMs_ >= 0 && nowMs - backgroundMs_ < kBackgroundValidMs &&
            playingDb_ - backgroundDb_ < kMinMarginDb)
            return Advice::Buried;
    }
    if (gainChangedMs_ >= 0 && nowMs - gainChangedMs_ < kGainChangedShowMs)
        return Advice::GainChanged;
    return Advice::None;
}

}  // namespace ap::analysis
