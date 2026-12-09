// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - measurement report as a PDF file: the conditions (date, audio
// interface, microphones and their calibration), then one section per
// measurement with its settings, an assessment of the values, graphs and
// tables of values.
#pragma once

#include "app/AssessmentText.h"

#include <QImage>
#include <QJsonObject>
#include <QSize>
#include <QList>
#include <QString>
#include <QStringList>

class QWidget;

namespace ap::app {

struct ReportTable {
    QString title;
    QList<QStringList> rows;  // first row = column heads; first column = row heads
    QStringList notes;        // below the table
};

struct ReportPicture {
    QString title;
    QImage image;
};

// The 1/3 octave levels of one mic (spectrum) or trace (transfer function),
// to compare the results of different places in one report.
struct ReportBands {
    QString name;
    // What was measured; only the same are compared. Spectrum: what the
    // generator played (AssessmentText::Playing). Transfer function: 0.
    int condition = 0;
    std::vector<analysis::BandLevel> thirds;
};

// Which measurement a section is.
enum class ReportKind { None = -1, Spectrum = 0, Transfer = 1, SoundLevel = 2, Impulse = 3 };

struct ReportSection {
    ReportKind kind = ReportKind::None;
    QString title;
    QStringList lines;  // settings and results, one line each ("Name: value")
    // What the numbers say and what to do (shown before the graphs).
    QList<Finding> findings;
    QList<ReportPicture> pictures;
    QList<ReportTable> tables;
    QStringList notes;
    QList<ReportBands> bands;  // not printed: for comparing parts
};

// The results of one moment (now, or a snapshot): its conditions and sections.
struct ReportPart {
    QString title;  // e.g. "Snapshot: Seat A (2026-12-09 10:00)"
    QStringList conditions;
    QList<ReportSection> sections;
};

struct ReportContent {
    QString title;
    QStringList conditions;
    QList<ReportSection> sections;
    // After the sections: each part from a new page, under its own title.
    QList<ReportPart> parts;
};

// The parts' spectrum and transfer function side by side (levels and tonal
// balance per place). Empty sections when fewer than two places have them.
QList<ReportSection> compareParts(const QList<ReportPart> &parts);

// A report part kept with a snapshot (".apreport", JSON with PNG pictures).
namespace reportfile {
constexpr const char *kFormat = "audioprobe-snapshot-report";
constexpr int kVersion = 1;
constexpr const char *kExtension = "apreport";
QJsonObject toJson(const ReportPart &part);
bool fromJson(const QJsonObject &o, ReportPart *part, QString *error);
}  // namespace reportfile

// A value for a table: fixed digits, "—" when not known, never "-0.0".
QString reportNumber(double value, int digits);

// A picture of a graph at a fixed size (also when its tab is not shown and
// it has no size of its own yet). The widget keeps its place afterwards.
QImage renderGraph(QWidget *widget, QSize size = QSize(1400, 520));

bool writeReport(const QString &path, const ReportContent &content, QString *error);

}  // namespace ap::app
