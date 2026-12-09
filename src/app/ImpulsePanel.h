// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - impulse response: sweep measurement (or a WAV file), the
// response, its decay, and the room acoustic parameters per band.
#pragma once

#include "analysis/RoomAcoustics.h"
#include "app/RtaPanel.h"

#include <QColor>
#include <QList>
#include <QPointer>
#include <QWidget>

#include <vector>

class QComboBox;
class QLabel;
class QPushButton;
class QStackedWidget;
class QTableWidget;
class QThread;
class QTimer;

namespace ap::dsp {
class Generator;
}

namespace ap::app {

class HelpButton;
struct ReportSection;
class TimeGraph;
class WaterfallView;

class ImpulsePanel : public QWidget {
    Q_OBJECT
public:
    explicit ImpulsePanel(QWidget *parent = nullptr);
    ~ImpulsePanel() override;

    // Called when audio starts (channels = inputs in use) or stops (empty).
    void setChannels(const QList<AnalysisChannel> &channels, double sampleRate, int totalChannels);
    // New colours for the same inputs (nothing else changes; the measurement goes on).
    void updateColors(const QList<AnalysisChannel> &channels);
    void setGenerator(dsp::Generator *generator);  // nullptr = no output
    // New input audio, interleaved with totalChannels per frame. Kept only while
    // measuring.
    void feed(const float *interleaved, std::size_t frames);
    void cancel();
    // For the timer: starts a measurement as the button does. Returns false
    // (with the reason) when it cannot start.
    bool startTimed(QString *error);
    bool isBusy() const { return state_ != State::Idle; }
    // For the timer: saves every result of the last measurement as WAV in
    // `dir` (names start with run) and adds one row per result to the CSV file
    // summaryCsv (created with a header row when missing).
    bool exportResults(const QString &dir, int run, const QString &summaryCsv, QString *error) const;
    // For the report: the settings and, for every result, its values, the
    // values per band and the graphs (decay, waveform, waterfall).
    bool hasResult() const { return !results_.empty(); }
    ReportSection reportSection();

signals:
    // Asks the main window to stop the signal generator (the sweep replaces it).
    void generatorStopRequested();
    // A measurement started with the button or startTimed() ended: ok = it has
    // new results (false: stopped or nothing recorded).
    void measurementEnded(bool ok);

protected:
    void changeEvent(QEvent *event) override;

private:
    struct Result {
        int input = -1;  // -1 = read from a file
        QString name;
        QColor color;
        double sampleRate = 48000.0;
        std::vector<float> ir;
        analysis::RoomResult room;
        QString source;  // "sweep" details or the file name
    };

    void retranslateUi();
    void startMeasurement();
    void finishRecording();
    void analyse(std::vector<Result> results);
    void showResults();
    void updateView();
    void updateTable();
    // "All mics": the last entry of the result list when there are two or more
    // results; the graph overlays them and the table compares them.
    bool allShown() const;
    void updateCompareTable();
    void updateCompareView();
    void updateUi();
    void openFile();
    void saveFile();
    double sweepSeconds() const;
    double tailSeconds() const;
    int fraction() const;  // 1, 3, or 0 = the user's bands
    bool chooseCustomBands();
    bool noise() const;
    std::vector<std::pair<double, double>> customBands_;
    int lastBandsIndex_ = 0;

    QList<AnalysisChannel> channels_;
    double sampleRate_ = 48000.0;
    int totalChannels_ = 0;
    dsp::Generator *gen_ = nullptr;

    // Measuring.
    enum class State { Idle, Recording, Analysing };
    State state_ = State::Idle;
    std::vector<float> sweep_;
    std::vector<int> recordInputs_;  // mic inputs, then the reference (if any) last
    int referenceSlot_ = -1;
    std::vector<std::vector<float>> recorded_;
    std::size_t needFrames_ = 0;
    std::size_t gotFrames_ = 0;
    QTimer *progress_ = nullptr;
    QPointer<QThread> worker_;

    std::vector<Result> results_;
    bool endPending_ = false;  // measurementEnded() is due when the analysis finishes

    QLabel *signalLabel_ = nullptr;
    QComboBox *signalCombo_ = nullptr;
    QLabel *sweepLabel_ = nullptr;
    QComboBox *sweepCombo_ = nullptr;
    QLabel *tailLabel_ = nullptr;
    QComboBox *tailCombo_ = nullptr;
    QLabel *bandsLabel_ = nullptr;
    QComboBox *bandsCombo_ = nullptr;
    QPushButton *measureButton_ = nullptr;
    QPushButton *openButton_ = nullptr;
    QPushButton *saveButton_ = nullptr;
    QLabel *status_ = nullptr;
    QLabel *resultLabel_ = nullptr;
    QComboBox *resultCombo_ = nullptr;
    QLabel *viewLabel_ = nullptr;
    QComboBox *viewCombo_ = nullptr;
    QLabel *bandLabel_ = nullptr;
    QComboBox *bandCombo_ = nullptr;
    QLabel *summary_ = nullptr;
    TimeGraph *graph_ = nullptr;
    WaterfallView *waterfall_ = nullptr;
    QStackedWidget *graphs_ = nullptr;
    QTableWidget *table_ = nullptr;
    QLabel *assessmentTitle_ = nullptr, *assessment_ = nullptr;  // next to the table
    void updateAssessment();
    void fillTable();
};

}  // namespace ap::app
