// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/Generator.h"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace ap::dsp {
namespace {
constexpr double kTwoPi = 6.283185307179586;
inline float dbToAmp(float db) { return std::pow(10.0f, db / 20.0f); }
}  // namespace

Generator::Generator()
{
    // Measure the RMS of the pink filter once, so that pink noise at a given
    // level has the same RMS as white noise at that level.
    double sum = 0.0;
    const int n = 1 << 18;
    for (int i = 0; i < 4096; ++i)
        nextPink();  // let the filter settle
    for (int i = 0; i < n; ++i) {
        const double v = nextPink();
        sum += v * v;
    }
    pinkScale_ = static_cast<float>(1.0 / std::sqrt(sum / n));
    std::fill(std::begin(pink_), std::end(pink_), 0.0f);
    rng_ = 0x12345678u;
}

void Generator::setSampleRate(double sampleRate)
{
    if (sampleRate > 0.0)
        sampleRate_ = sampleRate;
}

void Generator::setLevelDb(float dbfs) noexcept
{
    levelDb_.store(std::clamp(dbfs, kMinLevelDb, kMaxLevelDb));
}

void Generator::setFrequencyHz(float hz) noexcept
{
    frequencyHz_.store(std::clamp(hz, 1.0f, 96000.0f));
}

float Generator::nextWhite() noexcept
{
    // xorshift32; uniform in [-1, 1), scaled to RMS 1.
    rng_ ^= rng_ << 13;
    rng_ ^= rng_ >> 17;
    rng_ ^= rng_ << 5;
    const float u = static_cast<float>(rng_) * (2.0f / 4294967296.0f) - 1.0f;
    return u * 1.7320508f;  // sqrt(3)
}

float Generator::nextPink() noexcept
{
    // Sum of first-order low-pass filters at spaced corner frequencies gives a
    // -3 dB/octave slope across the audio band.
    const float w = nextWhite();
    float *b = pink_;
    b[0] = 0.99886f * b[0] + w * 0.0555179f;
    b[1] = 0.99332f * b[1] + w * 0.0750759f;
    b[2] = 0.96900f * b[2] + w * 0.1538520f;
    b[3] = 0.86650f * b[3] + w * 0.3104856f;
    b[4] = 0.55000f * b[4] + w * 0.5329522f;
    b[5] = -0.7616f * b[5] - w * 0.0168980f;
    const float p = b[0] + b[1] + b[2] + b[3] + b[4] + b[5] + b[6] + w * 0.5362f;
    b[6] = w * 0.115926f;
    return p * pinkScale_;
}

bool Generator::playOnce(const float *samples, std::size_t count) noexcept
{
    if (shotActive_.load(std::memory_order_acquire) || !samples || count == 0)
        return false;
    shotData_.store(samples, std::memory_order_relaxed);
    shotSize_.store(count, std::memory_order_relaxed);
    shotCancel_.store(false, std::memory_order_relaxed);
    shotActive_.store(true, std::memory_order_relaxed);
    shotSeq_.fetch_add(1, std::memory_order_release);
    return true;
}

void Generator::process(float *out, unsigned frames, unsigned channels) noexcept
{
    std::fill(out, out + static_cast<std::size_t>(frames) * channels, 0.0f);
    if (frames == 0 || channels == 0)
        return;

    // A one-shot (measurement sweep) replaces the running signal.
    const unsigned seq = shotSeq_.load(std::memory_order_acquire);
    if (seq != shotSeen_) {
        shotSeen_ = seq;
        shotPlaying_ = true;
        shotPos_ = 0;
        shotFadeLeft_ = 0;
    }
    if (shotPlaying_) {
        const float *data = shotData_.load(std::memory_order_relaxed);
        std::size_t size = shotSize_.load(std::memory_order_relaxed);
        const std::size_t fade = static_cast<std::size_t>(sampleRate_ * 0.005) + 1;
        if (shotCancel_.load(std::memory_order_relaxed) && shotFadeLeft_ == 0)
            shotFadeLeft_ = std::min(fade, size - std::min(size, shotPos_));
        const float amp = dbToAmp(levelDb_.load(std::memory_order_relaxed));
        const std::uint64_t mask = channelMask_.load(std::memory_order_relaxed);
        for (unsigned f = 0; f < frames && shotPos_ < size; ++f, ++shotPos_) {
            float v = data[shotPos_] * amp;
            if (shotFadeLeft_ > 0) {
                v *= static_cast<float>(shotFadeLeft_) / static_cast<float>(fade);
                if (--shotFadeLeft_ == 0)
                    shotPos_ = size - 1;  // ends after this sample
            }
            v = std::clamp(v, -1.0f, 1.0f);
            float *frame = out + static_cast<std::size_t>(f) * channels;
            for (unsigned c = 0; c < channels && c < 64; ++c)
                if (mask & (std::uint64_t{1} << c))
                    frame[c] = v;
        }
        if (shotPos_ >= size) {
            shotPlaying_ = false;
            shotActive_.store(false, std::memory_order_release);
        }
        // The running signal stays silent meanwhile and starts again with a fade.
        gainDb_ = kMinLevelDb;
        silent_.store(false, std::memory_order_relaxed);
        return;
    }

    const bool running = running_.load(std::memory_order_relaxed);
    float target = running ? levelDb_.load(std::memory_order_relaxed) : kMinLevelDb;
    // Noise peaks are higher than a sine's: keep them below full scale.
    const auto sigNow = static_cast<Signal>(signal_.load(std::memory_order_relaxed));
    if (sigNow == Signal::PinkNoise)
        target = std::min(target, kMaxPinkNoiseDb);
    else if (sigNow == Signal::WhiteNoise)
        target = std::min(target, kMaxWhiteNoiseDb);
    const float seconds = static_cast<float>(frames / sampleRate_);

    // Move the gain toward the target at a limited speed (per block, then
    // interpolate the amplitude linearly inside the block).
    const float startDb = gainDb_;
    float endDb = startDb;
    if (target > startDb)
        endDb = std::min(target, startDb + kFadeInDbPerSecond * seconds);
    else if (target < startDb)
        endDb = std::max(target, startDb - kFadeOutDbPerSecond * seconds);
    gainDb_ = endDb;

    const bool silentNow = startDb <= kMinLevelDb && endDb <= kMinLevelDb;
    silent_.store(silentNow && !running, std::memory_order_relaxed);
    if (silentNow)
        return;

    const float a0 = startDb <= kMinLevelDb ? 0.0f : dbToAmp(startDb);
    const float a1 = endDb <= kMinLevelDb ? 0.0f : dbToAmp(endDb);
    const float step = (a1 - a0) / static_cast<float>(frames);

    const Signal sig = static_cast<Signal>(signal_.load(std::memory_order_relaxed));
    const std::uint64_t mask = channelMask_.load(std::memory_order_relaxed);
    const double inc = frequencyHz_.load(std::memory_order_relaxed) / sampleRate_;
    constexpr float kNoiseToSineRms = 0.70710678f;  // full-scale sine RMS

    float amp = a0;
    for (unsigned f = 0; f < frames; ++f, amp += step) {
        float v;
        switch (sig) {
        case Signal::Sine:
            v = static_cast<float>(std::sin(kTwoPi * phase_));
            phase_ += inc;
            if (phase_ >= 1.0)
                phase_ -= std::floor(phase_);
            break;
        case Signal::WhiteNoise:
            v = nextWhite() * kNoiseToSineRms;
            break;
        case Signal::PinkNoise:
        default:
            v = nextPink() * kNoiseToSineRms;
            break;
        }
        v = std::clamp(v * amp, -1.0f, 1.0f);
        float *frame = out + static_cast<std::size_t>(f) * channels;
        for (unsigned c = 0; c < channels && c < 64; ++c)
            if (mask & (std::uint64_t{1} << c))
                frame[c] = v;
    }
}

}  // namespace ap::dsp
