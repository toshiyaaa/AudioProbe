// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - working with stored traces: export as CSV or text, import a
// text file from another program, average and difference.
#pragma once

#include "app/TraceFile.h"

#include <QList>
#include <QString>

#include <cmath>
#include <vector>

namespace ap::app::tracetools {

// csv: comma separated with a header row; otherwise text: frequency, dB and
// degrees separated by tabs, comment lines starting with '*'.
bool exportTrace(const QString &path, const StoredTrace &trace, bool csv, QString *error);

// A text or CSV file with columns for the frequency, the magnitude in dB and
// (optionally) the phase in degrees. Resampled onto evenly spaced bins.
bool importTrace(const QString &path, StoredTrace *out, QString *error);

// Average of several traces: mean of the magnitudes in dB, mean direction of
// the phases, mean coherence. Traces on other bins are resampled.
StoredTrace average(const QList<StoredTrace> &traces);

// a / b: magnitude difference in dB, phase difference; coherence = the lower one.
StoredTrace difference(const StoredTrace &a, const StoredTrace &b);

// Values per fractional-octave band (fraction 1 or 3) from 20 Hz to 20 kHz:
// the level is the power average of the bins in the band, the phase that of
// the sum, the coherence the mean.
struct BandValue {
    double centerHz = 0;
    double db = NAN, deg = NAN, coherence = NAN;
};
std::vector<BandValue> bandValues(const StoredTrace &trace, int fraction);

}  // namespace ap::app::tracetools
