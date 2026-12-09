// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - assessment of measured values: rules that turn the numbers of a
// transfer function and of a room's impulse response into findings (what the
// numbers say about the measurement, the loudspeaker and the space). Only the
// numbers are decided here; the words are made by the application.
//
// The limits are common guide values (ISO 3382, IEC 60268-16 and the usual
// practice of loudspeaker measurement); they are written next to each rule.
#pragma once

#include "analysis/RoomAcoustics.h"

#include <cmath>
#include <vector>

namespace ap::analysis {

// ------------------------------------------------------------ transfer

// One point of a transfer function: a (narrow) band and its values.
struct TransferPoint {
    double hz = 0;
    double db = NAN;
    double deg = NAN;        // -180..180
    double coherence = NAN;  // 0..1
};

struct TransferAssessment {
    // Coherence (0..1): median over 100 Hz..10 kHz, over 100 Hz..1 kHz and 2..10 kHz.
    double coherence = NAN, coherenceLow = NAN, coherenceHigh = NAN;
    // The longest stretch with coherence of at least kUsable (gaps up to a third
    // of an octave are bridged). 0 = none.
    double usableLowHz = 0, usableHighHz = 0;

    // Delay: the slope of the phase in the top octave of the usable range
    // (from 4 kHz up), where a loudspeaker's own phase is nearly flat.
    bool delayJudged = false;
    double fitLowHz = 0, fitHighHz = 0;
    double residualDelayMs = 0;   // > 0: the measured sound still arrives later (delay set too short)
    double phaseChangeDeg = 0;    // change of the fitted line over the fit range
    double meanPhaseDeg = 0;      // circular mean in the fit range
    bool delayAligned = false;    // |phaseChangeDeg| <= kFlatPhaseDeg
    bool polarityDoubt = false;   // aligned, but the phase is near ±180°

    // Magnitude, in 1/3 octave bands inside the usable range, relative to the
    // median of 500 Hz..4 kHz.
    double referenceDb = NAN;
    double maxDeviationDb = NAN, minDeviationDb = NAN;  // over the reliable bands
    double rangeLowHz = 0, rangeHighHz = 0;              // bands assessed
    struct Feature {
        double hz = 0;
        double deviationDb = 0;
        double coherence = NAN;
        bool lowCoherence = false;  // a dip where the coherence falls too: likely a cancellation
    };
    std::vector<Feature> peaks, dips;  // at most 3 each, by frequency
};

constexpr double kUsableCoherence = 0.5;   // below: drawn faint, not to be read
constexpr double kFlatPhaseDeg = 90.0;     // phase change over the top octave counted as flat
constexpr double kFeatureDb = 6.0;         // peaks and dips reported from ±6 dB

// fine: narrow bands (1/24 octave or finer) for the coherence and the phase;
// thirds: 1/3 octave bands for the magnitude.
TransferAssessment assessTransfer(const std::vector<TransferPoint> &fine, const std::vector<TransferPoint> &thirds);

// ------------------------------------------------------------ spectrum

// A band and its level (dB).
struct BandLevel {
    double hz = 0;
    double db = NAN;
};

// The spectrum while the generator plays noise: the response of the system
// and the space (no reference: reflections cannot be told apart).
// slopeDbPerOctave: the noise's own slope in 1/3 octave bands (pink 0, white +3).
struct NoiseResponseAssessment {
    double referenceDb = NAN;                  // median of 500 Hz..4 kHz (slope removed)
    double maxDeviationDb = NAN, minDeviationDb = NAN;
    double rangeLowHz = 0, rangeHighHz = 0;    // bands assessed (40 Hz..16 kHz)
    // Lowest and highest band from which, up to (down to) 1 kHz, every band is
    // within -6 dB of the reference; atRangeLow/High: already at the edge of the range.
    double low6Hz = 0, high6Hz = 0;
    bool low6AtEdge = false, high6AtEdge = false;
    struct Feature {
        double hz = 0;
        double deviationDb = 0;
    };
    std::vector<Feature> peaks, dips;          // ±6 dB, at most 3 each, by frequency
};
NoiseResponseAssessment assessNoiseResponse(const std::vector<BandLevel> &thirds, double slopeDbPerOctave);

// Noise rating (NR) from unweighted octave band levels in dB SPL, 63 Hz..8 kHz:
// the lowest NR curve that no band exceeds. -1 when fewer than 5 bands.
int noiseRating(const std::vector<BandLevel> &octaves);

// Tonal components by the 1/3 octave method: a band above both neighbours by
// 15 dB (25..125 Hz), 8 dB (160..400 Hz) or 5 dB (500 Hz..10 kHz). The exact
// frequency comes from the finest spectrum (the strongest line in the band).
struct TonalComponent {
    double bandHz = 0;
    double hz = 0;            // strongest line in the band
    double prominenceDb = 0;  // above the louder neighbour
    bool mains = false;       // within 1 % of a multiple (1..6) of 50 or 60 Hz
};
std::vector<TonalComponent> tonalComponents(const std::vector<BandLevel> &thirds, const std::vector<BandLevel> &fine);

// Differences between mics (seats), 1/3 octaves 125 Hz..8 kHz.
struct SpreadAssessment {
    double levelSpreadDb = NAN;   // between the mics' overall levels (median of the bands)
    double shapeMedianDb = NAN;   // spread of the shape (overall level removed), median of the bands
    double shapeMaxDb = NAN;
    double shapeMaxHz = 0;
};
SpreadAssessment assessSpread(const std::vector<std::vector<BandLevel>> &mics);

// ---------------------------------------------------------------- room

struct RoomAssessment {
    double dynamicRangeDb = 0;  // broadband, decay above the background noise
    int unreliableValues = 0;   // EDT, T20, T30 of the bands that are not reliable
    int filterLimitedBands = 0;

    // Reverberation time for the character of the space: the mean of the
    // 500 Hz and 1 kHz bands (T_mid, ISO 3382-1) from T30, else T20; without
    // those bands, the broadband value.
    enum class RtFrom { None, MidT30, MidT20, BroadT30, BroadT20 };
    RtFrom rtFrom = RtFrom::None;
    double rtSeconds = 0;
    enum class RtClass { None, Dry, Short, Medium, Long, VeryLong };
    RtClass rtClass = RtClass::None;  // < 0.6, < 1.0, < 1.6, < 2.4 s, longer

    // Bass ratio (T125 + T250) / (T500 + T1k), NaN when not known.
    double bassRatio = NAN;
    double lowT = NAN;  // longest reliable T of the bands up to 250 Hz, and its band
    double lowTHz = 0;

    // Curvature of the decay, 100 (T30 / T20 - 1) % (ISO 3382-2): the largest
    // of the 500 Hz, 1 kHz and 2 kHz bands. Over 10 %: not a straight decay.
    double curvaturePercent = NAN;
    double curvatureHz = 0;
    double broadbandCurvaturePercent = NAN;
    // The broadband decay is bent because the low frequencies ring longer.
    bool broadbandBentByLows = false;

    // EDT / T30 of the middle bands (NaN when not known).
    double edtRatio = NAN;
    double drrDb = NAN;
    double sti = -1;
    enum class StiClass { None, Bad, Poor, Fair, Good, Excellent };  // IEC 60268-16
    StiClass stiClass = StiClass::None;
    double d50 = NAN;  // mean of 500 Hz and 1 kHz, else broadband (0..1)
};

RoomAssessment assessRoom(const RoomResult &room);

}  // namespace ap::analysis
