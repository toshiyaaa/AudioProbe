// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - sound level log: the 0.1 s blocks of the sound level meters
// summed up into one row per interval (1 s, 1 min, ...), for each channel:
// Leq, maximum and minimum of the Fast level and the peak, in A, C and Z
// weighting, and whether the input was overloaded. The A-weighted Fast level
// of every block is kept as well, for statistical levels (L10, L50, L90).
//
// Levels are in dB on the 0 dBFS scale; the calibration offset of each
// channel is stored with the log and added when shown. No GUI.
#pragma once

#include "analysis/SoundLevels.h"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace ap::analysis {

constexpr int kLogWeightings = dsp::SoundLevelMeter::kWeightings;
using WeightedDb = std::array<double, kLogWeightings>;  // index = static_cast<int>(dsp::Weighting)

struct SplLogChannel {
    std::string name;         // e.g. "Input 1"
    std::string mic;          // microphone name (empty = none)
    std::string calibration;  // how it is calibrated (shown in the report)
    double offsetDb = 0.0;    // dB SPL at 0 dBFS (NaN = not calibrated)
};

struct SplLogValues {
    WeightedDb leq{}, maxFast{}, minFast{}, peak{};  // dB (0 dBFS scale), NaN = none
    bool overload = false;
};

struct SplLogRow {
    std::int64_t startMs = 0;  // wall clock, ms since 1970 (UTC)
    double seconds = 0.0;      // length of the row (shorter for the last one)
    std::vector<SplLogValues> channels;
};

struct SplLogSummary {
    WeightedDb leq{}, maxFast{}, minFast{}, peak{};
    double l10 = 0, l50 = 0, l90 = 0;  // A-weighted Fast level exceeded 10 / 50 / 90 % of the time
    double seconds = 0.0;
    bool overload = false;
};

class SplLog {
public:
    static constexpr double kBlockSeconds = SoundLevels::kBlockSeconds;

    void start(const std::vector<SplLogChannel> &channels, int intervalSeconds, std::int64_t startMs);
    // One block for every channel (same order as the channels). Unsettled blocks are ignored.
    void addBlock(const std::vector<const BlockResult *> &blocks, std::int64_t nowMs);
    // Ends the log: a partly filled interval becomes the last row.
    void finish();

    bool empty() const { return rows_.empty() && pendingBlocks_ == 0; }
    int intervalSeconds() const { return intervalSeconds_; }
    std::int64_t startMs() const { return startMs_; }
    double seconds() const;
    const std::vector<SplLogChannel> &channels() const { return channels_; }
    const std::vector<SplLogRow> &rows() const { return rows_; }
    // A-weighted Fast level of every block, dB (0 dBFS scale).
    const std::vector<float> &fastA(int channel) const { return fastA_[static_cast<std::size_t>(channel)]; }

    SplLogSummary summary(int channel) const;
    // The rows combined into longer rows of `seconds` (a multiple of the
    // interval): Leq from the energy, the highest maximum and peak, the
    // lowest minimum.
    std::vector<SplLogRow> grouped(int seconds) const;

    // For reading a stored log.
    void restore(const std::vector<SplLogChannel> &channels, int intervalSeconds, std::int64_t startMs,
                 std::vector<SplLogRow> rows, std::vector<std::vector<float>> fastA);

    // Level exceeded `percent` % of the time, from levels in dB. NaN when empty.
    static double exceeded(std::vector<float> levels, double percent);

private:
    struct Acc {
        WeightedDb energy{}, peak{}, maxFast{}, minFast{};
        double samples = 0;
        bool overload = false;
    };
    void closeRow();

    std::vector<SplLogChannel> channels_;
    int intervalSeconds_ = 1;
    std::int64_t startMs_ = 0;
    std::int64_t rowStartMs_ = 0;
    int pendingBlocks_ = 0;
    std::vector<Acc> acc_;
    std::vector<SplLogRow> rows_;
    std::vector<std::vector<float>> fastA_;
};

}  // namespace ap::analysis
