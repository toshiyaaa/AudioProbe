// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - judges the input gain of one measurement mic from what it hears.
//
// The gain knob cannot be read, so the judgement uses the level:
// - near clipping: peak above -3 dBFS (any time);
// - too low: while the signal generator plays, RMS below -50 dBFS;
// - buried: the level while the generator plays is less than 20 dB above the
//   background noise heard while it was stopped;
// - gain changed: (only for an SPL-calibrated input) the background noise
//   floor moved by more than 6 dB and stayed there: the gain was probably
//   turned, so the calibration no longer holds.
// Feed it once per meter reading (about 30 times a second). No allocation.
#pragma once

#include <array>
#include <cstdint>

namespace ap::analysis {

class LevelAdvisor {
public:
    enum class Advice { None, NearClip, TooLow, Buried, GainChanged };

    static constexpr float kNearClipDb = -3.0f;
    static constexpr float kTooLowDb = -50.0f;
    static constexpr float kMinMarginDb = 20.0f;
    static constexpr float kGainStepDb = 6.0f;

    void reset();

    // peak and rms: linear (full scale = 1) since the last call. generatorOn:
    // the signal generator plays a steady signal; calibrated: the input has an
    // SPL calibration. nowMs: a steady clock.
    void feed(float peak, float rms, bool generatorOn, bool calibrated, std::int64_t nowMs);

    // The most important advice now (None: the level is fine or unknown).
    Advice advice(std::int64_t nowMs) const;

    // Smoothed levels, for messages (NaN-free: -200 when unknown).
    float playingDb() const { return playingDb_; }
    float backgroundDb() const { return backgroundDb_; }

private:
    void closeSecond(std::int64_t nowMs, bool calibrated);

    // State of the generator, and since when.
    bool generatorOn_ = false;
    std::int64_t stateSinceMs_ = -1;

    // 1-second blocks of mean square.
    std::int64_t blockStartMs_ = -1;
    double blockSum_ = 0.0;
    int blockCount_ = 0;
    bool blockGenerator_ = false;   // the generator played for the whole block
    bool blockSettled_ = false;     // the state was older than 2 s at the block start

    float playingDb_ = -200.0f;     // last full second while the generator played
    std::int64_t playingMs_ = -1;
    float backgroundDb_ = -200.0f;  // background floor (generator stopped)
    std::int64_t backgroundMs_ = -1;

    // Background floor: the quietest of the last 10 seconds (talking or a door
    // does not move it; a turned gain knob does).
    std::array<float, 10> quiet_{};
    int quietCount_ = 0;
    int quietNext_ = 0;
    float referenceFloorDb_ = -200.0f;  // the floor the calibration is believed to match
    std::int64_t movedSinceMs_ = -1;    // the floor has been away from the reference since
    std::int64_t gainChangedMs_ = -1;

    std::int64_t nearClipMs_ = -1;
};

}  // namespace ap::analysis
