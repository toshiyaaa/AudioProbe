// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - transfer function panel: magnitude, phase and coherence of
// every measurement mic against the reference signal.
//
// Everyday controls: smoothing, averaging, the delay (found automatically),
// and "Capture" to keep the current result as a stored trace. The rest is
// under "Details" (closed by default).
#pragma once

#include "analysis/MicCompare.h"

#include "app/HelpTexts.h"
#include "app/RtaPanel.h"  // AnalysisChannel
#include "app/TransferReadout.h"
#include "app/TraceFile.h"  // StoredTrace
#include "dsp/DelayFinder.h"
#include "dsp/TransferFunction.h"

#include <QList>
#include <QWidget>

#include <memory>
#include <vector>

class QComboBox;
class QJsonObject;
class QLabel;
class QPushButton;
class QSplitter;

namespace ap::app {

class GraphWindow;

class HelpButton;
class SpectrumView;
class TraceLibrary;

class TimeGraph;

class TransferPanel : public QWidget {
    Q_OBJECT
public:
    explicit TransferPanel(TraceLibrary *library, QWidget *parent = nullptr);

    // New colours for the same inputs (nothing else changes; the measurement goes on).
    void updateColors(const QList<AnalysisChannel> &channels);
    void setChannels(const QList<AnalysisChannel> &channels, double sampleRate, int totalChannels,
                     const QString &device);
    void feed(const float *interleaved, std::size_t frames);
    // A graph is in a window of its own (it is fed even while another measurement is shown).
    bool hasWindows() const;
    // A problem with the signals that makes the result meaningless (shown in the
    // message bar): no signal on the reference input, or a coherence that stays
    // very low. Empty when all is well (or too early to tell).
    QString problemText() const;
    // The spectrum from the spectrum screen, for the RTA graph under the transfer graphs.
    void setRtaTraces(const QList<SpectrumView::Trace> &traces, float bottomDb, float topDb, const QString &unit);
    void resetAverages();
    void setAutoDelay(bool on);

    // The present average of each measurement mic, without the microphone
    // correction (for comparing microphones).
    struct RawTransfer {
        int input = 0;
        QString name;
        std::size_t frames = 0;
        analysis::TransferTake take;
    };
    QList<RawTransfer> rawTransfers() const;
    bool hasReference() const { return referenceInput_ >= 0 && !pairs_.empty(); }

    void setTraceVisible(int input, bool visible);
    // Keeps the current result of every shown mic as a stored trace.
    void capture();
    // The same without asking anything: returns the traces added (empty when
    // there is no result yet). tag is added to their names (may be empty).
    QList<StoredTrace> captureQuiet(const QString &tag);
    // For the web viewer: the present result of every shown mic (1/12 octave).
    QJsonObject webState() const;

    // For the report: settings, graphs, the values per band of the present
    // result of every mic and of the traces shown.
    bool hasResult() const;
    ReportSection reportSection() const;

    // Comparing with a snapshot (nullptr: not comparing).
    void setCompare(const Snapshot *snapshot, CompareMode mode, bool showB);
    // The live graphs (not the stored traces), for a snapshot.
    struct LiveGraphs {
        QList<SpectrumView::Trace> magnitude, phase, coherence;
    };
    const LiveGraphs &liveGraphs() const { return liveGraphs_; }
    // The graphs this screen offers to the custom screen, and their order.
    QList<std::pair<QString, GraphWindow *>> graphWindows() const;
    void arrangeGraphs();

signals:
    void captureAvailable(bool available);

protected:
    void changeEvent(QEvent *event) override;

private:
    class GraphArranger *arranger_ = nullptr;
    const Snapshot *compare_ = nullptr;
    CompareMode compareMode_ = CompareMode::Overlay;
    bool compareB_ = false;
    LiveGraphs liveGraphs_;
    void retitleGraphs();
    struct Pair {
        int mic = 0;  // input channel number
        QString name;
        QColor color;
        bool visible = true;
        std::unique_ptr<dsp::TransferAnalyzer> analyzer;
        dsp::DelayFinder finder;
        bool delayKnown = false;
        std::size_t pendingDelay = 0;  // auto mode: a new delay must be seen twice
        int pendingCount = 0;
        bool notFound = false;
        double micPower = 0.0;  // mean square, smoothed over about 1 s
        std::shared_ptr<const dsp::MicCorrection> correction;
        QString micName, micAccuracy;
        // Applies the microphone correction to one set of averaged spectra.
        void correct(dsp::CrossSpectra &s) const;
    };

    struct StoredTrace currentTrace(const Pair &p) const;
    void retranslateUi();
    void fillCombos();
    void loadSettings();
    void saveSettings() const;
    void rebuildAnalysis();
    void rebuildSmoother();
    void updateDisplay();
    void updateImpulse();
    void updateDelayLabel();
    void findDelays(bool manual);
    QWidget *captioned(QLabel **caption, QWidget *control, HelpButton **help = nullptr,
                       HelpTopic topic = HelpTopic::TfMagnitude);
    void updateAxes();
    dsp::TransferConfig analysisConfig() const;

    TraceLibrary *library_;
    QList<AnalysisChannel> channels_;
    int referenceInput_ = -1;
    std::vector<Pair> pairs_;
    double sampleRate_ = 48000.0;
    int totalChannels_ = 0;
    QString device_;
    dsp::OctaveSmoother smoother_;
    std::vector<double> gridHz_;
    std::size_t smootherBins_ = 0;
    std::vector<float> ref_, mic_;
    std::size_t samplesSinceDelayCheck_ = 0;
    bool loading_ = false;
    bool anyFrames_ = false;
    double refPower_ = 0.0;        // reference input: mean square, smoothed over about 1 s
    std::size_t framesSeen_ = 0;   // since the channels were set
    double medianCoherence_ = 1.0; // of the live traces, 100 Hz - 10 kHz
    // The band above the graphs, and what it reads from.
    HelpButton *readoutHelp_ = nullptr;
    TransferReadout *readout_ = nullptr;
    std::vector<dsp::TransferResult> live_;  // per pair, the last result (empty: none)
    void updateReadout();
    QString delayText(const Pair &p) const;
    void setCursor(double hz);
    // Coherence on the magnitude graph; the RTA graph.
    QPushButton *overlayButton_ = nullptr;
    QPushButton *rtaButton_ = nullptr;
    SpectrumView *rtaView_ = nullptr;
    GraphWindow *rtaWindow_ = nullptr;
    QWidget *rtaCorner_ = nullptr;
    QString rtaUnit_;

    QLabel *smoothingLabel_ = nullptr;
    QComboBox *smoothingCombo_ = nullptr;
    QLabel *averageLabel_ = nullptr;
    QComboBox *averageCombo_ = nullptr;
    QPushButton *resetButton_ = nullptr;
    QLabel *delayTitle_ = nullptr;
    QLabel *delayValue_ = nullptr;
    QPushButton *autoDelayButton_ = nullptr;
    QPushButton *findDelayButton_ = nullptr;
    QPushButton *detailsButton_ = nullptr;
    QWidget *details_ = nullptr;
    QLabel *fftLabel_ = nullptr;
    QComboBox *fftCombo_ = nullptr;
    QLabel *rangeLabel_ = nullptr;
    QComboBox *rangeCombo_ = nullptr;
    QLabel *graphsLabel_ = nullptr;
    QPushButton *phaseButton_ = nullptr;
    QPushButton *impulseButton_ = nullptr;
    QComboBox *impulseSpanCombo_ = nullptr;
    QWidget *impulseSpanBox_ = nullptr;
    QPushButton *coherenceButton_ = nullptr;
    HelpButton *smoothingHelp_ = nullptr;
    HelpButton *averageHelp_ = nullptr;
    HelpButton *delayHelp_ = nullptr;
    HelpButton *fftHelp_ = nullptr;
    HelpButton *magnitudeHelp_ = nullptr;
    // Each graph can be shown in a window of its own.
    GraphWindow *magnitudeWindow_ = nullptr, *phaseWindow_ = nullptr, *coherenceWindow_ = nullptr,
                *impulseWindow_ = nullptr;
    QWidget *magnitudeCorner_ = nullptr, *phaseCorner_ = nullptr, *coherenceCorner_ = nullptr;
    HelpButton *phaseHelp_ = nullptr;
    HelpButton *coherenceHelp_ = nullptr;
    QWidget *phaseBox_ = nullptr;
    QWidget *coherenceBox_ = nullptr;
    QSplitter *splitter_ = nullptr;
    TimeGraph *impulse_ = nullptr;  // live impulse response (shown on request)
    SpectrumView *magnitude_ = nullptr;
    SpectrumView *phase_ = nullptr;
    SpectrumView *coherence_ = nullptr;
};

}  // namespace ap::app
