// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - per-channel level meters fed by the audio callback.
//
// update() runs in the audio callback (lock-free, no allocation).
// take() runs in the GUI thread and returns the values since the last take().
#pragma once

#include <array>
#include <atomic>
#include <cmath>

namespace ap::audio {

constexpr unsigned kMaxChannels = 64;

class LevelMeters {
public:
    // A sample at or above this magnitude counts as clipping (about -0.01 dBFS).
    static constexpr float kClipThreshold = 0.999f;

    struct Reading {
        float peak = 0.0f;   // linear, 0..1 (1 = full scale)
        float rms = 0.0f;    // linear
        bool clipped = false;
    };

    void reset(unsigned channels) noexcept
    {
        channels_.store(channels < kMaxChannels ? channels : kMaxChannels);
        for (auto &c : ch_) {
            c.peak.store(0.0f);
            c.sumSq.store(0.0);
            c.count.store(0);
            c.clipped.store(false);
        }
    }

    unsigned channels() const noexcept { return channels_.load(); }

    void update(const float *interleaved, unsigned frames, unsigned channels) noexcept
    {
        const unsigned n = channels < channels_.load(std::memory_order_relaxed)
                               ? channels : channels_.load(std::memory_order_relaxed);
        for (unsigned c = 0; c < n; ++c) {
            float peak = 0.0f;
            double sum = 0.0;
            for (unsigned f = 0; f < frames; ++f) {
                const float v = interleaved[static_cast<std::size_t>(f) * channels + c];
                const float a = std::fabs(v);
                if (a > peak)
                    peak = a;
                sum += static_cast<double>(v) * v;
            }
            Channel &ch = ch_[c];
            float old = ch.peak.load(std::memory_order_relaxed);
            while (peak > old && !ch.peak.compare_exchange_weak(old, peak, std::memory_order_relaxed)) {
            }
            ch.sumSq.fetch_add(sum, std::memory_order_relaxed);
            ch.count.fetch_add(frames, std::memory_order_relaxed);
            if (peak >= kClipThreshold)
                ch.clipped.store(true, std::memory_order_relaxed);
        }
    }

    Reading take(unsigned channel) noexcept
    {
        Reading r;
        if (channel >= kMaxChannels)
            return r;
        Channel &ch = ch_[channel];
        r.peak = ch.peak.exchange(0.0f, std::memory_order_relaxed);
        const double sum = ch.sumSq.exchange(0.0, std::memory_order_relaxed);
        const unsigned count = ch.count.exchange(0, std::memory_order_relaxed);
        r.rms = count ? static_cast<float>(std::sqrt(sum / count)) : 0.0f;
        r.clipped = ch.clipped.exchange(false, std::memory_order_relaxed);
        return r;
    }

private:
    struct Channel {
        std::atomic<float> peak{0.0f};
        std::atomic<double> sumSq{0.0};
        std::atomic<unsigned> count{0};
        std::atomic<bool> clipped{false};
    };
    std::atomic<unsigned> channels_{0};
    std::array<Channel, kMaxChannels> ch_;
};

}  // namespace ap::audio
