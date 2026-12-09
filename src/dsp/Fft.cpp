// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/Fft.h"

#include <pocketfft_hdronly.h>

#include <stdexcept>

namespace ap::dsp {

RealFft::RealFft(std::size_t size) : size_(size)
{
    if (size < 2)
        throw std::invalid_argument("FFT size must be >= 2");
}

void RealFft::forward(const float *in, std::complex<float> *out) const
{
    const pocketfft::shape_t shape{size_};
    const pocketfft::stride_t strideIn{static_cast<std::ptrdiff_t>(sizeof(float))};
    const pocketfft::stride_t strideOut{static_cast<std::ptrdiff_t>(sizeof(std::complex<float>))};
    pocketfft::r2c(shape, strideIn, strideOut, 0, pocketfft::FORWARD, in, out, 1.0f);
}

void RealFft::inverse(const std::complex<float> *in, float *out) const
{
    const pocketfft::shape_t shape{size_};
    const pocketfft::stride_t strideIn{static_cast<std::ptrdiff_t>(sizeof(std::complex<float>))};
    const pocketfft::stride_t strideOut{static_cast<std::ptrdiff_t>(sizeof(float))};
    pocketfft::c2r(shape, strideIn, strideOut, 0, pocketfft::BACKWARD, in, out, 1.0f);
}

void RealFft::forward(const std::vector<float> &in, std::vector<std::complex<float>> &out) const
{
    if (in.size() != size_)
        throw std::invalid_argument("FFT input has the wrong length");
    out.resize(binCount());
    forward(in.data(), out.data());
}

}  // namespace ap::dsp
