// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - finds how much later the mic signal is than the reference.
//
// Generalised cross-correlation with phase transform (GCC-PHAT) over the
// last `window` samples of both signals: the spectrum of the cross
// correlation is whitened, so the peak is sharp for any broadband signal
// (pink noise, music). Only positive delays are searched (the mic hears the
// loudspeaker after the reference was sent).
#pragma once

#include "dsp/Fft.h"

#include <complex>
#include <cstddef>
#include <vector>

namespace ap::dsp {

struct DelayEstimate {
    bool found = false;
    double samples = 0.0;     // with sub-sample precision
    double confidence = 0.0;  // peak height / RMS of the correlation (higher is surer)
};

class DelayFinder {
public:
    // window: samples analysed (rounded up to a power of two).
    // maxDelay: longest delay searched, in samples (at most window - 1).
    void configure(std::size_t window, std::size_t maxDelay);
    void push(const float *reference, const float *mic, std::size_t n);
    void reset();
    bool configured() const { return window_ > 0; }
    bool ready() const { return window_ > 0 && filled_ >= window_; }

    DelayEstimate estimate() const;

    static constexpr double kMinConfidence = 8.0;

private:
    std::size_t window_ = 0;
    std::size_t maxDelay_ = 0;
    std::size_t pos_ = 0;     // next write position in the rings
    std::size_t filled_ = 0;
    std::vector<float> ref_, mic_;  // rings of `window_` samples
};

}  // namespace ap::dsp
