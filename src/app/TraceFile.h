// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - stored transfer-function traces ("audioprobe-trace" files).
//
// A trace keeps the unsmoothed result per FFT bin (magnitude, phase,
// coherence), so it can be shown with any smoothing later, and the
// conditions it was measured with. Unknown fields of a file are kept and
// written back unchanged.
#pragma once

#include <QColor>
#include <QDateTime>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QString>

#include <complex>
#include <vector>

namespace ap::app {

struct StoredTrace {
    QString id;  // file name without extension (in the trace library)
    QString name;
    QColor color;
    bool visible = true;
    QDateTime measured;
    // Conditions.
    QString device, reference, mic;
    QString micProfile, micCalibration;  // microphone used and how it was calibrated (may be empty)
    double sampleRate = 0.0;
    int fftSize = 0;
    int averageFrames = 0;
    double delayMs = 0.0;
    // Data per bin k (frequency k * binHz).
    double binHz = 0.0;
    std::vector<std::complex<double>> h;
    std::vector<double> coherence;
    QJsonObject original;  // the whole file as read (unknown fields are kept)
};

namespace tracefile {
constexpr const char *kFormat = "audioprobe-trace";
constexpr int kVersion = 1;
constexpr const char *kExtension = "aptrace";

QJsonObject toJson(const StoredTrace &trace);
bool fromJson(const QJsonObject &json, StoredTrace *out, QString *error);
bool write(const QString &path, const StoredTrace &trace, QString *error);
bool read(const QString &path, StoredTrace *out, QString *error);
}  // namespace tracefile

// Traces kept in the application's data folder; they stay after restarting.
class TraceLibrary : public QObject {
    Q_OBJECT
public:
    explicit TraceLibrary(QObject *parent = nullptr);
    explicit TraceLibrary(const QString &folder, QObject *parent = nullptr);

    const QList<StoredTrace> &traces() const { return traces_; }
    void load();
    bool add(StoredTrace trace);
    void remove(const QString &id);
    void rename(const QString &id, const QString &name);
    void setVisible(const QString &id, bool visible);
    void setColor(const QString &id, const QColor &color);
    QColor nextColor() const;

signals:
    void changed();

private:
    QString pathFor(const QString &id) const;
    void save(const StoredTrace &trace);

    QString folder_;
    QList<StoredTrace> traces_;
};

}  // namespace ap::app
