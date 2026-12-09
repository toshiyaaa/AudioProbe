// SPDX-License-Identifier: GPL-3.0-only
#include "app/Snapshot.h"

#include "app/Report.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QtEndian>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUuid>

#include <algorithm>
#include <cmath>
#include <cstring>

namespace ap::app {

namespace {

// Float arrays: little-endian 32-bit floats in Base64 (compact and exact).
QString packFloats(const std::vector<float> &v)
{
    QByteArray b(static_cast<qsizetype>(v.size() * sizeof(float)), Qt::Uninitialized);
    for (std::size_t i = 0; i < v.size(); ++i) {
        quint32 u;
        std::memcpy(&u, &v[i], sizeof u);
        u = qToLittleEndian(u);
        std::memcpy(b.data() + i * sizeof u, &u, sizeof u);
    }
    return QString::fromLatin1(b.toBase64());
}

std::vector<float> unpackFloats(const QJsonValue &value)
{
    const QByteArray b = QByteArray::fromBase64(value.toString().toLatin1());
    std::vector<float> v(static_cast<std::size_t>(b.size()) / sizeof(float));
    for (std::size_t i = 0; i < v.size(); ++i) {
        quint32 u;
        std::memcpy(&u, b.constData() + i * sizeof u, sizeof u);
        u = qFromLittleEndian(u);
        std::memcpy(&v[i], &u, sizeof u);
    }
    return v;
}

QJsonObject traceToJson(const SpectrumView::Trace &t)
{
    QJsonObject o{{QStringLiteral("name"), t.name},
                  {QStringLiteral("color"), t.color.name()},
                  {QStringLiteral("hz"), packFloats(t.hz)},
                  {QStringLiteral("db"), packFloats(t.db)}};
    if (t.bands) {
        o[QStringLiteral("bands")] = true;
        o[QStringLiteral("lo")] = packFloats(t.lo);
        o[QStringLiteral("hi")] = packFloats(t.hi);
    }
    if (t.emphasised)
        o[QStringLiteral("emphasised")] = true;
    if (t.points)
        o[QStringLiteral("points")] = true;
    if (t.wrap)
        o[QStringLiteral("wrap")] = true;
    if (!t.fill)
        o[QStringLiteral("fill")] = false;
    if (!t.weight.empty())
        o[QStringLiteral("weight")] = packFloats(t.weight);
    return o;
}

SpectrumView::Trace traceFromJson(const QJsonObject &o)
{
    SpectrumView::Trace t;
    t.name = o.value(QStringLiteral("name")).toString();
    t.color = QColor(o.value(QStringLiteral("color")).toString());
    t.hz = unpackFloats(o.value(QStringLiteral("hz")));
    t.db = unpackFloats(o.value(QStringLiteral("db")));
    t.bands = o.value(QStringLiteral("bands")).toBool();
    if (t.bands) {
        t.lo = unpackFloats(o.value(QStringLiteral("lo")));
        t.hi = unpackFloats(o.value(QStringLiteral("hi")));
    }
    t.emphasised = o.value(QStringLiteral("emphasised")).toBool();
    t.points = o.value(QStringLiteral("points")).toBool();
    t.wrap = o.value(QStringLiteral("wrap")).toBool();
    t.fill = o.value(QStringLiteral("fill")).toBool(true);
    t.weight = unpackFloats(o.value(QStringLiteral("weight")));
    // A broken entry is dropped by the caller (lengths must agree).
    return t;
}

bool traceValid(const SpectrumView::Trace &t)
{
    if (t.hz.size() != t.db.size() || t.hz.empty())
        return false;
    if (t.bands && (t.lo.size() != t.hz.size() || t.hi.size() != t.hz.size()))
        return false;
    return t.weight.empty() || t.weight.size() == t.hz.size();
}

QJsonArray tracesToJson(const QList<SpectrumView::Trace> &list)
{
    QJsonArray a;
    for (const auto &t : list)
        a.append(traceToJson(t));
    return a;
}

QList<SpectrumView::Trace> tracesFromJson(const QJsonValue &v)
{
    QList<SpectrumView::Trace> list;
    for (const QJsonValue &e : v.toArray()) {
        SpectrumView::Trace t = traceFromJson(e.toObject());
        if (traceValid(t))
            list.append(t);
    }
    return list;
}

float wrapDegrees(float d)
{
    d = std::fmod(d + 180.0f, 360.0f);
    if (d < 0)
        d += 360.0f;
    return d - 180.0f;
}

}  // namespace

bool Snapshot::empty() const
{
    return spectrum.isEmpty() && reference.isEmpty() && magnitude.isEmpty() && readings.isEmpty() &&
           reportKinds.isEmpty();
}

// ------------------------------------------------------------------ file

QJsonObject snapshotfile::toJson(const Snapshot &s)
{
    QJsonArray readings;
    for (const SnapshotReading &r : s.readings)
        readings.append(QJsonObject{{QStringLiteral("key"), r.key},
                                    {QStringLiteral("label"), r.label},
                                    {QStringLiteral("value"), std::isfinite(r.value) ? QJsonValue(r.value) : QJsonValue()},
                                    {QStringLiteral("unit"), r.unit}});
    QJsonArray kinds;
    for (int k : s.reportKinds)
        kinds.append(k);
    return QJsonObject{
        {QStringLiteral("format"), QString::fromLatin1(kFormat)},
        {QStringLiteral("reportKinds"), kinds},
        {QStringLiteral("version"), kVersion},
        {QStringLiteral("name"), s.name},
        {QStringLiteral("taken"), s.taken.toUTC().toString(Qt::ISODate)},
        {QStringLiteral("settings"), s.settings},
        {QStringLiteral("spectrum"), QJsonObject{{QStringLiteral("unit"), s.spectrumUnit},
                                                 {QStringLiteral("traces"), tracesToJson(s.spectrum)},
                                                 {QStringLiteral("reference"), tracesToJson(s.reference)}}},
        {QStringLiteral("transfer"), QJsonObject{{QStringLiteral("magnitude"), tracesToJson(s.magnitude)},
                                                 {QStringLiteral("phase"), tracesToJson(s.phase)},
                                                 {QStringLiteral("coherence"), tracesToJson(s.coherence)}}},
        {QStringLiteral("spl"), readings},
    };
}

bool snapshotfile::fromJson(const QJsonObject &o, Snapshot *s, QString *error)
{
    if (o.value(QStringLiteral("format")).toString() != QLatin1String(kFormat)) {
        if (error)
            *error = QCoreApplication::translate("ap::app::SnapshotStore", "This is not an AudioProbe snapshot.");
        return false;
    }
    if (o.value(QStringLiteral("version")).toInt() > kVersion) {
        if (error)
            *error = QCoreApplication::translate("ap::app::SnapshotStore",
                                                 "The snapshot was saved by a newer version of AudioProbe.");
        return false;
    }
    Snapshot r;
    r.name = o.value(QStringLiteral("name")).toString();
    r.taken = QDateTime::fromString(o.value(QStringLiteral("taken")).toString(), Qt::ISODate);
    r.settings = o.value(QStringLiteral("settings")).toObject();
    const QJsonObject sp = o.value(QStringLiteral("spectrum")).toObject();
    r.spectrumUnit = sp.value(QStringLiteral("unit")).toString();
    r.spectrum = tracesFromJson(sp.value(QStringLiteral("traces")));
    r.reference = tracesFromJson(sp.value(QStringLiteral("reference")));
    const QJsonObject tf = o.value(QStringLiteral("transfer")).toObject();
    r.magnitude = tracesFromJson(tf.value(QStringLiteral("magnitude")));
    r.phase = tracesFromJson(tf.value(QStringLiteral("phase")));
    r.coherence = tracesFromJson(tf.value(QStringLiteral("coherence")));
    for (const QJsonValue &v : o.value(QStringLiteral("spl")).toArray()) {
        const QJsonObject e = v.toObject();
        SnapshotReading rd;
        rd.key = e.value(QStringLiteral("key")).toString();
        rd.label = e.value(QStringLiteral("label")).toString();
        rd.value = e.value(QStringLiteral("value")).isDouble() ? e.value(QStringLiteral("value")).toDouble() : NAN;
        rd.unit = e.value(QStringLiteral("unit")).toString();
        if (!rd.key.isEmpty())
            r.readings.append(rd);
    }
    for (const QJsonValue &v : o.value(QStringLiteral("reportKinds")).toArray())
        if (v.toInt(-1) >= 0 && v.toInt(-1) <= 3)
            r.reportKinds << v.toInt();
    r.id = s->id;
    *s = r;
    return true;
}

// ------------------------------------------------------------- comparing

float valueAt(const SpectrumView::Trace &t, float hz)
{
    const auto &x = t.hz;
    if (x.empty() || !(hz > 0))
        return NAN;
    // Bands: the band that holds the frequency.
    if (t.bands) {
        for (std::size_t i = 0; i < x.size(); ++i)
            if (hz >= t.lo[i] && hz <= t.hi[i])
                return t.db[i];
        return NAN;
    }
    if (hz < x.front() * 0.999f || hz > x.back() * 1.001f)
        return NAN;
    const auto it = std::lower_bound(x.begin(), x.end(), hz);
    if (it == x.begin())
        return t.db.front();
    if (it == x.end())
        return t.db.back();
    const std::size_t i = static_cast<std::size_t>(it - x.begin());
    const float x0 = x[i - 1], x1 = x[i];
    if (!(x0 > 0) || x1 <= x0)
        return t.db[i];
    const float f = static_cast<float>(std::log(hz / x0) / std::log(x1 / x0));
    const float a = t.db[i - 1], b = t.db[i];
    if (!std::isfinite(a) || !std::isfinite(b))
        return f < 0.5f ? a : b;
    if (t.wrap && std::fabs(b - a) > 180.0f)  // phase across the ±180° jump
        return wrapDegrees(a + f * wrapDegrees(b - a));
    return a + f * (b - a);
}

QList<SpectrumView::Trace> compareTraces(const QList<SpectrumView::Trace> &live,
                                         const QList<SpectrumView::Trace> &snap, CompareMode mode, bool showB,
                                         bool wrap)
{
    switch (mode) {
    case CompareMode::AB:
        return showB ? snap : live;
    case CompareMode::Overlay: {
        QList<SpectrumView::Trace> out;
        for (SpectrumView::Trace t : snap) {
            t.faded = true;
            t.fill = false;
            t.emphasised = false;
            t.name = QCoreApplication::translate("ap::app::SnapshotStore", "%1 (snapshot)").arg(t.name);
            out.append(t);
        }
        out.append(live);
        return out;
    }
    case CompareMode::Difference:
        break;
    }
    QList<SpectrumView::Trace> out;
    for (qsizetype i = 0; i < live.size(); ++i) {
        const SpectrumView::Trace &t = live[i];
        const SpectrumView::Trace *s = nullptr;
        for (const auto &c : snap)
            if (c.name == t.name) {
                s = &c;
                break;
            }
        if (!s && i < snap.size())
            s = &snap[i];
        if (!s)
            continue;
        SpectrumView::Trace d = t;
        d.fill = false;
        // A difference reads best as a line around 0 dB (bars would grow from
        // the bottom of the graph): bands become points at their centres.
        if (d.bands) {
            d.bands = false;
            d.points = true;
            d.lo.clear();
            d.hi.clear();
        }
        for (std::size_t k = 0; k < d.db.size(); ++k) {
            const float v = valueAt(*s, t.hz[k]);
            d.db[k] = std::isfinite(v) && std::isfinite(t.db[k]) ? t.db[k] - v : NAN;
            if (wrap && std::isfinite(d.db[k]))
                d.db[k] = wrapDegrees(d.db[k]);
        }
        out.append(d);
    }
    return out;
}

// ----------------------------------------------------------------- store

SnapshotStore::SnapshotStore(QObject *parent)
    : SnapshotStore(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/snapshots"),
                    parent)
{
}

SnapshotStore::SnapshotStore(const QString &folder, QObject *parent) : QObject(parent), folder_(folder)
{
    load();
}

const Snapshot *SnapshotStore::find(const QString &id) const
{
    for (const Snapshot &s : list_)
        if (s.id == id)
            return &s;
    return nullptr;
}

void SnapshotStore::load()
{
    list_.clear();
    const QDir dir(folder_);
    for (const QFileInfo &fi :
         dir.entryInfoList({QStringLiteral("*.") + QLatin1String(snapshotfile::kExtension)}, QDir::Files)) {
        QFile f(fi.absoluteFilePath());
        if (!f.open(QIODevice::ReadOnly))
            continue;
        Snapshot s;
        s.id = fi.completeBaseName();
        if (snapshotfile::fromJson(QJsonDocument::fromJson(f.readAll()).object(), &s, nullptr))
            list_.append(s);
    }
    std::sort(list_.begin(), list_.end(), [](const Snapshot &a, const Snapshot &b) { return a.taken < b.taken; });
    emit changed();
}

QString SnapshotStore::save(Snapshot s, QString *error)
{
    static const QRegularExpression safe(QStringLiteral("^[A-Za-z0-9_-]{1,64}$"));
    if (!safe.match(s.id).hasMatch())
        s.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    if (!QDir().mkpath(folder_)) {
        if (error)
            *error = QCoreApplication::translate("ap::app::SnapshotStore", "The folder could not be created: %1")
                         .arg(folder_);
        return {};
    }
    QSaveFile f(QDir(folder_).filePath(s.id + QLatin1Char('.') + QLatin1String(snapshotfile::kExtension)));
    if (!f.open(QIODevice::WriteOnly) ||
        f.write(QJsonDocument(snapshotfile::toJson(s)).toJson(QJsonDocument::Compact)) < 0 || !f.commit()) {
        if (error)
            *error = f.errorString();
        return {};
    }
    bool replaced = false;
    for (Snapshot &e : list_)
        if (e.id == s.id) {
            e = s;
            replaced = true;
        }
    if (!replaced)
        list_.append(s);
    emit changed();
    return s.id;
}

void SnapshotStore::remove(const QString &id)
{
    QFile::remove(QDir(folder_).filePath(id + QLatin1Char('.') + QLatin1String(snapshotfile::kExtension)));
    QFile::remove(QDir(folder_).filePath(id + QLatin1Char('.') + QLatin1String(reportfile::kExtension)));
    list_.removeIf([&](const Snapshot &s) { return s.id == id; });
    emit changed();
}

void SnapshotStore::rename(const QString &id, const QString &name)
{
    const Snapshot *s = find(id);
    if (!s || name.trimmed().isEmpty())
        return;
    Snapshot copy = *s;
    copy.name = name.trimmed();
    save(copy);
}

bool SnapshotStore::saveReport(const QString &id, const ReportPart &part, QString *error)
{
    QSaveFile f(QDir(folder_).filePath(id + QLatin1Char('.') + QLatin1String(reportfile::kExtension)));
    if (!f.open(QIODevice::WriteOnly) ||
        f.write(QJsonDocument(reportfile::toJson(part)).toJson(QJsonDocument::Compact)) < 0 || !f.commit()) {
        if (error)
            *error = f.errorString();
        return false;
    }
    return true;
}

bool SnapshotStore::loadReport(const QString &id, ReportPart *part, QString *error) const
{
    QFile f(QDir(folder_).filePath(id + QLatin1Char('.') + QLatin1String(reportfile::kExtension)));
    if (!f.open(QIODevice::ReadOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    return reportfile::fromJson(QJsonDocument::fromJson(f.readAll()).object(), part, error);
}

QString SnapshotStore::nextName() const
{
    const QString base = QCoreApplication::translate("ap::app::SnapshotStore", "Snapshot %1");
    for (int n = 1;; ++n) {
        const QString name = base.arg(n);
        if (std::none_of(list_.begin(), list_.end(), [&](const Snapshot &s) { return s.name == name; }))
            return name;
    }
}

}  // namespace ap::app
