// SPDX-License-Identifier: GPL-3.0-only
#include "app/SplCalibrationDialog.h"

#include "app/HelpButton.h"
#include "app/HelpTexts.h"
#include "app/MicProfile.h"
#include "app/Theme.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>

#include <cmath>

namespace ap::app {
namespace {
constexpr int kCalibratorWeighting = 0;  // Z: the calibrator's tone is a single frequency
constexpr double kIntervalSeconds = 0.1;

double parsed(const QLineEdit *e)
{
    QString t = e->text().trimmed();
    t.replace(QLatin1Char(','), QLatin1Char('.'));
    t.remove(QLatin1Char('+'));
    bool ok = false;
    const double v = t.toDouble(&ok);
    return ok && !t.isEmpty() ? v : NAN;
}

QString db(double v, int decimals = 1)
{
    return std::isfinite(v) && v > -200 ? QLocale().toString(v, 'f', decimals) : QStringLiteral("—");
}

QLabel *bigReading(QWidget *parent)
{
    auto *l = new QLabel(QStringLiteral("—"), parent);
    QFont f = l->font();
    f.setPointSizeF(f.pointSizeF() * 2.0);
    f.setBold(true);
    l->setFont(f);
    l->setMinimumWidth(240);
    return l;
}
}  // namespace

SplCalibrationDialog::SplCalibrationDialog(const QList<Input> &inputs, const QString &device, double sampleRate,
                                           const MicLibrary *mics, QWidget *parent)
    : QDialog(parent), inputs_(inputs), device_(device), sampleRate_(sampleRate > 0 ? sampleRate : 48000.0),
      mics_(mics)
{
    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(14);

    auto *top = new QHBoxLayout;
    top->setSpacing(10);
    inputLabel_ = new QLabel(this);
    inputCombo_ = new QComboBox(this);
    for (const Input &in : inputs_)
        inputCombo_->addItem(in.name, in.input);
    theme::fitCombo(inputCombo_);
    top->addWidget(inputLabel_);
    top->addWidget(inputCombo_);
    top->addWidget(new HelpButton(HelpTopic::SplCalInput, this), 0, Qt::AlignVCenter);
    top->addSpacing(12);
    stateLabel_ = new QLabel(this);
    stateLabel_->setObjectName(QStringLiteral("valueChip"));
    stateLabel_->setMinimumHeight(theme::kControlHeight);
    top->addWidget(stateLabel_, 1);
    v->addLayout(top);

    auto *tabs = new QHBoxLayout;
    tabs->setSpacing(8);
    methods_ = new QButtonGroup(this);
    calibratorTab_ = new QPushButton(this);
    sensitivityTab_ = new QPushButton(this);
    meterTab_ = new QPushButton(this);
    int id = 0;
    for (QPushButton *b : {calibratorTab_, sensitivityTab_, meterTab_}) {
        theme::pill(b);
        b->setProperty("tab", true);
        methods_->addButton(b, id++);
        tabs->addWidget(b);
    }
    methodHelp_ = new HelpButton(HelpTopic::SplCalibration, this);
    tabs->addWidget(methodHelp_, 0, Qt::AlignVCenter);
    tabs->addStretch(1);
    v->addLayout(tabs);

    guide_ = new QLabel(this);
    guide_->setWordWrap(true);
    v->addWidget(guide_);

    panels_ = new QStackedWidget(this);
    auto panel = [&] {
        auto *f = new QFrame(panels_);
        theme::card(f);
        auto *g = new QGridLayout(f);
        g->setContentsMargins(18, 14, 18, 14);
        g->setHorizontalSpacing(14);
        g->setVerticalSpacing(10);
        panels_->addWidget(f);
        return g;
    };
    auto unitRow = [&](QWidget *parent, std::initializer_list<QWidget *> ws) {
        auto *w = new QWidget(parent);
        auto *h = new QHBoxLayout(w);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(6);
        for (QWidget *x : ws) {
            x->setParent(w);
            h->addWidget(x);
        }
        h->addStretch(1);
        return w;
    };
    // Calibrator.
    {
        QGridLayout *g = panel();
        QWidget *p = g->parentWidget();
        calLevelLabel_ = new QLabel(p);
        calLevel_ = new QComboBox(p);
        calLevel_->setEditable(true);
        for (const char *s : {"94.0", "114.0", "104.0", "124.0"})
            calLevel_->addItem(QString::fromLatin1(s));
        calLevel_->setMinimumWidth(110);
        calReading_ = bigReading(p);
        calSteady_ = new QLabel(p);
        calApply_ = new QPushButton(p);
        theme::secondary(calApply_);
        calApply_->setProperty("accent", true);
        g->addWidget(captionRow(p, calLevelLabel_, new HelpButton(HelpTopic::SplCalLevel, p)), 0, 0);
        g->addWidget(unitRow(p, {calLevel_, new QLabel(QStringLiteral("dB SPL"))}), 0, 1);
        g->addWidget(unitRow(p, {calReading_, new HelpButton(HelpTopic::SplCalReading, p)}), 1, 0, 1, 2);
        g->addWidget(calSteady_, 2, 0, 1, 2);
        g->addWidget(unitRow(p, {calApply_, new HelpButton(HelpTopic::SplCalApply, p)}), 3, 0, 1, 2, Qt::AlignLeft);
        g->setColumnStretch(1, 1);
        connect(calApply_, &QPushButton::clicked, this, [this] {
            QString t = calLevel_->currentText().trimmed();
            t.replace(QLatin1Char(','), QLatin1Char('.'));
            bool ok = false;
            const double target = t.toDouble(&ok);
            const double level = leq(kCalibratorWeighting, 20);
            if (!ok || target < 40 || target > 160) {
                QMessageBox::information(this, windowTitle(), tr("Enter the calibrator's level (for example 94)."));
                return;
            }
            if (!(level > -80.0)) {
                QMessageBox::information(this, windowTitle(), tr("No sound is coming in on this input."));
                return;
            }
            apply(target - level, SplMethod::Calibrator);
        });
    }
    // Sensitivity.
    {
        QGridLayout *g = panel();
        QWidget *p = g->parentWidget();
        sensLabel_ = new QLabel(p);
        maxLabel_ = new QLabel(p);
        gainLabel_ = new QLabel(p);
        sens_ = new QLineEdit(p);
        maxLevel_ = new QLineEdit(p);
        gain_ = new QLineEdit(p);
        for (QLineEdit *e : {sens_, maxLevel_, gain_}) {
            e->setFixedWidth(100);
            e->setAlignment(Qt::AlignRight);
        }
        sensUnit_ = new QComboBox(p);
        sensUnit_->addItems({QStringLiteral("dBV/Pa"), QStringLiteral("mV/Pa")});
        maxUnit_ = new QComboBox(p);
        maxUnit_->addItems({QStringLiteral("dBu"), QStringLiteral("dBV")});
        sensResult_ = bigReading(p);
        sensApply_ = new QPushButton(p);
        theme::secondary(sensApply_);
        sensApply_->setProperty("accent", true);
        g->addWidget(captionRow(p, sensLabel_, new HelpButton(HelpTopic::SplSensValue, p)), 0, 0);
        g->addWidget(unitRow(p, {sens_, sensUnit_}), 0, 1);
        g->addWidget(captionRow(p, maxLabel_, new HelpButton(HelpTopic::SplMaxInput, p)), 1, 0);
        g->addWidget(unitRow(p, {maxLevel_, maxUnit_}), 1, 1);
        g->addWidget(captionRow(p, gainLabel_, new HelpButton(HelpTopic::SplGain, p)), 2, 0);
        g->addWidget(unitRow(p, {gain_, new QLabel(QStringLiteral("dB"))}), 2, 1);
        g->addWidget(sensResult_, 3, 0, 1, 2);
        g->addWidget(unitRow(p, {sensApply_, new HelpButton(HelpTopic::SplSensApply, p)}), 4, 0, 1, 2, Qt::AlignLeft);
        g->setColumnStretch(1, 1);
        QSettings st;
        maxLevel_->setText(st.value(QStringLiteral("spl/maxInputLevel"), QStringLiteral("+4")).toString());
        maxUnit_->setCurrentIndex(st.value(QStringLiteral("spl/maxInputUnit"), 0).toInt());
        gain_->setText(st.value(QStringLiteral("spl/gain")).toString());
        for (QLineEdit *e : {sens_, maxLevel_, gain_})
            connect(e, &QLineEdit::textChanged, this, &SplCalibrationDialog::updateSensitivityResult);
        for (QComboBox *c : {sensUnit_, maxUnit_})
            connect(c, &QComboBox::currentIndexChanged, this, &SplCalibrationDialog::updateSensitivityResult);
        connect(sensApply_, &QPushButton::clicked, this, [this] {
            const double offset = sensApply_->property("offset").toDouble();
            if (!sensApply_->property("valid").toBool())
                return;
            QSettings st;
            st.setValue(QStringLiteral("spl/maxInputLevel"), maxLevel_->text());
            st.setValue(QStringLiteral("spl/maxInputUnit"), maxUnit_->currentIndex());
            st.setValue(QStringLiteral("spl/gain"), gain_->text());
            apply(offset, SplMethod::Sensitivity);
        });
    }
    // Sound level meter.
    {
        QGridLayout *g = panel();
        QWidget *p = g->parentWidget();
        slmValueLabel_ = new QLabel(p);
        slmWeightLabel_ = new QLabel(p);
        slmValue_ = new QLineEdit(p);
        slmValue_->setFixedWidth(100);
        slmValue_->setAlignment(Qt::AlignRight);
        slmWeight_ = new QComboBox(p);
        slmWeight_->addItem(QStringLiteral("A"), 1);
        slmWeight_->addItem(QStringLiteral("C"), 2);
        slmWeight_->addItem(QStringLiteral("Z"), 0);
        slmReading_ = bigReading(p);
        slmSteady_ = new QLabel(p);
        slmApply_ = new QPushButton(p);
        theme::secondary(slmApply_);
        slmApply_->setProperty("accent", true);
        g->addWidget(captionRow(p, slmWeightLabel_, new HelpButton(HelpTopic::SplSlmWeighting, p)), 0, 0);
        g->addWidget(unitRow(p, {slmWeight_}), 0, 1);
        g->addWidget(captionRow(p, slmValueLabel_, new HelpButton(HelpTopic::SplSlmValue, p)), 1, 0);
        g->addWidget(unitRow(p, {slmValue_, new QLabel(QStringLiteral("dB"))}), 1, 1);
        g->addWidget(slmReading_, 2, 0, 1, 2);
        g->addWidget(slmSteady_, 3, 0, 1, 2);
        g->addWidget(unitRow(p, {slmApply_, new HelpButton(HelpTopic::SplSlmApply, p)}), 4, 0, 1, 2, Qt::AlignLeft);
        g->setColumnStretch(1, 1);
        connect(slmApply_, &QPushButton::clicked, this, [this] {
            const double target = parsed(slmValue_);
            const double level = leq(slmWeight_->currentData().toInt(), 30);
            if (!std::isfinite(target) || target < 20 || target > 160) {
                QMessageBox::information(this, windowTitle(), tr("Enter the value the sound level meter shows."));
                return;
            }
            if (!(level > -90.0)) {
                QMessageBox::information(this, windowTitle(), tr("No sound is coming in on this input."));
                return;
            }
            apply(target - level, SplMethod::SoundLevelMeter);
        });
    }
    v->addWidget(panels_, 1);

    gainNote_ = new QLabel(this);
    gainNote_->setWordWrap(true);
    v->addWidget(gainNote_);

    auto *bottom = new QHBoxLayout;
    clearButton_ = new QPushButton(this);
    closeButton_ = new QPushButton(this);
    theme::secondary(clearButton_);
    theme::secondary(closeButton_);
    bottom->addWidget(clearButton_);
    bottom->addWidget(new HelpButton(HelpTopic::SplCalRemove, this), 0, Qt::AlignVCenter);
    bottom->addStretch(1);
    bottom->addWidget(closeButton_);
    v->addLayout(bottom);

    connect(inputCombo_, &QComboBox::currentIndexChanged, this, &SplCalibrationDialog::selectInput);
    connect(methods_, &QButtonGroup::idClicked, this, &SplCalibrationDialog::setMethod);
    connect(clearButton_, &QPushButton::clicked, this, &SplCalibrationDialog::clearCalibration);
    connect(closeButton_, &QPushButton::clicked, this, &QDialog::accept);

    timer_ = new QTimer(this);
    timer_->setInterval(200);
    connect(timer_, &QTimer::timeout, this, &SplCalibrationDialog::refresh);
    timer_->start();

    meter_.configure(sampleRate_);
    retranslateUi();
    setMethod(0);
    selectInput(0);
    theme::resizeWithinScreen(this, 760, 600);
}

void SplCalibrationDialog::retranslateUi()
{
    setWindowTitle(tr("SPL calibration"));
    inputLabel_->setText(tr("Input"));
    calibratorTab_->setText(tr("Sound calibrator"));
    sensitivityTab_->setText(tr("From the sensitivity"));
    meterTab_->setText(tr("Sound level meter"));
    calLevelLabel_->setText(tr("Calibrator level"));
    calApply_->setText(tr("Calibrate to this level"));
    sensLabel_->setText(tr("Microphone sensitivity"));
    maxLabel_->setText(tr("Interface input level at 0 dBFS"));
    gainLabel_->setText(tr("Input gain"));
    sensApply_->setText(tr("Use this value"));
    slmWeightLabel_->setText(tr("Weighting on the meter"));
    slmValueLabel_->setText(tr("Value on the meter"));
    slmApply_->setText(tr("Match the meter"));
    clearButton_->setText(tr("Remove calibration"));
    closeButton_->setText(tr("Close"));
    gainNote_->setText(tr("After calibrating, do not change the input gain of this input: the levels would be "
                          "wrong. Microphones that need phantom power (48 V) must have it switched on before "
                          "calibrating."));
}

void SplCalibrationDialog::setMethod(int method)
{
    methods_->button(method)->setChecked(true);
    panels_->setCurrentIndex(method);
    switch (method) {
    case 0:
        guide_->setText(tr("Put the sound calibrator on the microphone, switch it on and wait until the level "
                           "below is steady. Choose the level printed on the calibrator and press \"Calibrate to "
                           "this level\". This is the most exact way."));
        break;
    case 1:
        guide_->setText(tr("Without a calibrator: the level is calculated from the microphone's sensitivity and "
                           "the interface's input level (from its manual) and gain. Gain knobs are not exact, so "
                           "the result is a guide (often within a few dB)."));
        break;
    default:
        guide_->setText(tr("Without a calibrator: play steady noise (pink noise) from a loudspeaker, put the "
                           "microphone and the sound level meter at the same place, and enter the value the meter "
                           "shows (with the same weighting). The result is as good as the meter (a guide)."));
        break;
    }
}

void SplCalibrationDialog::selectInput(int index)
{
    inputIndex_ = index;
    meter_.reset();
    history_.clear();
    pending_ = {};
    pendingSamples_ = 0;
    // Sensitivity from the microphone registered on this input.
    if (index >= 0 && index < inputs_.size()) {
        const InputCalibration c = AudioSettings::inputCalibration(device_, inputs_[index].input);
        const MicProfile *m = mics_ ? mics_->find(c.micId) : nullptr;
        if (m && std::isfinite(m->sensitivityMvPerPa) && m->sensitivityMvPerPa > 0) {
            sensUnit_->setCurrentIndex(0);
            sens_->setText(QString::number(20.0 * std::log10(m->sensitivityMvPerPa / 1000.0), 'f', 1));
        } else {
            sens_->clear();
        }
    }
    updateState();
    updateSensitivityResult();
}

void SplCalibrationDialog::updateState()
{
    if (inputIndex_ < 0 || inputIndex_ >= inputs_.size()) {
        stateLabel_->setText(QString());
        return;
    }
    const InputCalibration c = AudioSettings::inputCalibration(device_, inputs_[inputIndex_].input);
    if (!c.splCalibrated())
        stateLabel_->setText(tr("Not calibrated yet"));
    else
        stateLabel_->setText(tr("0 dBFS = %1 dB SPL  ·  %2  ·  %3")
                                 .arg(db(c.splOffsetDb))
                                 .arg(AudioSettings::splMethodName(c.splMethod))
                                 .arg(QLocale().toString(c.splDate.toLocalTime().date(), QLocale::ShortFormat)));
    clearButton_->setEnabled(c.splCalibrated());
}

void SplCalibrationDialog::feed(const float *interleaved, std::size_t frames, int totalChannels)
{
    if (inputIndex_ < 0 || inputIndex_ >= inputs_.size() || totalChannels <= 0)
        return;
    const int ch = inputs_[inputIndex_].input;
    if (ch >= totalChannels)
        return;
    receiving_ = true;
    const std::size_t block = static_cast<std::size_t>(sampleRate_ * kIntervalSeconds);
    std::size_t done = 0;
    while (done < frames) {
        const std::size_t n = std::min(frames - done, block - pendingSamples_);
        meter_.push(interleaved + done * totalChannels + ch, n, static_cast<std::size_t>(totalChannels));
        pendingSamples_ += n;
        done += n;
        if (pendingSamples_ >= block) {
            history_.push_back(meter_.takeInterval());
            if (history_.size() > 100)
                history_.pop_front();
            pendingSamples_ = 0;
        }
    }
}

double SplCalibrationDialog::leq(int weighting, int intervals) const
{
    double sum = 0.0;
    std::size_t samples = 0;
    int n = 0;
    for (auto it = history_.rbegin(); it != history_.rend() && n < intervals; ++it, ++n) {
        sum += it->sumSquares[weighting];
        samples += it->samples;
    }
    return samples > 0 ? dsp::levelDb(sum / static_cast<double>(samples)) : NAN;
}

bool SplCalibrationDialog::steady(int weighting) const
{
    // The last 3 seconds in half-second steps stay within 0.3 dB.
    if (history_.size() < 30)
        return false;
    double lo = 1e9, hi = -1e9;
    for (int k = 0; k < 6; ++k) {
        double sum = 0.0;
        std::size_t samples = 0;
        for (int j = 0; j < 5; ++j) {
            const auto &iv = history_[history_.size() - 1 - (k * 5 + j)];
            sum += iv.sumSquares[weighting];
            samples += iv.samples;
        }
        const double l = dsp::levelDb(sum / static_cast<double>(std::max<std::size_t>(samples, 1)));
        lo = std::min(lo, l);
        hi = std::max(hi, l);
    }
    return hi - lo < 0.3;
}

void SplCalibrationDialog::refresh()
{
    const InputCalibration c = inputIndex_ >= 0 && inputIndex_ < inputs_.size()
                                   ? AudioSettings::inputCalibration(device_, inputs_[inputIndex_].input)
                                   : InputCalibration{};
    auto reading = [&](int weighting, int intervals) {
        const double l = leq(weighting, intervals);
        if (!std::isfinite(l))
            return receiving_ ? QStringLiteral("—") : tr("Press ▶ Measure first");
        QString s = db(l) + QStringLiteral(" dBFS");
        if (c.splCalibrated())
            s += QStringLiteral("   (") + db(l + c.splOffsetDb) + QStringLiteral(" dB SPL)");
        return s;
    };
    calReading_->setText(reading(kCalibratorWeighting, 20));
    const double calLevel = leq(kCalibratorWeighting, 20);
    QString calState;
    if (std::isfinite(calLevel) && calLevel > -1.0)
        calState = tr("Too loud: lower the input gain (the sound is close to clipping).");
    else if (std::isfinite(calLevel) && calLevel < -70.0)
        calState = tr("Very quiet: is the calibrator on, and phantom power switched on if the microphone needs it?");
    else if (std::isfinite(calLevel))
        calState = steady(kCalibratorWeighting) ? tr("Steady: ready to calibrate.") : tr("Waiting for a steady level…");
    calSteady_->setText(calState);
    calApply_->setEnabled(std::isfinite(calLevel) && calLevel <= -1.0 && calLevel >= -80.0);

    const int w = slmWeight_->currentData().toInt();
    slmReading_->setText(reading(w, 30));
    const double slmLevel = leq(w, 30);
    slmSteady_->setText(std::isfinite(slmLevel)
                            ? (steady(w) ? tr("Steady: ready to match.") : tr("Waiting for a steady level…"))
                            : QString());
    slmApply_->setEnabled(std::isfinite(slmLevel));
}

void SplCalibrationDialog::updateSensitivityResult()
{
    double s = parsed(sens_);
    const double max = parsed(maxLevel_);
    const double gain = parsed(gain_);
    bool valid = std::isfinite(s) && std::isfinite(max) && std::isfinite(gain);
    if (valid && sensUnit_->currentIndex() == 1)  // mV/Pa -> dBV/Pa
        s = s > 0 ? 20.0 * std::log10(s / 1000.0) : NAN;
    else if (valid)
        s = -std::abs(s);
    valid = valid && std::isfinite(s);
    double offset = NAN;
    if (valid) {
        // Voltage at the converter's full scale, referred to the microphone
        // input: the interface's level at 0 dBFS minus the gain.
        const double fullScaleDbv = (maxUnit_->currentIndex() == 0 ? max - 2.2185 : max) - gain;
        // 94 dB SPL = 1 Pa gives `s` dBV; 0 dBFS is fullScaleDbv - s dB above that.
        offset = 94.0 + fullScaleDbv - s;
    }
    sensResult_->setText(valid ? tr("0 dBFS = %1 dB SPL").arg(db(offset)) : QStringLiteral("—"));
    sensApply_->setProperty("offset", offset);
    sensApply_->setProperty("valid", valid);
    sensApply_->setEnabled(valid);
}

void SplCalibrationDialog::apply(double offset, SplMethod method)
{
    if (inputIndex_ < 0 || inputIndex_ >= inputs_.size())
        return;
    InputCalibration c = AudioSettings::inputCalibration(device_, inputs_[inputIndex_].input);
    c.splOffsetDb = std::round(offset * 100.0) / 100.0;
    c.splMethod = method;
    c.splDate = QDateTime::currentDateTime();
    AudioSettings::saveInputCalibration(device_, inputs_[inputIndex_].input, c);
    updateState();
    emit calibrationChanged();
}

void SplCalibrationDialog::clearCalibration()
{
    if (inputIndex_ < 0 || inputIndex_ >= inputs_.size())
        return;
    if (QMessageBox::question(this, windowTitle(), tr("Remove the SPL calibration of \"%1\"?")
                                                        .arg(inputs_[inputIndex_].name)) != QMessageBox::Yes)
        return;
    InputCalibration c = AudioSettings::inputCalibration(device_, inputs_[inputIndex_].input);
    c.splOffsetDb = NAN;
    c.splMethod = SplMethod::None;
    AudioSettings::saveInputCalibration(device_, inputs_[inputIndex_].input, c);
    updateState();
    emit calibrationChanged();
}

}  // namespace ap::app
