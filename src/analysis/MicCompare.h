// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - frequency response of a microphone by comparison with another
// one at the same place (comparison calibration with a calibrated reference
// microphone, or relative calibration with one of the user's microphones).
//
// Each measurement ("take") is a transfer function from the signal sent to
// the loudspeaker to the microphone. The impulse response is cut short after
// the direct sound (a time window, "gate"), so reflections of the room do not
// enter the result; below the frequency the window can resolve the full
// response is used. The difference target - reference, smoothed and averaged
// over the takes, plus the known response of the reference, is the response
// of the target microphone. No GUI.
#pragma once

#include <complex>
#include <functional>
#include <vector>

namespace ap::analysis {

struct TransferTake {
    std::vector<std::complex<double>> h;  // per FFT bin, k * binHz
    std::vector<double> coherence;        // 0..1 per bin (may be empty)
    double binHz = 0.0;
};

// Lowest frequency a time window of `gateSeconds` resolves.
double gateLowHz(double gateSeconds);

// Magnitude in dB per bin. gateSeconds > 0: only the direct sound (from 1 ms
// before the peak of the impulse response, `gateSeconds` long, soft edges).
std::vector<double> takeMagnitudeDb(const TransferTake &take, double gateSeconds);

// Power average over a band of 1/fraction octave around each frequency, dB.
std::vector<double> smoothDb(const std::vector<double> &binDb, double binHz, const std::vector<double> &hz,
                             int fraction);

struct CompareResult {
    std::vector<double> hz;
    std::vector<double> db;      // response of the target microphone, 0 dB at 1 kHz
    std::vector<double> spread;  // standard deviation over the takes, dB (0 with one take);
                                 // each take is set to 0 dB at 1 kHz first (levels do not count)
    std::vector<bool> reliable;  // coherence high enough
    double lowHz = 0.0;          // below: no time window (room reflections included)
    double maxSpread = 0.0;      // largest spread from 100 Hz to 10 kHz
};

// refTakes / targetTakes: measurements with the reference and the target at
// the same place. With the same number of takes they are paired (take i of
// both measured together, or one after the other). referenceDb: the known
// response of the reference microphone at a frequency (0 for a flat or
// unknown one).
CompareResult compareMics(const std::vector<TransferTake> &refTakes, const std::vector<TransferTake> &targetTakes,
                          double gateSeconds, const std::vector<double> &hz, int fraction,
                          const std::function<double(double)> &referenceDb);

}  // namespace ap::analysis
