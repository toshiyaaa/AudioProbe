// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - running FFT analysis of one channel.
//
// Samples are pushed as they arrive. Every `hop` samples a windowed FFT of
// the last `fftSize` samples is computed. Power |X|^2 is averaged; levels are
// derived with the helpers below. Runs on the analysis side, never in the
// audio callback.
#pragma once

#include "dsp/Averager.h"
#include "dsp/Fft.h"
#include "dsp/Window.h"

#include <complex>
#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

namespace ap::dsp {

struct SpectrumConfig {
    double sampleRate = 48000.0;
    std::size_t fftSize = 16384;
    std::size_t hop = 960;  // samples between frames
    WindowType window = WindowType::Hann;
    AverageMode average = AverageMode::Exponential;
    double averageAmount = 1.0;  // seconds (Exponential) or frames (Fixed)
};

class SpectrumAnalyzer {
public:
    explicit SpectrumAnalyzer(const SpectrumConfig &config = {});
    void configure(const SpectrumConfig &config);
    const SpectrumConfig &config() const { return config_; }

    // Feeds samples. onFrame (optional) receives every new raw |X|^2 frame,
    // e.g. for a spectrogram. Returns the number of new frames.
    std::size_t push(const float *samples, std::size_t n,
                     const std::function<void(const std::vector<float> &)> &onFrame = {});
    void resetAverage() { averager_.reset(); }

    std::size_t bins() const { return config_.fftSize / 2 + 1; }
    double binHz() const { return config_.sampleRate / static_cast<double>(config_.fftSize); }
    const std::vector<float> &averagedPower() const { return averager_.result(); }
    std::size_t averagedFrames() const { return averager_.frames(); }

    // Level of one bin as a sine amplitude: a full-scale sine centred on a bin
    // reads 0 dBFS (exact with the flat-top window).
    double binAmplitudeDb(const std::vector<float> &power, std::size_t k) const;
    // Same for a single |X|^2 value.
    double amplitudeDb(double power) const;
    // Factor that turns |X|^2 into mean-square power (Parseval, one-sided).
    double powerScale(std::size_t k) const;

private:
    SpectrumConfig config_;
    std::unique_ptr<RealFft> fft_;
    std::vector<float> window_;
    double windowSum_ = 1.0;
    double windowSqSum_ = 1.0;
    std::vector<float> history_;  // circular, fftSize
    std::size_t writePos_ = 0;
    std::size_t filled_ = 0;
    std::size_t sinceFrame_ = 0;
    std::vector<float> frame_;
    std::vector<std::complex<float>> spectrum_;
    std::vector<float> power_;
    Averager averager_;
};

}  // namespace ap::dsp
