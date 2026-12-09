// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - averaging of power spectra over time.
#pragma once

#include <cstddef>
#include <vector>

namespace ap::dsp {

enum class AverageMode : int {
    None = 0,         // latest frame only
    Exponential = 1,  // smooth, forgets old frames with a time constant
    Fixed = 2,        // mean of the last N frames
    Infinite = 3,     // mean of all frames since the last reset
};

class Averager {
public:
    // amount: time constant in seconds (Exponential) or number of frames (Fixed).
    // frameInterval: seconds between frames (for Exponential).
    void configure(AverageMode mode, double amount, double frameInterval, std::size_t bins);
    void reset();
    void add(const float *frame);

    const std::vector<float> &result() const { return result_; }
    std::size_t frames() const { return count_; }  // frames in the current average
    AverageMode mode() const { return mode_; }

private:
    AverageMode mode_ = AverageMode::None;
    double alpha_ = 1.0;
    std::size_t fixedN_ = 1;
    std::size_t bins_ = 0;
    std::size_t count_ = 0;
    std::vector<float> result_;
    std::vector<double> sum_;                  // Fixed / Infinite
    std::vector<std::vector<float>> history_;  // Fixed
    std::size_t historyPos_ = 0;
};

}  // namespace ap::dsp
