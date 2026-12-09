// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - room acoustic parameters from an impulse response: band
// filtering, the decay curve (backward integration with the noise tail
// truncated and compensated), reverberation times (EDT, T20, T30), clarity
// and definition (C50, C80, D50), direct-to-reverberant ratio, and the speech
// transmission index (STI, STIPA) from the modulation transfer function.
#pragma once

#include <string>
#include <utility>
#include <vector>

namespace ap::analysis {

// Band-limited copy of an impulse response: zero-phase filtering in the
// frequency domain with smooth edges. Neighbouring bands of the same width add
// up to the original. fraction: 1 = octave, 3 = third octave.
std::vector<float> bandFilter(const std::vector<float> &ir, double sampleRate, double centerHz, int fraction);
// Any band from lowHz to highHz (edges a quarter of the band wide).
std::vector<float> bandFilterRange(const std::vector<float> &ir, double sampleRate, double lowHz, double highHz);

// Index of the start of the impulse response: the first sample whose level
// reaches 20 dB below the peak.
std::size_t findStart(const std::vector<float> &ir);

struct Decay {
    double sampleRate = 48000.0;
    std::size_t start = 0;          // first sample used
    std::size_t truncation = 0;     // end of the useful part (crossing with the noise)
    double noiseDb = 0;             // background noise, dB re the peak of the envelope
    double peakToNoiseDb = 0;       // dynamic range of the response
    double energy = 0;              // total energy from `start` (with the compensated tail)
    std::vector<float> edcDb;       // decay curve from `start`, 0 dB at start, one value per millisecond
    std::vector<float> envelopeDb;  // smoothed energy (dB re peak), one value per millisecond from `start`
};

// The decay curve of a (band-filtered) impulse response. start: from
// findStart() on the broadband response.
Decay decayCurve(const std::vector<float> &ir, double sampleRate, std::size_t start);

struct ReverbTime {
    double seconds = 0;  // 0 = could not be measured
    double correlation = 0;  // of the straight line fit (|r|, 1 = straight)
    bool valid = false;      // enough dynamic range and a straight decay
    bool filterLimited = false;  // shorter than twice the band filter's own decay (mostly the filter)
};

// Time for 60 dB of decay, from the straight line fitted to the decay curve
// between `fromDb` and `toDb` (for example -5 and -25 for T20).
ReverbTime reverbTime(const Decay &d, double fromDb, double toDb);

struct BandResult {
    double centerHz = 0;          // 0 = all frequencies
    double lowHz = 0, highHz = 0; // edges of the band
    ReverbTime edt, t20, t30;
    double c50 = 0, c80 = 0, d50 = 0;  // dB, dB, ratio 0..1
    double peakToNoiseDb = 0;
    Decay decay;
};

struct RoomResult {
    std::vector<BandResult> bands;
    BandResult broadband;
    double drr = 0;     // direct-to-reverberant ratio (dB), broadband
    double sti = -1;    // -1 = not computed (response too short or no bands)
    double stipa = -1;
    std::vector<double> stiMti;  // per octave band 125 Hz..8 kHz
};

// All parameters. fraction: 1 = octave bands (63 Hz..8 kHz), 3 = third octave
// (50 Hz..10 kHz).
RoomResult analyseRoom(const std::vector<float> &ir, double sampleRate, int fraction);
// The same with bands chosen by the user: pairs of (lowHz, highHz).
RoomResult analyseRoom(const std::vector<float> &ir, double sampleRate,
                       const std::vector<std::pair<double, double>> &bands);

// Speech transmission index from the octave band responses 125 Hz..8 kHz
// (exactly 7), each from its start to its truncation. Without the level
// dependent masking terms (the absolute levels are not known).
// stipa: use the two modulation frequencies per band of the simplified method.
double speechTransmissionIndex(const std::vector<std::vector<float>> &octaveIrs, double sampleRate,
                               const std::vector<std::size_t> &starts, const std::vector<std::size_t> &ends,
                               bool stipa, std::vector<double> *mti = nullptr);

}  // namespace ap::analysis
