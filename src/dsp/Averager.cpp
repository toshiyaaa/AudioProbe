// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/Averager.h"

#include <algorithm>
#include <cmath>

namespace ap::dsp {

void Averager::configure(AverageMode mode, double amount, double frameInterval, std::size_t bins)
{
    mode_ = mode;
    bins_ = bins;
    alpha_ = 1.0;
    if (mode == AverageMode::Exponential && amount > 0.0 && frameInterval > 0.0)
        alpha_ = 1.0 - std::exp(-frameInterval / amount);
    fixedN_ = mode == AverageMode::Fixed ? std::max<std::size_t>(1, static_cast<std::size_t>(amount)) : 1;
    reset();
}

void Averager::reset()
{
    count_ = 0;
    historyPos_ = 0;
    result_.assign(bins_, 0.0f);
    sum_.assign(mode_ == AverageMode::Fixed || mode_ == AverageMode::Infinite ? bins_ : 0, 0.0);
    history_.clear();
    if (mode_ == AverageMode::Fixed)
        history_.assign(fixedN_, std::vector<float>(bins_, 0.0f));
}

void Averager::add(const float *frame)
{
    switch (mode_) {
    case AverageMode::None:
        std::copy(frame, frame + bins_, result_.begin());
        count_ = 1;
        break;
    case AverageMode::Exponential: {
        // The first frame starts the average (no slow rise from zero).
        const float a = count_ == 0 ? 1.0f : static_cast<float>(alpha_);
        for (std::size_t k = 0; k < bins_; ++k)
            result_[k] += a * (frame[k] - result_[k]);
        ++count_;
        break;
    }
    case AverageMode::Fixed: {
        std::vector<float> &slot = history_[historyPos_];
        for (std::size_t k = 0; k < bins_; ++k) {
            sum_[k] += static_cast<double>(frame[k]) - slot[k];
            slot[k] = frame[k];
        }
        historyPos_ = (historyPos_ + 1) % fixedN_;
        count_ = std::min(count_ + 1, fixedN_);
        for (std::size_t k = 0; k < bins_; ++k)
            result_[k] = static_cast<float>(std::max(0.0, sum_[k]) / static_cast<double>(count_));
        break;
    }
    case AverageMode::Infinite:
        ++count_;
        for (std::size_t k = 0; k < bins_; ++k) {
            sum_[k] += frame[k];
            result_[k] = static_cast<float>(sum_[k] / static_cast<double>(count_));
        }
        break;
    }
}

}  // namespace ap::dsp
