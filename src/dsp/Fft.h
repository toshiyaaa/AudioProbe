// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - thin wrapper around pocketfft (real input -> complex spectrum).
#pragma once

#include <complex>
#include <cstddef>
#include <vector>

namespace ap::dsp {

class RealFft {
public:
    explicit RealFft(std::size_t size);

    std::size_t size() const noexcept { return size_; }
    std::size_t binCount() const noexcept { return size_ / 2 + 1; }

    // in: size() samples. out: binCount() complex values (not normalised).
    // Not for the audio callback: pocketfft may allocate. Use it on the DSP thread.
    void forward(const float *in, std::complex<float> *out) const;
    void forward(const std::vector<float> &in, std::vector<std::complex<float>> &out) const;
    // in: binCount() complex values. out: size() samples (not normalised: a
    // forward + inverse round trip multiplies by size()).
    void inverse(const std::complex<float> *in, float *out) const;

private:
    std::size_t size_;
};

}  // namespace ap::dsp
