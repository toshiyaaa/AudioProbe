// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - sessions: the measurement settings, the screen arrangement and
// the stored traces, saved together in one file and opened again.
#pragma once

#include <QJsonObject>
#include <QString>

namespace ap::app {

class TraceLibrary;

namespace sessionfile {
constexpr const char *kFormat = "audioprobe-session";
constexpr int kVersion = 1;
constexpr const char *kExtension = "apsession";

// True for the settings keys that belong to a session (measurement settings
// and the screen arrangement). Not: the audio interface, calibrations,
// the language and the folders.
bool inSession(const QString &key);

// The session settings alone (also kept in snapshots), and writing them back
// (keys missing from the object go back to their defaults).
QJsonObject captureSettings();
void applySettings(const QJsonObject &settings);
// The current settings and all traces (with whether they are shown).
QJsonObject capture(const TraceLibrary &library);
bool write(const QString &path, const QJsonObject &session, QString *error);
bool read(const QString &path, QJsonObject *session, QString *error);

// Replaces the session settings with the ones in the file (keys missing from
// the file go back to their defaults), adds the traces that are not in the
// library yet and shows exactly the traces of the session. The window has to
// be built again for the settings to take effect.
void apply(const QJsonObject &session, TraceLibrary *library);
}  // namespace sessionfile

}  // namespace ap::app
