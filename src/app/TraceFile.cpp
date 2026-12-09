// SPDX-License-Identifier: GPL-3.0-only
#include "app/TraceFile.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUuid>

#include <algorithm>
#include <cmath>

namespace ap::app {
namespace tracefile {
namespace {
constexpr double kRadToDeg = 57.29577951308232;

double rounded(double v, double step)
{
    return std::round(v / step) * step;
}

QJsonArray array(const std::vector<double> &v, double step)
{
    QJsonArray a;
    for (double x : v)
        a.append(std::isfinite(x) ? rounded(x, step) : -300.0);
    return a;
}

std::vector<double> numbers(const QJsonValue &v)
{
    std::vector<double> out;
    const QJsonArray a = v.toArray();
    out.reserve(static_cast<std::size_t>(a.size()));
    for (const QJsonValue &x : a)
        out.push_back(x.toDouble());
    return out;
}
}  // namespace

QJsonObject toJson(const StoredTrace &t)
{
    QJsonObject o = t.original;  // keep fields this version does not know
    o[QStringLiteral("format")] = QLatin1String(kFormat);
    o[QStringLiteral("version")] = kVersion;
    o[QStringLiteral("app")] = QStringLiteral("AudioProbe ") + QCoreApplication::applicationVersion();
    o[QStringLiteral("saved")] = QDateTime::currentDateTimeUtc().toString(Qt::ISODate);
    o[QStringLiteral("name")] = t.name;
    o[QStringLiteral("color")] = t.color.name(QColor::HexRgb);
    o[QStringLiteral("visible")] = t.visible;
    o[QStringLiteral("measured")] = t.measured.toUTC().toString(Qt::ISODate);

    QJsonObject m = o.value(QStringLiteral("measurement")).toObject();
    m[QStringLiteral("type")] = QStringLiteral("transfer");
    m[QStringLiteral("device")] = t.device;
    m[QStringLiteral("reference")] = t.reference;
    m[QStringLiteral("mic")] = t.mic;
    m[QStringLiteral("micProfile")] = t.micProfile;
    m[QStringLiteral("micCalibration")] = t.micCalibration;
    m[QStringLiteral("sampleRateHz")] = t.sampleRate;
    m[QStringLiteral("fftSize")] = t.fftSize;
    m[QStringLiteral("averageFrames")] = t.averageFrames;
    m[QStringLiteral("delayMs")] = rounded(t.delayMs, 0.0001);
    o[QStringLiteral("measurement")] = m;

    std::vector<double> mag(t.h.size()), phase(t.h.size());
    for (std::size_t k = 0; k < t.h.size(); ++k) {
        mag[k] = 20.0 * std::log10(std::abs(t.h[k]) + 1e-15);
        phase[k] = std::arg(t.h[k]) * kRadToDeg;
    }
    QJsonObject d;
    d[QStringLiteral("binSpacingHz")] = t.binHz;
    d[QStringLiteral("magnitudeReference")] = QStringLiteral("dB relative to the reference signal");
    d[QStringLiteral("magnitudeDb")] = array(mag, 0.001);
    d[QStringLiteral("phaseDeg")] = array(phase, 0.01);
    d[QStringLiteral("coherence")] = array(t.coherence, 0.0001);
    o[QStringLiteral("data")] = d;
    return o;
}

bool fromJson(const QJsonObject &o, StoredTrace *out, QString *error)
{
    auto fail = [error](const QString &why) {
        if (error)
            *error = why;
        return false;
    };
    if (o.value(QStringLiteral("format")).toString() != QLatin1String(kFormat))
        return fail(QStringLiteral("not an AudioProbe trace"));
    const int version = o.value(QStringLiteral("version")).toInt(0);
    if (version < 1)
        return fail(QStringLiteral("unknown version"));
    // Version 1 is the only version so far. Later versions convert here.

    StoredTrace t;
    t.original = o;
    t.name = o.value(QStringLiteral("name")).toString();
    t.color = QColor(o.value(QStringLiteral("color")).toString(QStringLiteral("#2ed3bf")));
    if (!t.color.isValid())
        t.color = QColor(0x2e, 0xd3, 0xbf);
    t.visible = o.value(QStringLiteral("visible")).toBool(true);
    t.measured = QDateTime::fromString(o.value(QStringLiteral("measured")).toString(), Qt::ISODate);
    const QJsonObject m = o.value(QStringLiteral("measurement")).toObject();
    t.device = m.value(QStringLiteral("device")).toString();
    t.reference = m.value(QStringLiteral("reference")).toString();
    t.mic = m.value(QStringLiteral("mic")).toString();
    t.micProfile = m.value(QStringLiteral("micProfile")).toString();
    t.micCalibration = m.value(QStringLiteral("micCalibration")).toString();
    t.sampleRate = m.value(QStringLiteral("sampleRateHz")).toDouble(0.0);
    t.fftSize = m.value(QStringLiteral("fftSize")).toInt(0);
    t.averageFrames = m.value(QStringLiteral("averageFrames")).toInt(0);
    t.delayMs = m.value(QStringLiteral("delayMs")).toDouble(0.0);

    const QJsonObject d = o.value(QStringLiteral("data")).toObject();
    t.binHz = d.value(QStringLiteral("binSpacingHz")).toDouble(0.0);
    const auto mag = numbers(d.value(QStringLiteral("magnitudeDb")));
    const auto phase = numbers(d.value(QStringLiteral("phaseDeg")));
    auto coh = numbers(d.value(QStringLiteral("coherence")));
    if (t.binHz <= 0.0 || mag.size() < 2)
        return fail(QStringLiteral("no data"));
    t.h.resize(mag.size());
    for (std::size_t k = 0; k < mag.size(); ++k)
        t.h[k] = std::polar(std::pow(10.0, mag[k] / 20.0), (k < phase.size() ? phase[k] : 0.0) / kRadToDeg);
    coh.resize(mag.size(), 1.0);  // coherence is optional
    t.coherence = std::move(coh);
    if (t.name.isEmpty())
        t.name = t.mic;
    *out = std::move(t);
    return true;
}

bool write(const QString &path, const StoredTrace &trace, QString *error)
{
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    f.write(QJsonDocument(toJson(trace)).toJson(QJsonDocument::Compact));
    if (!f.commit()) {
        if (error)
            *error = f.errorString();
        return false;
    }
    return true;
}

bool read(const QString &path, StoredTrace *out, QString *error)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    QJsonParseError pe;
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll(), &pe);
    if (!doc.isObject()) {
        if (error)
            *error = pe.errorString();
        return false;
    }
    return fromJson(doc.object(), out, error);
}
}  // namespace tracefile

// ----------------------------------------------------------------- TraceLibrary

TraceLibrary::TraceLibrary(QObject *parent)
    : TraceLibrary(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/traces"),
                   parent)
{
}

TraceLibrary::TraceLibrary(const QString &folder, QObject *parent) : QObject(parent), folder_(folder)
{
}

QString TraceLibrary::pathFor(const QString &id) const
{
    return folder_ + QLatin1Char('/') + id + QLatin1Char('.') + QLatin1String(tracefile::kExtension);
}

void TraceLibrary::load()
{
    traces_.clear();
    const QDir dir(folder_);
    const QStringList files =
        dir.entryList({QStringLiteral("*.") + QLatin1String(tracefile::kExtension)}, QDir::Files, QDir::Name);
    for (const QString &name : files) {
        StoredTrace t;
        if (tracefile::read(dir.filePath(name), &t, nullptr)) {
            t.id = QFileInfo(name).completeBaseName();
            traces_.append(std::move(t));
        }
    }
    std::stable_sort(traces_.begin(), traces_.end(),
                     [](const StoredTrace &a, const StoredTrace &b) { return a.measured < b.measured; });
    emit changed();
}

void TraceLibrary::save(const StoredTrace &trace)
{
    QDir().mkpath(folder_);
    tracefile::write(pathFor(trace.id), trace, nullptr);
}

bool TraceLibrary::add(StoredTrace trace)
{
    if (trace.id.isEmpty())
        trace.id = trace.measured.toUTC().toString(QStringLiteral("yyyyMMdd-HHmmss")) + QLatin1Char('-') +
                   QUuid::createUuid().toString(QUuid::Id128).left(6);
    QDir().mkpath(folder_);
    QString error;
    if (!tracefile::write(pathFor(trace.id), trace, &error))
        return false;
    traces_.append(std::move(trace));
    emit changed();
    return true;
}

void TraceLibrary::remove(const QString &id)
{
    for (int i = 0; i < traces_.size(); ++i)
        if (traces_[i].id == id) {
            QFile::remove(pathFor(id));
            traces_.removeAt(i);
            emit changed();
            return;
        }
}

void TraceLibrary::rename(const QString &id, const QString &name)
{
    for (StoredTrace &t : traces_)
        if (t.id == id && t.name != name && !name.trimmed().isEmpty()) {
            t.name = name.trimmed();
            save(t);
            emit changed();
            return;
        }
}

void TraceLibrary::setVisible(const QString &id, bool visible)
{
    for (StoredTrace &t : traces_)
        if (t.id == id && t.visible != visible) {
            t.visible = visible;
            save(t);
            emit changed();
            return;
        }
}

void TraceLibrary::setColor(const QString &id, const QColor &color)
{
    for (StoredTrace &t : traces_)
        if (t.id == id && color.isValid() && t.color != color) {
            t.color = color;
            save(t);
            emit changed();
            return;
        }
}

QColor TraceLibrary::nextColor() const
{
    // Stored traces use a palette that starts away from the live colours.
    static const QColor colors[] = {
        QColor(0xa7, 0x8b, 0xfa), QColor(0xff, 0xc1, 0x5e), QColor(0x5a, 0xb8, 0xff),
        QColor(0x9b, 0xe1, 0x5d), QColor(0xff, 0x8a, 0x65), QColor(0x7e, 0xe8, 0xfa),
        QColor(0xff, 0x7e, 0xb6), QColor(0xe2, 0xe6, 0xee),
    };
    // The first one no stored trace has yet; when all are taken, in turn.
    for (const QColor &c : colors) {
        bool used = false;
        for (const StoredTrace &t : traces_)
            used = used || t.color == c;
        if (!used)
            return c;
    }
    return colors[traces_.size() % 8];
}

}  // namespace ap::app
