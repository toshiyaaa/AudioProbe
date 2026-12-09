// SPDX-License-Identifier: GPL-3.0-only
// Trace export and import, average and difference.
#include "check.h"
#include "app/TraceTools.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>

#include <cmath>
#include <numbers>

using namespace ap::app;

namespace {

// A trace with a level of `db` and a phase of `deg` at every frequency, or a
// slope of `perOctave` dB around 1 kHz.
StoredTrace flat(double db, double deg, double perOctave = 0)
{
    StoredTrace t;
    t.name = QStringLiteral("t");
    t.sampleRate = 48000;
    t.fftSize = 8192;
    t.binHz = 48000.0 / 8192;
    t.h.resize(4097);
    t.coherence.assign(4097, 0.9);
    for (std::size_t k = 0; k < t.h.size(); ++k) {
        const double f = std::max(t.binHz * static_cast<double>(k), 1.0);
        const double level = db + perOctave * std::log2(f / 1000.0);
        t.h[k] = std::polar(std::pow(10.0, level / 20.0), deg * std::numbers::pi / 180.0);
    }
    return t;
}

double dbAt(const StoredTrace &t, double f)
{
    const auto k = static_cast<std::size_t>(std::lround(f / t.binHz));
    return 20.0 * std::log10(std::abs(t.h[k]));
}

double degAt(const StoredTrace &t, double f)
{
    const auto k = static_cast<std::size_t>(std::lround(f / t.binHz));
    return std::arg(t.h[k]) * 180.0 / std::numbers::pi;
}

void exportAndImport()
{
    QTemporaryDir dir;
    const StoredTrace t = flat(-6.0, 45.0, 3.0);
    for (const bool csv : {true, false}) {
        const QString path = dir.filePath(csv ? QStringLiteral("a.csv") : QStringLiteral("a.txt"));
        QString error;
        CHECK(tracetools::exportTrace(path, t, csv, &error));
        StoredTrace back;
        CHECK(tracetools::importTrace(path, &back, &error));
        for (double f : {100.0, 1000.0, 8000.0}) {
            CHECK_NEAR(dbAt(back, f), dbAt(t, f), 0.05);
            CHECK_NEAR(degAt(back, f), 45.0, 0.5);
        }
        CHECK(back.name == QStringLiteral("a"));
    }
}

void importWithoutPhase()
{
    QTemporaryDir dir;
    const QString path = dir.filePath(QStringLiteral("b.txt"));
    QFile f(path);
    CHECK(f.open(QIODevice::WriteOnly));
    f.write("Freq dB\n20 0\n1000 6\n20000 0\n");
    f.close();
    StoredTrace t;
    QString error;
    CHECK(tracetools::importTrace(path, &t, &error));
    CHECK_NEAR(dbAt(t, 1000.0), 6.0, 0.05);
    // Interpolated on a logarithmic frequency axis.
    CHECK_NEAR(dbAt(t, std::sqrt(20.0 * 1000.0)), 3.0, 0.1);
    CHECK_NEAR(degAt(t, 1000.0), 0.0, 1e-9);
}

void averageAndDifference()
{
    const StoredTrace a = flat(0.0, 30.0), b = flat(-6.0, 10.0);
    const StoredTrace avg = tracetools::average({a, b});
    CHECK_NEAR(dbAt(avg, 1000.0), -3.0, 1e-6);
    CHECK_NEAR(degAt(avg, 1000.0), 20.0, 1e-6);
    CHECK_NEAR(avg.coherence[100], 0.9, 1e-9);
    const StoredTrace d = tracetools::difference(a, b);
    CHECK_NEAR(dbAt(d, 1000.0), 6.0, 1e-6);
    CHECK_NEAR(degAt(d, 1000.0), 20.0, 1e-6);
    // Different bins are resampled.
    StoredTrace c = flat(-6.0, 10.0);
    c.binHz *= 2;
    c.fftSize /= 2;
    c.h.resize(2049);
    c.coherence.resize(2049);
    CHECK_NEAR(dbAt(tracetools::difference(a, c), 1000.0), 6.0, 0.01);
}

void bands()
{
    const auto v = tracetools::bandValues(flat(-6.0, 45.0), 3);
    CHECK(v.size() >= 30);
    for (const auto &b : v) {
        CHECK_NEAR(b.db, -6.0, 1e-6);
        CHECK_NEAR(b.deg, 45.0, 1e-6);
        CHECK_NEAR(b.coherence, 0.9, 1e-9);
    }
    // A slope of 3 dB per octave: about -3 dB one octave below 1 kHz.
    const auto o = tracetools::bandValues(flat(0.0, 0.0, 3.0), 1);
    for (const auto &b : o)
        if (std::abs(b.centerHz - 500.0) < 20)
            CHECK_NEAR(b.db, -3.0, 0.3);
}

}  // namespace

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    exportAndImport();
    importWithoutPhase();
    averageAndDifference();
    bands();
    return testResult("test_tracetools");
}
