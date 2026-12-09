// SPDX-License-Identifier: GPL-3.0-only
#include "app/MicCompareDialog.h"

#include "app/HelpButton.h"
#include "app/HelpTexts.h"
#include "app/MicProfile.h"
#include "app/SpectrumView.h"
#include "app/Theme.h"
#include "app/TransferPanel.h"

#include <QComboBox>
#include <QDate>
#include <QEvent>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace ap::app {

namespace {
constexpr int kTickMs = 500;
constexpr int kSettleTicks = 3;     // 1.5 s: the average fills with the new microphone
constexpr int kSnapshotTicks = 8;   // then 4 s of snapshots make one take

std::vector<double> logGrid()
{
    std::vector<double> hz;
    for (double f = 20.0; f <= 20000.0 * 1.0001; f *= std::pow(2.0, 1.0 / 24.0))
        hz.push_back(f);
    return hz;
}

// Adds a snapshot to a running sum (complex transfer function and coherence).
void accumulate(analysis::TransferTake &sum, const analysis::TransferTake &t)
{
    if (sum.h.size() != t.h.size()) {
        sum = t;
        return;
    }
    for (std::size_t k = 0; k < t.h.size(); ++k) {
        sum.h[k] += t.h[k];
        sum.coherence[k] += t.coherence[k];
    }
}
analysis::TransferTake averaged(analysis::TransferTake sum, int n)
{
    for (auto &v : sum.h)
        v /= static_cast<double>(n);
    for (auto &v : sum.coherence)
        v /= static_cast<double>(n);
    return sum;
}
}  // namespace

MicCompareDialog::MicCompareDialog(MicLibrary *mics, TransferPanel *transfer, const QList<Input> &inputs,
                                   QWidget *parent)
    : QDialog(parent), mics_(mics), transfer_(transfer), inputs_(inputs)
{
    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(18, 16, 18, 16);
    v->setSpacing(12);

    guide_ = new QLabel(this);
    guide_->setWordWrap(true);
    v->addWidget(guide_);

    // Settings: two columns of "label ? [control]".
    auto *box = new QFrame(this);
    theme::card(box);
    auto *g = new QGridLayout(box);
    g->setContentsMargins(16, 12, 16, 12);
    g->setHorizontalSpacing(12);
    g->setVerticalSpacing(10);
    auto field = [&](QLabel **label, QComboBox **combo, HelpTopic topic, int row, int col) {
        *label = new QLabel(box);
        *combo = new QComboBox(box);
        g->addWidget(captionRow(box, *label, new HelpButton(topic, box)), row, col * 2);
        g->addWidget(*combo, row, col * 2 + 1);
    };
    field(&methodLabel_, &method_, HelpTopic::CmpMethod, 0, 0);
    field(&gateLabel_, &gate_, HelpTopic::CmpGate, 0, 1);
    field(&refMicLabel_, &refMic_, HelpTopic::CmpRefMic, 1, 0);
    field(&targetMicLabel_, &targetMic_, HelpTopic::CmpTargetMic, 1, 1);
    field(&arrangeLabel_, &arrange_, HelpTopic::CmpArrange, 2, 0);
    field(&refInputLabel_, &refInput_, HelpTopic::CmpInput, 3, 0);
    field(&targetInputLabel_, &targetInput_, HelpTopic::CmpInput, 3, 1);
    g->setColumnStretch(1, 1);
    g->setColumnStretch(3, 1);
    v->addWidget(box);
    for (int i = 0; i < 2; ++i)
        method_->addItem(QString(), i);
    for (int i = 0; i < 2; ++i)
        arrange_->addItem(QString(), i);
    for (int ms : {0, 3, 5, 10})
        gate_->addItem(QString(), ms);
    gate_->setCurrentIndex(2);
    for (const Input &in : inputs_) {
        refInput_->addItem(in.name, in.input);
        targetInput_->addItem(in.name, in.input);
    }
    if (targetInput_->count() > 1)
        targetInput_->setCurrentIndex(1);

    // Measuring.
    auto *mrow = new QHBoxLayout;
    mrow->setSpacing(8);
    measureRef_ = new QPushButton(this);
    measureTarget_ = new QPushButton(this);
    measureBoth_ = new QPushButton(this);
    clearButton_ = new QPushButton(this);
    for (QPushButton *b : {measureRef_, measureTarget_, measureBoth_, clearButton_})
        theme::secondary(b);
    for (QPushButton *b : {measureRef_, measureTarget_, measureBoth_})
        b->setProperty("accent", true);
    sequentialBox_ = new QWidget(this);
    {
        auto *h = new QHBoxLayout(sequentialBox_);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(8);
        h->addWidget(measureRef_);
        h->addWidget(measureTarget_);
        h->addWidget(new HelpButton(HelpTopic::CmpMeasure, sequentialBox_), 0, Qt::AlignVCenter);
    }
    bothBox_ = new QWidget(this);
    {
        auto *h = new QHBoxLayout(bothBox_);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(8);
        h->addWidget(measureBoth_);
        h->addWidget(new HelpButton(HelpTopic::CmpMeasure, bothBox_), 0, Qt::AlignVCenter);
    }
    mrow->addWidget(sequentialBox_);
    mrow->addWidget(bothBox_);
    mrow->addSpacing(12);
    mrow->addWidget(clearButton_);
    mrow->addWidget(new HelpButton(HelpTopic::CmpClear, this), 0, Qt::AlignVCenter);
    mrow->addSpacing(12);
    status_ = new QLabel(this);
    status_->setWordWrap(true);
    mrow->addWidget(status_, 1);
    v->addLayout(mrow);

    graph_ = new SpectrumView(this);
    graph_->setUnit(QStringLiteral("dB"));
    graph_->setLevelRange(-15.0f, 15.0f);
    graph_->setValueStep(5.0f);
    graph_->setFrequencyRange(20.0, 20000.0);
    graph_->setMinimumHeight(260);
    graph_->setTitle(QString(), new HelpButton(HelpTopic::CmpResult, graph_));
    v->addWidget(graph_, 1);
    warning_ = new QLabel(this);
    warning_->setWordWrap(true);
    theme::alert(warning_);
    v->addWidget(warning_);

    auto *bottom = new QHBoxLayout;
    bottom->setSpacing(8);
    saveButton_ = new QPushButton(this);
    closeButton_ = new QPushButton(this);
    theme::secondary(saveButton_);
    theme::secondary(closeButton_);
    saveButton_->setProperty("accent", true);
    bottom->addWidget(saveButton_);
    bottom->addWidget(new HelpButton(HelpTopic::CmpSave, this), 0, Qt::AlignVCenter);
    bottom->addStretch(1);
    bottom->addWidget(closeButton_);
    v->addLayout(bottom);

    timer_ = new QTimer(this);
    timer_->setInterval(kTickMs);
    connect(timer_, &QTimer::timeout, this, &MicCompareDialog::step);
    connect(measureRef_, &QPushButton::clicked, this, [this] { startMeasuring(Target::Reference); });
    connect(measureTarget_, &QPushButton::clicked, this, [this] { startMeasuring(Target::Calibrated); });
    connect(measureBoth_, &QPushButton::clicked, this, [this] { startMeasuring(Target::Both); });
    connect(clearButton_, &QPushButton::clicked, this, &MicCompareDialog::clearTakes);
    connect(saveButton_, &QPushButton::clicked, this, &MicCompareDialog::save);
    connect(closeButton_, &QPushButton::clicked, this, &QDialog::close);
    for (QComboBox *c : {method_, refMic_, targetMic_, arrange_, refInput_, targetInput_})
        connect(c, &QComboBox::currentIndexChanged, this, [this] {
            fillMics();
            clearTakes();
        });
    connect(gate_, &QComboBox::currentIndexChanged, this, &MicCompareDialog::computeResult);

    retranslateUi();
    fillMics();
    updateUi();
    theme::resizeWithinScreen(this, 980, 760);
}

bool MicCompareDialog::simultaneous() const { return arrange_->currentData().toInt() == 1; }
bool MicCompareDialog::comparison() const { return method_->currentData().toInt() == 0; }

void MicCompareDialog::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QDialog::changeEvent(event);
}

void MicCompareDialog::retranslateUi()
{
    setWindowTitle(tr("Comparison and relative calibration"));
    guide_->setText(tr("Put the loudspeaker about 1–2 m from the microphones, away from walls, and play pink noise "
                       "(signal generator) with the reference signal connected (transfer function). Point both "
                       "microphones the same way at the same place. Measure each several times, moving the "
                       "microphones out and back in between; the result is their average."));
    methodLabel_->setText(tr("Method"));
    refMicLabel_->setText(tr("Reference mic"));
    targetMicLabel_->setText(tr("Mic to calibrate"));
    arrangeLabel_->setText(tr("Arrangement"));
    gateLabel_->setText(tr("Time window"));
    const QSignalBlocker b1(method_), b2(arrange_), b3(gate_);
    method_->setItemText(0, tr("Comparison (calibrated reference mic)"));
    method_->setItemText(1, tr("Relative (match to one of my mics)"));
    arrange_->setItemText(0, tr("One after the other, same input"));
    arrange_->setItemText(1, tr("Side by side, two inputs"));
    gate_->setItemText(0, tr("None"));
    for (int i = 1; i < gate_->count(); ++i)
        gate_->setItemText(i, tr("%1 ms").arg(gate_->itemData(i).toInt()));
    measureRef_->setText(tr("Measure the reference mic"));
    measureTarget_->setText(tr("Measure the mic to calibrate"));
    measureBoth_->setText(tr("Measure both"));
    clearButton_->setText(tr("Start again"));
    saveButton_->setText(tr("Save to the mic to calibrate"));
    closeButton_->setText(tr("Close"));
    graph_->setTitle(tr("Response of the mic to calibrate (dB, 0 dB at 1 kHz)"));
    for (QComboBox *c : {method_, arrange_, gate_})
        theme::fitCombo(c);
    updateUi();
}

void MicCompareDialog::fillMics()
{
    // Reference: for a comparison only microphones with a measured response.
    const QString refId = refMic_->currentData().toString(), targetId = targetMic_->currentData().toString();
    const QSignalBlocker b1(refMic_), b2(targetMic_);
    refMic_->clear();
    targetMic_->clear();
    for (const MicProfile &m : mics_->mics()) {
        const bool measured = !m.response.empty() && (m.calibration == MicCalibration::Maker ||
                                                      m.calibration == MicCalibration::Comparison);
        if (!comparison() || measured)
            refMic_->addItem(m.name, m.id);
        targetMic_->addItem(m.name, m.id);
    }
    refMic_->setCurrentIndex(std::max(0, refMic_->findData(refId)));
    int t = targetMic_->findData(targetId);
    if (t < 0)
        t = targetMic_->count() > 1 && targetMic_->itemData(0) == refMic_->currentData() ? 1 : 0;
    targetMic_->setCurrentIndex(t);
    refInputLabel_->setText(simultaneous() ? tr("Input of the reference") : tr("Input"));
    targetInputLabel_->setText(tr("Input of the mic to calibrate"));
    updateUi();
}

void MicCompareDialog::updateUi()
{
    const bool sim = simultaneous();
    sequentialBox_->setVisible(!sim);
    bothBox_->setVisible(sim);
    targetInputLabel_->parentWidget()->setVisible(sim);
    targetInput_->setVisible(sim);
    const bool micsOk = refMic_->count() > 0 && targetMic_->count() > 0 &&
                        refMic_->currentData() != targetMic_->currentData();
    const bool inputsOk = !inputs_.isEmpty() && (!sim || refInput_->currentData() != targetInput_->currentData());
    const bool ready = micsOk && inputsOk && !busy_;
    for (QPushButton *b : {measureRef_, measureTarget_, measureBoth_})
        b->setEnabled(ready);
    clearButton_->setEnabled(!busy_ && (!refTakes_.empty() || !targetTakes_.empty()));
    for (QComboBox *c : {method_, refMic_, targetMic_, arrange_, refInput_, targetInput_, gate_})
        c->setEnabled(!busy_);
    saveButton_->setEnabled(haveResult_ && !busy_ && micsOk);

    if (busy_)
        return;  // the status shows the progress
    QString s;
    if (inputs_.isEmpty())
        s = tr("Set at least one input to \"Measurement mic\" and one to \"Reference signal\" (I/O setup), and "
               "press ▶ Measure.");
    else if (comparison() && refMic_->count() == 0)
        s = tr("No reference mic: a comparison needs a microphone with a maker's calibration file (Measurement mic "
               "settings). For two of your own microphones, choose \"Relative\".");
    else if (!micsOk)
        s = tr("Choose two different microphones.");
    else if (sim && !inputsOk)
        s = tr("Choose two different inputs.");
    else
        s = tr("Measured: reference %1 time(s), mic to calibrate %2 time(s).")
                .arg(refTakes_.size())
                .arg(targetTakes_.size());
    status_->setText(s);
}

void MicCompareDialog::startMeasuring(Target target)
{
    if (!transfer_->hasReference()) {
        QMessageBox::information(this, windowTitle(),
                                 tr("The transfer function is not running. Set one input to \"Reference signal\" "
                                    "(I/O setup), press ▶ Measure and play pink noise."));
        return;
    }
    measuring_ = target;
    busy_ = true;
    ticks_ = 0;
    snapshots_ = 0;
    sumRef_.assign(1, {});
    sumTarget_.assign(1, {});
    transfer_->resetAverages();
    status_->setText(tr("Measuring… keep quiet and do not move the microphones."));
    updateUi();
    timer_->start();
}

void MicCompareDialog::step()
{
    ++ticks_;
    if (ticks_ <= kSettleTicks)
        return;
    const auto raws = transfer_->rawTransfers();
    auto find = [&](int input) -> const TransferPanel::RawTransfer * {
        for (const auto &r : raws)
            if (r.input == input && r.frames > 0)
                return &r;
        return nullptr;
    };
    const int refIn = refInput_->currentData().toInt();
    const int targetIn = simultaneous() ? targetInput_->currentData().toInt() : refIn;
    const auto *a = find(refIn);
    const auto *b = find(targetIn);
    if ((measuring_ != Target::Calibrated && !a) || (measuring_ != Target::Reference && !b)) {
        timer_->stop();
        busy_ = false;
        updateUi();
        status_->setText(tr("No signal from the input. Check that the generator plays pink noise and the input is "
                            "set to \"Measurement mic\"."));
        return;
    }
    if (measuring_ != Target::Calibrated)
        accumulate(sumRef_[0], a->take);
    if (measuring_ != Target::Reference)
        accumulate(sumTarget_[0], measuring_ == Target::Both ? b->take : a->take);
    ++snapshots_;
    status_->setText(tr("Measuring… %1 s").arg((kSnapshotTicks - snapshots_) * kTickMs / 1000.0, 0, 'f', 1));
    if (snapshots_ < kSnapshotTicks)
        return;
    timer_->stop();
    busy_ = false;
    if (measuring_ != Target::Calibrated)
        refTakes_.push_back(averaged(sumRef_[0], snapshots_));
    if (measuring_ != Target::Reference)
        targetTakes_.push_back(averaged(sumTarget_[0], snapshots_));
    computeResult();
    updateUi();
}

void MicCompareDialog::clearTakes()
{
    if (busy_)
        return;
    refTakes_.clear();
    targetTakes_.clear();
    haveResult_ = false;
    graph_->setTraces({});
    warning_->clear();
    updateUi();
}

void MicCompareDialog::computeResult()
{
    haveResult_ = false;
    warning_->clear();
    if (refTakes_.empty() || targetTakes_.empty()) {
        graph_->setTraces({});
        updateUi();
        return;
    }
    const MicProfile *ref = mics_->find(refMic_->currentData().toString());
    std::function<double(double)> refDb;
    if (ref && !ref->response.empty() && ref->calibration != MicCalibration::None) {
        auto corr = std::make_shared<dsp::MicCorrection>(ref->correction());
        refDb = [corr](double hz) { return corr->db(hz); };
    }
    const double gate = gate_->currentData().toInt() / 1000.0;
    result_ = analysis::compareMics(refTakes_, targetTakes_, gate, logGrid(), 6, refDb);
    haveResult_ = true;

    SpectrumView::Trace line, hi, lo;
    line.name = targetMic_->currentText();
    line.color = theme::color::accent;
    line.points = true;
    line.fill = false;
    hi.color = lo.color = theme::color::accent;
    hi.points = lo.points = true;
    hi.fill = lo.fill = false;
    hi.faded = lo.faded = true;
    for (std::size_t i = 0; i < result_.hz.size(); ++i) {
        if (!std::isfinite(result_.db[i]))
            continue;
        const auto f = static_cast<float>(result_.hz[i]);
        line.hz.push_back(f);
        line.db.push_back(static_cast<float>(result_.db[i]));
        hi.hz.push_back(f);
        lo.hz.push_back(f);
        hi.db.push_back(static_cast<float>(result_.db[i] + result_.spread[i]));
        lo.db.push_back(static_cast<float>(result_.db[i] - result_.spread[i]));
    }
    QList<SpectrumView::Trace> traces;
    if (refTakes_.size() > 1 || targetTakes_.size() > 1)
        traces << hi << lo;
    traces << line;
    graph_->setTraces(traces);

    QStringList warn;
    if (result_.maxSpread > 1.0)
        warn << tr("The measurements differ by up to %1 dB (faint lines). Put the microphones at exactly the same "
                   "place and angle, and measure again.")
                    .arg(QLocale().toString(result_.maxSpread, 'f', 1));
    int unreliable = 0;
    for (std::size_t i = 0; i < result_.hz.size(); ++i)
        if (result_.hz[i] >= 100 && result_.hz[i] <= 10000 && !result_.reliable[i])
            ++unreliable;
    if (unreliable > 0)
        warn << tr("The coherence was low at some frequencies: play the pink noise louder or make the room quieter.");
    if (refTakes_.size() < 3 || targetTakes_.size() < 3)
        warn << tr("Measure each microphone at least 3 times for a dependable result.");
    if (gate > 0)
        warn << tr("Below about %1 Hz the time window cannot separate the room: the result there includes the "
                   "room and is less exact.")
                    .arg(QLocale().toString(result_.lowHz, 'f', 0));
    warning_->setText(warn.join(QLatin1Char('\n')));
    updateUi();
}

void MicCompareDialog::save()
{
    const MicProfile *found = mics_->find(targetMic_->currentData().toString());
    const MicProfile *ref = mics_->find(refMic_->currentData().toString());
    if (!found || !ref || !haveResult_)
        return;
    MicProfile m = *found;
    if (!m.response.empty() && m.calibration == MicCalibration::Maker &&
        QMessageBox::question(this, windowTitle(),
                              tr("\"%1\" has a response from the maker's calibration file. Replace it with this "
                                 "result?")
                                  .arg(m.name)) != QMessageBox::Yes)
        return;
    std::vector<dsp::CorrectionPoint> pts;
    for (std::size_t i = 0; i < result_.hz.size(); ++i)
        if (std::isfinite(result_.db[i]))
            pts.push_back({result_.hz[i], result_.db[i], NAN});
    m.response = pts;
    m.calibration = comparison() ? MicCalibration::Comparison : MicCalibration::Relative;
    m.calibrated = QDate::currentDate();
    m.source = (comparison() ? tr("Compared with %1") : tr("Matched to %1")).arg(ref->name);
    QString error;
    if (mics_->save(m, &error).isEmpty()) {
        QMessageBox::warning(this, windowTitle(), tr("The microphone could not be saved: %1").arg(error));
        return;
    }
    QMessageBox::information(this, windowTitle(),
                             tr("The response of \"%1\" was saved. It is used for every input this microphone is "
                                "assigned to.")
                                 .arg(m.name));
}

}  // namespace ap::app
