// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the stored sound level logs: list, summary, graph and table,
// export as CSV and a report (PDF).
#pragma once

#include "app/SplLogFile.h"
#include "dsp/SoundLevel.h"

#include <QDialog>
#include <QWidget>

class QComboBox;
class QLabel;
class QListWidget;
class QPainter;
class QPushButton;
class QTableView;
class QTableWidget;

namespace ap::app {

class HelpButton;
class LogRowModel;

// Leq per row (lines in the channel colours) and the Fast maximum (faint).
class LogGraph : public QWidget {
    Q_OBJECT
public:
    explicit LogGraph(QWidget *parent = nullptr);
    void setLog(const StoredLog *log, dsp::Weighting weighting);

    // Draws the graph into `area`; print = dark lines on white paper.
    static void paintGraph(QPainter &p, const QRectF &area, const StoredLog &log, dsp::Weighting weighting,
                           bool print);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    const StoredLog *log_ = nullptr;
    dsp::Weighting weighting_ = dsp::Weighting::A;
};

class SplLogDialog : public QDialog {
    Q_OBJECT
public:
    // select: id of the log to show first (empty = the newest).
    explicit SplLogDialog(const QString &select = QString(), QWidget *parent = nullptr);
    ~SplLogDialog() override;

    // The report of a log as a PDF file (A4): conditions, values of the whole
    // log, graph, and a table of the levels.
    static bool writeReport(const QString &path, const StoredLog &log, dsp::Weighting weighting, QString *error);

private:
    void retranslateUi();
    void reloadList(const QString &select);
    void showLog(int row);
    void updateView();
    void exportCsv();
    void saveReport();
    void removeLog();
    dsp::Weighting weighting() const;

    QList<logfile::Entry> entries_;
    StoredLog log_;
    bool loaded_ = false;

    QLabel *listTitle_ = nullptr;
    QListWidget *list_ = nullptr;
    QPushButton *removeButton_ = nullptr;
    QLabel *title_ = nullptr;
    QLabel *details_ = nullptr;
    QLabel *weightingLabel_ = nullptr;
    QComboBox *weightingCombo_ = nullptr;
    QLabel *summaryTitle_ = nullptr;
    QTableWidget *summary_ = nullptr;
    QLabel *graphTitle_ = nullptr;
    LogGraph *graph_ = nullptr;
    QLabel *tableTitle_ = nullptr;
    QTableView *table_ = nullptr;
    LogRowModel *model_ = nullptr;
    QPushButton *csvButton_ = nullptr;
    QPushButton *reportButton_ = nullptr;
    QPushButton *closeButton_ = nullptr;
    QLabel *emptyLabel_ = nullptr;
    QWidget *view_ = nullptr;
};

}  // namespace ap::app
