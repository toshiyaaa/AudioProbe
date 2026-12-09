// SPDX-License-Identifier: GPL-3.0-only
#include "analysis/MultiSpectrum.h"

namespace ap::analysis {

void MultiSpectrum::configure(const dsp::SpectrumConfig &config, const std::vector<int> &channels,
                              int totalChannels)
{
    config_ = config;
    channels_ = channels;
    totalChannels_ = totalChannels;
    analyzers_.clear();
    analyzers_.reserve(channels.size());
    for (std::size_t i = 0; i < channels.size(); ++i)
        analyzers_.emplace_back(config);
}

std::size_t MultiSpectrum::pushInterleaved(const float *data, std::size_t frames,
                                           const std::function<void(int, const std::vector<float> &)> &onFrame)
{
    if (totalChannels_ <= 0 || frames == 0)
        return 0;
    scratch_.resize(frames);
    std::size_t produced = 0;
    for (std::size_t s = 0; s < analyzers_.size(); ++s) {
        const int ch = channels_[s];
        if (ch < 0 || ch >= totalChannels_)
            continue;
        for (std::size_t f = 0; f < frames; ++f)
            scratch_[f] = data[f * static_cast<std::size_t>(totalChannels_) + static_cast<std::size_t>(ch)];
        const int slot = static_cast<int>(s);
        const std::size_t n = analyzers_[s].push(
            scratch_.data(), frames,
            onFrame ? std::function<void(const std::vector<float> &)>(
                          [&onFrame, slot](const std::vector<float> &p) { onFrame(slot, p); })
                    : std::function<void(const std::vector<float> &)>());
        if (s == 0)
            produced = n;
    }
    return produced;
}

void MultiSpectrum::resetAverages()
{
    for (auto &a : analyzers_)
        a.resetAverage();
}

void MultiSpectrum::meanSquare(int slot, const std::vector<double> &weights, std::vector<double> &out) const
{
    const auto &a = analyzers_[slot];
    const auto &p = a.averagedPower();
    out.resize(p.size());
    for (std::size_t k = 0; k < p.size(); ++k)
        out[k] = p[k] * a.powerScale(k) * (weights.empty() ? 1.0 : weights[k]);
}

}  // namespace ap::analysis
