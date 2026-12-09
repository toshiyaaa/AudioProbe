// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - transfer function of one pair: reference signal (x) and
// measurement mic (y).
//
// Dual-channel FFT: every `hop` samples both signals are windowed and
// transformed; the auto spectra Gxx, Gyy and the cross spectrum Gxy = X*·Y
// are averaged. Then
//   H(f)   = Gxy / Gxx                  (magnitude and phase)
//   γ²(f)  = |Gxy|² / (Gxx · Gyy)       (coherence, 0..1)
// The reference is delayed by `delay` samples so that it lines up with the
// mic (sound takes time to travel from the loudspeaker to the mic).
#pragma once

#include "dsp/Averager.h"
#include "dsp/Fft.h"
#include "dsp/Window.h"

#include <complex>
#include <cstddef>
#include <vector>

namespace ap::dsp {

struct TransferConfig {
    double sampleRate = 48000.0;
    std::size_t fftSize = 16384;
    std::size_t hop = 4096;
    WindowType window = WindowType::Hann;
    AverageMode average = AverageMode::Exponential;
    double averageAmount = 1.0;  // seconds (Exponential) or frames (Fixed)
};

// Averaged spectra of one pair (per bin).
struct CrossSpectra {
    std::vector<double> gxx, gyy;
    std::vector<std::complex<double>> gxy;
    double binHz = 0.0;
    std::size_t frames = 0;  // frames in the average
};

class TransferAnalyzer {
public:
    explicit TransferAnalyzer(const TransferConfig &config = {});
    void configure(const TransferConfig &config);
    const TransferConfig &config() const { return config_; }

    // Delay of the reference in samples. Changing it restarts the average.
    void setDelay(std::size_t samples);
    std::size_t delay() const { return delay_; }

    // Feeds n samples of both signals. Returns the number of new frames.
    std::size_t push(const float *reference, const float *mic, std::size_t n);
    void resetAverage();

    std::size_t binCount() const { return config_.fftSize / 2 + 1; }
    double binHz() const { return config_.sampleRate / static_cast<double>(config_.fftSize); }
    std::size_t frames() const { return averager_.frames(); }
    void spectra(CrossSpectra &out) const;

private:
    void clearBuffers();

    TransferConfig config_;
    RealFft fft_;
    std::vector<float> window_;
    Averager averager_;  // packed: gxx | gyy | re(gxy) | im(gxy)
    std::size_t delay_ = 0;
    std::vector<float> ref_, mic_;  // pending samples (ref_ starts with `delay_` zeros)
    std::vector<float> frameX_, frameY_, packed_;
    std::vector<std::complex<float>> specX_, specY_;
};

// Fractional-octave smoothing of per-bin values onto log-spaced frequencies.
// Each output is the mean of the bins within ±1/(2·fraction) octave of its
// frequency (fraction 0 = no smoothing: linear interpolation between bins).
class OctaveSmoother {
public:
    void configure(std::size_t bins, double binHz, const std::vector<double> &hz, int fraction);
    void apply(const double *in, double *out) const;
    const std::vector<double> &hz() const { return hz_; }

private:
    struct Span {
        double lo = 0, hi = 0;  // in bins
        bool interpolate = false;
    };
    std::size_t bins_ = 0;
    std::vector<double> hz_;
    std::vector<Span> spans_;
    mutable std::vector<double> prefix_;
};

// Log-spaced frequencies from lowHz to highHz, `perOctave` points per octave.
std::vector<double> logFrequencies(double lowHz, double highHz, int perOctave);

// Magnitude (dB), phase (degrees, -180..180) and coherence (0..1) on the
// smoother's frequencies, from the (unsmoothed) averaged spectra.
struct TransferResult {
    std::vector<float> hz, magnitudeDb, phaseDeg, coherence;
};
void transferFromSpectra(const CrossSpectra &s, const OctaveSmoother &smoother, TransferResult &out);

// Same, from per-bin H and coherence (e.g. a stored trace).
void transferFromBins(const std::vector<std::complex<double>> &h, const std::vector<double> &coherence,
                      const OctaveSmoother &smoother, TransferResult &out);

}  // namespace ap::dsp
