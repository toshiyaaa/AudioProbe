// SPDX-License-Identifier: GPL-3.0-only
#include "audio/StreamProcessor.h"

namespace ap::audio {

void StreamProcessor::prepare(double sampleRate, unsigned inputChannels, unsigned outputChannels)
{
    sampleRate_ = sampleRate;
    inputChannels_ = inputChannels;
    outputChannels_ = outputChannels;
    meters_.reset(inputChannels);
    generator_.setSampleRate(sampleRate);
    dropouts_.store(0);
    captureOverruns_.store(0);
    // About two seconds of input for the analysis side.
    capture_.reset();
    if (inputChannels > 0)
        capture_ = std::make_unique<SpscRingBuffer<float>>(
            static_cast<std::size_t>(sampleRate * 2.0) * inputChannels);
}

void StreamProcessor::process(const float *in, float *out, unsigned frames) noexcept
{
    if (in && inputChannels_ > 0) {
        meters_.update(in, frames, inputChannels_);
        if (capture_ && !capture_->push(in, static_cast<std::size_t>(frames) * inputChannels_))
            captureOverruns_.fetch_add(1, std::memory_order_relaxed);
    }
    if (out && outputChannels_ > 0)
        generator_.process(out, frames, outputChannels_);
}

}  // namespace ap::audio
