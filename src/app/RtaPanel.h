// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - spectrum (RTA) panel: controls, spectrum graph, spectrogram.
//
// The few everyday choices are always visible (resolution, averaging,
// spectrogram on/off). Everything else is under "Details" (closed by default).
#pragma once

#include "analysis/MultiSpectrum.h"
#include "app/AudioSettings.h"
#include "app/HelpTexts.h"
#include "app/Snapshot.h"
#include "app/SpectrumView.h"
#include "dsp/MicCorrection.h"
#include "dsp/OctaveBands.h"

#include <QList>
#include <QWidget>

#include <cmath>
#include <memory>

#include <vector>

class QCheckBox;
class QJsonObject;
class QComboBox;
class QHBoxLayout;
class QLabel;
class QPushButton;
class QSplitter;
class QToolButton;

namespace ap::app {

class GraphWindow;

class HelpButton;
class SpectrogramView;

struct ReportSection;
struct ReportTable;

struct AnalysisChannel {
    int input = 0;  // input channel number, 0-based
    QString name;
    InputRole role = InputRole::Off;
    // Measurement mics: the microphone's response (subtracted from the
    // measurement) and the sound pressure calibration (dB SPL at 0 dBFS).
    std::shared_ptr<const dsp::MicCorrection> correction;
    double splOffsetDb = NAN;
    QString micName;     // for stored results
    QString micAccuracy; // how the microphone is calibrated (shown and stored)
    QColor color;        // the input's colour (invalid: automatic, by input number)
    bool splCalibrated() const { return std::isfinite(splOffsetDb); }
    QColor shownColor() const;
};

class RtaPanel : public QWidget {
    Q_OBJECT
public:
    explicit RtaPanel(QWidget *parent = nullptr);

    // Called when audio starts (channels = inputs in use) or stops (empty).
    void setChannels(const QList<AnalysisChannel> &channels, double sampleRate, int totalChannels);
    // New colours for the same inputs (nothing else changes; the measurement goes on).
    void updateColors(const QList<AnalysisChannel> &channels);
    // New input audio, interleaved with totalChannels per frame.
    void feed(const float *interleaved, std::size_t frames);
    // A graph is in a window of its own (it is fed even while another measurement is shown).
    bool hasWindows() const;

    // Which traces are drawn (the switches live on the input cards).
    void setTraceVisible(int input, bool visible);
    bool isTraceVisible(int input) const;
    void setAverageVisible(bool visible);
    bool isAverageVisible() const;

    // For the report: settings, graphs and the band levels of every input.
    bool hasResult() const;
    ReportSection reportSection() const;
    // What the signal generator plays (for the assessment in the report):
    // 0 nothing, 1 pink noise, 2 white noise, 3 sine.
    void setGeneratorPlaying(int playing) { generatorPlaying_ = playing; }
    // The band levels of every input (1/3 octave and octave), as in the report.
    QList<ReportTable> bandTables() const;
    // For the web viewer: the 1/3 octave band levels of every input.
    QJsonObject webState() const;

signals:
    // The spectrum lines were redrawn (for the RTA graph on the transfer screen).
    void spectrumUpdated(const QList<ap::app::SpectrumView::Trace> &traces, float bottomDb, float topDb,
                         const QString &unit);

protected:
    void changeEvent(QEvent *event) override;

public:
    // Comparing with a snapshot (nullptr: not comparing). The snapshot must
    // stay alive until setCompare is called again.
    void setCompare(const Snapshot *snapshot, CompareMode mode, bool showB);
    // The live graphs as shown without a comparison (for a snapshot).
    const QList<SpectrumView::Trace> &liveTraces() const { return liveTraces_; }
    const QList<SpectrumView::Trace> &liveReferenceTraces() const { return liveRefTraces_; }
    QString unit() const { return spl_ ? QStringLiteral("dB SPL") : QStringLiteral("dBFS"); }
    // The graphs this screen offers to the custom screen, and their order.
    QList<std::pair<QString, GraphWindow *>> graphWindows() const;
    void arrangeGraphs();

private:
    class GraphArranger *arranger_ = nullptr;
    const Snapshot *compare_ = nullptr;
    CompareMode compareMode_ = CompareMode::Overlay;
    bool compareB_ = false;
    QList<SpectrumView::Trace> liveTraces_, liveRefTraces_;
    void emitSpectrum(const QList<SpectrumView::Trace> &traces);
    void retranslateUi();
    void fillCombos();
    void loadSettings();
    void saveSettings() const;
    void rebuildAnalysis();
    QWidget *captioned(QLabel **caption, QWidget *control, HelpButton **help = nullptr,
                       HelpTopic topic = HelpTopic::RtaGraph);
    void updateDisplay();
    void updateWeights();
    int fraction() const;
    // Mean square per FFT bin of every input with a result (and the mic
    // average when there are two mics or more), with names and colours.
    struct BandPowers {
        std::vector<std::vector<double>> power;
        QStringList names;
        QList<QColor> colors;
    };
    BandPowers bandPowers() const;

    int generatorPlaying_ = 0;
    analysis::MultiSpectrum ms_;
    QList<AnalysisChannel> channels_;
    double sampleRate_ = 48000.0;
    int totalChannels_ = 0;
    dsp::BandMapper mapper_;
    std::vector<double> weights_;   // linear power gain per bin (frequency weighting)
    std::vector<float> weightsDb_;  // same in dB
    // Per channel: weighting, microphone correction and calibration together.
    std::vector<std::vector<double>> slotWeights_;
    std::vector<std::vector<float>> slotWeightsDb_;
    bool spl_ = false;  // levels in dB SPL (every measurement mic is calibrated)
    void applyRange();
    void retranslateTitle();
    std::vector<float> binHz_;
    int spectrogramSlot_ = -1;
    bool loading_ = false;

    QLabel *resolutionLabel_ = nullptr;
    QComboBox *resolutionCombo_ = nullptr;
    QLabel *averageLabel_ = nullptr;
    QComboBox *averageCombo_ = nullptr;
    QPushButton *resetButton_ = nullptr;
    QPushButton *spectrogramButton_ = nullptr;
    // Reference and mics in two graphs, one above the other (same frequency axis).
    QPushButton *compareButton_ = nullptr;
    SpectrumView *refView_ = nullptr;
    GraphWindow *refWindow_ = nullptr;
    QWidget *refCorner_ = nullptr;
    bool comparing() const;
    void placeZoomButtons();
    QPushButton *detailsButton_ = nullptr;
    QWidget *details_ = nullptr;
    QLabel *fftLabel_ = nullptr;
    QComboBox *fftCombo_ = nullptr;
    QLabel *windowLabel_ = nullptr;
    QComboBox *windowCombo_ = nullptr;
    QLabel *weightingLabel_ = nullptr;
    QComboBox *weightingCombo_ = nullptr;
    QLabel *rangeLabel_ = nullptr;
    QComboBox *rangeCombo_ = nullptr;
    QLabel *spectroChannelLabel_ = nullptr;
    QComboBox *spectroChannelCombo_ = nullptr;
    HelpButton *graphHelp_ = nullptr;
    GraphWindow *viewWindow_ = nullptr, *spectrogramWindow_ = nullptr;  // each in a window of its own
    QWidget *viewCorner_ = nullptr;
    HelpButton *resolutionHelp_ = nullptr;
    HelpButton *averageHelp_ = nullptr;
    HelpButton *spectrogramHelp_ = nullptr;
    HelpButton *windowHelp_ = nullptr;
    HelpButton *weightingHelp_ = nullptr;
    QList<bool> traceVisible_;  // one per slot
    bool averageVisible_ = true;
    QSplitter *splitter_ = nullptr;
    SpectrumView *view_ = nullptr;
    SpectrogramView *spectrogram_ = nullptr;
};

}  // namespace ap::app
