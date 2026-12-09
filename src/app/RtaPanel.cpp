// SPDX-License-Identifier: GPL-3.0-only
#include "app/CustomPanel.h"
#include "app/GraphArranger.h"
#include "app/RtaPanel.h"

#include "analysis/Assessment.h"
#include "app/AssessmentText.h"
#include "dsp/Weighting.h"

#include "app/SpectrogramView.h"
#include "app/FlowLayout.h"
#include "app/GraphWindow.h"
#include "app/GraphZoom.h"
#include "app/HelpButton.h"
#include "app/Report.h"
#include "dsp/OctaveBands.h"
#include "dsp/Window.h"
#include "app/SpectrumView.h"
#include "app/Theme.h"
#include "dsp/Weighting.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QCheckBox>
#include <QComboBox>
#include <QEvent>
#include <QGridLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QSignalBlocker>
#include <QSplitter>
#include <QToolButton>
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
const AveragePreset kAveragePresets[] = {
    {dsp::AverageMode::None, 0},          {dsp::AverageMode::Exponential, 0.25},
    {dsp::AverageMode::Exponential, 1.0}, {dsp::AverageMode::Exponential, 4.0},
    {dsp::AverageMode::Fixed, 8},         {dsp::AverageMode::Fixed, 32},
    {dsp::AverageMode::Infinite, 0},
};
constexpr int kDefaultAverage = 2;
const int kFractions[] = {1, 3, 6, 12, 24, 48, 0};  // 0 = FFT
constexpr int kDefaultFraction = 3;
const int kFftSizes[] = {4096, 8192, 16384, 32768, 65536};
constexpr int kDefaultFft = 16384;
const int kRangeBottoms[] = {-60, -80, -100, -120, -140};
constexpr int kDefaultRangeBottom = -100;

QString key(const char *name)
{
    return QStringLiteral("rta/") + QLatin1String(name);
}
}  // namespace

QWidget *RtaPanel::captioned(QLabel **caption, QWidget *control, HelpButton **help, HelpTopic topic)
{
    *caption = new QLabel(this);
    HelpButton *h = nullptr;
    if (help)
        h = *help = new HelpButton(topic, this);
    return inlineField(this, *caption, h, control);
}

RtaPanel::RtaPanel(QWidget *parent) : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    // ---- Everyday controls: one row, "label ? [control]" ----
    // Wraps to a second line when the window is narrow, so nothing is cut.
    auto *barBox = new QWidget(this);
    auto *bar = new FlowLayout(barBox, 18, 8);
    resolutionCombo_ = new QComboBox(this);
    averageCombo_ = new QComboBox(this);
    resetButton_ = new QPushButton(this);
    spectrogramButton_ = new QPushButton(this);
    compareButton_ = new QPushButton(this);
    theme::pill(compareButton_);
    detailsButton_ = new QPushButton(this);
    theme::secondary(resetButton_);
    theme::pill(spectrogramButton_);
    theme::pill(detailsButton_);
    bar->addWidget(captioned(&resolutionLabel_, resolutionCombo_, &resolutionHelp_, HelpTopic::RtaResolution));
    auto *avg = new QHBoxLayout;
    avg->setSpacing(8);
    avg->addWidget(captioned(&averageLabel_, averageCombo_, &averageHelp_, HelpTopic::RtaAverage));
    {
        auto *box = new QWidget(this);
        auto *h = new QHBoxLayout(box);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(6);
        resetButton_->setParent(box);
        h->addWidget(resetButton_);
        h->addWidget(new HelpButton(HelpTopic::RtaReset, box), 0, Qt::AlignVCenter);
        avg->addWidget(box);
    }
    bar->addWidget(asWidget(avg, this));
    auto *sg = new QHBoxLayout;
    sg->setSpacing(6);
    sg->addWidget(spectrogramButton_);
    spectrogramHelp_ = new HelpButton(HelpTopic::RtaSpectrogramToggle, this);
    sg->addWidget(spectrogramHelp_, 0, Qt::AlignVCenter);
    bar->addWidget(asWidget(sg, this));
    {
        auto *cg = new QHBoxLayout;
        cg->setSpacing(6);
        cg->addWidget(compareButton_);
        cg->addWidget(new HelpButton(HelpTopic::RtaCompareRef, this), 0, Qt::AlignVCenter);
        bar->addWidget(asWidget(cg, this));
    }
    {
        auto *dg = new QHBoxLayout;
        dg->setSpacing(6);
        dg->addWidget(detailsButton_);
        dg->addWidget(new HelpButton(HelpTopic::Details, this), 0, Qt::AlignVCenter);
        bar->addWidget(asWidget(dg, this));
    }
    layout->addWidget(barBox);

    // ---- Details (closed by default; open/closed is remembered) ----
    details_ = new QFrame(this);
    details_->setObjectName(QStringLiteral("detailsBox"));
    auto *grid = new QGridLayout(details_);
    grid->setContentsMargins(14, 10, 14, 10);
    grid->setHorizontalSpacing(24);
    grid->setVerticalSpacing(8);
    fftCombo_ = new QComboBox(details_);
    windowCombo_ = new QComboBox(details_);
    weightingCombo_ = new QComboBox(details_);
    rangeCombo_ = new QComboBox(details_);
    spectroChannelCombo_ = new QComboBox(details_);
    HelpButton *fftHelp = nullptr, *rangeHelp = nullptr, *spectroHelp = nullptr;
    const QList<QWidget *> fields = {
        captioned(&fftLabel_, fftCombo_, &fftHelp, HelpTopic::RtaFft),
        captioned(&windowLabel_, windowCombo_, &windowHelp_, HelpTopic::RtaWindow),
        captioned(&weightingLabel_, weightingCombo_, &weightingHelp_, HelpTopic::RtaWeighting),
        captioned(&rangeLabel_, rangeCombo_, &rangeHelp, HelpTopic::RtaRange),
        captioned(&spectroChannelLabel_, spectroChannelCombo_, &spectroHelp, HelpTopic::RtaSpectroInput),
    };
    for (int k = 0; k < fields.size(); ++k)
        grid->addWidget(fields[k], k / 3, k % 3, Qt::AlignLeft);
    grid->setColumnStretch(3, 1);
    layout->addWidget(details_);
    for (QComboBox *c : {resolutionCombo_, averageCombo_, fftCombo_, windowCombo_, weightingCombo_, rangeCombo_,
                         spectroChannelCombo_}) {
        c->setSizeAdjustPolicy(QComboBox::AdjustToContents);  // never cut the text
        c->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
        c->setMinimumWidth(130);
    }

    // ---- Graphs: title and "?" inside each graph ----
    splitter_ = new QSplitter(Qt::Vertical, this);
    splitter_->setHandleWidth(8);
    splitter_->setChildrenCollapsible(false);
    refView_ = new SpectrumView(splitter_);
    refView_->setUnitLabelVisible(false);
    refView_->setFrequencyLabelsVisible(false);
    refView_->setUnit(QStringLiteral("dBFS"));
    refWindow_ = new GraphWindow(refView_, splitter_);
    refView_->zoom()->setFitHandler([this] { refView_->fitValues(); });
    refCorner_ = refWindow_->corner(new HelpButton(HelpTopic::RtaCompareRef, refView_), refView_->zoom()->buttons());
    view_ = new SpectrumView(splitter_);
    view_->setUnitLabelVisible(false);
    graphHelp_ = new HelpButton(HelpTopic::RtaGraph, view_);
    spectrogram_ = new SpectrogramView(splitter_);
    viewWindow_ = new GraphWindow(view_, splitter_);
    spectrogramWindow_ = new GraphWindow(spectrogram_, splitter_);
    // Each graph has its own zoom buttons (they are different kinds of graph).
    view_->zoom()->setFitHandler([this] { view_->fitValues(); });
    viewCorner_ = viewWindow_->corner(graphHelp_, view_->zoom()->buttons());
    // One set of zoom buttons for the screen (the graphs zoom their frequencies
    // together): on the top graph shown, the reference or the mics.
    spectrogram_->zoom()->buttons()->hide();
    spectrogram_->setCornerWidget(spectrogramWindow_->corner(new HelpButton(HelpTopic::RtaSpectrogramGraph, spectrogram_)));
    splitter_->addWidget(refView_);
    splitter_->addWidget(view_);
    splitter_->addWidget(spectrogram_);
    splitter_->setStretchFactor(0, 3);
    splitter_->setStretchFactor(1, 3);
    splitter_->setStretchFactor(2, 2);
    splitter_->setSizes({3000, 3000, 2000});
    // The two spectra share the frequency axis: zooming one moves the other.
    // ... and the spectrogram below them, whose frequencies run across too.
    connect(view_->zoom(), &GraphZoom::xChanged, this, [this](double lo, double hi) {
        refView_->showFrequencies(lo, hi);
        spectrogram_->showFrequencies(lo, hi);
    });
    connect(refView_->zoom(), &GraphZoom::xChanged, this, [this](double lo, double hi) {
        view_->showFrequencies(lo, hi);
        spectrogram_->showFrequencies(lo, hi);
    });
    connect(spectrogram_->zoom(), &GraphZoom::xChanged, this, [this](double lo, double hi) {
        view_->showFrequencies(lo, hi);
        refView_->showFrequencies(lo, hi);
    });
    layout->addWidget(splitter_, 1);

    fillCombos();
    loadSettings();

    auto changed = [this] {
        if (loading_)
            return;
        saveSettings();
        rebuildAnalysis();
    };
    connect(resolutionCombo_, &QComboBox::currentIndexChanged, this, [this] {
        if (loading_)
            return;
        saveSettings();
        rebuildAnalysis();
    });
    connect(averageCombo_, &QComboBox::currentIndexChanged, this, changed);
    connect(fftCombo_, &QComboBox::currentIndexChanged, this, changed);
    connect(windowCombo_, &QComboBox::currentIndexChanged, this, changed);
    connect(weightingCombo_, &QComboBox::currentIndexChanged, this, [this] {
        if (loading_)
            return;
        saveSettings();
        updateWeights();
        updateDisplay();
    });
    connect(rangeCombo_, &QComboBox::currentIndexChanged, this, [this] {
        if (loading_)
            return;
        saveSettings();
        applyRange();
    });
    connect(spectroChannelCombo_, &QComboBox::currentIndexChanged, this, [this] {
        if (loading_)
            return;
        saveSettings();
        const int input = spectroChannelCombo_->currentData().toInt();
        spectrogramSlot_ = -1;
        for (int s = 0; s < channels_.size(); ++s)
            if (channels_[s].input == input)
                spectrogramSlot_ = s;
        spectrogram_->clear();
        applyRange();
        retranslateUi();
    });
    connect(resetButton_, &QPushButton::clicked, this, [this] {
        ms_.resetAverages();
        updateDisplay();
    });
    connect(spectrogramButton_, &QPushButton::toggled, this, [this](bool on) {
        spectrogramWindow_->setShown(on);
        if (!loading_)
            saveSettings();
    });
    connect(compareButton_, &QPushButton::toggled, this, [this](bool on) {
        refWindow_->setShown(on);
        placeZoomButtons();
        retranslateTitle();
        if (!loading_)
            saveSettings();
        updateDisplay();
    });
    connect(detailsButton_, &QPushButton::toggled, this, [this](bool on) {
        details_->setVisible(on);
        if (!loading_)
            saveSettings();
    });

    retranslateUi();
    arranger_ = new GraphArranger(splitter_, QStringLiteral("rta/graphs"),
                                  {{QStringLiteral("rta.reference"), refWindow_},
                                   {QStringLiteral("rta.level"), viewWindow_},
                                   {QStringLiteral("rta.spectrogram"), spectrogramWindow_}},
                                  &CustomPanel::instrumentTitle, true, this);
    // The two spectra share the frequency numbers: under the lower one shown.
    auto labels = [this] {
        const bool ref = compareButton_->isChecked();
        const int r = splitter_->indexOf(refView_), v = splitter_->indexOf(view_);
        const bool refLower = ref && r > v;
        refView_->setFrequencyLabelsVisible(r < 0 || v < 0 || refLower);
        view_->setFrequencyLabelsVisible(v < 0 || r < 0 || !refLower);
    };
    connect(arranger_, &GraphArranger::orderChanged, this, labels);
    for (GraphWindow *w : {refWindow_, viewWindow_})
        connect(w, &GraphWindow::placeChanged, this, labels);
    connect(compareButton_, &QPushButton::toggled, this, labels);
    arranger_->restore();
    labels();
}

QList<std::pair<QString, GraphWindow *>> RtaPanel::graphWindows() const
{
    return {{QStringLiteral("rta.level"), viewWindow_},
            {QStringLiteral("rta.reference"), refWindow_},
            {QStringLiteral("rta.spectrogram"), spectrogramWindow_}};
}

void RtaPanel::arrangeGraphs()
{
    arranger_->openDialog(this);
}

void RtaPanel::fillCombos()
{
    const QSignalBlocker b1(resolutionCombo_), b2(averageCombo_), b3(fftCombo_), b4(windowCombo_),
        b5(weightingCombo_), b6(rangeCombo_);
    const int res = resolutionCombo_->currentIndex(), avg = averageCombo_->currentIndex(),
              fft = fftCombo_->currentIndex(), win = windowCombo_->currentIndex(),
              wt = weightingCombo_->currentIndex(), rng = rangeCombo_->currentIndex();

    resolutionCombo_->clear();
    for (int f : kFractions)
        resolutionCombo_->addItem(f == 0 ? tr("FFT (finest)") : tr("1/%1 octave").arg(f), f);
    averageCombo_->clear();
    averageCombo_->addItem(tr("None"));
    averageCombo_->addItem(tr("Short (0.25 s)"));
    averageCombo_->addItem(tr("Medium (1 s)"));
    averageCombo_->addItem(tr("Long (4 s)"));
    averageCombo_->addItem(tr("Last %n frame(s)", nullptr, 8));
    averageCombo_->addItem(tr("Last %n frame(s)", nullptr, 32));
    averageCombo_->addItem(tr("Until reset"));
    fftCombo_->clear();
    for (int n : kFftSizes)
        fftCombo_->addItem(QString::number(n), n);
    windowCombo_->clear();
    windowCombo_->addItem(tr("Hann (general)"), static_cast<int>(dsp::WindowType::Hann));
    windowCombo_->addItem(tr("Blackman-Harris (low leakage)"), static_cast<int>(dsp::WindowType::BlackmanHarris));
    windowCombo_->addItem(tr("Flat top (accurate tone level)"), static_cast<int>(dsp::WindowType::FlatTop));
    windowCombo_->addItem(tr("Rectangular (none)"), static_cast<int>(dsp::WindowType::Rectangular));
    weightingCombo_->clear();
    weightingCombo_->addItem(tr("Z (none)"), static_cast<int>(dsp::Weighting::Z));
    weightingCombo_->addItem(tr("A"), static_cast<int>(dsp::Weighting::A));
    weightingCombo_->addItem(tr("C"), static_cast<int>(dsp::Weighting::C));
    rangeCombo_->clear();
    for (int b : kRangeBottoms)
        rangeCombo_->addItem(tr("0 to %1 dB").arg(b), b);

    if (res >= 0) {
        resolutionCombo_->setCurrentIndex(res);
        averageCombo_->setCurrentIndex(avg);
        fftCombo_->setCurrentIndex(fft);
        windowCombo_->setCurrentIndex(win);
        weightingCombo_->setCurrentIndex(wt);
        rangeCombo_->setCurrentIndex(rng);
    }
}

void RtaPanel::loadSettings()
{
    loading_ = true;
    QSettings s;
    auto select = [](QComboBox *c, const QVariant &v) {
        const int i = c->findData(v);
        if (i >= 0)
            c->setCurrentIndex(i);
    };
    select(resolutionCombo_, s.value(key("resolution"), kDefaultFraction).toInt());
    averageCombo_->setCurrentIndex(std::clamp(s.value(key("average"), kDefaultAverage).toInt(), 0,
                                              averageCombo_->count() - 1));
    select(fftCombo_, s.value(key("fftSize"), kDefaultFft).toInt());
    select(windowCombo_, s.value(key("window"), static_cast<int>(dsp::WindowType::Hann)).toInt());
    select(weightingCombo_, s.value(key("weighting"), static_cast<int>(dsp::Weighting::Z)).toInt());
    select(rangeCombo_, s.value(key("rangeBottom"), kDefaultRangeBottom).toInt());
    spectrogramButton_->setChecked(s.value(key("spectrogram"), true).toBool());
    spectrogramWindow_->setShown(spectrogramButton_->isChecked());
    compareButton_->setChecked(s.value(key("compareReference"), false).toBool());
    refWindow_->setShown(compareButton_->isChecked());
    placeZoomButtons();
    detailsButton_->setChecked(s.value(key("detailsOpen"), false).toBool());
    details_->setVisible(detailsButton_->isChecked());
    averageVisible_ = s.value(key("showAverage"), true).toBool();
    applyRange();
    loading_ = false;
}

void RtaPanel::saveSettings() const
{
    QSettings s;
    s.setValue(key("resolution"), resolutionCombo_->currentData().toInt());
    s.setValue(key("average"), averageCombo_->currentIndex());
    s.setValue(key("fftSize"), fftCombo_->currentData().toInt());
    s.setValue(key("window"), windowCombo_->currentData().toInt());
    s.setValue(key("weighting"), weightingCombo_->currentData().toInt());
    s.setValue(key("rangeBottom"), rangeCombo_->currentData().toInt());
    s.setValue(key("spectrogram"), spectrogramButton_->isChecked());
    s.setValue(key("compareReference"), compareButton_->isChecked());
    s.setValue(key("detailsOpen"), detailsButton_->isChecked());
    s.setValue(key("showAverage"), averageVisible_);
    if (spectroChannelCombo_->currentIndex() >= 0)
        s.setValue(key("spectrogramInput"), spectroChannelCombo_->currentData().toInt());
    for (int i = 0; i < traceVisible_.size() && i < channels_.size(); ++i)
        s.setValue(key("show/") + QString::number(channels_[i].input + 1), traceVisible_[i]);
}

int RtaPanel::fraction() const
{
    return resolutionCombo_->currentData().toInt();
}

QColor AnalysisChannel::shownColor() const
{
    return color.isValid() ? color : theme::channelColor(input);
}

void RtaPanel::updateColors(const QList<AnalysisChannel> &channels)
{
    for (auto &c : channels_)
        for (const auto &n : channels)
            if (n.input == c.input)
                c.color = n.color;
}

void RtaPanel::setChannels(const QList<AnalysisChannel> &channels, double sampleRate, int totalChannels)
{
    channels_ = channels;
    sampleRate_ = sampleRate > 0 ? sampleRate : 48000.0;
    totalChannels_ = totalChannels;
    traceVisible_.clear();
    {
        QSettings st;
        for (const auto &c : channels_)  // default: measurement mics shown, reference hidden
            traceVisible_.append(
                st.value(key("show/") + QString::number(c.input + 1), c.role == InputRole::Mic).toBool());
    }

    loading_ = true;
    spectroChannelCombo_->clear();
    for (const auto &c : channels_)
        spectroChannelCombo_->addItem(c.name, c.input);
    int want = QSettings().value(key("spectrogramInput"), -1).toInt();
    int idx = spectroChannelCombo_->findData(want);
    if (idx < 0)  // first measurement mic, else first channel
        for (int s = 0; s < channels_.size() && idx < 0; ++s)
            if (channels_[s].role == InputRole::Mic)
                idx = s;
    spectroChannelCombo_->setCurrentIndex(idx < 0 ? 0 : idx);
    spectrogramSlot_ = spectroChannelCombo_->currentIndex();
    loading_ = false;

    spectrogram_->setFrequencyRange(20.0, std::min(20000.0, sampleRate_ / 2.0));
    view_->setFrequencyRange(20.0, std::min(20000.0, sampleRate_ / 2.0));
    spectrogram_->clear();
    rebuildAnalysis();
    retranslateUi();
}

void RtaPanel::setTraceVisible(int input, bool visible)
{
    for (int i = 0; i < channels_.size() && i < traceVisible_.size(); ++i)
        if (channels_[i].input == input)
            traceVisible_[i] = visible;
    saveSettings();
    updateDisplay();
}

bool RtaPanel::isTraceVisible(int input) const
{
    for (int i = 0; i < channels_.size() && i < traceVisible_.size(); ++i)
        if (channels_[i].input == input)
            return traceVisible_[i];
    return false;
}

void RtaPanel::setAverageVisible(bool visible)
{
    averageVisible_ = visible;
    saveSettings();
    updateDisplay();
}

bool RtaPanel::isAverageVisible() const
{
    return averageVisible_;
}

void RtaPanel::rebuildAnalysis()
{
    dsp::SpectrumConfig c;
    c.sampleRate = sampleRate_;
    c.fftSize = static_cast<std::size_t>(fftCombo_->currentData().toInt());
    // About 50 frames per second, but at most 8x overlap (CPU).
    c.hop = std::max<std::size_t>(static_cast<std::size_t>(sampleRate_ / 50.0), c.fftSize / 8);
    c.window = static_cast<dsp::WindowType>(windowCombo_->currentData().toInt());
    const AveragePreset &preset = kAveragePresets[std::clamp(averageCombo_->currentIndex(), 0, 6)];
    c.average = preset.mode;
    c.averageAmount = preset.amount;
    resetButton_->parentWidget()->setVisible(preset.mode == dsp::AverageMode::Fixed || preset.mode == dsp::AverageMode::Infinite);

    std::vector<int> inputs;
    for (const auto &ch : channels_)
        inputs.push_back(ch.input);
    ms_.configure(c, inputs, totalChannels_);

    const std::size_t bins = c.fftSize / 2 + 1;
    const double binHz = sampleRate_ / static_cast<double>(c.fftSize);
    binHz_.resize(bins);
    for (std::size_t k = 0; k < bins; ++k)
        binHz_[k] = static_cast<float>(k * binHz);
    if (fraction() > 0)
        mapper_.setup(dsp::makeBands(fraction(), 20.0, std::min(20000.0, sampleRate_ / 2.0)), bins, binHz,
                      dsp::windowEnbwBins(c.window));
    view_->setBarsForBands(fraction() > 0 && fraction() <= 3);
    updateWeights();
    updateDisplay();
}

void RtaPanel::updateWeights()
{
    const auto w = static_cast<dsp::Weighting>(weightingCombo_->currentData().toInt());
    weights_.assign(binHz_.size(), 1.0);
    weightsDb_.assign(binHz_.size(), 0.0f);
    if (w != dsp::Weighting::Z)
        for (std::size_t k = 0; k < binHz_.size(); ++k) {
            const double db = dsp::weightingDb(w, binHz_[k]);
            weightsDb_[k] = static_cast<float>(db);
            weights_[k] = std::pow(10.0, db / 10.0);
        }
    // dB SPL when every measurement mic has a sound pressure calibration.
    int mics = 0, calibrated = 0;
    for (const auto &c : channels_)
        if (c.role == InputRole::Mic) {
            ++mics;
            calibrated += c.splCalibrated();
        }
    spl_ = mics > 0 && calibrated == mics;
    slotWeights_.assign(static_cast<std::size_t>(channels_.size()), {});
    slotWeightsDb_.assign(static_cast<std::size_t>(channels_.size()), {});
    for (int s = 0; s < channels_.size(); ++s) {
        const AnalysisChannel &c = channels_[s];
        auto &lin = slotWeights_[s];
        auto &db = slotWeightsDb_[s];
        lin.resize(binHz_.size());
        db.resize(binHz_.size());
        const double offset = spl_ && c.splCalibrated() ? c.splOffsetDb : 0.0;
        for (std::size_t k = 0; k < binHz_.size(); ++k) {
            double v = weightsDb_[k] + offset;
            if (c.correction)
                v -= c.correction->db(binHz_[k]);
            db[k] = static_cast<float>(v);
            lin[k] = std::pow(10.0, v / 10.0);
        }
    }
    applyRange();
    retranslateTitle();
}

void RtaPanel::setCompare(const Snapshot *snapshot, CompareMode mode, bool showB)
{
    const bool wasDiff = compare_ && compareMode_ == CompareMode::Difference;
    compare_ = snapshot;
    compareMode_ = mode;
    compareB_ = showB;
    const bool diff = compare_ && compareMode_ == CompareMode::Difference;
    if (diff != wasDiff) {
        view_->zoom()->reset();
        refView_->zoom()->reset();
        applyRange();
        retranslateTitle();
    }
    updateDisplay();
}

void RtaPanel::applyRange()
{
    const float bottom = static_cast<float>(rangeCombo_->currentData().toInt());
    const float top = spl_ ? 130.0f : 0.0f;
    if (compare_ && compareMode_ == CompareMode::Difference) {
        // Live minus snapshot: around 0 dB.
        view_->setLevelRange(-30.0f, 30.0f);
        refView_->setLevelRange(-30.0f, 30.0f);
        spectrogram_->setLevelRange((spl_ ? 130.0f : 0.0f) + bottom, spl_ ? 130.0f : 0.0f);
        spectrogram_->setUnit(spl_ ? QStringLiteral("dB SPL") : QStringLiteral("dBFS"));
        return;
    }
    view_->setLevelRange(top + bottom, top);
    refView_->setLevelRange(bottom, 0.0f);  // the reference is never on the SPL scale
    const bool spectroSpl =
        spl_ && spectrogramSlot_ >= 0 && spectrogramSlot_ < channels_.size() && channels_[spectrogramSlot_].splCalibrated();
    spectrogram_->setLevelRange((spectroSpl ? 130.0f : 0.0f) + bottom, spectroSpl ? 130.0f : 0.0f);
    spectrogram_->setUnit(spectroSpl ? QStringLiteral("dB SPL") : QStringLiteral("dBFS"));
}

void RtaPanel::emitSpectrum(const QList<SpectrumView::Trace> &traces)
{
    const float bottom = static_cast<float>(rangeCombo_->currentData().toInt());
    const float top = spl_ ? 130.0f : 0.0f;
    emit spectrumUpdated(traces, top + bottom, top, spl_ ? QStringLiteral("dB SPL") : QStringLiteral("dBFS"));
}

void RtaPanel::retranslateTitle()
{
    view_->setTitle(tr("Level") + (spl_ ? QStringLiteral("  (dB SPL)") : QStringLiteral("  (dBFS)")), viewCorner_);
    viewWindow_->setTitle(tr("Spectrum"));
    spectrogramWindow_->setTitle(tr("Spectrogram"));
    view_->setUnit(spl_ ? QStringLiteral("dB SPL") : QStringLiteral("dBFS"));
    refView_->setTitle(tr("Reference  (dBFS)"), refCorner_);
    refWindow_->setTitle(tr("Reference"));
    refView_->setEmptyText(tr("No input is set to \"Reference\" in I/O setup, or it has no signal yet."));
    if (comparing())
        view_->setTitle(tr("Measurement mics") + (spl_ ? QStringLiteral("  (dB SPL)") : QStringLiteral("  (dBFS)")), viewCorner_);
    if (compare_ && compareMode_ == CompareMode::Difference) {
        view_->setTitle(tr("Difference: live − snapshot  (dB)"), viewCorner_);
        refView_->setTitle(tr("Reference: live − snapshot  (dB)"), refCorner_);
        view_->setUnit(QStringLiteral("dB"));
    }
}

void RtaPanel::feed(const float *interleaved, std::size_t frames)
{
    if (channels_.isEmpty())
        return;
    std::vector<float> column;
    // Also when the custom screen shows the spectrogram (even if it is off here).
    const bool wantSpectrogram =
        (spectrogramButton_->isChecked() || spectrogramWindow_->isLent()) && spectrogramSlot_ >= 0;
    const std::size_t produced = ms_.pushInterleaved(
        interleaved, frames, [&](int slot, const std::vector<float> &power) {
            if (!wantSpectrogram || slot != spectrogramSlot_)
                return;
            const auto &a = ms_.analyzer(slot);
            column.resize(power.size());
            for (std::size_t k = 0; k < power.size(); ++k)
                column[k] = static_cast<float>(a.amplitudeDb(power[k])) +
                            (static_cast<std::size_t>(slot) < slotWeightsDb_.size() ? slotWeightsDb_[slot][k]
                                                                                    : weightsDb_[k]);
            spectrogram_->addColumn(column, a.binHz());
        });
    if (produced > 0)
        updateDisplay();
}

void RtaPanel::updateDisplay()
{
    QList<SpectrumView::Trace> traces;
    if (channels_.isEmpty() || ms_.slotCount() == 0) {
        view_->setTraces(traces);
        refView_->setTraces(traces);
        emitSpectrum(traces);
        return;
    }
    const int frac = fraction();
    std::vector<double> ms;
    std::vector<double> micSum;
    std::vector<float> micPower;
    int micCount = 0;
    QList<SpectrumView::Trace> refTraces;

    auto makeTrace = [&](const QString &name, const QColor &color, const std::vector<double> &meanSquare,
                         bool emphasised) {
        SpectrumView::Trace t;
        t.name = name;
        t.color = color;
        t.emphasised = emphasised;
        if (frac > 0) {
            t.bands = true;
            mapper_.levelsDb(meanSquare, t.db);
            t.weight = mapper_.resolved();  // bands finer than the FFT resolution: faint
            for (const auto &b : mapper_.bands()) {
                t.hz.push_back(static_cast<float>(b.centerHz));
                t.lo.push_back(static_cast<float>(b.lowHz));
                t.hi.push_back(static_cast<float>(b.highHz));
            }
        } else {
            // FFT: level of each bin as a sine amplitude (0 dBFS = full-scale sine).
            const auto &a = ms_.analyzer(0);
            t.hz = binHz_;
            t.db.resize(meanSquare.size());
            for (std::size_t k = 0; k < meanSquare.size(); ++k)
                t.db[k] = static_cast<float>(a.amplitudeDb(meanSquare[k] / a.powerScale(k)));
        }
        traces.append(t);
    };

    for (int s = 0; s < ms_.slotCount(); ++s) {
        if (ms_.analyzer(s).averagedFrames() == 0)
            continue;
        // The reference goes to its own graph when that is shown, here or on the custom screen.
        const bool toReference =
            (comparing() || refWindow_->isLent()) && channels_[s].role == InputRole::Reference;
        if (spl_ && !channels_[s].splCalibrated() && !toReference)
            continue;  // not on the dB SPL scale (e.g. the reference signal)
        ms_.meanSquare(s, static_cast<std::size_t>(s) < slotWeights_.size() ? slotWeights_[s] : weights_, ms);
        if (channels_[s].role == InputRole::Mic) {
            if (micSum.empty())
                micSum.assign(ms.size(), 0.0);
            for (std::size_t k = 0; k < ms.size(); ++k)
                micSum[k] += ms[k];
            ++micCount;
        }
        if (toReference) {
            // In its own graph above (always shown there, whatever its card says).
            const qsizetype before = traces.size();
            makeTrace(channels_[s].name, channels_[s].shownColor(), ms, false);
            refTraces.append(traces.takeAt(before));
        } else if (s < traceVisible_.size() && traceVisible_[s]) {
            makeTrace(channels_[s].name, channels_[s].shownColor(), ms, false);
        }
    }
    if (micCount >= 2 && averageVisible_) {
        for (double &v : micSum)
            v /= micCount;
        makeTrace(tr("Mic average"), theme::color::text, micSum, true);
    }
    liveTraces_ = traces;
    liveRefTraces_ = refTraces;
    if (compare_) {
        refView_->setTraces(compareTraces(refTraces, compare_->reference, compareMode_, compareB_));
        view_->setTraces(compareTraces(traces, compare_->spectrum, compareMode_, compareB_));
    } else {
        refView_->setTraces(refTraces);
        view_->setTraces(traces);
    }
    emitSpectrum(traces);
}

bool RtaPanel::hasResult() const
{
    for (int s = 0; s < ms_.slotCount(); ++s)
        if (ms_.analyzer(s).averagedFrames() > 0)
            return true;
    return false;
}

ReportSection RtaPanel::reportSection() const
{
    ReportSection r;
    r.kind = ReportKind::Spectrum;
    r.title = tr("Spectrum");
    const QString unit = spl_ ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
    r.lines << tr("Resolution: %1").arg(resolutionCombo_->currentText())
            << tr("Averaging: %1").arg(averageCombo_->currentText())
            << tr("FFT size: %1 · Window: %2").arg(fftCombo_->currentText(), windowCombo_->currentText())
            << tr("Frequency weighting: %1").arg(weightingCombo_->currentText())
            << tr("Levels: %1 (%2)").arg(unit, spl_ ? tr("calibrated sound pressure level")
                                                     : tr("0 dBFS = full-scale sine; not calibrated"));
    int frames = 0;
    for (int s = 0; s < ms_.slotCount(); ++s)
        frames = std::max(frames, static_cast<int>(ms_.analyzer(s).averagedFrames()));
    r.lines << tr("Frames in the average: %1").arg(frames);
    // What the numbers say: when the values are from, then per mic.
    if (ms_.slotCount() > 0 && binHz_.size() >= 2) {
        const AveragePreset &preset = kAveragePresets[std::clamp(averageCombo_->currentIndex(), 0, 6)];
        const double fft = fftCombo_->currentData().toDouble();
        const double hop = std::max(std::floor(sampleRate_ / 50.0), fft / 8.0) / sampleRate_;
        r.findings << AssessmentText::averagingPeriod(preset.mode, preset.amount, static_cast<std::size_t>(frames),
                                                      hop, fft / sampleRate_);
        const auto playing = static_cast<AssessmentText::Playing>(std::clamp(generatorPlaying_, 0, 3));
        r.findings << AssessmentText::spectrumPlaying(playing);
        const double binHz = binHz_[1];
        const double top = std::min(20000.0, sampleRate_ / 2.0);
        dsp::BandMapper thirdsMap, octMap;
        thirdsMap.setup(dsp::makeBands(3, 20.0, top), binHz_.size(), binHz);
        octMap.setup(dsp::makeBands(1, 20.0, top), binHz_.size(), binHz);
        std::vector<std::vector<analysis::BandLevel>> micThirds;
        QList<Finding> perMic;
        int mics = 0;
        for (int s = 0; s < ms_.slotCount(); ++s)
            mics += channels_[s].role == InputRole::Mic && ms_.analyzer(s).averagedFrames() > 0;
        std::vector<double> lin(binHz_.size()), ms;
        std::vector<float> lv;
        for (int s = 0; s < ms_.slotCount(); ++s) {
            const AnalysisChannel &c = channels_[s];
            if (c.role != InputRole::Mic || ms_.analyzer(s).averagedFrames() == 0)
                continue;
            // Unweighted (Z), with the mic correction and the SPL calibration of this input.
            const double offset = c.splCalibrated() ? c.splOffsetDb : 0.0;
            for (std::size_t k = 0; k < binHz_.size(); ++k)
                lin[k] = std::pow(10.0, (offset - (c.correction ? c.correction->db(binHz_[k]) : 0.0)) / 10.0);
            ms_.meanSquare(s, lin, ms);
            auto bands = [&](const dsp::BandMapper &m, bool resolvedOnly) {
                m.levelsDb(ms, lv);
                std::vector<analysis::BandLevel> out;
                for (std::size_t b = 0; b < m.bands().size() && b < lv.size(); ++b)
                    if (!resolvedOnly || m.resolved()[b] > 0.5f)
                        out.push_back({dsp::nominalHz(m.bands()[b].centerHz), lv[b]});
                return out;
            };
            const auto thirds = bands(thirdsMap, true), octaves = bands(octMap, true);
            micThirds.push_back(thirds);
            r.bands << ReportBands{c.name, static_cast<int>(playing), thirds};
            if (mics > 1)
                perMic << Finding{Finding::Heading, c.name};
            if (playing == AssessmentText::Playing::PinkNoise || playing == AssessmentText::Playing::WhiteNoise) {
                const bool white = playing == AssessmentText::Playing::WhiteNoise;
                perMic << AssessmentText::noiseResponse(analysis::assessNoiseResponse(thirds, white ? 3.0 : 0.0), white);
            } else if (playing == AssessmentText::Playing::Nothing) {
                std::vector<analysis::BandLevel> fine;
                double a = 0, cw = 0;
                for (std::size_t k = 1; k < ms.size(); ++k) {
                    fine.push_back({binHz_[k], 10.0 * std::log10(std::max(ms[k], 1e-30))});
                    a += ms[k] * std::pow(10.0, dsp::weightingDb(dsp::Weighting::A, binHz_[k]) / 10.0);
                    cw += ms[k] * std::pow(10.0, dsp::weightingDb(dsp::Weighting::C, binHz_[k]) / 10.0);
                }
                const double lcMinusLa = a > 0 && cw > 0 ? 10.0 * std::log10(cw / a) : NAN;
                perMic << AssessmentText::stoppedSound(c.splCalibrated() ? analysis::noiseRating(octaves) : -1, lcMinusLa,
                                                       analysis::tonalComponents(thirds, fine), c.splCalibrated());
            }
        }
        r.findings << perMic;
        if (micThirds.size() >= 2)
            r.findings << AssessmentText::spread(analysis::assessSpread(micThirds), static_cast<int>(micThirds.size()));
    }

    if (compareButton_->isChecked())
        r.pictures << ReportPicture{tr("Reference"), renderGraph(refView_, QSize(1400, 360))};
    r.pictures << ReportPicture{tr("Spectrum"), renderGraph(view_)};
    if (spectrogram_->isVisible() || spectrogramButton_->isChecked())
        r.pictures << ReportPicture{tr("Spectrogram (%1)").arg(spectroChannelCombo_->currentText()),
                                    renderGraph(spectrogram_)};

    r.tables << bandTables();
    return r;
}

QList<ReportTable> RtaPanel::bandTables() const
{
    QList<ReportTable> tables;
    const QString unit = spl_ ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
    // Band levels of every input (and the mic average) in 1/3 octaves and octaves.
    if (ms_.slotCount() == 0 || binHz_.size() < 2)
        return tables;
    const double binHz = binHz_[1];
    const BandPowers bp = bandPowers();
    const auto &power = bp.power;
    const QStringList heads = QStringList{tr("Band (Hz)")} + bp.names;
    if (power.empty())
        return tables;
    const QString weighting = weightingCombo_->currentData().toInt() == static_cast<int>(dsp::Weighting::Z)
                                  ? QString()
                                  : QStringLiteral(" ") + weightingCombo_->currentText();
    for (int frac : {3, 1}) {
        dsp::BandMapper m;
        m.setup(dsp::makeBands(frac, 20.0, std::min(20000.0, sampleRate_ / 2.0)), binHz_.size(), binHz);
        ReportTable t;
        t.title = (frac == 3 ? tr("1/3 octave band levels (%1%2)") : tr("Octave band levels (%1%2)")).arg(unit, weighting);
        t.rows << heads;
        std::vector<std::vector<float>> levels(power.size());
        for (std::size_t i = 0; i < power.size(); ++i)
            m.levelsDb(power[i], levels[i]);
        for (std::size_t b = 0; b < m.bands().size(); ++b) {
            QStringList row{QString::fromStdString(dsp::nominalLabel(m.bands()[b].centerHz))};
            for (const auto &l : levels)
                row << (l[b] > -300 ? reportNumber(l[b], 1) : QStringLiteral("—"));
            t.rows << row;
        }
        QStringList total{tr("Total 20 Hz–20 kHz")};
        for (const auto &l : levels) {
            double sum = 0;
            for (float v : l)
                if (std::isfinite(v))
                    sum += std::pow(10.0, v / 10.0);
            total << (sum > 0 ? QString::number(10.0 * std::log10(sum), 'f', 1) : QStringLiteral("—"));
        }
        t.rows << total;
        tables << t;
    }
    return tables;
}

RtaPanel::BandPowers RtaPanel::bandPowers() const
{
    BandPowers out;
    if (ms_.slotCount() == 0 || binHz_.size() < 2)
        return out;
    std::vector<double> micSum;
    int micCount = 0;
    std::vector<double> ms;
    for (int s = 0; s < ms_.slotCount(); ++s) {
        if (ms_.analyzer(s).averagedFrames() == 0 || (spl_ && !channels_[s].splCalibrated()))
            continue;
        ms_.meanSquare(s, static_cast<std::size_t>(s) < slotWeights_.size() ? slotWeights_[s] : weights_, ms);
        out.power.push_back(ms);
        out.names << channels_[s].name;
        out.colors << channels_[s].shownColor();
        if (channels_[s].role == InputRole::Mic) {
            if (micSum.empty())
                micSum.assign(ms.size(), 0.0);
            for (std::size_t k = 0; k < ms.size(); ++k)
                micSum[k] += ms[k];
            ++micCount;
        }
    }
    if (micCount >= 2) {
        for (double &v : micSum)
            v /= micCount;
        out.power.push_back(micSum);
        out.names << tr("Mic average");
        out.colors << theme::color::text;
    }
    return out;
}

QJsonObject RtaPanel::webState() const
{
    QJsonObject o;
    o[QStringLiteral("unit")] = spl_ ? QStringLiteral("dB SPL") : QStringLiteral("dBFS");
    o[QStringLiteral("weighting")] = weightingCombo_->currentData().toInt() == static_cast<int>(dsp::Weighting::Z)
                                         ? QString()
                                         : weightingCombo_->currentText();
    const BandPowers bp = bandPowers();
    if (bp.power.empty())
        return o;
    dsp::BandMapper m;
    m.setup(dsp::makeBands(3, 20.0, std::min(20000.0, sampleRate_ / 2.0)), binHz_.size(), binHz_[1]);
    QJsonArray centers;
    for (const auto &b : m.bands())
        centers << b.centerHz;
    o[QStringLiteral("centers")] = centers;
    QJsonArray inputs;
    std::vector<float> levels;
    for (std::size_t i = 0; i < bp.power.size(); ++i) {
        m.levelsDb(bp.power[i], levels);
        QJsonArray l;
        for (float v : levels)
            l << (std::isfinite(v) && v > -300 ? QJsonValue(std::round(v * 10.0) / 10.0) : QJsonValue());
        inputs << QJsonObject{{QStringLiteral("name"), bp.names[static_cast<int>(i)]},
                              {QStringLiteral("color"), bp.colors[static_cast<int>(i)].name()},
                              {QStringLiteral("levels"), l}};
    }
    o[QStringLiteral("inputs")] = inputs;
    return o;
}

void RtaPanel::retranslateUi()
{
    retranslateTitle();
    resolutionLabel_->setText(tr("Resolution"));
    averageLabel_->setText(tr("Averaging"));
    resetButton_->setText(tr("Restart average"));
    spectrogramButton_->setText(tr("Spectrogram"));
    spectrogram_->setNowText(tr("now"));
    compareButton_->setText(tr("Compare with reference"));
    compareButton_->setToolTip(tr("Shows the reference signal in a graph of its own above the measurement mics."));
    detailsButton_->setText(tr("Details"));
    fftLabel_->setText(tr("FFT size"));
    windowLabel_->setText(tr("Window"));
    weightingLabel_->setText(tr("Weighting"));
    rangeLabel_->setText(tr("Level range"));
    spectroChannelLabel_->setText(tr("Spectrogram input"));
    resolutionCombo_->setToolTip(tr("1/3 octave is the usual view. Finer resolutions show more detail."));
    averageCombo_->setToolTip(tr("Averaging steadies the display. Slow averaging is calmer but reacts later."));
    fftCombo_->setToolTip(tr("Larger sizes give finer frequency detail but react more slowly."));
    view_->setEmptyText(channels_.isEmpty() ? tr("Press Measure to see the spectrum.")
                                            : tr("Waiting for audio…"));
    const int slot = spectrogramSlot_;
    spectrogram_->setTitle(slot >= 0 && slot < channels_.size()
                               ? tr("Spectrogram: %1").arg(channels_[slot].name)
                               : tr("Spectrogram"));
    fillCombos();
    for (QComboBox *c : {resolutionCombo_, averageCombo_, fftCombo_, windowCombo_, weightingCombo_, rangeCombo_,
                         spectroChannelCombo_})
        theme::fitCombo(c);
}

void RtaPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

void RtaPanel::placeZoomButtons()
{
    const bool top = comparing();
    refView_->zoom()->buttons()->setVisible(top);
    view_->zoom()->buttons()->setVisible(!top);
    refCorner_->adjustSize();
    viewCorner_->adjustSize();
    retranslateTitle();  // places the corners again at their new width
}

bool RtaPanel::comparing() const
{
    return compareButton_ && compareButton_->isChecked();
}

bool RtaPanel::hasWindows() const
{
    return viewWindow_->isDetached() || spectrogramWindow_->isDetached() || refWindow_->isDetached();
}

}  // namespace ap::app
