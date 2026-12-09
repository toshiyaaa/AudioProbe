// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - test signal generator (pink noise, white noise, sine).
//
// Safety rules built in:
//  - A new generator is stopped and quiet.
//  - Starting, stopping and level changes never jump: the gain moves in dB at
//    a limited speed (fade in slowly, fade out faster).
//
// Control functions may be called from any thread. process() runs in the
// audio callback: no allocation, no locks.
#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>

namespace ap::dsp {

enum class Signal : int { PinkNoise = 0, WhiteNoise = 1, Sine = 2 };

class Generator {
public:
    // Level is given in dBFS where a full-scale sine is 0 dBFS (RMS based).
    static constexpr float kMinLevelDb = -90.0f;
    static constexpr float kMaxLevelDb = 0.0f;
    // Highest noise levels whose peaks stay below full scale (RMS on the
    // full-scale-sine scale; pink noise peaks are about 4x its RMS).
    static constexpr float kMaxPinkNoiseDb = -10.0f;
    static constexpr float kMaxWhiteNoiseDb = -2.0f;
    static constexpr float kDefaultLevelDb = -40.0f;
    static constexpr float kFadeInDbPerSecond = 40.0f;
    static constexpr float kFadeOutDbPerSecond = 120.0f;

    Generator();

    void setSampleRate(double sampleRate);  // not while process() is running

    void setSignal(Signal s) noexcept { signal_.store(static_cast<int>(s)); }
    Signal signal() const noexcept { return static_cast<Signal>(signal_.load()); }
    void setLevelDb(float dbfs) noexcept;
    float levelDb() const noexcept { return levelDb_.load(); }
    void setFrequencyHz(float hz) noexcept;
    float frequencyHz() const noexcept { return frequencyHz_.load(); }
    // Bit n set = output channel n carries the signal. Others stay silent.
    void setChannelMask(std::uint64_t mask) noexcept { channelMask_.store(mask); }
    std::uint64_t channelMask() const noexcept { return channelMask_.load(); }
    void setRunning(bool on) noexcept { running_.store(on); }
    bool isRunning() const noexcept { return running_.load(); }
    // True when the output has fully faded out (safe to say "stopped").
    bool isSilent() const noexcept { return silent_.load(); }

    // Plays `count` samples once (a measurement sweep) at the output level on
    // the selected channels, in place of the running signal. No fade: the
    // samples carry their own. The caller keeps the samples alive while
    // oneShotActive() is true. Returns false while another one is playing.
    bool playOnce(const float *samples, std::size_t count) noexcept;
    // Stops a one-shot early (with a 5 ms fade).
    void cancelOneShot() noexcept { shotCancel_.store(true); }
    bool oneShotActive() const noexcept { return shotActive_.load(std::memory_order_acquire); }

    // Fills an interleaved buffer (overwrites it).
    void process(float *out, unsigned frames, unsigned channels) noexcept;

private:
    float nextWhite() noexcept;   // uniform, RMS 1
    float nextPink() noexcept;    // RMS about 1

    double sampleRate_ = 48000.0;
    std::atomic<int> signal_{static_cast<int>(Signal::PinkNoise)};
    std::atomic<float> levelDb_{kDefaultLevelDb};
    std::atomic<float> frequencyHz_{1000.0f};
    std::atomic<std::uint64_t> channelMask_{0x3};
    std::atomic<bool> running_{false};
    std::atomic<bool> silent_{true};

    std::atomic<const float *> shotData_{nullptr};
    std::atomic<std::size_t> shotSize_{0};
    std::atomic<unsigned> shotSeq_{0};
    std::atomic<bool> shotActive_{false};
    std::atomic<bool> shotCancel_{false};

    // Audio-thread state.
    unsigned shotSeen_ = 0;
    bool shotPlaying_ = false;
    std::size_t shotPos_ = 0;
    std::size_t shotFadeLeft_ = 0;  // > 0: fading out after a cancel
    float gainDb_ = kMinLevelDb;  // current gain, kMinLevelDb = silent
    double phase_ = 0.0;
    std::uint32_t rng_ = 0x12345678u;
    float pink_[7] = {};
    float pinkScale_ = 1.0f;
};

}  // namespace ap::dsp
