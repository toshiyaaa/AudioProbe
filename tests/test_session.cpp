// SPDX-License-Identifier: GPL-3.0-only
// Sessions: the settings and traces come back as saved; other settings stay.
#include "check.h"
#include "app/SessionFile.h"
#include "app/TraceFile.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryDir>

using namespace ap::app;

namespace {

StoredTrace trace(const QString &name, bool visible)
{
    StoredTrace t;
    t.name = name;
    t.visible = visible;
    t.measured = QDateTime::currentDateTimeUtc();
    t.sampleRate = 48000;
    t.fftSize = 16;
    t.binHz = 3000;
    t.h.assign(9, std::complex<double>(0.5, 0.0));
    t.coherence.assign(9, 1.0);
    t.color = Qt::red;
    return t;
}

void roundTrip()
{
    QTemporaryDir dir;
    {
        QSettings s;
        s.clear();
        s.setValue(QStringLiteral("ui/mode"), 3);
        s.setValue(QStringLiteral("ui/language"), QStringLiteral("ja"));
        s.setValue(QStringLiteral("rta/fftSize"), 16384);
        s.setValue(QStringLiteral("spl/meters"), QStringList{QStringLiteral("a"), QStringLiteral("b")});
        s.setValue(QStringLiteral("spl/splitter"), QByteArray("\x00\x01\xff", 3));
        s.setValue(QStringLiteral("audio/api"), QStringLiteral("pulse"));
        s.setValue(QStringLiteral("inputs/Dev/1/role"), 2);
        s.setValue(QStringLiteral("inputs/Dev/1/splOffset"), 120.5);
    }
    TraceLibrary lib(dir.filePath(QStringLiteral("a")));
    lib.add(trace(QStringLiteral("one"), true));
    lib.add(trace(QStringLiteral("two"), false));
    const QJsonObject session = sessionfile::capture(lib);
    CHECK(session.value(QStringLiteral("traces")).toArray().size() == 2);
    const QString path = dir.filePath(QStringLiteral("s.apsession"));
    QString error;
    CHECK(sessionfile::write(path, session, &error));

    // Change everything, then open the session.
    {
        QSettings s;
        s.setValue(QStringLiteral("ui/mode"), 0);
        s.setValue(QStringLiteral("ui/language"), QStringLiteral("en"));
        s.remove(QStringLiteral("rta/fftSize"));
        s.setValue(QStringLiteral("transfer/average"), 5);  // not in the session: removed
        s.setValue(QStringLiteral("audio/api"), QStringLiteral("alsa"));
        s.setValue(QStringLiteral("inputs/Dev/1/role"), 1);
        s.setValue(QStringLiteral("inputs/Dev/1/splOffset"), 99.0);
    }
    QJsonObject back;
    CHECK(sessionfile::read(path, &back, &error));
    TraceLibrary other(dir.filePath(QStringLiteral("b")));  // another computer: no traces yet
    other.add(trace(QStringLiteral("mine"), true));
    sessionfile::apply(back, &other);
    QSettings s;
    CHECK(s.value(QStringLiteral("ui/mode")).toInt() == 3);
    CHECK(s.value(QStringLiteral("rta/fftSize")).toInt() == 16384);
    CHECK(s.value(QStringLiteral("spl/meters")).toStringList() == (QStringList{QStringLiteral("a"), QStringLiteral("b")}));
    CHECK(s.value(QStringLiteral("spl/splitter")).toByteArray() == QByteArray("\x00\x01\xff", 3));
    CHECK(!s.contains(QStringLiteral("transfer/average")));
    CHECK(s.value(QStringLiteral("inputs/Dev/1/role")).toInt() == 2);
    // Not part of a session.
    CHECK(s.value(QStringLiteral("ui/language")).toString() == QStringLiteral("en"));
    CHECK(s.value(QStringLiteral("audio/api")).toString() == QStringLiteral("alsa"));
    CHECK(s.value(QStringLiteral("inputs/Dev/1/splOffset")).toDouble() == 99.0);
    // Traces: the two of the session added, shown as in the session; the
    // trace that was not in the session is kept but hidden.
    CHECK(other.traces().size() == 3);
    for (const StoredTrace &t : other.traces()) {
        if (t.name == QStringLiteral("one"))
            CHECK(t.visible);
        else
            CHECK(!t.visible);
    }
    // Opening it again adds nothing.
    sessionfile::apply(back, &other);
    CHECK(other.traces().size() == 3);
}

void rejectsOtherFiles()
{
    QTemporaryDir dir;
    const QString path = dir.filePath(QStringLiteral("x.apsession"));
    QFile f(path);
    CHECK(f.open(QIODevice::WriteOnly));
    f.write(R"({"format":"audioprobe-trace","version":1})");
    f.close();
    QJsonObject o;
    QString error;
    CHECK(!sessionfile::read(path, &o, &error));
}

}  // namespace

int main(int argc, char **argv)
{
    // Settings in a temporary folder, not in the user's own.
    QTemporaryDir config;
    qputenv("XDG_CONFIG_HOME", config.path().toLocal8Bit());
    QCoreApplication app(argc, argv);
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, config.path());
    QCoreApplication::setOrganizationName(QStringLiteral("AudioProbeTest"));
    QCoreApplication::setApplicationName(QStringLiteral("test_session"));
    roundTrip();
    rejectsOtherFiles();
    return testResult("test_session");
}
