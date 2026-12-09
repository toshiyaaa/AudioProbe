// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - fractional-octave bands (1/1 ... 1/48) from an FFT power spectrum.
//
// Band centres follow the base-10 rule of IEC 61260-1 (G = 10^(3/10)),
// with 1 kHz as reference. Band power is the sum of the FFT bins inside the
// band edges; bins on an edge count in proportion to their overlap.
#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace ap::dsp {

struct Band {
    double centerHz = 0;  // exact centre
    double lowHz = 0;
    double highHz = 0;
};

// fraction = 1, 3, 6, 12, 24 or 48 (bands per octave).
std::vector<Band> makeBands(int fraction, double minHz, double maxHz);

// Nominal label of a 1/1 or 1/3 octave centre ("31.5", "1k", "12.5k").
std::string nominalLabel(double centerHz);
// The same as a number (125 for a centre of 125.9 Hz, 1000 for "1k").
double nominalHz(double centerHz);

class BandMapper {
public:
    // binHz: FFT bin spacing. bins: number of bins (fftSize/2 + 1).
    // enbwBins: the window's equivalent noise bandwidth in bins (Hann 1.5).
    void setup(const std::vector<Band> &bands, std::size_t bins, double binHz, double enbwBins = 1.5);
    const std::vector<Band> &bands() const { return bands_; }
    // Per band: 1 = wide enough for the FFT resolution, 0 = narrower than
    // 1.25 x the window's noise bandwidth: a tone in it reads too low and
    // spills into the neighbours. (Bands of 2 to 4 bins still read a tone up to
    // about 1 dB low near their edges; noise is right in every band.)
    const std::vector<float> &resolved() const { return resolved_; }

    // power: mean-square power per bin (already scaled with powerScale and any
    // weighting). out: one level per band in dB re full-scale sine (0 dBFS).
    void levelsDb(const std::vector<double> &power, std::vector<float> &out) const;

private:
    struct Part {
        std::size_t bin;
        float weight;
    };
    std::vector<Band> bands_;
    std::vector<std::vector<Part>> parts_;
    std::vector<float> resolved_;
};

}  // namespace ap::dsp
