// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - stored sound level logs ("audioprobe-spllog" files) and
// their export as CSV.
//
// Logs are kept in the application's data folder ("logs"), one file per
// recording, so they can be looked at again after restarting.
#pragma once

#include "analysis/SplLog.h"

#include <QDateTime>
#include <QJsonObject>
#include <QList>
#include <QString>

namespace ap::app {

struct StoredLog {
    QString id;     // file name without extension
    QString name;   // shown in the list (start time by default)
    QString device;
    analysis::SplLog log;
};

namespace logfile {
constexpr const char *kFormat = "audioprobe-spllog";
constexpr int kVersion = 1;
constexpr const char *kExtension = "apspl";

QJsonObject toJson(const StoredLog &log);
bool fromJson(const QJsonObject &json, StoredLog *out, QString *error);
bool write(const QString &path, const StoredLog &log, QString *error);
bool read(const QString &path, StoredLog *out, QString *error);
// The folder of the stored logs (created when needed).
QString folder();
// Stored logs, newest first (only id, name and start; rows are not read).
struct Entry {
    QString id, name, path;
    QDateTime start;
    double seconds = 0;
};
QList<Entry> list();
// One row per interval: time, then per channel the levels in dB SPL (or dBFS
// when not calibrated). Decimal point ".", separator ",".
bool writeCsv(const QString &path, const StoredLog &log, QString *error);
}  // namespace logfile

}  // namespace ap::app
