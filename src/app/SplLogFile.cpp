// SPDX-License-Identifier: GPL-3.0-only
#include "app/SplLogFile.h"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTextStream>

#include <cmath>
#include <limits>

namespace ap::app::logfile {

namespace {
using analysis::kLogWeightings;
constexpr double kNan = std::numeric_limits<double>::quiet_NaN();
const char *const kWeightName[kLogWeightings] = {"Z", "A", "C"};  // index = dsp::Weighting

QJsonValue num(double v, int decimals = 2)
{
    if (!std::isfinite(v))
        return QJsonValue(QJsonValue::Null);
    const double f = std::pow(10.0, decimals);
    return std::round(v * f) / f;
}
double fromNum(const QJsonValue &v) { return v.isDouble() ? v.toDouble() : kNan; }

QJsonArray weighted(const analysis::WeightedDb &v)
{
    QJsonArray a;
    for (double x : v)
        a.append(num(x));
    return a;
}
analysis::WeightedDb weighted(const QJsonValue &v)
{
    analysis::WeightedDb out{};
    const QJsonArray a = v.toArray();
    for (int i = 0; i < kLogWeightings; ++i)
        out[static_cast<std::size_t>(i)] = i < a.size() ? fromNum(a[i]) : kNan;
    return out;
}

// Block levels as 16-bit hundredths of a dB, base64 (compact for long logs).
QString packLevels(const std::vector<float> &v)
{
    QByteArray b;
    b.resize(static_cast<qsizetype>(v.size() * 2));
    for (std::size_t i = 0; i < v.size(); ++i) {
        const float x = v[i];
        const int c = std::isfinite(x) ? std::clamp(static_cast<int>(std::lround(x * 100.0f)), -32767, 32767) : -32768;
        const auto u = static_cast<quint16>(static_cast<qint16>(c));
        b[static_cast<qsizetype>(2 * i)] = static_cast<char>(u & 0xff);
        b[static_cast<qsizetype>(2 * i + 1)] = static_cast<char>(u >> 8);
    }
    return QString::fromLatin1(b.toBase64());
}
std::vector<float> unpackLevels(const QString &s)
{
    const QByteArray b = QByteArray::fromBase64(s.toLatin1());
    std::vector<float> v(static_cast<std::size_t>(b.size() / 2));
    for (std::size_t i = 0; i < v.size(); ++i) {
        const auto u = static_cast<quint16>(static_cast<quint8>(b[static_cast<qsizetype>(2 * i)]) |
                                            (static_cast<quint8>(b[static_cast<qsizetype>(2 * i + 1)]) << 8));
        const auto c = static_cast<qint16>(u);
        v[i] = c == -32768 ? std::numeric_limits<float>::quiet_NaN() : static_cast<float>(c) / 100.0f;
    }
    return v;
}
}  // namespace

QJsonObject toJson(const StoredLog &l)
{
    QJsonObject o;
    o[QStringLiteral("format")] = QString::fromLatin1(kFormat);
    o[QStringLiteral("version")] = kVersion;
    o[QStringLiteral("app")] = QStringLiteral("AudioProbe");
    o[QStringLiteral("name")] = l.name;
    o[QStringLiteral("device")] = l.device;
    o[QStringLiteral("start")] = QDateTime::fromMSecsSinceEpoch(l.log.startMs(), QTimeZone::UTC).toString(Qt::ISODateWithMs);
    o[QStringLiteral("intervalSeconds")] = l.log.intervalSeconds();
    o[QStringLiteral("blockSeconds")] = analysis::SplLog::kBlockSeconds;
    o[QStringLiteral("seconds")] = num(l.log.seconds(), 1);
    o[QStringLiteral("levelScale")] = QStringLiteral("dBFS; add offsetDb for dB SPL");
    o[QStringLiteral("weightings")] = QJsonArray{QStringLiteral("Z"), QStringLiteral("A"), QStringLiteral("C")};
    QJsonArray chans;
    for (std::size_t c = 0; c < l.log.channels().size(); ++c) {
        const auto &ch = l.log.channels()[c];
        QJsonObject j;
        j[QStringLiteral("name")] = QString::fromStdString(ch.name);
        j[QStringLiteral("mic")] = QString::fromStdString(ch.mic);
        j[QStringLiteral("calibration")] = QString::fromStdString(ch.calibration);
        j[QStringLiteral("offsetDb")] = num(ch.offsetDb, 3);
        j[QStringLiteral("fastA")] = packLevels(l.log.fastA(static_cast<int>(c)));
        chans.append(j);
    }
    o[QStringLiteral("channels")] = chans;
    QJsonArray rows;
    for (const auto &r : l.log.rows()) {
        QJsonObject j;
        j[QStringLiteral("t")] = QDateTime::fromMSecsSinceEpoch(r.startMs, QTimeZone::UTC).toString(Qt::ISODateWithMs);
        j[QStringLiteral("s")] = num(r.seconds, 1);
        QJsonArray vs;
        for (const auto &v : r.channels) {
            QJsonObject x;
            x[QStringLiteral("leq")] = weighted(v.leq);
            x[QStringLiteral("max")] = weighted(v.maxFast);
            x[QStringLiteral("min")] = weighted(v.minFast);
            x[QStringLiteral("peak")] = weighted(v.peak);
            if (v.overload)
                x[QStringLiteral("overload")] = true;
            vs.append(x);
        }
        j[QStringLiteral("v")] = vs;
        rows.append(j);
    }
    o[QStringLiteral("rows")] = rows;
    return o;
}

bool fromJson(const QJsonObject &o, StoredLog *out, QString *error)
{
    if (o.value(QStringLiteral("format")).toString() != QLatin1String(kFormat)) {
        if (error)
            *error = QStringLiteral("not a sound level log");
        return false;
    }
    if (o.value(QStringLiteral("version")).toInt() > kVersion) {
        if (error)
            *error = QStringLiteral("made by a newer version");
        return false;
    }
    out->name = o.value(QStringLiteral("name")).toString();
    out->device = o.value(QStringLiteral("device")).toString();
    const auto start = QDateTime::fromString(o.value(QStringLiteral("start")).toString(), Qt::ISODateWithMs);
    std::vector<analysis::SplLogChannel> chans;
    std::vector<std::vector<float>> fastA;
    for (const QJsonValue &v : o.value(QStringLiteral("channels")).toArray()) {
        const QJsonObject j = v.toObject();
        analysis::SplLogChannel c;
        c.name = j.value(QStringLiteral("name")).toString().toStdString();
        c.mic = j.value(QStringLiteral("mic")).toString().toStdString();
        c.calibration = j.value(QStringLiteral("calibration")).toString().toStdString();
        c.offsetDb = fromNum(j.value(QStringLiteral("offsetDb")));
        chans.push_back(c);
        fastA.push_back(unpackLevels(j.value(QStringLiteral("fastA")).toString()));
    }
    std::vector<analysis::SplLogRow> rows;
    for (const QJsonValue &v : o.value(QStringLiteral("rows")).toArray()) {
        const QJsonObject j = v.toObject();
        analysis::SplLogRow r;
        r.startMs = QDateTime::fromString(j.value(QStringLiteral("t")).toString(), Qt::ISODateWithMs).toMSecsSinceEpoch();
        r.seconds = j.value(QStringLiteral("s")).toDouble();
        for (const QJsonValue &x : j.value(QStringLiteral("v")).toArray()) {
            const QJsonObject k = x.toObject();
            analysis::SplLogValues lv;
            lv.leq = weighted(k.value(QStringLiteral("leq")));
            lv.maxFast = weighted(k.value(QStringLiteral("max")));
            lv.minFast = weighted(k.value(QStringLiteral("min")));
            lv.peak = weighted(k.value(QStringLiteral("peak")));
            lv.overload = k.value(QStringLiteral("overload")).toBool();
            r.channels.push_back(lv);
        }
        r.channels.resize(chans.size());
        rows.push_back(std::move(r));
    }
    out->log.restore(chans, o.value(QStringLiteral("intervalSeconds")).toInt(1),
                     start.isValid() ? start.toMSecsSinceEpoch() : 0, std::move(rows), std::move(fastA));
    return true;
}

bool write(const QString &path, const StoredLog &log, QString *error)
{
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    f.write(QJsonDocument(toJson(log)).toJson(QJsonDocument::Compact));
    if (!f.commit()) {
        if (error)
            *error = f.errorString();
        return false;
    }
    return true;
}

bool read(const QString &path, StoredLog *out, QString *error)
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
    out->id = QFileInfo(path).completeBaseName();
    return fromJson(doc.object(), out, error);
}

QString folder()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/logs");
    QDir().mkpath(dir);
    return dir;
}

QList<Entry> list()
{
    QList<Entry> out;
    const QDir dir(folder());
    for (const QFileInfo &fi :
         dir.entryInfoList({QStringLiteral("*.") + QLatin1String(kExtension)}, QDir::Files, QDir::Name | QDir::Reversed)) {
        QFile f(fi.absoluteFilePath());
        if (!f.open(QIODevice::ReadOnly))
            continue;
        const QJsonObject o = QJsonDocument::fromJson(f.readAll()).object();
        if (o.value(QStringLiteral("format")).toString() != QLatin1String(kFormat))
            continue;
        Entry e;
        e.id = fi.completeBaseName();
        e.path = fi.absoluteFilePath();
        e.name = o.value(QStringLiteral("name")).toString();
        e.start = QDateTime::fromString(o.value(QStringLiteral("start")).toString(), Qt::ISODateWithMs);
        e.seconds = o.value(QStringLiteral("seconds")).toDouble();
        out.append(e);
    }
    return out;
}

bool writeCsv(const QString &path, const StoredLog &l, QString *error)
{
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    QTextStream out(&f);
    out.setEncoding(QStringConverter::Utf8);
    out << "\xEF\xBB\xBF";  // byte order mark: spreadsheets then read UTF-8 names correctly
    const auto &chans = l.log.channels();
    auto unit = [&](std::size_t c) {
        return std::isfinite(chans[c].offsetDb) ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
    };
    out << "# AudioProbe sound level log\n";
    out << "# start," << QDateTime::fromMSecsSinceEpoch(l.log.startMs()).toString(Qt::ISODate) << "\n";
    out << "# interval (s)," << l.log.intervalSeconds() << "\n";
    for (std::size_t c = 0; c < chans.size(); ++c)
        out << "# " << QString::fromStdString(chans[c].name) << "," << QString::fromStdString(chans[c].mic) << ","
            << QString::fromStdString(chans[c].calibration) << "," << unit(c) << "\n";
    out << "time,seconds";
    for (std::size_t c = 0; c < chans.size(); ++c) {
        const QString n = QString::fromStdString(chans[c].name);
        for (const char *what : {"eq", "Fmax", "Fmin", "peak"})
            for (int w = 0; w < kLogWeightings; ++w)
                out << "," << n << " L" << kWeightName[w] << what << " (" << unit(c) << ")";
        out << "," << n << " overload";
    }
    out << "\n";
    auto cell = [](double v, double off) {
        return std::isfinite(v) ? QString::number(v + (std::isfinite(off) ? off : 0.0), 'f', 1) : QString();
    };
    for (const auto &r : l.log.rows()) {
        out << QDateTime::fromMSecsSinceEpoch(r.startMs).toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")) << ","
            << QString::number(r.seconds, 'f', 1);
        for (std::size_t c = 0; c < chans.size() && c < r.channels.size(); ++c) {
            const auto &v = r.channels[c];
            const double off = chans[c].offsetDb;
            for (const auto *arr : {&v.leq, &v.maxFast, &v.minFast, &v.peak})
                for (double x : *arr)
                    out << "," << cell(x, off);
            out << "," << (v.overload ? 1 : 0);
        }
        out << "\n";
    }
    out.flush();
    if (!f.commit()) {
        if (error)
            *error = f.errorString();
        return false;
    }
    return true;
}

}  // namespace ap::app::logfile
