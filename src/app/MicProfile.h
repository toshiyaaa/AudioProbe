// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - measurement microphones ("audioprobe-mic" files).
//
// A profile describes one microphone: who made it, its sensitivity, its
// frequency response (the correction) and how that response was obtained.
// Profiles are kept in the application's data folder, one file each, and
// can be exported and imported to share them. Unknown fields of a file are
// kept and written back unchanged.
#pragma once

#include "dsp/MicCorrection.h"

#include <QDate>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QString>

#include <cmath>
#include <vector>

namespace ap::app {

// How the frequency response was obtained.
enum class MicCalibration {
    None = 0,        // no correction
    Maker = 1,       // calibration file from the maker
    Comparison = 2,  // compared with a calibrated reference mic
    Relative = 3,    // matched to another mic of the user's
    Typical = 4,     // typical response of the model (a guide only)
    Datasheet = 5,   // traced from the maker's response graph (a guide only)
    Specification = 6,  // made from the specified range and tolerance (rough)
};

// What the data sheet says, for microphones without a response graph.
struct MicSpec {
    QString type;     // "dynamic", "condenser", "electret", "measurement", "other" or empty
    QString pattern;  // "omni", "cardioid", "supercardioid", "hypercardioid", "figure8", "other" or empty
    double lowHz = NAN, highHz = NAN;  // frequency range
    double toleranceDb = NAN;          // "±3 dB" -> 3; NaN = not given
    double presenceHz = NAN, presenceDb = NAN;  // a rise in the highs, if the data sheet shows one
    bool isEmpty() const { return !std::isfinite(lowHz) && !std::isfinite(highHz); }
};

// A rough response from the specifications: flat inside the range, falling
// off outside it like a second-order filter, reaching -tolerance (3 dB when
// not given) at the ends of the range; optionally a broad rise in the highs.
std::vector<dsp::CorrectionPoint> responseFromSpec(const MicSpec &spec);

struct MicProfile {
    QString id;  // file name without extension (in the library)
    QString name;
    QString maker, model, serial;
    double sensitivityMvPerPa = NAN;  // NaN = not known
    MicCalibration calibration = MicCalibration::None;
    QDate calibrated;                 // when the response was measured
    QString source;                   // e.g. the calibration file's name
    QString notes;
    MicSpec spec;
    std::vector<dsp::CorrectionPoint> response;
    QJsonObject original;  // the whole file as read (unknown fields are kept)

    dsp::MicCorrection correction() const { return dsp::MicCorrection(response); }
};

QString calibrationName(MicCalibration c);
QString calibrationKey(MicCalibration c);  // as stored in files
MicCalibration calibrationFromKey(const QString &key);

namespace micfile {
constexpr const char *kFormat = "audioprobe-mic";
constexpr int kVersion = 1;
constexpr const char *kExtension = "apmic";

QJsonObject toJson(const MicProfile &mic);
bool fromJson(const QJsonObject &json, MicProfile *out, QString *error);
bool write(const QString &path, const MicProfile &mic, QString *error);
bool read(const QString &path, MicProfile *out, QString *error);
}  // namespace micfile

// A calibration file as plain text: one frequency per line, with columns for
// the frequency, the response in dB and sometimes the phase. Separators may
// be spaces, tabs, commas or semicolons; lines that are not numbers (titles,
// comments) are skipped. A sensitivity written in the header (mV/Pa or
// dBV/Pa) is read too.
struct CalibrationText {
    std::vector<std::vector<double>> rows;  // numeric lines
    int columns = 0;                        // most common number of columns
    int skippedLines = 0;
    double sensitivityMvPerPa = NAN;
    int frequencyColumn = 0, dbColumn = 1, phaseColumn = -1;  // guessed (0-based, -1 = none)

    std::vector<dsp::CorrectionPoint> points(int frequencyColumn, int dbColumn, int phaseColumn) const;
};
CalibrationText parseCalibrationText(const QString &text);
bool readCalibrationFile(const QString &path, CalibrationText *out, QString *error);

// Profiles kept in the application's data folder.
class MicLibrary : public QObject {
    Q_OBJECT
public:
    explicit MicLibrary(QObject *parent = nullptr);
    explicit MicLibrary(const QString &folder, QObject *parent = nullptr);

    const QList<MicProfile> &mics() const { return mics_; }
    const MicProfile *find(const QString &id) const;
    void load();
    // Adds (empty id) or replaces a profile. Returns the id, or empty on failure.
    QString save(MicProfile mic, QString *error = nullptr);
    void remove(const QString &id);

signals:
    void changed();

private:
    QString pathFor(const QString &id) const;
    QString folder_;
    QList<MicProfile> mics_;
};

}  // namespace ap::app
