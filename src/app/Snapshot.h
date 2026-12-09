// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - snapshots: everything at one moment (the measurement settings,
// the spectrum, the transfer function and the sound level readings), kept to
// compare the live measurement with it later.
//
// Comparing: overlay (the snapshot drawn thin under the live lines, its
// readings next to the live ones), difference (live minus snapshot) or A/B
// (switch between the live measurement and the snapshot).
#pragma once

#include "app/SpectrumView.h"

#include <QDateTime>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QString>

namespace ap::app {

struct ReportPart;

struct SnapshotReading {
    QString key;    // the same meter on the panel: "<input name>|<index>"
    QString label;  // e.g. "In 1  LAeq"
    double value = 0;
    QString unit;   // "dB SPL" or "dBFS"
};

struct Snapshot {
    QString id;  // file name without extension
    QString name;
    QDateTime taken;  // UTC
    QJsonObject settings;  // the measurement settings (as in a session)
    QList<SpectrumView::Trace> spectrum, reference;  // spectrum screen
    QString spectrumUnit;
    QList<SpectrumView::Trace> magnitude, phase, coherence;  // transfer function
    QList<SnapshotReading> readings;  // sound level meters
    // The measurements (ReportKind) whose report is kept with the snapshot
    // (a file of its own, read only to make a report). Empty in snapshots
    // taken by versions without it.
    QList<int> reportKinds;
    bool empty() const;
};

enum class CompareMode { Overlay = 0, Difference = 1, AB = 2 };

namespace snapshotfile {
constexpr const char *kFormat = "audioprobe-snapshot";
constexpr int kVersion = 1;
constexpr const char *kExtension = "apsnap";
QJsonObject toJson(const Snapshot &s);
bool fromJson(const QJsonObject &o, Snapshot *s, QString *error);
}  // namespace snapshotfile

// What a graph shows while comparing with a snapshot.
// live: the live traces; snap: the snapshot's traces of the same graph.
// - Overlay: the snapshot's traces (thin, faded), then the live ones.
// - Difference: every live trace minus the snapshot trace of the same name
//   (or, without one, at the same position); wrap: phase (±180°).
// - AB with showB: the snapshot's traces instead of the live ones.
QList<SpectrumView::Trace> compareTraces(const QList<SpectrumView::Trace> &live,
                                         const QList<SpectrumView::Trace> &snap, CompareMode mode, bool showB,
                                         bool wrap = false);
// The snapshot trace's value at a frequency (log-frequency interpolation; NaN
// outside its range).
float valueAt(const SpectrumView::Trace &t, float hz);

// The snapshots kept on this computer (a folder of .apsnap files).
class SnapshotStore : public QObject {
    Q_OBJECT
public:
    explicit SnapshotStore(QObject *parent = nullptr);
    SnapshotStore(const QString &folder, QObject *parent = nullptr);

    const QList<Snapshot> &snapshots() const { return list_; }  // the oldest first
    const Snapshot *find(const QString &id) const;
    void load();
    // Adds (empty id) or replaces. Returns the id, or empty on failure.
    QString save(Snapshot s, QString *error = nullptr);
    void remove(const QString &id);
    void rename(const QString &id, const QString &name);
    // The report kept with a snapshot (its own file next to it).
    bool saveReport(const QString &id, const ReportPart &part, QString *error = nullptr);
    bool loadReport(const QString &id, ReportPart *part, QString *error = nullptr) const;
    // "Snapshot 3": the next free number.
    QString nextName() const;

signals:
    void changed();

private:
    QString folder_;
    QList<Snapshot> list_;
};

}  // namespace ap::app
