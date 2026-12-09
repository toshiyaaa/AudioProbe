// SPDX-License-Identifier: GPL-3.0-only
#include "app/MicProfile.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUuid>

#include <algorithm>
#include <map>

namespace ap::app {

QString calibrationName(MicCalibration c)
{
    switch (c) {
    case MicCalibration::Maker: return QCoreApplication::translate("ap::app::MicProfile", "Maker calibration");
    case MicCalibration::Comparison: return QCoreApplication::translate("ap::app::MicProfile", "Comparison calibration");
    case MicCalibration::Relative: return QCoreApplication::translate("ap::app::MicProfile", "Relative calibration");
    case MicCalibration::Typical: return QCoreApplication::translate("ap::app::MicProfile", "Typical response (guide)");
    case MicCalibration::Datasheet: return QCoreApplication::translate("ap::app::MicProfile", "Traced from the data sheet (guide)");
    case MicCalibration::Specification: return QCoreApplication::translate("ap::app::MicProfile", "From the specifications (rough)");
    case MicCalibration::None:
    default: return QCoreApplication::translate("ap::app::MicProfile", "No correction");
    }
}

QString calibrationKey(MicCalibration c)
{
    switch (c) {
    case MicCalibration::Maker: return QStringLiteral("maker");
    case MicCalibration::Comparison: return QStringLiteral("comparison");
    case MicCalibration::Relative: return QStringLiteral("relative");
    case MicCalibration::Typical: return QStringLiteral("typical");
    case MicCalibration::Datasheet: return QStringLiteral("datasheet");
    case MicCalibration::Specification: return QStringLiteral("specification");
    case MicCalibration::None:
    default: return QStringLiteral("none");
    }
}

MicCalibration calibrationFromKey(const QString &key)
{
    for (MicCalibration c : {MicCalibration::Maker, MicCalibration::Comparison, MicCalibration::Relative,
                             MicCalibration::Typical, MicCalibration::Datasheet, MicCalibration::Specification})
        if (calibrationKey(c) == key)
            return c;
    return MicCalibration::None;
}

std::vector<dsp::CorrectionPoint> responseFromSpec(const MicSpec &spec)
{
    std::vector<dsp::CorrectionPoint> out;
    const double tol = std::isfinite(spec.toleranceDb) && spec.toleranceDb > 0.05 ? spec.toleranceDb : 3.0;
    // Second-order Butterworth: |H|^2 = 1 / (1 + (fc/f)^4) (high-pass). It is
    // -tol at the end of the range when fc = f_end * (10^(tol/10) - 1)^(1/4).
    const double k = std::pow(std::pow(10.0, tol / 10.0) - 1.0, 0.25);
    const double fcLow = std::isfinite(spec.lowHz) && spec.lowHz > 0 ? spec.lowHz * k : NAN;
    const double fcHigh = std::isfinite(spec.highHz) && spec.highHz > 0 ? spec.highHz / k : NAN;
    for (int i = 0; ; ++i) {
        const double f = 10.0 * std::pow(2.0, i / 12.0);
        if (f > 24000.0)
            break;
        double db = 0.0;
        if (std::isfinite(fcLow))
            db += -10.0 * std::log10(1.0 + std::pow(fcLow / f, 4.0));
        if (std::isfinite(fcHigh))
            db += -10.0 * std::log10(1.0 + std::pow(f / fcHigh, 4.0));
        if (std::isfinite(spec.presenceHz) && std::isfinite(spec.presenceDb) && spec.presenceHz > 0) {
            // A broad bell, about one and a half octaves wide.
            const double octaves = std::log2(f / spec.presenceHz);
            db += spec.presenceDb * std::exp(-0.5 * std::pow(octaves / 0.65, 2.0));
        }
        out.push_back({f, std::round(db * 100.0) / 100.0, NAN});
    }
    return out;
}

namespace micfile {
namespace {
double rounded(double v, double step)
{
    return std::round(v / step) * step;
}
}  // namespace

QJsonObject toJson(const MicProfile &m)
{
    QJsonObject o = m.original;
    o[QStringLiteral("format")] = QLatin1String(kFormat);
    o[QStringLiteral("version")] = kVersion;
    o[QStringLiteral("app")] = QStringLiteral("AudioProbe ") + QCoreApplication::applicationVersion();
    o[QStringLiteral("saved")] = QDateTime::currentDateTimeUtc().toString(Qt::ISODate);
    o[QStringLiteral("name")] = m.name;
    o[QStringLiteral("maker")] = m.maker;
    o[QStringLiteral("model")] = m.model;
    o[QStringLiteral("serial")] = m.serial;
    if (std::isfinite(m.sensitivityMvPerPa))
        o[QStringLiteral("sensitivityMvPerPa")] = rounded(m.sensitivityMvPerPa, 0.0001);
    else
        o.remove(QStringLiteral("sensitivityMvPerPa"));
    QJsonObject c = o.value(QStringLiteral("calibration")).toObject();
    c[QStringLiteral("method")] = calibrationKey(m.calibration);
    if (m.calibrated.isValid())
        c[QStringLiteral("date")] = m.calibrated.toString(Qt::ISODate);
    else
        c.remove(QStringLiteral("date"));
    c[QStringLiteral("source")] = m.source;
    o[QStringLiteral("calibration")] = c;
    o[QStringLiteral("notes")] = m.notes;
    {
        QJsonObject sp = o.value(QStringLiteral("specification")).toObject();
        auto num = [&sp](const char *key, double v) {
            if (std::isfinite(v))
                sp[QLatin1String(key)] = v;
            else
                sp.remove(QLatin1String(key));
        };
        sp[QStringLiteral("type")] = m.spec.type;
        sp[QStringLiteral("pattern")] = m.spec.pattern;
        num("lowHz", m.spec.lowHz);
        num("highHz", m.spec.highHz);
        num("toleranceDb", m.spec.toleranceDb);
        num("presenceHz", m.spec.presenceHz);
        num("presenceDb", m.spec.presenceDb);
        o[QStringLiteral("specification")] = sp;
    }

    QJsonArray hz, db, ph;
    bool phase = !m.response.empty();
    for (const auto &p : m.response) {
        hz.append(rounded(p.hz, 0.001));
        db.append(rounded(p.db, 0.001));
        phase = phase && std::isfinite(p.phaseDeg);
    }
    QJsonObject r;
    r[QStringLiteral("frequencyHz")] = hz;
    r[QStringLiteral("db")] = db;
    if (phase) {
        for (const auto &p : m.response)
            ph.append(rounded(p.phaseDeg, 0.01));
        r[QStringLiteral("phaseDeg")] = ph;
    }
    o[QStringLiteral("response")] = r;
    return o;
}

bool fromJson(const QJsonObject &o, MicProfile *out, QString *error)
{
    auto fail = [error](const QString &why) {
        if (error)
            *error = why;
        return false;
    };
    if (o.value(QStringLiteral("format")).toString() != QLatin1String(kFormat))
        return fail(QStringLiteral("not an AudioProbe microphone file"));
    if (o.value(QStringLiteral("version")).toInt(0) < 1)
        return fail(QStringLiteral("unknown version"));
    // Version 1 is the only version so far. Later versions convert here.

    MicProfile m;
    m.original = o;
    m.name = o.value(QStringLiteral("name")).toString();
    m.maker = o.value(QStringLiteral("maker")).toString();
    m.model = o.value(QStringLiteral("model")).toString();
    m.serial = o.value(QStringLiteral("serial")).toString();
    const QJsonValue s = o.value(QStringLiteral("sensitivityMvPerPa"));
    m.sensitivityMvPerPa = s.isDouble() ? s.toDouble() : NAN;
    const QJsonObject c = o.value(QStringLiteral("calibration")).toObject();
    m.calibration = calibrationFromKey(c.value(QStringLiteral("method")).toString());
    m.calibrated = QDate::fromString(c.value(QStringLiteral("date")).toString(), Qt::ISODate);
    m.source = c.value(QStringLiteral("source")).toString();
    m.notes = o.value(QStringLiteral("notes")).toString();
    {
        const QJsonObject sp = o.value(QStringLiteral("specification")).toObject();
        auto num = [&sp](const char *key) {
            const QJsonValue v = sp.value(QLatin1String(key));
            return v.isDouble() ? v.toDouble() : NAN;
        };
        m.spec.type = sp.value(QStringLiteral("type")).toString();
        m.spec.pattern = sp.value(QStringLiteral("pattern")).toString();
        m.spec.lowHz = num("lowHz");
        m.spec.highHz = num("highHz");
        m.spec.toleranceDb = num("toleranceDb");
        m.spec.presenceHz = num("presenceHz");
        m.spec.presenceDb = num("presenceDb");
    }
    const QJsonObject r = o.value(QStringLiteral("response")).toObject();
    const QJsonArray hz = r.value(QStringLiteral("frequencyHz")).toArray();
    const QJsonArray db = r.value(QStringLiteral("db")).toArray();
    const QJsonArray ph = r.value(QStringLiteral("phaseDeg")).toArray();
    const qsizetype n = std::min(hz.size(), db.size());
    for (qsizetype i = 0; i < n; ++i)
        m.response.push_back({hz[i].toDouble(), db[i].toDouble(), i < ph.size() ? ph[i].toDouble() : NAN});
    m.response = dsp::MicCorrection(m.response).points();  // sorted, invalid points dropped
    if (m.name.isEmpty())
        m.name = (m.maker + QLatin1Char(' ') + m.model).trimmed();
    *out = std::move(m);
    return true;
}

bool write(const QString &path, const MicProfile &mic, QString *error)
{
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    f.write(QJsonDocument(toJson(mic)).toJson(QJsonDocument::Indented));
    if (!f.commit()) {
        if (error)
            *error = f.errorString();
        return false;
    }
    return true;
}

bool read(const QString &path, MicProfile *out, QString *error)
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
}  // namespace micfile

// ------------------------------------------------------------- calibration text

std::vector<dsp::CorrectionPoint> CalibrationText::points(int fc, int dc, int pc) const
{
    std::vector<dsp::CorrectionPoint> out;
    for (const auto &r : rows) {
        const int n = static_cast<int>(r.size());
        if (fc < 0 || dc < 0 || fc >= n || dc >= n)
            continue;
        out.push_back({r[fc], r[dc], (pc >= 0 && pc < n) ? r[pc] : NAN});
    }
    return dsp::MicCorrection(out).points();
}

CalibrationText parseCalibrationText(const QString &text)
{
    CalibrationText out;
    static const QRegularExpression mvPerPa(QStringLiteral("(-?\\d+(?:[.,]\\d+)?)\\s*mV\\s*/\\s*Pa"),
                                            QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression dbvPerPa(QStringLiteral("(-?\\d+(?:[.,]\\d+)?)\\s*dBV\\s*(?:/\\s*Pa|re\\s*1\\s*V\\s*/\\s*Pa)?"),
                                             QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression spaces(QStringLiteral("[\\s]+"));
    static const QRegularExpression commaSep(QStringLiteral("[\\s,]+"));
    static const QRegularExpression semiSep(QStringLiteral("[\\s;]+"));

    std::map<int, int> columnCounts;
    const QStringList lines = text.split(QRegularExpression(QStringLiteral("\\r\\n|\\r|\\n")));
    for (QString line : lines) {
        line = line.trimmed();
        if (line.startsWith(QChar(0xfeff)))
            line.remove(0, 1);
        if (line.isEmpty())
            continue;
        const bool comment = line.startsWith(QLatin1Char('*')) || line.startsWith(QLatin1Char('#')) ||
                             line.startsWith(QLatin1Char(';')) || line.startsWith(QLatin1String("//")) ||
                             line.startsWith(QLatin1Char('"'));
        // Sensitivity in a header or comment line.
        if (!std::isfinite(out.sensitivityMvPerPa)) {
            auto num = [](QString s) { return s.replace(QLatin1Char(','), QLatin1Char('.')).toDouble(); };
            if (const auto m = mvPerPa.match(line); m.hasMatch())
                out.sensitivityMvPerPa = std::abs(num(m.captured(1)));
            else if (const auto d = dbvPerPa.match(line); d.hasMatch() && line.contains(QLatin1String("sens"), Qt::CaseInsensitive))
                out.sensitivityMvPerPa = 1000.0 * std::pow(10.0, num(d.captured(1)) / 20.0);
        }
        if (comment) {
            ++out.skippedLines;
            continue;
        }
        // Separators: with semicolons or tabs, a comma is a decimal comma.
        QStringList parts;
        if (line.contains(QLatin1Char(';')) || line.contains(QLatin1Char('\t'))) {
            QString l = line;
            parts = l.replace(QLatin1Char(','), QLatin1Char('.')).split(semiSep, Qt::SkipEmptyParts);
        } else {
            parts = line.split(commaSep, Qt::SkipEmptyParts);
        }
        std::vector<double> row;
        bool ok = !parts.isEmpty();
        for (const QString &p : parts) {
            bool good = false;
            const double v = p.toDouble(&good);
            if (!good || !std::isfinite(v)) {
                ok = false;
                break;
            }
            row.push_back(v);
        }
        if (!ok || row.size() < 2) {
            ++out.skippedLines;
            continue;
        }
        ++columnCounts[static_cast<int>(row.size())];
        out.rows.push_back(std::move(row));
    }
    int best = 0;
    for (const auto &[cols, count] : columnCounts)
        if (count > best) {
            best = count;
            out.columns = cols;
        }
    // Guess the columns: frequency = the first column that rises through the
    // file and stays in the audio range; dB = the next one; phase = the one
    // after that, if its values look like degrees.
    auto column = [&](int c) {
        std::vector<double> v;
        for (const auto &r : out.rows)
            if (c < static_cast<int>(r.size()))
                v.push_back(r[c]);
        return v;
    };
    for (int c = 0; c < out.columns; ++c) {
        const auto v = column(c);
        if (v.size() >= 2 && v.front() > 0.0 && v.back() <= 200000.0 && v.back() > v.front() * 4.0 &&
            std::is_sorted(v.begin(), v.end())) {
            out.frequencyColumn = c;
            break;
        }
    }
    out.dbColumn = out.frequencyColumn + 1 < out.columns ? out.frequencyColumn + 1 : (out.frequencyColumn == 0 ? 1 : 0);
    out.phaseColumn = -1;
    if (out.dbColumn + 1 < out.columns && out.dbColumn + 1 != out.frequencyColumn) {
        const auto v = column(out.dbColumn + 1);
        const bool degrees = std::all_of(v.begin(), v.end(), [](double x) { return std::abs(x) <= 360.0; });
        if (degrees)
            out.phaseColumn = out.dbColumn + 1;
    }
    return out;
}

bool readCalibrationFile(const QString &path, CalibrationText *out, QString *error)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    const QByteArray bytes = f.readAll();
    QString text = QString::fromUtf8(bytes);
    if (text.contains(QChar::ReplacementCharacter))
        text = QString::fromLatin1(bytes);  // older files are often Latin-1
    *out = parseCalibrationText(text);
    if (out->rows.size() < 2) {
        if (error)
            *error = QCoreApplication::translate("ap::app::MicProfile",
                                                 "No lines with numbers (frequency and dB) were found in the file.");
        return false;
    }
    return true;
}

// ------------------------------------------------------------------- MicLibrary

MicLibrary::MicLibrary(QObject *parent)
    : MicLibrary(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/mics"), parent)
{
}

MicLibrary::MicLibrary(const QString &folder, QObject *parent) : QObject(parent), folder_(folder)
{
}

QString MicLibrary::pathFor(const QString &id) const
{
    return folder_ + QLatin1Char('/') + id + QLatin1Char('.') + QLatin1String(micfile::kExtension);
}

const MicProfile *MicLibrary::find(const QString &id) const
{
    if (id.isEmpty())
        return nullptr;
    for (const MicProfile &m : mics_)
        if (m.id == id)
            return &m;
    return nullptr;
}

void MicLibrary::load()
{
    mics_.clear();
    const QDir dir(folder_);
    const QStringList files =
        dir.entryList({QStringLiteral("*.") + QLatin1String(micfile::kExtension)}, QDir::Files, QDir::Name);
    for (const QString &name : files) {
        MicProfile m;
        if (micfile::read(dir.filePath(name), &m, nullptr)) {
            m.id = QFileInfo(name).completeBaseName();
            mics_.append(std::move(m));
        }
    }
    std::stable_sort(mics_.begin(), mics_.end(), [](const MicProfile &a, const MicProfile &b) {
        return QString::localeAwareCompare(a.name, b.name) < 0;
    });
    emit changed();
}

QString MicLibrary::save(MicProfile mic, QString *error)
{
    if (mic.id.isEmpty())
        mic.id = QUuid::createUuid().toString(QUuid::Id128);
    QDir().mkpath(folder_);
    if (!micfile::write(pathFor(mic.id), mic, error))
        return QString();
    const QString id = mic.id;
    bool replaced = false;
    for (MicProfile &m : mics_)
        if (m.id == id) {
            m = mic;
            replaced = true;
        }
    if (!replaced)
        mics_.append(std::move(mic));
    std::stable_sort(mics_.begin(), mics_.end(), [](const MicProfile &a, const MicProfile &b) {
        return QString::localeAwareCompare(a.name, b.name) < 0;
    });
    emit changed();
    return id;
}

void MicLibrary::remove(const QString &id)
{
    for (int i = 0; i < mics_.size(); ++i)
        if (mics_[i].id == id) {
            QFile::remove(pathFor(id));
            mics_.removeAt(i);
            emit changed();
            return;
        }
}

}  // namespace ap::app
