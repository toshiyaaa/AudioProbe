// SPDX-License-Identifier: GPL-3.0-only
#include "app/TraceTools.h"

#include "app/MicProfile.h"
#include "dsp/OctaveBands.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QSaveFile>
#include <QTextStream>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace ap::app::tracetools {

namespace {

QString tr(const char *s, int n = -1) { return QCoreApplication::translate("ap::app::tracetools", s, nullptr, n); }

// Complex value of a trace at frequency f (linear interpolation between bins).
std::complex<double> hAt(const StoredTrace &t, double f, double *coherence)
{
    const double x = f / t.binHz;
    const auto n = t.h.size();
    if (n == 0) {
        *coherence = 0;
        return 0;
    }
    if (x <= 0) {
        *coherence = t.coherence.empty() ? 1.0 : t.coherence[0];
        return t.h[0];
    }
    const auto i = static_cast<std::size_t>(x);
    if (i + 1 >= n) {
        *coherence = t.coherence.empty() ? 1.0 : t.coherence[n - 1];
        return t.h[n - 1];
    }
    const double a = x - static_cast<double>(i);
    *coherence = t.coherence.size() == n ? t.coherence[i] * (1 - a) + t.coherence[i + 1] * a : 1.0;
    return t.h[i] * (1 - a) + t.h[i + 1] * a;
}

StoredTrace sameShape(const StoredTrace &like)
{
    StoredTrace t;
    t.binHz = like.binHz;
    t.sampleRate = like.sampleRate;
    t.fftSize = like.fftSize;
    t.h.assign(like.h.size(), 0);
    t.coherence.assign(like.h.size(), 0);
    t.measured = QDateTime::currentDateTime();
    t.visible = true;
    return t;
}

}  // namespace

bool exportTrace(const QString &path, const StoredTrace &t, bool csv, QString *error)
{
    QString out;
    QTextStream s(&out);
    s.setRealNumberNotation(QTextStream::FixedNotation);
    if (csv) {
        s << "Frequency (Hz),Magnitude (dB),Phase (degrees),Coherence\n";
    } else {
        s << "* " << t.name << "\n";
        s << "* " << t.measured.toString(Qt::ISODate) << "\n";
        if (!t.micProfile.isEmpty())
            s << "* Microphone: " << t.micProfile << (t.micCalibration.isEmpty() ? QString() : QStringLiteral(" (") + t.micCalibration + QLatin1Char(')')) << "\n";
        s << "* Frequency (Hz)\tMagnitude (dB)\tPhase (degrees)\n";
    }
    const QChar sep = csv ? QLatin1Char(',') : QLatin1Char('\t');
    for (std::size_t k = 1; k < t.h.size(); ++k) {
        const double f = t.binHz * static_cast<double>(k);
        const double db = 20.0 * std::log10(std::max(std::abs(t.h[k]), 1e-12));
        const double deg = std::arg(t.h[k]) * 180.0 / std::numbers::pi;
        s.setRealNumberPrecision(3);
        s << f << sep;
        s.setRealNumberPrecision(3);
        s << db << sep << deg;
        if (csv) {
            s.setRealNumberPrecision(4);
            s << sep << (k < t.coherence.size() ? t.coherence[k] : 1.0);
        }
        s << "\n";
    }
    s.flush();
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(out.toUtf8()) < 0 || !file.commit()) {
        if (error)
            *error = file.errorString();
        return false;
    }
    return true;
}

bool importTrace(const QString &path, StoredTrace *out, QString *error)
{
    CalibrationText text;
    if (!readCalibrationFile(path, &text, error))
        return false;
    const auto pts = text.points(text.frequencyColumn, text.dbColumn, text.phaseColumn);
    if (pts.size() < 2) {
        if (error)
            *error = tr("No frequency and level columns were found.");
        return false;
    }
    const bool phase = text.phaseColumn >= 0;
    // Evenly spaced bins (48 kHz, 32768 points).
    StoredTrace t;
    t.sampleRate = 48000.0;
    t.fftSize = 32768;
    t.binHz = t.sampleRate / t.fftSize;
    const std::size_t bins = static_cast<std::size_t>(t.fftSize / 2 + 1);
    t.h.resize(bins);
    t.coherence.assign(bins, 1.0);
    // Unwrapped phase for the interpolation.
    std::vector<double> ph(pts.size());
    for (std::size_t i = 0; i < pts.size(); ++i) {
        ph[i] = pts[i].phaseDeg;
        if (i > 0)
            while (ph[i] - ph[i - 1] > 180.0)
                ph[i] -= 360.0;
        if (i > 0)
            while (ph[i] - ph[i - 1] < -180.0)
                ph[i] += 360.0;
    }
    std::size_t j = 0;
    for (std::size_t k = 0; k < bins; ++k) {
        const double f = std::max(t.binHz * static_cast<double>(k), pts.front().hz);
        while (j + 2 < pts.size() && pts[j + 1].hz < f)
            ++j;
        double db, deg;
        if (f >= pts.back().hz) {
            db = pts.back().db;
            deg = ph.back();
        } else {
            const double a = std::clamp(std::log(f / pts[j].hz) / std::log(pts[j + 1].hz / pts[j].hz), 0.0, 1.0);
            db = pts[j].db * (1 - a) + pts[j + 1].db * a;
            deg = ph[j] * (1 - a) + ph[j + 1] * a;
        }
        t.h[k] = std::polar(std::pow(10.0, db / 20.0), phase ? deg * std::numbers::pi / 180.0 : 0.0);
    }
    const QFileInfo info(path);
    t.name = info.completeBaseName();
    t.measured = info.lastModified();
    t.device = tr("Imported from %1").arg(info.fileName());
    t.visible = true;
    *out = std::move(t);
    return true;
}

StoredTrace average(const QList<StoredTrace> &traces)
{
    if (traces.isEmpty())
        return {};
    StoredTrace out = sameShape(traces.first());
    for (std::size_t k = 0; k < out.h.size(); ++k) {
        const double f = out.binHz * static_cast<double>(k);
        double db = 0, coh = 0;
        std::complex<double> dir = 0;
        for (const StoredTrace &t : traces) {
            double c;
            const std::complex<double> v = hAt(t, f, &c);
            const double m = std::abs(v);
            db += 20.0 * std::log10(std::max(m, 1e-12));
            if (m > 0)
                dir += v / m;
            coh += c;
        }
        const double n = static_cast<double>(traces.size());
        out.h[k] = std::polar(std::pow(10.0, db / n / 20.0), std::arg(dir));
        out.coherence[k] = coh / n;
    }
    out.name = tr("Average of %n trace(s)", static_cast<int>(traces.size()));
    QStringList names;
    for (const StoredTrace &t : traces)
        names << t.name;
    out.device = names.join(QStringLiteral(" + "));
    return out;
}

std::vector<BandValue> bandValues(const StoredTrace &t, int fraction)
{
    std::vector<BandValue> out;
    if (t.h.size() < 2 || t.binHz <= 0)
        return out;
    const double top = std::min(20000.0, t.binHz * static_cast<double>(t.h.size() - 1));
    for (const dsp::Band &b : dsp::makeBands(fraction, 20.0, top)) {
        BandValue v;
        v.centerHz = b.centerHz;
        double power = 0, coh = 0;
        std::complex<double> sum = 0;
        int n = 0;
        const auto k0 = static_cast<std::size_t>(std::ceil(b.lowHz / t.binHz));
        for (std::size_t k = std::max<std::size_t>(k0, 1); k < t.h.size() && t.binHz * static_cast<double>(k) < b.highHz; ++k) {
            power += std::norm(t.h[k]);
            sum += t.h[k];
            coh += k < t.coherence.size() ? t.coherence[k] : 1.0;
            ++n;
        }
        if (n == 0) {  // narrower than one bin: the value at the centre
            double c;
            const std::complex<double> h = hAt(t, b.centerHz, &c);
            power = std::norm(h);
            sum = h;
            coh = c;
            n = 1;
        }
        v.db = 10.0 * std::log10(std::max(power / n, 1e-24));
        v.deg = std::arg(sum) * 180.0 / std::numbers::pi;
        v.coherence = coh / n;
        out.push_back(v);
    }
    return out;
}

StoredTrace difference(const StoredTrace &a, const StoredTrace &b)
{
    StoredTrace out = sameShape(a);
    for (std::size_t k = 0; k < out.h.size(); ++k) {
        const double f = out.binHz * static_cast<double>(k);
        double cb;
        const std::complex<double> vb = hAt(b, f, &cb);
        const double ca = k < a.coherence.size() ? a.coherence[k] : 1.0;
        out.h[k] = std::abs(vb) > 1e-12 ? a.h[k] / vb : std::complex<double>(0);
        out.coherence[k] = std::min(ca, cb);
    }
    out.name = a.name + QStringLiteral(" − ") + b.name;
    out.device = out.name;
    return out;
}

}  // namespace ap::app::tracetools
