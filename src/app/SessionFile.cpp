// SPDX-License-Identifier: GPL-3.0-only
#include "app/SessionFile.h"

#include "app/TraceFile.h"

#include <QDateTime>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSet>
#include <QSettings>

namespace ap::app::sessionfile {

namespace {

QJsonValue toJson(const QVariant &v)
{
    if (v.typeId() == QMetaType::QByteArray)
        return QJsonObject{{QStringLiteral("bytes"), QString::fromLatin1(v.toByteArray().toBase64())}};
    if (v.typeId() == QMetaType::QStringList)
        return QJsonArray::fromStringList(v.toStringList());
    return QJsonValue::fromVariant(v);
}

QVariant fromJson(const QJsonValue &v)
{
    if (v.isObject() && v.toObject().contains(QStringLiteral("bytes")))
        return QByteArray::fromBase64(v.toObject().value(QStringLiteral("bytes")).toString().toLatin1());
    if (v.isArray()) {
        QStringList list;
        for (const QJsonValue &x : v.toArray())
            list << x.toString();
        return list;
    }
    return v.toVariant();
}

}  // namespace

bool inSession(const QString &key)
{
    for (const char *group : {"rta/", "transfer/", "impulse/", "spl/", "custom/"})
        if (key.startsWith(QLatin1String(group)))
            return true;
    if (key == QLatin1String("ui/mode"))
        return true;
    // The names and uses of the inputs (not their microphones or calibrations).
    if (key.startsWith(QLatin1String("inputs/")) &&
        (key.endsWith(QLatin1String("/name")) || key.endsWith(QLatin1String("/role"))))
        return true;
    return false;
}

QJsonObject captureSettings()
{
    QJsonObject settings;
    QSettings s;
    for (const QString &k : s.allKeys())
        if (inSession(k))
            settings.insert(k, toJson(s.value(k)));
    return settings;
}

void applySettings(const QJsonObject &settings)
{
    QSettings s;
    for (const QString &k : s.allKeys())
        if (inSession(k))
            s.remove(k);
    for (auto it = settings.begin(); it != settings.end(); ++it)
        if (inSession(it.key()))
            s.setValue(it.key(), fromJson(it.value()));
    s.sync();
}

QJsonObject capture(const TraceLibrary &library)
{
    const QJsonObject settings = captureSettings();
    QJsonArray traces;
    for (const StoredTrace &t : library.traces()) {
        QJsonObject o;
        o[QStringLiteral("id")] = t.id;
        o[QStringLiteral("trace")] = tracefile::toJson(t);
        traces.append(o);
    }
    return QJsonObject{{QStringLiteral("format"), QLatin1String(kFormat)},
                       {QStringLiteral("version"), kVersion},
                       {QStringLiteral("saved"), QDateTime::currentDateTimeUtc().toString(Qt::ISODate)},
                       {QStringLiteral("settings"), settings},
                       {QStringLiteral("traces"), traces}};
}

bool write(const QString &path, const QJsonObject &session, QString *error)
{
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly) || f.write(QJsonDocument(session).toJson(QJsonDocument::Compact)) < 0 ||
        !f.commit()) {
        if (error)
            *error = f.errorString();
        return false;
    }
    return true;
}

bool read(const QString &path, QJsonObject *session, QString *error)
{
    auto fail = [&](const QString &e) {
        if (error)
            *error = e;
        return false;
    };
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return fail(f.errorString());
    QJsonParseError pe;
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll(), &pe);
    if (!doc.isObject())
        return fail(pe.errorString());
    const QJsonObject o = doc.object();
    if (o.value(QStringLiteral("format")).toString() != QLatin1String(kFormat))
        return fail(QStringLiteral("not an AudioProbe session"));
    if (o.value(QStringLiteral("version")).toInt(0) < 1)
        return fail(QStringLiteral("unknown version"));
    // Version 1 is the only version so far. Later versions convert here.
    *session = o;
    return true;
}

void apply(const QJsonObject &session, TraceLibrary *library)
{
    applySettings(session.value(QStringLiteral("settings")).toObject());

    // Traces: add the missing ones, show exactly those of the session.
    QSet<QString> have, shown;
    for (const StoredTrace &t : library->traces())
        have.insert(t.id);
    for (const QJsonValue &v : session.value(QStringLiteral("traces")).toArray()) {
        const QJsonObject o = v.toObject();
        StoredTrace t;
        if (!tracefile::fromJson(o.value(QStringLiteral("trace")).toObject(), &t, nullptr))
            continue;
        t.id = o.value(QStringLiteral("id")).toString();
        // The id becomes a file name: letters, digits, '-' and '_' only.
        static const QRegularExpression safe(QStringLiteral("^[A-Za-z0-9_-]{1,64}$"));
        if (!safe.match(t.id).hasMatch())
            t.id.clear();
        if (t.visible)
            shown.insert(t.id);
        if (!have.contains(t.id) || t.id.isEmpty()) {
            library->add(t);
            if (t.id.isEmpty())
                shown.insert(library->traces().last().id);
        }
    }
    const QList<StoredTrace> all = library->traces();
    for (const StoredTrace &t : all)
        if (t.visible != shown.contains(t.id))
            library->setVisible(t.id, shown.contains(t.id));
}

}  // namespace ap::app::sessionfile
