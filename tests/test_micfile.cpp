// SPDX-License-Identifier: GPL-3.0-only
// Microphone files and calibration text files.
#include "check.h"
#include "app/MicProfile.h"

#include <QCoreApplication>
#include <QDir>
#include <QJsonObject>
#include <QTemporaryDir>

using namespace ap::app;

namespace {
void readsVersion1()
{
    MicProfile m;
    QString error;
    CHECK(micfile::read(QStringLiteral(AUDIOPROBE_FIXTURES "/mic_v1.apmic"), &m, &error));
    CHECK(m.name == QStringLiteral("Example measurement mic"));
    CHECK(m.maker == QStringLiteral("Example") && m.model == QStringLiteral("MM-1"));
    CHECK_NEAR(m.sensitivityMvPerPa, 12.5, 1e-9);
    CHECK(m.calibration == MicCalibration::Maker);
    CHECK(m.calibrated == QDate(2026, 11, 30));
    CHECK(m.spec.pattern == QStringLiteral("omni"));
    CHECK_NEAR(m.spec.toleranceDb, 1.0, 1e-9);
    CHECK(m.response.size() == 5);
    const auto c = m.correction();
    CHECK(c.hasPhase());
    CHECK_NEAR(c.db(1000.0), 0.0, 1e-9);
    CHECK_NEAR(c.db(20000.0), 3.0, 1e-9);
    // Unknown fields survive a save.
    const QJsonObject out = micfile::toJson(m);
    CHECK(out.value(QStringLiteral("futureField")).toObject().value(QStringLiteral("kept")).toBool());
    MicProfile again;
    CHECK(micfile::fromJson(out, &again, &error));
    CHECK(again.response.size() == 5);
    CHECK(again.calibration == MicCalibration::Maker);
    CHECK_NEAR(again.sensitivityMvPerPa, 12.5, 1e-9);
}

void readsCalibrationTexts()
{
    // Header with a sensitivity, quoted comment, spaces.
    auto a = parseCalibrationText(QStringLiteral("\"Sens Factor =-1.23dB, SERNO: 7000123\"\n"
                                                 "* Sensitivity: 12.6 mV/Pa\n"
                                                 "10.0  -2.5\n20 -1.0\n1000 0.0\n20000 2.1\n"));
    CHECK(a.rows.size() == 4);
    CHECK_NEAR(a.sensitivityMvPerPa, 12.6, 1e-9);
    CHECK(a.frequencyColumn == 0 && a.dbColumn == 1 && a.phaseColumn == -1);
    CHECK(a.points(0, 1, -1).size() == 4);
    // Semicolons with decimal commas and a phase column, a text header.
    auto b = parseCalibrationText(QStringLiteral("Freq;dB;Phase\n20;-1,5;12,0\n1000;0,0;0\n10000;1,25;-8\n"));
    CHECK(b.rows.size() == 3);
    CHECK(b.skippedLines == 1);
    CHECK(b.phaseColumn == 2);
    const auto pb = b.points(0, 1, 2);
    CHECK_NEAR(pb[0].db, -1.5, 1e-9);
    CHECK_NEAR(pb[2].phaseDeg, -8.0, 1e-9);
    // Commas as separators, sensitivity in dBV.
    auto c = parseCalibrationText(QStringLiteral("# Sensitivity -38.0 dBV/Pa\n100,0.5\n1000,0\n10000,-0.5\n"));
    CHECK(c.rows.size() == 3);
    CHECK_NEAR(c.sensitivityMvPerPa, 12.589, 0.01);
    // Frequency in the second column (an index first).
    auto d = parseCalibrationText(QStringLiteral("1 20 -1\n2 100 0\n3 1000 0\n4 10000 1\n"));
    CHECK(d.frequencyColumn == 1 && d.dbColumn == 2);
}

void responseFromSpecs()
{
    MicSpec s;
    s.lowHz = 50.0;
    s.highHz = 15000.0;  // no tolerance given: 3 dB
    const ap::dsp::MicCorrection c(responseFromSpec(s));
    CHECK_NEAR(c.db(1000.0), 0.0, 0.05);
    CHECK_NEAR(c.db(50.0), -3.0, 0.15);
    CHECK_NEAR(c.db(15000.0), -3.0, 0.15);
    CHECK(c.db(25.0) < -10.0);  // second-order fall below the range
    s.toleranceDb = 2.0;
    s.presenceHz = 5000.0;
    s.presenceDb = 4.0;
    const ap::dsp::MicCorrection p(responseFromSpec(s));
    CHECK_NEAR(p.db(5000.0), 4.0, 0.3);
    CHECK_NEAR(p.db(50.0), -2.0, 0.15);
}

void library()
{
    QTemporaryDir dir;
    MicLibrary lib(dir.path());
    lib.load();
    CHECK(lib.mics().isEmpty());
    MicProfile m;
    m.name = QStringLiteral("Test");
    m.response = {{100, 1.0}, {1000, 0.0}};
    m.calibration = MicCalibration::Datasheet;
    const QString id = lib.save(m);
    CHECK(!id.isEmpty());
    MicLibrary again(dir.path());
    again.load();
    CHECK(again.mics().size() == 1);
    CHECK(again.find(id) && again.find(id)->calibration == MicCalibration::Datasheet);
    again.remove(id);
    CHECK(again.mics().isEmpty());
}
}  // namespace

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    readsVersion1();
    readsCalibrationTexts();
    responseFromSpecs();
    library();
    return testResult("test_micfile");
}
