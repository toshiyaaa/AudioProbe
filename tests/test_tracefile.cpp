// SPDX-License-Identifier: GPL-3.0-only
// Trace files: the version 1 sample always opens, and saving keeps unknown
// fields.
#include "check.h"
#include "app/TraceFile.h"

#include <QCoreApplication>
#include <QTemporaryDir>

#include <cmath>

using namespace ap::app;

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    const QString sample = QStringLiteral(AUDIOPROBE_FIXTURES "/trace_v1.aptrace");

    StoredTrace t;
    QString error;
    CHECK(tracefile::read(sample, &t, &error));
    CHECK(t.name == QStringLiteral("Main L, seat 12"));
    CHECK(t.color == QColor(0xa7, 0x8b, 0xfa));
    CHECK(t.mic == QStringLiteral("In 1") && t.reference == QStringLiteral("In 2"));
    CHECK_NEAR(t.sampleRate, 48000.0, 1e-9);
    CHECK(t.fftSize == 8 && t.averageFrames == 24);
    CHECK_NEAR(t.delayMs, 3.25, 1e-9);
    CHECK_NEAR(t.binHz, 6000.0, 1e-9);
    CHECK(t.h.size() == 5 && t.coherence.size() == 5);
    CHECK_NEAR(std::abs(t.h[0]), 0.5, 1e-4);
    CHECK_NEAR(std::arg(t.h[1]) * 57.29577951308232, 90.0, 1e-6);
    CHECK_NEAR(20 * std::log10(std::abs(t.h[3])), -12.0, 1e-6);
    CHECK_NEAR(t.coherence[2], 0.5, 1e-9);

    // Save, read again: same data, unknown field kept.
    QTemporaryDir dir;
    const QString copy = dir.filePath(QStringLiteral("copy.aptrace"));
    CHECK(tracefile::write(copy, t, &error));
    StoredTrace u;
    CHECK(tracefile::read(copy, &u, &error));
    CHECK(u.name == t.name && u.h.size() == t.h.size());
    for (std::size_t k = 0; k < t.h.size(); ++k) {
        CHECK_NEAR(std::abs(u.h[k] - t.h[k]), 0.0, 1e-3);
        CHECK_NEAR(u.coherence[k], t.coherence[k], 1e-4);
    }
    CHECK(u.original.value(QStringLiteral("futureField")).toObject().value(QStringLiteral("kept")).toBool());

    // Not a trace: refused.
    CHECK(!tracefile::fromJson(QJsonObject{{QStringLiteral("format"), QStringLiteral("other")}}, &u, &error));

    // Library: add, rename, remove.
    TraceLibrary lib(dir.filePath(QStringLiteral("lib")));
    lib.load();
    CHECK(lib.traces().isEmpty());
    StoredTrace n = t;
    n.id.clear();
    n.original = {};
    CHECK(lib.add(n));
    CHECK(lib.traces().size() == 1);
    const QString id = lib.traces().front().id;
    lib.rename(id, QStringLiteral("Renamed"));
    TraceLibrary again(dir.filePath(QStringLiteral("lib")));
    again.load();
    CHECK(again.traces().size() == 1 && again.traces().front().name == QStringLiteral("Renamed"));
    again.remove(id);
    TraceLibrary empty(dir.filePath(QStringLiteral("lib")));
    empty.load();
    CHECK(empty.traces().isEmpty());

    return testResult("test_tracefile");
}
