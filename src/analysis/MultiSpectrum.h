// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - spectrum analysis of several input channels at once.
//
// Takes interleaved input blocks, splits them into channels and runs one
// SpectrumAnalyzer per analysed channel. No GUI, no audio API.
#pragma once

#include "dsp/SpectrumAnalyzer.h"

#include <functional>
#include <vector>

namespace ap::analysis {

class MultiSpectrum {
public:
    // channels: input channel numbers (0-based) to analyse.
    // totalChannels: channels per frame in the interleaved input.
    void configure(const dsp::SpectrumConfig &config, const std::vector<int> &channels, int totalChannels);

    // Returns the number of new frames (of the first analysed channel).
    // onFrame(slot, power) is called for every new raw frame of every channel.
    std::size_t pushInterleaved(const float *data, std::size_t frames,
                                const std::function<void(int slot, const std::vector<float> &)> &onFrame = {});
    void resetAverages();

    int slotCount() const { return static_cast<int>(channels_.size()); }
    int channel(int slot) const { return channels_[slot]; }
    const dsp::SpectrumAnalyzer &analyzer(int slot) const { return analyzers_[slot]; }
    const dsp::SpectrumConfig &config() const { return config_; }

    // Mean-square power per bin of one slot (averaged), with the weighting
    // gains given per bin (linear power gains, may be empty = none).
    void meanSquare(int slot, const std::vector<double> &weights, std::vector<double> &out) const;

private:
    dsp::SpectrumConfig config_;
    std::vector<int> channels_;
    int totalChannels_ = 0;
    std::vector<dsp::SpectrumAnalyzer> analyzers_;
    std::vector<float> scratch_;
};

}  // namespace ap::analysis
