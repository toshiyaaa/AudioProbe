// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/SpectrumAnalyzer.h"

#include <algorithm>
#include <cmath>

namespace ap::dsp {

SpectrumAnalyzer::SpectrumAnalyzer(const SpectrumConfig &config)
{
    configure(config);
}

void SpectrumAnalyzer::configure(const SpectrumConfig &config)
{
    config_ = config;
    if (config_.fftSize < 64)
        config_.fftSize = 64;
    if (config_.hop == 0)
        config_.hop = config_.fftSize / 2;
    fft_ = std::make_unique<RealFft>(config_.fftSize);
    window_ = makeWindow(config_.window, config_.fftSize);
    windowSum_ = 0.0;
    windowSqSum_ = 0.0;
    for (float w : window_) {
        windowSum_ += w;
        windowSqSum_ += static_cast<double>(w) * w;
    }
    history_.assign(config_.fftSize, 0.0f);
    writePos_ = filled_ = sinceFrame_ = 0;
    frame_.assign(config_.fftSize, 0.0f);
    spectrum_.assign(bins(), {});
    power_.assign(bins(), 0.0f);
    averager_.configure(config_.average, config_.averageAmount,
                        static_cast<double>(config_.hop) / config_.sampleRate, bins());
}

std::size_t SpectrumAnalyzer::push(const float *samples, std::size_t n,
                                   const std::function<void(const std::vector<float> &)> &onFrame)
{
    const std::size_t size = config_.fftSize;
    std::size_t frames = 0;
    for (std::size_t i = 0; i < n; ++i) {
        history_[writePos_] = samples[i];
        writePos_ = (writePos_ + 1) % size;
        if (filled_ < size)
            ++filled_;
        if (++sinceFrame_ < config_.hop || filled_ < size)
            continue;
        sinceFrame_ = 0;

        // Oldest sample is at writePos_.
        for (std::size_t j = 0; j < size; ++j)
            frame_[j] = history_[(writePos_ + j) % size] * window_[j];
        fft_->forward(frame_.data(), spectrum_.data());
        for (std::size_t k = 0; k < spectrum_.size(); ++k)
            power_[k] = std::norm(spectrum_[k]);
        averager_.add(power_.data());
        if (onFrame)
            onFrame(power_);
        ++frames;
    }
    return frames;
}

double SpectrumAnalyzer::binAmplitudeDb(const std::vector<float> &power, std::size_t k) const
{
    if (k >= power.size())
        return -300.0;
    return amplitudeDb(power[k]);
}

double SpectrumAnalyzer::amplitudeDb(double power) const
{
    const double amp = 2.0 * std::sqrt(power) / windowSum_;
    return amp > 1e-15 ? 20.0 * std::log10(amp) : -300.0;
}

double SpectrumAnalyzer::powerScale(std::size_t k) const
{
    const bool edge = k == 0 || k == bins() - 1;
    return (edge ? 1.0 : 2.0) / (static_cast<double>(config_.fftSize) * windowSqSum_);
}

}  // namespace ap::dsp
