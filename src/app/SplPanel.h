// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - sound level (SPL) panel: meters the user arranges, the level
// over time and octave band levels.
//
// Every measurement mic runs a sound level meter (A/C/Z, Fast/Slow, peak,
// Leq). The user chooses which readings are shown, in which order and size.
// Readings are in dB SPL for calibrated inputs, otherwise in dBFS.
#pragma once

#include "analysis/MultiSpectrum.h"
#include "analysis/SoundLevels.h"
#include "analysis/SplLog.h"
#include "app/RtaPanel.h"  // AnalysisChannel

#include <QList>
#include <QWidget>

#include <vector>

class QComboBox;
class QJsonObject;
class QGridLayout;
class QLabel;
class QPushButton;
class QScrollArea;
class QSplitter;

namespace ap::app {

class GraphWindow;

class HelpButton;
class SpectrumView;
class LevelHistoryView;
class MeterTile;

// One meter on the panel.
struct MeterDef {
    int input = 0;  // input channel number, 0-based
    analysis::LevelSpec spec;
    bool big = false;
    bool operator==(const MeterDef &) const = default;
};

// Symbol of a reading as rich text: a large "L" followed by the index
// ("AF", "Aeq,1 min", ...) a little smaller, both easy to read.
// pointSize: size of the "L".
QString levelSymbol(const analysis::LevelSpec &spec, double pointSize, const QColor &color = QColor());
// The index after the "L" as plain text: "AF", "Aeq,1 min", ...
QString levelIndex(const analysis::LevelSpec &spec);
// Description in words, and the "?" topic that explains the reading.
HelpTopic levelHelpTopic(const analysis::LevelSpec &spec);
QString levelDescription(const analysis::LevelSpec &spec);
QString leqDurationText(int seconds);

class SplPanel : public QWidget {
    Q_OBJECT
public:
    explicit SplPanel(QWidget *parent = nullptr);

    void setChannels(const QList<AnalysisChannel> &channels, double sampleRate, int totalChannels);
    // New colours for the same inputs (nothing else changes; the measurement goes on).
    void updateColors(const QList<AnalysisChannel> &channels);
    // The meters (the numbers) in a window of their own (from the View menu).
    void showMetersInWindow();
    // Audio interface name (stored with sound level logs).
    void setDeviceName(const QString &name) { deviceName_ = name; }
    bool isRecording() const { return recording_; }
    // Ends a running log and saves it (e.g. when the application closes).
    void stopRecording();
    // Starts a log without asking anything (for the timer). False when there
    // is no measurement mic.
    bool startRecordingQuiet();
    bool hasMics() const { return !mics_.isEmpty(); }
    // For the web viewer: the meters on the panel with their present values.
    QJsonObject webState() const;
    void openLogs(const QString &select = QString());
    // Always fed (also while another measurement is shown), so Leq keeps counting.
    void feed(const float *interleaved, std::size_t frames);
    // Pause: the meters and graph stop changing; Leq and logs go on counting.
    void setDisplayPaused(bool paused);

    // For the report: all readings of every measurement mic, the meters on
    // the screen, the band levels and the graphs.
    bool hasResult() const;
    ReportSection reportSection() const;

    // The meters' present values (for a snapshot), and comparing with one.
    QList<SnapshotReading> readings() const;
    void setCompare(const Snapshot *snapshot, CompareMode mode, bool showB);
    // The graphs this screen offers to the custom screen, and their order.
    QList<std::pair<QString, GraphWindow *>> graphWindows() const;
    void arrangeGraphs();

protected:
    void changeEvent(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    bool displayPaused_ = false;
    class GraphArranger *arranger_ = nullptr;
    class QHBoxLayout *viewRow_ = nullptr;
    const Snapshot *compare_ = nullptr;
    CompareMode compareMode_ = CompareMode::Overlay;
    bool compareB_ = false;
    struct Mic {
        AnalysisChannel channel;
        int colorIndex = 0;  // index among all analysed channels (card colour)
        int slot = 0;        // slot in levels_ / bands_
    };
    void retranslateUi();
    void fillCombos();
    void loadMeters();
    void saveMeters() const;
    void defaultMeters();
    void rebuildTiles();
    void layoutTiles();
    void updateTiles();
    void updateGraph();
    void fillGraphs(LevelHistoryView *history, SpectrumView *bandView, QWidget *historyHelp, QWidget *bandsHelp) const;
    void rebuildBands();
    void resetMeasurement();
    void startRecording();
    void saveLog();
    void updateRecordUi();
    void addMeter();
    void editMeter(int index);
    void moveMeter(int index, int delta);
    void removeMeter(int index);
    const Mic *micFor(int input) const;
    bool splScale() const;  // graphs in dB SPL (every measurement mic calibrated)
    int columns() const;

    QList<Mic> mics_;
    // The statistics of the long trend as last drawn (for the report).
    struct TrendStat {
        QString name;
        double leq = NAN, max = NAN, l10 = NAN, l50 = NAN, l90 = NAN;
    };
    QList<TrendStat> trendStats_;
    double trendSeconds_ = 0;
    QString trendWeighting_, trendUnit_;
    ReportTable trendTable() const;
    double sampleRate_ = 48000.0;
    int totalChannels_ = 0;
    analysis::SoundLevels levels_;
    analysis::SplLog log_;
    bool recording_ = false;
    QString logId_;
    QString deviceName_;
    qint64 lastSaveMs_ = 0;
    QString lastLogMessage_;
    analysis::MultiSpectrum bands_;
    dsp::BandMapper mapper_;
    std::vector<std::vector<double>> bandWeights_;  // per slot: weighting, mic correction, calibration
    QList<MeterDef> meters_;
    QList<MeterTile *> tiles_;
    int laidOutColumns_ = 0;

    QPushButton *addButton_ = nullptr;
    QPushButton *resetButton_ = nullptr;
    HelpButton *metersHelp_ = nullptr;
    HelpButton *resetHelp_ = nullptr;
    QLabel *elapsedLabel_ = nullptr;
    QLabel *intervalLabel_ = nullptr;
    QComboBox *intervalCombo_ = nullptr;
    QPushButton *recordButton_ = nullptr;
    QLabel *recordLabel_ = nullptr;
    QPushButton *logsButton_ = nullptr;
    QLabel *overloadLabel_ = nullptr;
    QLabel *emptyLabel_ = nullptr;
    QScrollArea *scroll_ = nullptr;
    QWidget *grid_ = nullptr;
    QGridLayout *gridLayout_ = nullptr;
    QSplitter *splitter_ = nullptr;
    QPushButton *historyTab_ = nullptr;
    QPushButton *bandsTab_ = nullptr;
    HelpButton *graphHelp_ = nullptr;
    GraphWindow *metersWindow_ = nullptr, *graphWindow_ = nullptr;  // each in a window of its own
    HelpButton *historyHelp_ = nullptr;
    HelpButton *bandsHelp_ = nullptr;
    QWidget *bandsCorner_ = nullptr;  // help and zoom buttons
    QLabel *weightingLabel_ = nullptr;
    QComboBox *weightingCombo_ = nullptr;
    QLabel *spanLabel_ = nullptr;
    QComboBox *spanCombo_ = nullptr;
    QLabel *bandLabel_ = nullptr;
    QComboBox *bandCombo_ = nullptr;
    QWidget *spanField_ = nullptr;
    QWidget *bandField_ = nullptr;
    LevelHistoryView *history_ = nullptr;
    // The long trend (Leq per 10 s or 1 min over hours) and its statistics.
    LevelHistoryView *trend_ = nullptr;
    HelpButton *trendHelp_ = nullptr;
    QWidget *trendCorner_ = nullptr, *historyCorner_ = nullptr;
    QLabel *trendLabel_ = nullptr;
    QComboBox *trendSpanCombo_ = nullptr;
    QWidget *trendField_ = nullptr;
    QLabel *statsLabel_ = nullptr;
    QWidget *statsRow_ = nullptr;
    std::size_t trendDrawnSeconds_ = static_cast<std::size_t>(-1);
    // into: a copy of the long trend for the report (not the one on the screen).
    void updateTrend(bool force, LevelHistoryView *into = nullptr);
    // The meters folded to one line each (default) or open with all their buttons.
    QPushButton *detailsButton_ = nullptr;
    void applyFold(bool resizeSplitter);
    SpectrumView *bandView_ = nullptr;
};

}  // namespace ap::app
