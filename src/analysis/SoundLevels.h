// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - sound level meters for several input channels at once.
//
// Every input channel runs one dsp::SoundLevelMeter (A, C and Z weighting,
// Fast and Slow). The results are collected in blocks of 0.1 s; from them
// come the readings a sound level meter shows: the time-weighted level, the
// peak, the maximum and minimum and equivalent levels (Leq) over the time
// since the last reset or over a moving window.
//
// All levels are in dB on the 0 dBFS = full-scale sine scale; adding the
// calibration offset of the input gives dB SPL. No GUI, no audio API.
#pragma once

#include "dsp/SoundLevel.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace ap::analysis {

enum class LevelKind {
    Fast = 0,     // time weighting Fast (0.125 s), current value
    Slow = 1,     // time weighting Slow (1 s), current value
    Peak = 2,     // highest peak since the reset
    Leq = 3,      // equivalent level since the reset or over a moving window
    FastMax = 4,  // highest Fast level since the reset
    FastMin = 5,  // lowest Fast level since the reset
};
constexpr int kLevelKinds = 6;

// What one 0.1 s block of one channel gave (0 dBFS scale, linear values).
struct BlockResult {
    std::array<double, dsp::SoundLevelMeter::kWeightings> meanSquare{};  // for Leq
    std::array<double, dsp::SoundLevelMeter::kWeightings> peak{};        // max |x| after weighting
    std::array<double, dsp::SoundLevelMeter::kWeightings> maxFast{}, minFast{};  // Fast mean square
    std::array<double, dsp::SoundLevelMeter::kWeightings> fastEnd{};     // Fast mean square at the end
    std::size_t samples = 0;
    bool overload = false;
    bool settled = false;  // false while the meters are still rising from silence
};

struct LevelSpec {
    LevelKind kind = LevelKind::Fast;
    dsp::Weighting weighting = dsp::Weighting::A;
    int seconds = 0;  // Leq only: moving window length; 0 = since the reset
    bool operator==(const LevelSpec &) const = default;
};

class SoundLevels {
public:
    static constexpr double kBlockSeconds = 0.1;
    static constexpr int kMaxWindowSeconds = 3600;  // longest moving Leq window
    static constexpr int kHistorySeconds = 3600;    // level history kept for graphs
    static constexpr int kLongHistorySeconds = 24 * 3600;  // the long history: one value per second

    // channels: input channel numbers (0-based); totalChannels: per frame.
    void configure(double sampleRate, const std::vector<int> &channels, int totalChannels);
    // Starts a new measurement: Leq since the reset, maxima, minima, peaks
    // and the overload flag start again. The meters themselves keep running.
    void reset();

    // Interleaved input. Returns the number of completed 0.1 s blocks.
    std::size_t push(const float *interleaved, std::size_t frames);
    // The blocks completed by the last push(): index 0 .. push() - 1, oldest first.
    const BlockResult &block(int slot, std::size_t index) const
    {
        return slots_[static_cast<std::size_t>(slot)].completed[index];
    }

    int slotCount() const { return static_cast<int>(slots_.size()); }
    int channel(int slot) const { return channels_[static_cast<std::size_t>(slot)]; }

    // Reading in dB (0 dBFS scale). NaN when there is no value yet.
    double value(int slot, const LevelSpec &spec) const;
    // Seconds measured since the reset (whole blocks).
    double elapsedSeconds() const { return static_cast<double>(blocksSinceReset_) * kBlockSeconds; }
    // How much of a moving Leq window of `seconds` holds measured sound so far
    // (less than `seconds` until the window has filled).
    double windowFilledSeconds(int seconds) const
    {
        return std::min(static_cast<double>(seconds), static_cast<double>(blocksTotal_) * kBlockSeconds);
    }

    // The input reached full scale (overload) since the reset / in the last blocks.
    bool overloadSinceReset(int slot) const { return slots_[static_cast<std::size_t>(slot)].overload; }
    bool overloadRecently(int slot, int blocks) const;

    // Fast level history (one value per 0.1 s block, dB). age 0 = newest.
    std::size_t historySize() const { return std::min(blocksTotal_, historyBlocks()); }
    float history(int slot, dsp::Weighting w, std::size_t age) const;

    // The long history: per whole second, the Leq of that second and its
    // highest Fast level (dB). age 0 = the last whole second.
    std::size_t longHistorySize() const { return std::min(secondsTotal_, static_cast<std::size_t>(kLongHistorySeconds)); }
    float longLeq(int slot, dsp::Weighting w, std::size_t age) const;
    std::size_t longSecondsTotal() const { return secondsTotal_; }  // grows every second (for redraws)
    float longMax(int slot, dsp::Weighting w, std::size_t age) const;

private:
    static constexpr std::size_t windowBlocks() { return static_cast<std::size_t>(kMaxWindowSeconds * 10); }
    static constexpr std::size_t historyBlocks() { return static_cast<std::size_t>(kHistorySeconds * 10); }
    static constexpr int kSettleBlocks = 5;  // after configure: meters still rising from silence
    static constexpr int W = dsp::SoundLevelMeter::kWeightings;

    struct Slot {
        dsp::SoundLevelMeter meter;
        std::array<double, W> energy{};  // sum of squares since the reset
        double samples = 0;              // samples since the reset
        std::array<double, W> peak{}, fastMax{}, fastMin{};
        bool haveMinMax = false;
        bool overload = false;
        std::size_t lastOverloadBlock = 0;
        bool everOverloaded = false;
        std::vector<std::array<double, W>> blockMs;  // ring: mean square of each block (Leq windows)
        std::vector<std::array<float, W>> fastDb;    // ring: Fast level at the end of each block
        std::vector<BlockResult> completed;          // blocks of the last push()
        std::array<double, W> secMs{}, secMax{};     // the second being collected
        std::vector<std::array<float, W>> longLeq, longMax;  // rings: one value per second (dB)
    };

    double sampleRate_ = 48000.0;
    std::vector<int> channels_;
    int totalChannels_ = 0;
    std::size_t blockSize_ = 4800;
    std::size_t inBlock_ = 0;
    std::vector<Slot> slots_;
    std::size_t blocksTotal_ = 0;       // since configure
    std::size_t blocksSinceReset_ = 0;
    std::size_t secondsTotal_ = 0;      // whole seconds in the long history
    std::vector<float> scratch_;
    void finishBlock();
};

}  // namespace ap::analysis
