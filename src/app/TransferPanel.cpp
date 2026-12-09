// SPDX-License-Identifier: GPL-3.0-only
#include "app/CustomPanel.h"
#include "app/GraphArranger.h"
#include "app/TransferPanel.h"

#include "analysis/Assessment.h"
#include "app/AssessmentText.h"

#include "app/FlowLayout.h"
#include "app/GraphWindow.h"
#include "app/GraphZoom.h"
#include "app/HelpButton.h"
#include "app/SpectrumView.h"
#include "app/Theme.h"
#include "app/TimeGraph.h"
#include "dsp/Fft.h"
#include "app/TraceFile.h"
#include "app/TraceTools.h"
#include "app/Report.h"
#include "dsp/OctaveBands.h"
#include "dsp/SoundLevel.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QComboBox>
#include <QEvent>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QLocale>
#include <QSettings>
#include <QSignalBlocker>
#include <QSplitter>
#include <QTime>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ap::app {
namespace {

// A row of controls as one widget, so it moves to the next line as a whole.
QWidget *asWidget(QLayout *row, QWidget *parent)
{
    auto *w = new QWidget(parent);
    row->setContentsMargins(0, 0, 0, 0);
    w->setLayout(row);
    return w;
}
struct AveragePreset {
    dsp::AverageMode mode;
    double amount;
};
// Same choices as the spectrum panel.
const AveragePreset kAveragePresets[] = {
    {dsp::AverageMode::None, 0},          {dsp::AverageMode::Exponential, 0.25},
    {dsp::AverageMode::Exponential, 1.0}, {dsp::AverageMode::Exponential, 4.0},
    {dsp::AverageMode::Fixed, 8},         {dsp::AverageMode::Fixed, 32},
    {dsp::AverageMode::Infinite, 0},
};
constexpr int kSmoothing[] = {3, 6, 12, 24, 48};
constexpr int kFftSizes[] = {8192, 16384, 32768, 65536};
constexpr int kRanges[] = {15, 30, 60};  // ± dB
constexpr int kPointsPerOctave = 48;
constexpr double kLowHz = 20.0;

QString key(const char *name)
{
    return QStringLiteral("transfer/") + QLatin1String(name);
}
}  // namespace

QWidget *TransferPanel::captioned(QLabel **caption, QWidget *control, HelpButton **help, HelpTopic topic)
{
    *caption = new QLabel(this);
    HelpButton *h = nullptr;
    if (help)
        h = *help = new HelpButton(topic, this);
    return inlineField(this, *caption, h, control);
}

TransferPanel::TransferPanel(TraceLibrary *library, QWidget *parent) : QWidget(parent), library_(library)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    // ---- Everyday controls: one row, "label ? [control]" ----
    // Wraps to a second line when the window is narrow, so nothing is cut.
    auto *barBox = new QWidget(this);
    auto *bar = new FlowLayout(barBox, 14, 8);
    smoothingCombo_ = new QComboBox(this);
    averageCombo_ = new QComboBox(this);
    resetButton_ = new QPushButton(this);
    theme::secondary(resetButton_);
    bar->addWidget(captioned(&smoothingLabel_, smoothingCombo_, &smoothingHelp_, HelpTopic::TfSmoothing));
    auto *avg = new QHBoxLayout;
    avg->setSpacing(8);
    avg->addWidget(captioned(&averageLabel_, averageCombo_, &averageHelp_, HelpTopic::TfAverage));
    {
        auto *box = new QWidget(this);
        auto *h = new QHBoxLayout(box);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(6);
        resetButton_->setParent(box);
        h->addWidget(resetButton_);
        h->addWidget(new HelpButton(HelpTopic::TfReset, box), 0, Qt::AlignVCenter);
        avg->addWidget(box);
    }
    bar->addWidget(asWidget(avg, this));

    // Delay: value, automatic on/off, measure now (only when automatic is off).
    delayValue_ = new QLabel(this);
    delayValue_->setObjectName(QStringLiteral("valueChip"));
    delayValue_->setMinimumHeight(theme::kControlHeight);
    delayValue_->setMinimumWidth(96);
    delayValue_->setAlignment(Qt::AlignCenter);
    auto *delayRow = new QHBoxLayout;
    delayRow->setSpacing(8);
    delayRow->addWidget(captioned(&delayTitle_, delayValue_, &delayHelp_, HelpTopic::TfDelay));
    autoDelayButton_ = new QPushButton(this);
    theme::pill(autoDelayButton_);
    findDelayButton_ = new QPushButton(this);
    theme::secondary(findDelayButton_);
    delayRow->addWidget(autoDelayButton_);
    delayRow->addWidget(new HelpButton(HelpTopic::TfAutoDelay, this), 0, Qt::AlignVCenter);
    {
        auto *box = new QWidget(this);
        auto *h = new QHBoxLayout(box);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(6);
        findDelayButton_->setParent(box);
        h->addWidget(findDelayButton_);
        h->addWidget(new HelpButton(HelpTopic::TfFindDelay, box), 0, Qt::AlignVCenter);
        delayRow->addWidget(box);
    }
    bar->addWidget(asWidget(delayRow, this));

    detailsButton_ = new QPushButton(this);
    theme::pill(detailsButton_);
    {
        auto *dg = new QHBoxLayout;
        dg->setSpacing(6);
        dg->addWidget(detailsButton_);
        dg->addWidget(new HelpButton(HelpTopic::Details, this), 0, Qt::AlignVCenter);
        bar->addWidget(asWidget(dg, this));
    }
    layout->addWidget(barBox);

    // ---- Details ----
    auto *details = new QFrame(this);
    details->setObjectName(QStringLiteral("detailsBox"));
    details_ = details;
    auto *row = new QHBoxLayout(details);
    row->setContentsMargins(14, 10, 14, 10);
    row->setSpacing(24);
    fftCombo_ = new QComboBox(details);
    rangeCombo_ = new QComboBox(details);
    row->addWidget(captioned(&fftLabel_, fftCombo_, &fftHelp_, HelpTopic::TfFft));
    HelpButton *rangeHelp = nullptr;
    row->addWidget(captioned(&rangeLabel_, rangeCombo_, &rangeHelp, HelpTopic::TfRange));
    graphsLabel_ = new QLabel(details);
    phaseButton_ = new QPushButton(details);
    coherenceButton_ = new QPushButton(details);
    theme::pill(phaseButton_);
    theme::pill(coherenceButton_);
    auto *gh = new QHBoxLayout;
    gh->setSpacing(8);
    gh->addWidget(graphsLabel_);
    gh->addSpacing(4);
    gh->addWidget(phaseButton_);
    gh->addWidget(new HelpButton(HelpTopic::TfShowPhase, details), 0, Qt::AlignVCenter);
    gh->addSpacing(6);
    gh->addWidget(coherenceButton_);
    gh->addWidget(new HelpButton(HelpTopic::TfShowCoherence, details), 0, Qt::AlignVCenter);
    gh->addSpacing(6);
    overlayButton_ = new QPushButton(details);
    theme::pill(overlayButton_);
    gh->addWidget(overlayButton_);
    gh->addWidget(new HelpButton(HelpTopic::TfShowOverlay, details), 0, Qt::AlignVCenter);
    gh->addSpacing(6);
    rtaButton_ = new QPushButton(details);
    theme::pill(rtaButton_);
    gh->addWidget(rtaButton_);
    gh->addWidget(new HelpButton(HelpTopic::TfShowRta, details), 0, Qt::AlignVCenter);
    gh->addSpacing(6);
    impulseButton_ = new QPushButton(details);
    theme::pill(impulseButton_);
    gh->addWidget(impulseButton_);
    gh->addWidget(new HelpButton(HelpTopic::TfShowImpulse, details), 0, Qt::AlignVCenter);
    impulseSpanCombo_ = new QComboBox(details);
    for (int ms : {20, 50, 100, 200, 500})
        impulseSpanCombo_->addItem(QString(), ms);
    impulseSpanBox_ = impulseSpanCombo_;
    gh->addWidget(impulseSpanCombo_);
    row->addLayout(gh);
    row->addStretch(1);
    layout->addWidget(details);
    for (QComboBox *c : {smoothingCombo_, averageCombo_, fftCombo_, rangeCombo_}) {
        c->setSizeAdjustPolicy(QComboBox::AdjustToContents);  // never cut the text
        c->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
        c->setMinimumWidth(130);
    }

    // ---- Graphs: magnitude (largest), phase, coherence. One frequency scale,
    // under the lowest graph shown; title and "?" inside each graph. ----
    // The band with the levels, the delays and the values under the mouse.
    auto *readoutRow = new QHBoxLayout;
    readoutRow->setSpacing(6);
    readout_ = new TransferReadout(this);
    readoutRow->addWidget(readout_, 1);
    readoutHelp_ = new HelpButton(HelpTopic::TfReadout, this);
    readoutRow->addWidget(readoutHelp_, 0, Qt::AlignTop);
    layout->addLayout(readoutRow);
    readout_->hide();
    readoutHelp_->hide();  // no empty row while there is nothing to read

    splitter_ = new QSplitter(Qt::Vertical, this);
    splitter_->setHandleWidth(6);
    splitter_->setChildrenCollapsible(false);
    magnitude_ = new SpectrumView(splitter_);
    magnitude_->setUnit(QStringLiteral("dB"));
    phase_ = new SpectrumView(splitter_);
    phase_->setUnit(QStringLiteral("°"));
    phase_->setLevelRange(-180.0f, 180.0f);
    phase_->setValueStep(90.0f);
    coherence_ = new SpectrumView(splitter_);
    coherence_->setUnit(QStringLiteral("%"));
    coherence_->setLevelRange(0.0f, 100.0f);
    coherence_->setValueStep(50.0f);
    magnitudeHelp_ = new HelpButton(HelpTopic::TfMagnitude, magnitude_);
    phaseHelp_ = new HelpButton(HelpTopic::TfPhase, phase_);
    coherenceHelp_ = new HelpButton(HelpTopic::TfCoherence, coherence_);
    rtaView_ = new SpectrumView(splitter_);
    rtaView_->setLevelRange(-100.0f, 0.0f);
    rtaView_->setMinimumHeight(110);
    for (SpectrumView *v : {magnitude_, phase_, coherence_, rtaView_}) {
        v->setUnitLabelVisible(false);
        splitter_->addWidget(v);
        // The graphs share the frequency axis: zooming one zooms all.
        connect(v->zoom(), &GraphZoom::xChanged, this, [this, v](double lo, double hi) {
            for (SpectrumView *o : {magnitude_, phase_, coherence_, rtaView_})
                if (o != v)
                    o->showFrequencies(lo, hi);
        });
        // One cursor for all: the band above shows the values.
        connect(v, &SpectrumView::hoverHz, this, &TransferPanel::setCursor);
    }
    for (SpectrumView *v : {magnitude_, phase_, coherence_})
        v->setHoverBoxVisible(false);
    phaseBox_ = phase_;
    coherenceBox_ = coherence_;
    splitter_->setStretchFactor(0, 5);
    splitter_->setStretchFactor(1, 3);
    splitter_->setStretchFactor(2, 3);
    splitter_->setStretchFactor(3, 4);
    splitter_->setSizes({5000, 3000, 2600, 3600});
    phase_->setLegendVisible(false);
    coherence_->setLegendVisible(false);
    impulse_ = new TimeGraph(splitter_);
    magnitudeWindow_ = new GraphWindow(magnitude_, splitter_);
    phaseWindow_ = new GraphWindow(phase_, splitter_);
    coherenceWindow_ = new GraphWindow(coherence_, splitter_);
    impulseWindow_ = new GraphWindow(impulse_, splitter_);
    rtaWindow_ = new GraphWindow(rtaView_, splitter_);
    rtaView_->zoom()->setFitHandler([this] { rtaView_->fitValues(); });
    rtaCorner_ = rtaWindow_->corner(new HelpButton(HelpTopic::TfRtaGraph, rtaView_), rtaView_->zoom()->buttons());
    // Zoom buttons in each title row (the horizontal axis is shared by the three).
    magnitude_->zoom()->setFitHandler([this] { magnitude_->fitValues(); });
    magnitudeCorner_ = magnitudeWindow_->corner(magnitudeHelp_, magnitude_->zoom()->buttons());
    // One set of zoom buttons, on the magnitude: the graphs zoom together.
    phase_->zoom()->buttons()->hide();
    coherence_->zoom()->buttons()->hide();
    phaseCorner_ = phaseWindow_->corner(phaseHelp_);
    coherenceCorner_ = coherenceWindow_->corner(coherenceHelp_);
    impulse_->setTitle(QString(), impulseWindow_->corner(new HelpButton(HelpTopic::TfImpulse, impulse_), impulse_->zoom()->buttons()));
    for (GraphWindow *w : {magnitudeWindow_, phaseWindow_, coherenceWindow_, impulseWindow_, rtaWindow_})
        connect(w, &GraphWindow::placeChanged, this, &TransferPanel::updateAxes);
    impulse_->setMinimumHeight(120);
    splitter_->addWidget(impulse_);
    splitter_->setStretchFactor(4, 3);
    splitter_->setSizes({5000, 3000, 2600, 3600, 3000});
    layout->addWidget(splitter_, 1);

    fillCombos();
    retranslateUi();
    loadSettings();

    connect(smoothingCombo_, &QComboBox::currentIndexChanged, this, [this] {
        rebuildSmoother();
        saveSettings();
        updateDisplay();
    });
    connect(averageCombo_, &QComboBox::currentIndexChanged, this, [this] {
        rebuildAnalysis();
        saveSettings();
    });
    connect(fftCombo_, &QComboBox::currentIndexChanged, this, [this] {
        rebuildAnalysis();
        saveSettings();
    });
    connect(rangeCombo_, &QComboBox::currentIndexChanged, this, [this] {
        const int r = kRanges[std::clamp(rangeCombo_->currentIndex(), 0, 2)];
        magnitude_->setLevelRange(-float(r), float(r));
        magnitude_->setValueStep(r >= 60 ? 20.0f : r >= 30 ? 10.0f : 5.0f);
        saveSettings();
    });
    connect(resetButton_, &QPushButton::clicked, this, &TransferPanel::resetAverages);
    connect(autoDelayButton_, &QPushButton::toggled, this, [this](bool on) {
        findDelayButton_->parentWidget()->setVisible(!on);
        saveSettings();
    });
    connect(findDelayButton_, &QPushButton::clicked, this, [this] { findDelays(true); });
    connect(detailsButton_, &QPushButton::toggled, this, [this](bool on) {
        details_->setVisible(on);
        saveSettings();
    });
    connect(phaseButton_, &QPushButton::toggled, this, [this](bool on) {
        phaseWindow_->setShown(on);
        updateAxes();
        saveSettings();
    });
    connect(impulseButton_, &QPushButton::toggled, this, [this](bool on) {
        impulseWindow_->setShown(on);
        impulseSpanBox_->setVisible(on);
        saveSettings();
        updateDisplay();
    });
    connect(impulseSpanCombo_, &QComboBox::currentIndexChanged, this, [this] {
        saveSettings();
        updateDisplay();
    });
    connect(overlayButton_, &QPushButton::toggled, this, [this] {
        saveSettings();
        updateDisplay();
    });
    connect(rtaButton_, &QPushButton::toggled, this, [this](bool on) {
        rtaWindow_->setShown(on);
        updateAxes();
        saveSettings();
    });
    connect(coherenceButton_, &QPushButton::toggled, this, [this](bool on) {
        coherenceWindow_->setShown(on);
        updateAxes();
        saveSettings();
    });
    if (library_)
        connect(library_, &TraceLibrary::changed, this, &TransferPanel::updateDisplay);
    emit rangeCombo_->currentIndexChanged(rangeCombo_->currentIndex());
    updateDisplay();
    arranger_ = new GraphArranger(splitter_, QStringLiteral("transfer/graphs"),
                                  {{QStringLiteral("transfer.magnitude"), magnitudeWindow_},
                                   {QStringLiteral("transfer.phase"), phaseWindow_},
                                   {QStringLiteral("transfer.coherence"), coherenceWindow_},
                                   {QStringLiteral("transfer.rta"), rtaWindow_},
                                   {QStringLiteral("transfer.impulse"), impulseWindow_}},
                                  &CustomPanel::instrumentTitle, true, this);
    connect(arranger_, &GraphArranger::orderChanged, this, &TransferPanel::updateAxes);
    arranger_->restore();
}

QList<std::pair<QString, GraphWindow *>> TransferPanel::graphWindows() const
{
    return {{QStringLiteral("transfer.magnitude"), magnitudeWindow_},
            {QStringLiteral("transfer.phase"), phaseWindow_},
            {QStringLiteral("transfer.coherence"), coherenceWindow_},
            {QStringLiteral("transfer.impulse"), impulseWindow_},
            {QStringLiteral("transfer.rta"), rtaWindow_}};
}

void TransferPanel::arrangeGraphs()
{
    arranger_->openDialog(this);
}

void TransferPanel::fillCombos()
{
    const QSignalBlocker b1(fftCombo_);
    fftCombo_->clear();
    for (int n : kFftSizes)
        fftCombo_->addItem(QString::number(n), n);
}

void TransferPanel::loadSettings()
{
    loading_ = true;
    QSettings s;
    smoothingCombo_->setCurrentIndex(std::clamp(s.value(key("smoothing"), 2).toInt(), 0, 4));
    averageCombo_->setCurrentIndex(std::clamp(s.value(key("average"), 2).toInt(), 0, 6));
    const int fft = fftCombo_->findData(s.value(key("fftSize"), 16384).toInt());
    fftCombo_->setCurrentIndex(fft < 0 ? 1 : fft);
    rangeCombo_->setCurrentIndex(std::clamp(s.value(key("range"), 1).toInt(), 0, 2));
    autoDelayButton_->setChecked(s.value(key("autoDelay"), true).toBool());
    detailsButton_->setChecked(s.value(key("detailsOpen"), false).toBool());
    details_->setVisible(detailsButton_->isChecked());
    phaseButton_->setChecked(s.value(key("showPhase"), true).toBool());
    coherenceButton_->setChecked(s.value(key("showCoherence"), true).toBool());
    phaseWindow_->setShown(phaseButton_->isChecked());
    coherenceWindow_->setShown(coherenceButton_->isChecked());
    impulseButton_->setChecked(s.value(key("showImpulse"), false).toBool());
    overlayButton_->setChecked(s.value(key("coherenceOnMagnitude"), true).toBool());
    rtaButton_->setChecked(s.value(key("showRta"), false).toBool());
    rtaWindow_->setShown(rtaButton_->isChecked());
    impulseWindow_->setShown(impulseButton_->isChecked());
    impulseSpanCombo_->setCurrentIndex(std::max(0, impulseSpanCombo_->findData(s.value(key("impulseSpanMs"), 50).toInt())));
    impulseSpanBox_->setVisible(impulseButton_->isChecked());
    findDelayButton_->setVisible(!autoDelayButton_->isChecked());
    updateAxes();
    loading_ = false;
}

void TransferPanel::saveSettings() const
{
    if (loading_)
        return;
    QSettings s;
    s.setValue(key("smoothing"), smoothingCombo_->currentIndex());
    s.setValue(key("average"), averageCombo_->currentIndex());
    s.setValue(key("fftSize"), fftCombo_->currentData().toInt());
    s.setValue(key("range"), rangeCombo_->currentIndex());
    s.setValue(key("autoDelay"), autoDelayButton_->isChecked());
    s.setValue(key("detailsOpen"), detailsButton_->isChecked());
    s.setValue(key("showPhase"), phaseButton_->isChecked());
    s.setValue(key("showCoherence"), coherenceButton_->isChecked());
    s.setValue(key("showImpulse"), impulseButton_->isChecked());
    s.setValue(key("coherenceOnMagnitude"), overlayButton_->isChecked());
    s.setValue(key("showRta"), rtaButton_->isChecked());
    s.setValue(key("impulseSpanMs"), impulseSpanCombo_->currentData().toInt());
}

dsp::TransferConfig TransferPanel::analysisConfig() const
{
    dsp::TransferConfig c;
    c.sampleRate = sampleRate_;
    c.fftSize = static_cast<std::size_t>(fftCombo_->currentData().toInt());
    if (c.fftSize == 0)
        c.fftSize = 16384;
    c.hop = c.fftSize / 4;
    c.window = dsp::WindowType::Hann;
    const AveragePreset &p = kAveragePresets[std::clamp(averageCombo_->currentIndex(), 0, 6)];
    c.average = p.mode;
    c.averageAmount = p.amount;
    return c;
}

void TransferPanel::updateColors(const QList<AnalysisChannel> &channels)
{
    for (auto &c : channels_)
        for (const auto &n : channels)
            if (n.input == c.input)
                c.color = n.color;
    for (auto &p : pairs_)
        for (const auto &n : channels)
            if (n.input == p.mic)
                p.color = n.shownColor();
    updateDisplay();
}

void TransferPanel::setChannels(const QList<AnalysisChannel> &channels, double sampleRate, int totalChannels,
                                const QString &device)
{
    channels_ = channels;
    sampleRate_ = sampleRate > 0 ? sampleRate : 48000.0;
    totalChannels_ = totalChannels;
    device_ = device;
    referenceInput_ = -1;
    for (const auto &c : channels)
        if (c.role == InputRole::Reference) {
            referenceInput_ = c.input;
            break;
        }
    pairs_.clear();
    if (referenceInput_ >= 0)
        for (int i = 0; i < channels.size(); ++i)
            if (channels[i].role == InputRole::Mic) {
                Pair p;
                p.mic = channels[i].input;
                p.name = channels[i].name;
                p.color = channels[i].shownColor();
                p.correction = channels[i].correction;
                p.micName = channels[i].micName;
                p.micAccuracy = channels[i].micAccuracy;
                pairs_.push_back(std::move(p));
            }
    rebuildAnalysis();
}

void TransferPanel::Pair::correct(dsp::CrossSpectra &s) const
{
    // The mic signal Y is divided by the mic's response C: Gxy -> Gxy / C,
    // Gyy -> Gyy / |C|^2 (coherence is unchanged).
    if (!correction || correction->empty())
        return;
    constexpr double kDegToRad = 0.017453292519943295;
    const bool phase = correction->hasPhase();
    for (std::size_t k = 0; k < s.gxy.size(); ++k) {
        const double f = static_cast<double>(k) * s.binHz;
        const double g = std::pow(10.0, -correction->db(f) / 20.0);
        const std::complex<double> c = std::polar(g, phase ? -correction->phaseDeg(f) * kDegToRad : 0.0);
        s.gxy[k] *= c;
        s.gyy[k] *= g * g;
    }
}

void TransferPanel::rebuildAnalysis()
{
    const dsp::TransferConfig c = analysisConfig();
    std::size_t window = 1024;
    while (window < static_cast<std::size_t>(sampleRate_ * 1.4))
        window *= 2;
    for (Pair &p : pairs_) {
        const std::size_t delay = p.analyzer ? p.analyzer->delay() : 0;
        p.analyzer = std::make_unique<dsp::TransferAnalyzer>(c);
        p.analyzer->setDelay(delay);
        if (!p.finder.configured())
            p.finder.configure(window, window / 2);
    }
    const auto &preset = kAveragePresets[std::clamp(averageCombo_->currentIndex(), 0, 6)];
    resetButton_->parentWidget()->setVisible(preset.mode == dsp::AverageMode::Fixed || preset.mode == dsp::AverageMode::Infinite);
    anyFrames_ = false;
    refPower_ = 0.0;
    framesSeen_ = 0;
    for (Pair &p : pairs_)
        p.micPower = 0.0;
    readout_->setVisible(!pairs_.empty());
    readoutHelp_->setVisible(!pairs_.empty());
    medianCoherence_ = 1.0;
    rebuildSmoother();
    updateDelayLabel();
    updateDisplay();
}

void TransferPanel::rebuildSmoother()
{
    const double high = std::min(20000.0, sampleRate_ * 0.45);
    gridHz_ = dsp::logFrequencies(kLowHz, high, kPointsPerOctave);
    const dsp::TransferConfig c = analysisConfig();
    smootherBins_ = c.fftSize / 2 + 1;
    smoother_.configure(smootherBins_, sampleRate_ / static_cast<double>(c.fftSize), gridHz_,
                        kSmoothing[std::clamp(smoothingCombo_->currentIndex(), 0, 4)]);
    for (SpectrumView *v : {magnitude_, phase_, coherence_})
        v->setFrequencyRange(kLowHz, high);
}

void TransferPanel::updateAxes()
{
    // Frequency numbers only under the lowest frequency graph shown (the order
    // can be changed). A graph elsewhere (its own window, the custom screen)
    // always has them.
    const std::pair<SpectrumView *, bool> views[] = {{magnitude_, true},
                                                     {phase_, phaseButton_->isChecked()},
                                                     {coherence_, coherenceButton_->isChecked()},
                                                     {rtaView_, rtaButton_->isChecked()}};
    SpectrumView *lowest = nullptr;
    int lowestAt = -1;
    for (const auto &[v, shown] : views) {
        const int at = splitter_->indexOf(v);
        if (shown && at > lowestAt) {
            lowestAt = at;
            lowest = v;
        }
    }
    for (const auto &[v, shown] : views)
        v->setFrequencyLabelsVisible(v == lowest || splitter_->indexOf(v) < 0);
}

void TransferPanel::setAutoDelay(bool on)
{
    autoDelayButton_->setChecked(on);
}

void TransferPanel::resetAverages()
{
    for (Pair &p : pairs_)
        if (p.analyzer)
            p.analyzer->resetAverage();
    updateDisplay();
}

void TransferPanel::setTraceVisible(int input, bool visible)
{
    for (Pair &p : pairs_)
        if (p.mic == input)
            p.visible = visible;
    updateDisplay();
}

void TransferPanel::feed(const float *interleaved, std::size_t frames)
{
    if (pairs_.empty() || referenceInput_ < 0 || referenceInput_ >= totalChannels_ || frames == 0)
        return;
    const auto stride = static_cast<std::size_t>(totalChannels_);
    ref_.resize(frames);
    mic_.resize(frames);
    double sum = 0.0;
    for (std::size_t f = 0; f < frames; ++f) {
        ref_[f] = interleaved[f * stride + static_cast<std::size_t>(referenceInput_)];
        sum += static_cast<double>(ref_[f]) * ref_[f];
    }
    // About one second of smoothing.
    const double a = std::min(1.0, static_cast<double>(frames) / sampleRate_);
    refPower_ += a * (sum / static_cast<double>(frames) - refPower_);
    framesSeen_ += frames;
    std::size_t produced = 0;
    for (Pair &p : pairs_) {
        if (p.mic >= totalChannels_)
            continue;
        double micSum = 0.0;
        for (std::size_t f = 0; f < frames; ++f) {
            mic_[f] = interleaved[f * stride + static_cast<std::size_t>(p.mic)];
            micSum += static_cast<double>(mic_[f]) * mic_[f];
        }
        p.micPower += a * (micSum / static_cast<double>(frames) - p.micPower);
        produced += p.analyzer->push(ref_.data(), mic_.data(), frames);
        p.finder.push(ref_.data(), mic_.data(), frames);
    }
    // Delay: look often until it is known, then about once a second.
    samplesSinceDelayCheck_ += frames;
    bool unknown = false;
    for (const Pair &p : pairs_)
        unknown = unknown || !p.delayKnown;
    const double every = unknown ? 0.5 : 1.0;
    if (samplesSinceDelayCheck_ >= static_cast<std::size_t>(sampleRate_ * every)) {
        samplesSinceDelayCheck_ = 0;
        if (autoDelayButton_->isChecked() || unknown)
            findDelays(false);
    }
    if (produced > 0) {
        anyFrames_ = true;
        updateDisplay();
    }
}

void TransferPanel::findDelays(bool manual)
{
    for (Pair &p : pairs_) {
        if (!p.finder.ready())
            continue;
        const dsp::DelayEstimate e = p.finder.estimate();
        if (!e.found) {
            if (manual)
                p.notFound = true;
            continue;
        }
        p.notFound = false;
        const auto d = static_cast<std::size_t>(std::lround(e.samples));
        const std::size_t current = p.analyzer->delay();
        const std::size_t diff = d > current ? d - current : current - d;
        if (manual || !p.delayKnown) {
            p.analyzer->setDelay(d);
            p.delayKnown = true;
            p.pendingCount = 0;
        } else if (diff > 1) {
            // Automatic: follow a change only when it is seen twice in a row.
            const std::size_t pd = d > p.pendingDelay ? d - p.pendingDelay : p.pendingDelay - d;
            if (p.pendingCount > 0 && pd <= 1)
                ++p.pendingCount;
            else {
                p.pendingDelay = d;
                p.pendingCount = 1;
            }
            if (p.pendingCount >= 2) {
                p.analyzer->setDelay(d);
                p.pendingCount = 0;
            }
        } else {
            p.pendingCount = 0;
        }
    }
    updateDelayLabel();
}

void TransferPanel::updateDelayLabel()
{
    QStringList parts;
    for (const Pair &p : pairs_) {
        const QString v = delayText(p);
        parts << (pairs_.size() > 1 ? p.name + QStringLiteral(": ") + v : v);
    }
    delayValue_->setText(parts.isEmpty() ? QStringLiteral("—") : parts.join(QStringLiteral("  ·  ")));
    const bool enabled = !pairs_.empty();
    findDelayButton_->setEnabled(enabled);
    emit captureAvailable(enabled);
}

void TransferPanel::updateDisplay()
{
    QList<SpectrumView::Trace> mags, phases, cohs;
    auto add = [&](const QString &name, const QColor &color, const dsp::TransferResult &r, bool faded) {
        SpectrumView::Trace m;
        m.name = name;
        m.color = color;
        m.points = true;
        m.fill = false;
        m.faded = faded;
        m.hz = r.hz;
        SpectrumView::Trace ph = m, co = m;
        m.db = r.magnitudeDb;
        ph.db = r.phaseDeg;
        ph.wrap = true;
        co.db.resize(r.coherence.size());
        for (std::size_t i = 0; i < r.coherence.size(); ++i)
            co.db[i] = r.coherence[i] * 100.0f;
        // Low coherence: the magnitude and the phase are drawn faint there.
        m.weight.assign(r.coherence.begin(), r.coherence.end());
        ph.weight = m.weight;
        mags.append(m);
        phases.append(ph);
        cohs.append(co);
    };

    // Stored traces under the live ones.
    if (library_) {
        const int fraction = kSmoothing[std::clamp(smoothingCombo_->currentIndex(), 0, 4)];
        for (const StoredTrace &t : library_->traces()) {
            if (!t.visible || t.h.size() < 2)
                continue;
            dsp::OctaveSmoother sm;
            sm.configure(t.h.size(), t.binHz, gridHz_, fraction);
            dsp::TransferResult r;
            dsp::transferFromBins(t.h, t.coherence, sm, r);
            add(t.name, t.color, r, true);
        }
    }
    live_.assign(pairs_.size(), {});
    for (std::size_t i = 0; i < pairs_.size(); ++i) {
        const Pair &p = pairs_[i];
        if (!p.visible || !p.analyzer || p.analyzer->frames() == 0)
            continue;
        dsp::CrossSpectra s;
        p.analyzer->spectra(s);
        if (s.gxx.size() != smootherBins_)
            continue;
        p.correct(s);
        dsp::TransferResult r;
        dsp::transferFromSpectra(s, smoother_, r);
        add(p.name, p.color, r, false);
        live_[i] = r;
    }
    // The median coherence of the live traces (the stored ones come first).
    {
        std::vector<float> c;
        for (const SpectrumView::Trace &t : cohs)
            if (!t.faded)
                for (std::size_t i = 0; i < t.db.size(); ++i)
                    if (t.hz[i] >= 100.0f && t.hz[i] <= 10000.0f)
                        c.push_back(t.db[i] / 100.0f);
        if (!c.empty()) {
            std::nth_element(c.begin(), c.begin() + static_cast<std::ptrdiff_t>(c.size() / 2), c.end());
            medianCoherence_ = c[c.size() / 2];
        }
    }
    // Live: the traces that are not stored ones (those come first, faded).
    auto split = [](const QList<SpectrumView::Trace> &all, QList<SpectrumView::Trace> &stored,
                    QList<SpectrumView::Trace> &live) {
        for (const auto &t : all)
            (t.faded ? stored : live).append(t);
    };
    QList<SpectrumView::Trace> storedM, storedP, storedC;
    liveGraphs_ = {};
    split(mags, storedM, liveGraphs_.magnitude);
    split(phases, storedP, liveGraphs_.phase);
    split(cohs, storedC, liveGraphs_.coherence);
    if (compare_) {
        const bool diff = compareMode_ == CompareMode::Difference;
        // A difference of stored traces would not mean anything: they are left out then.
        mags = (diff ? QList<SpectrumView::Trace>() : storedM) +
               compareTraces(liveGraphs_.magnitude, compare_->magnitude, compareMode_, compareB_);
        phases = (diff ? QList<SpectrumView::Trace>() : storedP) +
                 compareTraces(liveGraphs_.phase, compare_->phase, compareMode_, compareB_, true);
        // The coherence is not subtracted: it is shown over the snapshot's.
        cohs = storedC + compareTraces(liveGraphs_.coherence, compare_->coherence,
                                       diff ? CompareMode::Overlay : compareMode_, compareB_);
    }
    magnitude_->setTraces(mags);
    phase_->setTraces(phases);
    coherence_->setTraces(cohs);
    // The coherence of the live traces also on the magnitude graph.
    QList<SpectrumView::Trace> overlay;
    if (overlayButton_->isChecked())
        for (const SpectrumView::Trace &t : cohs)
            if (!t.faded)
                overlay << t;
    magnitude_->setOverlay(overlay);
    updateReadout();
    if (impulseButton_->isChecked() || impulseWindow_->isLent() || impulseWindow_->isDetached())
        updateImpulse();

    QString empty;
    if (channels_.isEmpty())
        empty = QString();
    else if (referenceInput_ < 0 || pairs_.empty())
        empty = tr("To measure a transfer function, set one input to \"Reference signal\" and at least one to "
                   "\"Measurement mic\" in I/O setup.");
    else if (!anyFrames_)
        empty = tr("Waiting for sound. Press ▶ Generate in the signal generator.");
    magnitude_->setEmptyText(empty);
}

void TransferPanel::updateImpulse()
{
    // The impulse response of each pair: inverse FFT of H = Gxy / Gxx. The
    // reference is delayed by the measured delay, so the direct sound is near
    // 0 ms; a few milliseconds before it are shown too (from the end of the
    // circular result).
    const double spanS = impulseSpanCombo_->currentData().toInt() / 1000.0;
    const double preS = std::min(0.005, spanS * 0.1);
    QList<TimeGraph::Series> series;
    float peak = 0;
    for (const Pair &p : pairs_) {
        if (!p.visible || !p.analyzer || p.analyzer->frames() == 0)
            continue;
        dsp::CrossSpectra s;
        p.analyzer->spectra(s);
        if (s.gxx.size() < 2)
            continue;
        p.correct(s);
        const std::size_t n = (s.gxx.size() - 1) * 2;
        const dsp::RealFft fft(n);
        std::vector<std::complex<float>> h(s.gxx.size());
        for (std::size_t k = 0; k < h.size(); ++k)
            h[k] = std::complex<float>(s.gxy[k] / (s.gxx[k] + 1e-30));
        h[0] = 0;  // no DC
        std::vector<float> ir(n);
        fft.inverse(h.data(), ir.data());
        const double fs = s.binHz * static_cast<double>(n);
        const auto pre = std::min(n / 4, static_cast<std::size_t>(preS * fs));
        const auto post = std::min(n - pre, static_cast<std::size_t>(spanS * fs) + 1);
        TimeGraph::Series ser;
        ser.values.reserve(pre + post);
        for (std::size_t i = n - pre; i < n; ++i)
            ser.values.push_back(ir[i]);
        for (std::size_t i = 0; i < post; ++i)
            ser.values.push_back(ir[i]);
        for (float v : ser.values)
            peak = std::max(peak, std::abs(v));
        ser.startSeconds = -static_cast<double>(pre) / fs;
        ser.stepSeconds = 1.0 / fs;
        ser.color = p.color;
        ser.width = 1.3;
        series.append(std::move(ser));
    }
    // One scale for all: the loudest peak is 1.
    if (peak > 0)
        for (TimeGraph::Series &ser : series)
            for (float &v : ser.values)
                v /= peak;
    impulse_->setRange(-preS, spanS, -1.0, 1.0);
    impulse_->setValueStep(0.5);
    impulse_->setSeries(series);
}

QList<TransferPanel::RawTransfer> TransferPanel::rawTransfers() const
{
    QList<RawTransfer> out;
    for (const Pair &p : pairs_) {
        if (!p.analyzer || p.analyzer->frames() == 0)
            continue;
        dsp::CrossSpectra s;
        p.analyzer->spectra(s);
        RawTransfer r;
        r.input = p.mic;
        r.name = p.name;
        r.frames = s.frames;
        r.take.binHz = s.binHz;
        r.take.h.resize(s.gxx.size());
        r.take.coherence.resize(s.gxx.size());
        for (std::size_t k = 0; k < s.gxx.size(); ++k) {
            r.take.h[k] = s.gxy[k] / (s.gxx[k] + 1e-30);
            r.take.coherence[k] = std::clamp(std::norm(s.gxy[k]) / (s.gxx[k] * s.gyy[k] + 1e-30), 0.0, 1.0);
        }
        out.append(std::move(r));
    }
    return out;
}

void TransferPanel::capture()
{
    if (captureQuiet(QString()).isEmpty())
        QMessageBox::information(this, tr("Capture"), tr("There is no result to capture yet. Start the measurement "
                                                         "and the signal generator first."));
}

QList<StoredTrace> TransferPanel::captureQuiet(const QString &tag)
{
    QList<StoredTrace> added;
    for (const Pair &p : pairs_) {
        if (!p.visible || !p.analyzer || p.analyzer->frames() == 0)
            continue;
        StoredTrace t = currentTrace(p);
        if (!tag.isEmpty())
            t.name = tag + QLatin1Char(' ') + t.name;
        t.color = library_->nextColor();
        if (library_->add(t))
            added << library_->traces().last();
    }
    return added;
}

QJsonObject TransferPanel::webState() const
{
    QJsonArray mics;
    for (const Pair &p : pairs_) {
        if (!p.visible || !p.analyzer || p.analyzer->frames() == 0)
            continue;
        const StoredTrace t = currentTrace(p);
        QJsonArray f, db, coh;
        const auto round = [](double v, double step) {
            return std::isfinite(v) ? QJsonValue(std::round(v / step) * step) : QJsonValue();
        };
        for (const tracetools::BandValue &b : tracetools::bandValues(t, 12)) {
            f << round(b.centerHz, 0.1);
            db << round(b.db, 0.01);
            coh << round(b.coherence, 0.001);
        }
        mics << QJsonObject{{QStringLiteral("name"), p.name},
                            {QStringLiteral("color"), p.color.name()},
                            {QStringLiteral("delayMs"), t.delayMs},
                            {QStringLiteral("f"), f},
                            {QStringLiteral("db"), db},
                            {QStringLiteral("coh"), coh}};
    }
    return QJsonObject{{QStringLiteral("canCapture"), !mics.isEmpty()}, {QStringLiteral("mics"), mics}};
}

StoredTrace TransferPanel::currentTrace(const Pair &p) const
{
    {
        dsp::CrossSpectra s;
        p.analyzer->spectra(s);
        p.correct(s);
        StoredTrace t;
        t.measured = QDateTime::currentDateTime();
        t.name = p.name + QLatin1Char(' ') + QTime::currentTime().toString(QStringLiteral("HH:mm:ss"));
        t.color = p.color;
        t.device = device_;
        t.mic = p.name;
        t.micProfile = p.micName;
        t.micCalibration = p.micAccuracy;
        for (const auto &c : channels_)
            if (c.input == referenceInput_)
                t.reference = c.name;
        t.sampleRate = sampleRate_;
        t.fftSize = static_cast<int>(p.analyzer->config().fftSize);
        t.averageFrames = static_cast<int>(s.frames);
        t.delayMs = p.analyzer->delay() * 1000.0 / sampleRate_;
        t.binHz = s.binHz;
        t.h.resize(s.gxx.size());
        t.coherence.resize(s.gxx.size());
        for (std::size_t k = 0; k < s.gxx.size(); ++k) {
            t.h[k] = s.gxy[k] / (s.gxx[k] + 1e-30);
            t.coherence[k] = std::clamp(std::norm(s.gxy[k]) / (s.gxx[k] * s.gyy[k] + 1e-30), 0.0, 1.0);
        }
        return t;
    }
}

bool TransferPanel::hasResult() const
{
    for (const Pair &p : pairs_)
        if (p.analyzer && p.analyzer->frames() > 0)
            return true;
    for (const StoredTrace &t : library_->traces())
        if (t.visible)
            return true;
    return false;
}

ReportSection TransferPanel::reportSection() const
{
    ReportSection r;
    r.kind = ReportKind::Transfer;
    r.title = tr("Transfer function");
    QString reference = tr("none");
    for (const auto &c : channels_)
        if (c.input == referenceInput_)
            reference = c.name;
    r.lines << tr("Reference signal: %1").arg(reference)
            << tr("Smoothing: %1 · Averaging: %2 · FFT size: %3")
                   .arg(smoothingCombo_->currentText(), averageCombo_->currentText(), fftCombo_->currentText())
            << tr("Delay: %1").arg(autoDelayButton_->isChecked() ? tr("followed automatically") : tr("fixed"));
    // The present result of every mic, and the traces shown.
    QList<StoredTrace> traces;
    for (const Pair &p : pairs_) {
        if (!p.analyzer || p.analyzer->frames() == 0)
            continue;
        StoredTrace t = currentTrace(p);
        t.name = tr("%1 (present result)").arg(p.name);
        r.lines << tr("%1: delay %2 ms · %3 frames averaged · %4%5")
                       .arg(p.name, QString::number(t.delayMs, 'f', 2))
                       .arg(t.averageFrames)
                       .arg(p.micName.isEmpty() ? tr("no microphone registered") : p.micName,
                            p.micAccuracy.isEmpty() ? QString() : QStringLiteral(" · ") + p.micAccuracy);
        traces << t;
    }
    const qsizetype present = traces.size();
    for (const StoredTrace &t : library_->traces())
        if (t.visible)
            traces << t;

    // What the numbers say: the present results (or, without any, the traces shown).
    {
        auto points = [](const std::vector<tracetools::BandValue> &bands) {
            std::vector<analysis::TransferPoint> out;
            for (const auto &b : bands)
                out.push_back({b.centerHz, b.db, b.deg, b.coherence});
            return out;
        };
        // When the values are from.
        {
            const dsp::TransferConfig cfg = analysisConfig();
            const AveragePreset &p = kAveragePresets[std::clamp(averageCombo_->currentIndex(), 0, 6)];
            std::size_t frames = 0;
            for (const Pair &pr : pairs_)
                if (pr.analyzer)
                    frames = std::max<std::size_t>(frames, pr.analyzer->frames());
            if (present > 0 && sampleRate_ > 0)
                r.findings << AssessmentText::averagingPeriod(p.mode, p.amount, frames,
                                                              static_cast<double>(cfg.hop) / sampleRate_,
                                                              static_cast<double>(cfg.fftSize) / sampleRate_);
            else
                r.findings << Finding{Finding::Info, tr("Time of the values: the traces shown (measured at the time "
                                                        "in the table of traces).")};
        }
        const qsizetype count = present > 0 ? present : traces.size();
        for (qsizetype i = 0; i < count; ++i) {
            const StoredTrace &t = traces[i];
            if (count > 1)
                r.findings << Finding{Finding::Heading, t.name};
            const auto thirds = tracetools::bandValues(t, 3);
            r.findings << AssessmentText::transfer(analysis::assessTransfer(points(tracetools::bandValues(t, 24)),
                                                                           points(thirds)));
            ReportBands b{t.name, 0, {}};
            for (const auto &v : thirds)
                b.thirds.push_back({dsp::nominalHz(v.centerHz), v.db});
            r.bands << b;
        }
    }

    r.pictures << ReportPicture{tr("Magnitude"), renderGraph(magnitude_)};
    if (phaseButton_->isChecked())
        r.pictures << ReportPicture{tr("Phase"), renderGraph(phase_, QSize(1400, 360))};
    if (coherenceButton_->isChecked())
        r.pictures << ReportPicture{tr("Coherence"), renderGraph(coherence_, QSize(1400, 300))};
    if (impulseButton_->isChecked())
        r.pictures << ReportPicture{tr("Impulse response (after the delay)"), renderGraph(impulse_, QSize(1400, 400))};
    if (rtaButton_->isChecked())
        r.pictures << ReportPicture{tr("Spectrum (RTA)"), renderGraph(rtaView_, QSize(1400, 400))};

    // Stored traces shown.
    ReportTable list;
    list.title = tr("Traces shown");
    list.rows << QStringList{tr("Name"), tr("Measured"), tr("Microphone"), tr("Calibration"), tr("Delay (ms)"),
                             tr("Frames")};
    for (const StoredTrace &t : library_->traces())
        if (t.visible)
            list.rows << QStringList{t.name, t.measured.toLocalTime().toString(QStringLiteral("yyyy-MM-dd HH:mm")),
                                     t.micProfile.isEmpty() ? QStringLiteral("—") : t.micProfile,
                                     t.micCalibration.isEmpty() ? QStringLiteral("—") : t.micCalibration,
                                     QString::number(t.delayMs, 'f', 2), QString::number(t.averageFrames)};
    if (list.rows.size() > 1)
        r.tables << list;

    auto num = [](double v, int digits) { return reportNumber(v, digits); };
    // Octave bands: the magnitude of every result side by side.
    if (!traces.isEmpty()) {
        ReportTable oct;
        oct.title = tr("Magnitude per octave band (dB)");
        QStringList heads{tr("Band (Hz)")};
        std::vector<std::vector<tracetools::BandValue>> values;
        for (const StoredTrace &t : traces) {
            heads << t.name;
            values.push_back(tracetools::bandValues(t, 1));
        }
        oct.rows << heads;
        for (std::size_t b = 0; b < values.front().size(); ++b) {
            QStringList row{QString::fromStdString(dsp::nominalLabel(values.front()[b].centerHz))};
            for (const auto &v : values)
                row << (b < v.size() ? num(v[b].db, 1) : QStringLiteral("—"));
            oct.rows << row;
        }
        r.tables << oct;
    }
    // 1/3 octave bands: magnitude, phase and coherence of each result.
    for (const StoredTrace &t : traces) {
        ReportTable third;
        third.title = tr("%1: values per 1/3 octave band").arg(t.name);
        third.rows << QStringList{tr("Band (Hz)"), tr("Magnitude (dB)"), tr("Phase (°)"), tr("Coherence")};
        for (const auto &v : tracetools::bandValues(t, 3))
            third.rows << QStringList{QString::fromStdString(dsp::nominalLabel(v.centerHz)), num(v.db, 1), num(v.deg, 0),
                                      num(v.coherence, 2)};
        r.tables << third;
    }
    r.notes << tr("Magnitude: power average of the frequency response in the band, after the microphone correction. "
                  "Phase: of the sum in the band. Coherence: mean in the band (1 = fully explained by the reference).");
    return r;
}

void TransferPanel::retitleGraphs()
{
    if (compare_ && compareMode_ == CompareMode::Difference) {
        magnitude_->setTitle(tr("Magnitude: live − snapshot") + QStringLiteral("  (dB)"), magnitudeCorner_);
        phase_->setTitle(tr("Phase: live − snapshot") + QStringLiteral("  (°)"), phaseCorner_);
    } else {
        magnitude_->setTitle(tr("Magnitude") + QStringLiteral("  (dB)"), magnitudeCorner_);
        phase_->setTitle(tr("Phase") + QStringLiteral("  (°)"), phaseCorner_);
    }
}

void TransferPanel::setCompare(const Snapshot *snapshot, CompareMode mode, bool showB)
{
    compare_ = snapshot;
    compareMode_ = mode;
    compareB_ = showB;
    retitleGraphs();
    updateDisplay();
}

void TransferPanel::retranslateUi()
{
    smoothingLabel_->setText(tr("Smoothing"));
    averageLabel_->setText(tr("Averaging"));
    resetButton_->setText(tr("Restart average"));
    delayTitle_->setText(tr("Delay"));
    autoDelayButton_->setText(tr("Auto"));
    autoDelayButton_->setToolTip(tr("Follow changes of the delay automatically (e.g. when the mic is moved)."));
    findDelayButton_->setText(tr("Find delay"));
    findDelayButton_->setToolTip(tr("Measure the delay between the reference signal and the mic now."));
    delayValue_->setToolTip(tr("Time the sound needs from the reference signal to the mic. The reference is "
                               "delayed by this much so that both line up."));
    detailsButton_->setText(tr("Details"));
    fftLabel_->setText(tr("FFT size"));
    rangeLabel_->setText(tr("Magnitude range"));
    graphsLabel_->setText(tr("Graphs"));
    phaseButton_->setText(tr("Phase"));
    coherenceButton_->setText(tr("Coherence"));
    impulseButton_->setText(tr("Impulse response"));
    overlayButton_->setText(tr("Coherence on magnitude"));
    overlayButton_->setToolTip(tr("Draws the coherence on the magnitude graph too (dashed, right-hand axis 0–100 %)."));
    rtaButton_->setText(tr("RTA"));
    rtaButton_->setToolTip(tr("Shows the spectrum (RTA) of the inputs under the transfer graphs."));
    rtaView_->setTitle(tr("Spectrum (RTA)") + (rtaUnit_.isEmpty() ? QString() : QStringLiteral("  (") + rtaUnit_ + QStringLiteral(")")),
                       rtaCorner_);
    rtaWindow_->setTitle(tr("Transfer function: spectrum (RTA)"));
    for (int i = 0; i < impulseSpanCombo_->count(); ++i)
        impulseSpanCombo_->setItemText(i, tr("%1 ms").arg(impulseSpanCombo_->itemData(i).toInt()));
    impulse_->setTitle(tr("Impulse response (after the delay)"));
    coherenceButton_->setToolTip(tr("How reliable the result is at each frequency (100 % = fully reliable). "
                                    "Low values mean noise, reverberation or a missing signal."));

    retitleGraphs();
    coherence_->setTitle(tr("Coherence") + QStringLiteral("  (%)"), coherenceCorner_);
    magnitudeWindow_->setTitle(tr("Transfer function: magnitude"));
    phaseWindow_->setTitle(tr("Transfer function: phase"));
    coherenceWindow_->setTitle(tr("Transfer function: coherence"));
    impulseWindow_->setTitle(tr("Transfer function: impulse response"));

    const int s = smoothingCombo_->currentIndex();
    const int a = averageCombo_->currentIndex();
    const int r = rangeCombo_->currentIndex();
    {
        const QSignalBlocker b1(smoothingCombo_), b2(averageCombo_), b3(rangeCombo_);
        smoothingCombo_->clear();
        for (int n : kSmoothing)
            smoothingCombo_->addItem(tr("1/%1 octave").arg(n));
        averageCombo_->clear();
        averageCombo_->addItem(tr("None"));
        averageCombo_->addItem(tr("Short (0.25 s)"));
        averageCombo_->addItem(tr("Medium (1 s)"));
        averageCombo_->addItem(tr("Long (4 s)"));
        averageCombo_->addItem(tr("Last %n frame(s)", nullptr, 8));
        averageCombo_->addItem(tr("Last %n frame(s)", nullptr, 32));
        averageCombo_->addItem(tr("Until reset"));
        rangeCombo_->clear();
        for (int v : kRanges)
            rangeCombo_->addItem(tr("±%1 dB").arg(v));
        smoothingCombo_->setCurrentIndex(std::max(s, 0));
        averageCombo_->setCurrentIndex(std::max(a, 0));
        rangeCombo_->setCurrentIndex(std::max(r, 0));
    }
    for (QComboBox *c : {smoothingCombo_, averageCombo_, fftCombo_, rangeCombo_})
        theme::fitCombo(c);
    updateDelayLabel();
    updateDisplay();
}

void TransferPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

bool TransferPanel::hasWindows() const
{
    return magnitudeWindow_->isDetached() || phaseWindow_->isDetached() || coherenceWindow_->isDetached() ||
           impulseWindow_->isDetached();
}

QString TransferPanel::problemText() const
{
    if (pairs_.empty() || referenceInput_ < 0 || framesSeen_ < static_cast<std::size_t>(sampleRate_ * 3.0))
        return {};
    const double refDb = dsp::levelDb(std::max(refPower_, 1e-20));
    QString refName;
    for (const auto &c : channels_)
        if (c.input == referenceInput_)
            refName = c.name;
    if (refDb < -70.0)
        return tr("Transfer function: the reference input (%1) receives almost no signal (%2 dBFS), so the graphs "
                  "mean nothing. Connect the signal that goes to the speaker also to this input (a loopback "
                  "cable from the output, or the mixer's send), and start the signal generator.")
            .arg(refName)
            .arg(refDb, 0, 'f', 0);
    if (anyFrames_ && medianCoherence_ < 0.3)
        return tr("Transfer function: the coherence is very low (%1 %), so the graphs are not reliable. The mic "
                  "does not hear the reference signal: check that the speaker plays it, that the mic and the "
                  "reference are the right inputs, and that the delay is found.")
            .arg(qRound(medianCoherence_ * 100.0));
    return {};
}

QString TransferPanel::delayText(const Pair &p) const
{
    if (p.notFound)
        return tr("not found");
    if (p.delayKnown && p.analyzer)
        return tr("%1 ms").arg(QLocale().toString(p.analyzer->delay() * 1000.0 / sampleRate_, 'f', 2));
    return QStringLiteral("—");
}

void TransferPanel::setCursor(double hz)
{
    for (SpectrumView *v : {magnitude_, phase_, coherence_, rtaView_})
        v->setCursorHz(hz);
    readout_->setFrequency(hz);
    updateReadout();
}

void TransferPanel::updateReadout()
{
    if (readout_->isHidden())
        return;
    const double hz = readout_->frequency();
    const double refDb = dsp::levelDb(std::max(refPower_, 1e-20));
    QVector<TransferReadout::Row> rows;
    for (std::size_t i = 0; i < pairs_.size(); ++i) {
        const Pair &p = pairs_[i];
        TransferReadout::Row row;
        row.name = p.name;
        row.color = p.color;
        row.micDb = dsp::levelDb(std::max(p.micPower, 1e-20));
        row.refDb = refDb;
        row.delay = delayText(p);
        if (std::isfinite(hz) && i < live_.size() && live_[i].hz.size() >= 2) {
            // The nearest point of the (log-spaced) result.
            const dsp::TransferResult &r = live_[i];
            const auto it = std::lower_bound(r.hz.begin(), r.hz.end(), static_cast<float>(hz));
            std::size_t k = static_cast<std::size_t>(std::clamp<std::ptrdiff_t>(it - r.hz.begin(), 0, static_cast<std::ptrdiff_t>(r.hz.size()) - 1));
            if (k > 0 && std::fabs(std::log(r.hz[k - 1] / hz)) < std::fabs(std::log(r.hz[k] / hz)))
                --k;
            if (k < r.magnitudeDb.size())
                row.magnitudeDb = r.magnitudeDb[k];
            if (k < r.phaseDeg.size())
                row.phaseDeg = r.phaseDeg[k];
            if (k < r.coherence.size())
                row.coherence = r.coherence[k];
        }
        rows << row;
    }
    readout_->setRows(rows);
}

void TransferPanel::setRtaTraces(const QList<SpectrumView::Trace> &traces, float bottomDb, float topDb,
                                 const QString &unit)
{
    if (!rtaButton_->isChecked() && !rtaWindow_->isDetached() && !rtaWindow_->isLent())
        return;
    rtaView_->setLevelRange(bottomDb, topDb);
    rtaView_->setUnit(unit);
    if (unit != rtaUnit_) {
        rtaUnit_ = unit;
        rtaView_->setTitle(tr("Spectrum (RTA)") + QStringLiteral("  (") + rtaUnit_ + QStringLiteral(")"), rtaCorner_);
    }
    rtaView_->setTraces(traces);
}

}  // namespace ap::app
