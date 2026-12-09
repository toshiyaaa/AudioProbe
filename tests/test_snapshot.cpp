// SPDX-License-Identifier: GPL-3.0-only
// Snapshots: saving and opening keep every value; comparing (overlay,
// difference, A/B) gives the expected traces.
#include "check.h"
#include "app/Report.h"
#include "app/Snapshot.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QTemporaryDir>

#include <cmath>

using namespace ap::app;

namespace {
SpectrumView::Trace line(const QString &name, std::vector<float> hz, std::vector<float> db)
{
    SpectrumView::Trace t;
    t.name = name;
    t.color = QColor(0x2d, 0xd4, 0xbf);
    t.points = true;
    t.hz = std::move(hz);
    t.db = std::move(db);
    return t;
}
}  // namespace

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTemporaryDir dir;
    CHECK(dir.isValid());

    // ---- Saving and opening
    {
        SnapshotStore store(dir.path());
        CHECK(store.snapshots().isEmpty());
        CHECK(store.nextName() == QStringLiteral("Snapshot 1"));
        Snapshot s;
        s.name = store.nextName();
        s.taken = QDateTime(QDate(2026, 12, 8), QTime(12, 0), QTimeZone::UTC);
        s.settings = QJsonObject{{QStringLiteral("rta/fraction"), 3}};
        s.spectrumUnit = QStringLiteral("dBFS");
        SpectrumView::Trace b;
        b.name = QStringLiteral("In 1");
        b.color = Qt::red;
        b.bands = true;
        b.hz = {500.f, 1000.f};
        b.lo = {354.f, 707.f};
        b.hi = {707.f, 1414.f};
        b.db = {-20.25f, -18.5f};
        s.spectrum = {b};
        SpectrumView::Trace m = line(QStringLiteral("In 1"), {100.f, 1000.f, 10000.f}, {1.f, 2.f, 3.f});
        m.weight = {0.5f, 0.9f, 1.f};
        s.magnitude = {m};
        s.readings = {{QStringLiteral("In 1|Aeq"), QStringLiteral("In 1  LAeq"), 94.25, QStringLiteral("dB SPL")}};
        const QString id = store.save(s);
        CHECK(!id.isEmpty());
        CHECK(store.nextName() == QStringLiteral("Snapshot 2"));

        SnapshotStore again(dir.path());
        CHECK(again.snapshots().size() == 1);
        const Snapshot *r = again.find(id);
        CHECK(r != nullptr);
        if (r) {
            CHECK(r->name == QStringLiteral("Snapshot 1"));
            CHECK(r->taken == s.taken);
            CHECK(r->settings.value(QStringLiteral("rta/fraction")).toInt() == 3);
            CHECK(r->spectrum.size() == 1 && r->spectrum[0].bands);
            CHECK(r->spectrum[0].lo.size() == 2 && r->spectrum[0].db[0] == -20.25f);
            CHECK(r->spectrum[0].color == QColor(Qt::red));
            CHECK(r->magnitude.size() == 1 && r->magnitude[0].weight.size() == 3);
            CHECK(r->magnitude[0].points && !r->magnitude[0].bands);
            CHECK(r->readings.size() == 1 && r->readings[0].value == 94.25);
            CHECK(r->readings[0].unit == QStringLiteral("dB SPL"));
        }
        again.rename(id, QStringLiteral("Main L before EQ"));
        SnapshotStore third(dir.path());
        CHECK(third.find(id) && third.find(id)->name == QStringLiteral("Main L before EQ"));
        third.remove(id);
        CHECK(SnapshotStore(dir.path()).snapshots().isEmpty());
    }

    // ---- Not a snapshot, or from a newer version
    {
        Snapshot s;
        CHECK(!snapshotfile::fromJson(QJsonObject{{QStringLiteral("format"), QStringLiteral("x")}}, &s, nullptr));
        CHECK(!snapshotfile::fromJson(QJsonObject{{QStringLiteral("format"), QStringLiteral("audioprobe-snapshot")},
                                                  {QStringLiteral("version"), 99}},
                                      &s, nullptr));
    }

    // ---- Values between points: log-frequency interpolation
    {
        const auto t = line(QStringLiteral("a"), {100.f, 1000.f}, {0.f, 10.f});
        CHECK_NEAR(valueAt(t, 316.2278f), 5.0, 1e-3);
        CHECK(std::isnan(valueAt(t, 50.f)));
        SpectrumView::Trace ph = line(QStringLiteral("p"), {100.f, 200.f}, {170.f, -170.f});
        ph.wrap = true;
        CHECK_NEAR(std::fabs(valueAt(ph, 141.42f)), 180.0, 1e-2);  // across the jump, not through 0
    }

    // ---- Comparing
    {
        const QList<SpectrumView::Trace> live = {line(QStringLiteral("In 1"), {100.f, 1000.f}, {6.f, -4.f})};
        const QList<SpectrumView::Trace> snap = {line(QStringLiteral("In 1"), {100.f, 1000.f}, {3.f, -4.f})};
        const auto over = compareTraces(live, snap, CompareMode::Overlay, false);
        CHECK(over.size() == 2 && over[0].faded && !over[1].faded);
        const auto diff = compareTraces(live, snap, CompareMode::Difference, false);
        CHECK(diff.size() == 1);
        CHECK_NEAR(diff[0].db[0], 3.0, 1e-6);
        CHECK_NEAR(diff[0].db[1], 0.0, 1e-6);
        const auto a = compareTraces(live, snap, CompareMode::AB, false);
        const auto b = compareTraces(live, snap, CompareMode::AB, true);
        CHECK(a.size() == 1 && a[0].db[0] == 6.f);
        CHECK(b.size() == 1 && b[0].db[0] == 3.f);
        // Phase: the difference wraps to ±180°.
        const QList<SpectrumView::Trace> pl = {line(QStringLiteral("In 1"), {100.f}, {170.f})};
        const QList<SpectrumView::Trace> ps = {line(QStringLiteral("In 1"), {100.f}, {-170.f})};
        CHECK_NEAR(compareTraces(pl, ps, CompareMode::Difference, false, true)[0].db[0], -20.0, 1e-4);
        // A live trace without a matching name falls back to the same position.
        const QList<SpectrumView::Trace> other = {line(QStringLiteral("In 2"), {100.f, 1000.f}, {0.f, 0.f})};
        CHECK_NEAR(compareTraces(live, other, CompareMode::Difference, false)[0].db[0], 6.0, 1e-6);
    }
    // ---- The report kept with a snapshot, and comparing places
    {
        SnapshotStore store(dir.path());
        Snapshot s;
        s.name = QStringLiteral("Seat A");
        s.taken = QDateTime::currentDateTimeUtc();
        s.reportKinds = {0, 3};
        const QString id = store.save(s);
        CHECK(!id.isEmpty());
        ReportPart part;
        part.title = QStringLiteral("Seat A");
        part.conditions = {QStringLiteral("Measured: now")};
        ReportSection sec;
        sec.kind = ReportKind::Spectrum;
        sec.title = QStringLiteral("Spectrum");
        sec.lines = {QStringLiteral("Averaging: Medium")};
        sec.findings = {Finding{Finding::Good, QStringLiteral("even")}};
        QImage img(40, 20, QImage::Format_RGB32);
        img.fill(Qt::blue);
        sec.pictures = {ReportPicture{QStringLiteral("Graph"), img}};
        sec.tables = {ReportTable{QStringLiteral("T"), {{QStringLiteral("a"), QStringLiteral("b")}}, {QStringLiteral("n")}}};
        sec.bands = {ReportBands{QStringLiteral("Mic 1"), 1, {}}};
        for (double f : {125.0, 250.0, 500.0, 1000.0, 2000.0, 4000.0})
            sec.bands[0].thirds.push_back({f, 70.0});
        part.sections = {sec};
        CHECK(store.saveReport(id, part));
        SnapshotStore again(dir.path());
        const Snapshot *r = again.find(id);
        CHECK(r && r->reportKinds == QList<int>({0, 3}));
        ReportPart back;
        CHECK(again.loadReport(id, &back));
        CHECK(back.title == part.title && back.conditions == part.conditions && back.sections.size() == 1);
        if (back.sections.size() == 1) {
            const ReportSection &b = back.sections[0];
            CHECK(b.kind == ReportKind::Spectrum && b.lines == sec.lines);
            CHECK(b.findings.size() == 1 && b.findings[0].kind == Finding::Good && b.findings[0].text == QStringLiteral("even"));
            CHECK(b.pictures.size() == 1 && b.pictures[0].image.size() == img.size() &&
                  b.pictures[0].image.pixelColor(3, 3) == QColor(Qt::blue));
            CHECK(b.tables.size() == 1 && b.tables[0].rows.size() == 1 && b.tables[0].notes.size() == 1);
            CHECK(b.bands.size() == 1 && b.bands[0].thirds.size() == 6 && b.bands[0].thirds[2].db == 70.0);
            CHECK(b.bands[0].condition == 1);
        }
        // Two places, the second 4 dB louder: one comparison of the spectrum.
        ReportPart other = part;
        other.title = QStringLiteral("Seat B");
        for (auto &x : other.sections[0].bands[0].thirds)
            x.db += 4.0;
        const QList<ReportSection> cmp = compareParts({part, other});
        CHECK(cmp.size() == 1);
        if (cmp.size() == 1) {
            CHECK(cmp[0].kind == ReportKind::Spectrum);
            CHECK(cmp[0].tables.size() == 1 && cmp[0].tables[0].rows.size() == 7);
            CHECK(cmp[0].tables[0].rows[1].size() == 3);
        }
        CHECK(compareParts({part}).isEmpty());
        // Pink noise at one place, the generator stopped at the other: not compared.
        other.sections[0].bands[0].condition = 0;
        CHECK(compareParts({part, other}).isEmpty());
        again.remove(id);
        CHECK(!QFile::exists(QDir(dir.path()).filePath(id + QStringLiteral(".apreport"))));
    }

    return testResult("test_snapshot");
}
