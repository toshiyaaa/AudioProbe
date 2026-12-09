// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - what happens to every block of audio (independent of RtAudio,
// so it can be tested without an audio device).
#pragma once

#include "audio/LevelMeters.h"
#include "audio/SpscRingBuffer.h"
#include "dsp/Generator.h"

#include <atomic>
#include <cstdint>
#include <memory>

namespace ap::audio {

class StreamProcessor {
public:
    // Call before the stream starts (not real-time safe).
    void prepare(double sampleRate, unsigned inputChannels, unsigned outputChannels);

    // Real-time: called by the audio callback. in/out are interleaved float
    // buffers and may be null when the stream has no input/output.
    void process(const float *in, float *out, unsigned frames) noexcept;

    // The audio API reported an overflow/underflow (a dropout).
    void noteDropout() noexcept { dropouts_.fetch_add(1, std::memory_order_relaxed); }
    std::uint64_t dropouts() const noexcept { return dropouts_.load(); }

    // Input samples for analysis (interleaved, inputChannels() per frame).
    // Read on the analysis side. Returns the number of floats read.
    std::size_t readInput(float *out, std::size_t maxFloats) noexcept
    {
        return capture_ ? capture_->pop(out, maxFloats - maxFloats % (inputChannels_ ? inputChannels_ : 1)) : 0;
    }
    // Blocks lost because the analysis side did not read in time.
    std::uint64_t captureOverruns() const noexcept { return captureOverruns_.load(); }

    LevelMeters &inputMeters() noexcept { return meters_; }
    dsp::Generator &generator() noexcept { return generator_; }
    unsigned inputChannels() const noexcept { return inputChannels_; }
    unsigned outputChannels() const noexcept { return outputChannels_; }
    double sampleRate() const noexcept { return sampleRate_; }

private:
    double sampleRate_ = 48000.0;
    unsigned inputChannels_ = 0;
    unsigned outputChannels_ = 0;
    LevelMeters meters_;
    dsp::Generator generator_;
    std::atomic<std::uint64_t> dropouts_{0};
    std::unique_ptr<SpscRingBuffer<float>> capture_;
    std::atomic<std::uint64_t> captureOverruns_{0};
};

}  // namespace ap::audio
