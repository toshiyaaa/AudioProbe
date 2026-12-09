// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/Fft.h"
#include "check.h"

#include <cmath>
#include <complex>
#include <numbers>
#include <vector>

using ap::dsp::RealFft;

// A sine that falls exactly on bin k must give one peak of height N/2 at k.
static void sineOnBin()
{
    constexpr std::size_t n = 4096;
    constexpr std::size_t k = 100;
    const double amp = 0.5;
    std::vector<float> in(n);
    for (std::size_t i = 0; i < n; ++i)
        in[i] = static_cast<float>(amp * std::sin(2.0 * std::numbers::pi * k * i / n));

    RealFft fft(n);
    std::vector<std::complex<float>> out;
    fft.forward(in, out);
    CHECK(out.size() == n / 2 + 1);

    std::size_t peak = 0;
    for (std::size_t i = 1; i < out.size(); ++i)
        if (std::abs(out[i]) > std::abs(out[peak]))
            peak = i;
    CHECK(peak == k);
    CHECK_NEAR(std::abs(out[k]), amp * n / 2.0, 1e-2 * n);
    CHECK(std::abs(out[k + 3]) < 1e-3 * n);
}

// Parseval: energy in time equals energy in frequency (one-sided spectrum).
static void parseval()
{
    constexpr std::size_t n = 1024;
    std::vector<float> in(n);
    unsigned int seed = 12345;
    double timeEnergy = 0;
    for (auto &x : in) {
        seed = seed * 1664525u + 1013904223u;
        x = static_cast<float>((seed >> 8) / double(1u << 24) - 0.5);
        timeEnergy += double(x) * x;
    }
    RealFft fft(n);
    std::vector<std::complex<float>> out;
    fft.forward(in, out);
    double freqEnergy = std::norm(out[0]) + std::norm(out[n / 2]);
    for (std::size_t i = 1; i < n / 2; ++i)
        freqEnergy += 2.0 * std::norm(out[i]);
    freqEnergy /= n;
    CHECK_NEAR(freqEnergy, timeEnergy, 1e-3 * timeEnergy);
}

int main()
{
    sineOnBin();
    parseval();
    return testResult("test_fft");
}
