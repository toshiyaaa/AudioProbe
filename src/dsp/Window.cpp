// SPDX-License-Identifier: GPL-3.0-only
#include "dsp/Window.h"

#include <cmath>

namespace ap::dsp {

std::vector<float> makeWindow(WindowType type, std::size_t n)
{
    std::vector<float> w(n, 1.0f);
    const double twoPi = 6.283185307179586;
    for (std::size_t i = 0; i < n; ++i) {
        const double x = twoPi * static_cast<double>(i) / static_cast<double>(n);
        double v = 1.0;
        switch (type) {
        case WindowType::Hann:
            v = 0.5 - 0.5 * std::cos(x);
            break;
        case WindowType::BlackmanHarris:
            v = 0.35875 - 0.48829 * std::cos(x) + 0.14128 * std::cos(2 * x) - 0.01168 * std::cos(3 * x);
            break;
        case WindowType::FlatTop:
            v = 0.21557895 - 0.41663158 * std::cos(x) + 0.277263158 * std::cos(2 * x) -
                0.083578947 * std::cos(3 * x) + 0.006947368 * std::cos(4 * x);
            break;
        case WindowType::Rectangular:
            v = 1.0;
            break;
        }
        w[i] = static_cast<float>(v);
    }
    return w;
}

double windowEnbwBins(WindowType type)
{
    const std::vector<float> w = makeWindow(type, 4096);
    double s1 = 0, s2 = 0;
    for (float v : w) {
        s1 += v;
        s2 += static_cast<double>(v) * v;
    }
    return s1 > 0 ? static_cast<double>(w.size()) * s2 / (s1 * s1) : 1.0;
}

}  // namespace ap::dsp
