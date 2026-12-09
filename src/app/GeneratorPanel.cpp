// SPDX-License-Identifier: GPL-3.0-only
#include "app/GeneratorPanel.h"

#include "dsp/Generator.h"

#include "app/HelpButton.h"
#include "app/Theme.h"

#include <QComboBox>
#include <QCoreApplication>
#include <QEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSlider>
#include <QSpinBox>
#include <QTimer>

namespace ap::app {

namespace {
// A control and its "?" side by side.
QWidget *withHelp(QWidget *parent, QWidget *control, HelpButton *help, QWidget *extra = nullptr)
{
    auto *box = new QWidget(parent);
    auto *h = new QHBoxLayout(box);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(4);
    h->addWidget(control, 1);
    if (extra)
        h->addWidget(extra);
    h->addWidget(help, 0, Qt::AlignVCenter);
    return box;
}
}  // namespace

// One row, without a frame: it sits in the bar at the top of the window.
GeneratorPanel::GeneratorPanel(QWidget *parent) : QFrame(parent)
{
    auto *row = new QHBoxLayout(this);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(10);

    runButton_ = new QPushButton(this);
    runButton_->setObjectName(QStringLiteral("generatorRun"));
    runButton_->setCheckable(true);
    theme::primary(runButton_);
    runButton_->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    runButton_->setMinimumWidth(120);
    runButton_->setMaximumWidth(150);
    row->addWidget(withHelp(this, runButton_, new HelpButton(HelpTopic::GenRun, this)));

    signalCombo_ = new QComboBox(this);
    signalCombo_->setMinimumWidth(130);
    row->addWidget(withHelp(this, signalCombo_, signalHelp_ = new HelpButton(HelpTopic::GenSignal, this)));

    freqSpin_ = new QSpinBox(this);
    freqSpin_->setRange(10, 20000);
    freqSpin_->setValue(1000);
    freqSpin_->setSuffix(QStringLiteral(" Hz"));
    freqSpin_->setAccelerated(true);
    freqSpin_->setMinimumWidth(96);
    freqWidget_ = withHelp(this, freqSpin_, new HelpButton(HelpTopic::GenFrequency, this));
    row->addWidget(freqWidget_);

    levelSlider_ = new QSlider(Qt::Horizontal, this);
    levelSlider_->setRange(kMinSliderDb, 0);
    levelSlider_->setValue(lastAcceptedLevel_);
    levelSlider_->setPageStep(6);
    levelSlider_->setMinimumWidth(90);
    levelSlider_->setMinimumHeight(theme::kControlHeight);
    levelValue_ = new QLabel(this);
    levelValue_->setMinimumWidth(66);
    levelValue_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    QFont vf = levelValue_->font();
    vf.setBold(true);
    levelValue_->setFont(vf);
    row->addWidget(withHelp(this, levelSlider_, levelHelp_ = new HelpButton(HelpTopic::GenLevel, this), levelValue_), 1);

    outputsButton_ = new QPushButton(this);
    theme::secondary(outputsButton_);
    outputsButton_->setMenu(new QMenu(outputsButton_));
    row->addWidget(withHelp(this, outputsButton_, new HelpButton(HelpTopic::GenOutputs, this)));

    connect(runButton_, &QPushButton::toggled, this, [this](bool on) {
        running_ = on;
        applyToGenerator();
        updateRunButton();
    });
    connect(signalCombo_, &QComboBox::currentIndexChanged, this, [this] {
        const bool sine = signalCombo_->currentData().toInt() == static_cast<int>(ap::dsp::Signal::Sine);
        freqWidget_->setVisible(sine);
        limitLevelToSignal();
        applyToGenerator();
    });
    connect(freqSpin_, &QSpinBox::valueChanged, this, [this] { applyToGenerator(); });
    connect(levelSlider_, &QSlider::valueChanged, this, &GeneratorPanel::onLevelChanged);

    retranslateUi();
    limitLevelToSignal();
    attach(nullptr, {}, 0);
}

void GeneratorPanel::attach(ap::dsp::Generator *generator, const QStringList &outputNames, quint64 mask)
{
    gen_ = generator;
    // A new stream always starts with the generator stopped.
    {
        const QSignalBlocker b(runButton_);
        runButton_->setChecked(false);
    }
    running_ = false;

    QMenu *menu = outputsButton_->menu();
    menu->clear();
    outputActions_.clear();
    for (int i = 0; i < outputNames.size(); ++i) {
        // In the list: OUT1, OUT2… and the name given in I/O setup, if any.
        QString label = QStringLiteral("OUT%1").arg(i + 1);
        if (outputNames[i] != QCoreApplication::translate("ap::app::AudioSettings", "Out %1").arg(i + 1))
            label += QStringLiteral("  ") + outputNames[i];
        QAction *act = menu->addAction(label);
        act->setCheckable(true);
        act->setChecked(mask & (quint64(1) << i));
        connect(act, &QAction::toggled, this, [this] {
            applyToGenerator();
            updateOutputsText();
            emit outputMaskChanged(currentMask());
        });
        outputActions_.append(act);
    }
    const bool hasOutput = gen_ && !outputNames.isEmpty();
    outputsButton_->setEnabled(hasOutput);
    updateOutputsText();
    runButton_->setEnabled(hasOutput);
    signalCombo_->setEnabled(hasOutput);
    levelSlider_->setEnabled(hasOutput);
    freqSpin_->setEnabled(hasOutput);
    applyToGenerator();
    updateRunButton();
}

void GeneratorPanel::setSignal(int signal)
{
    const int i = signalCombo_->findData(signal);
    if (i >= 0)
        signalCombo_->setCurrentIndex(i);
}

void GeneratorPanel::stopGenerator()
{
    runButton_->setChecked(false);
}

quint64 GeneratorPanel::currentMask() const
{
    quint64 mask = 0;
    for (int i = 0; i < outputActions_.size(); ++i)
        if (outputActions_[i]->isChecked())
            mask |= quint64(1) << i;
    return mask;
}

void GeneratorPanel::applyToGenerator()
{
    if (!gen_)
        return;
    gen_->setSignal(static_cast<ap::dsp::Signal>(signalCombo_->currentData().toInt()));
    gen_->setFrequencyHz(static_cast<float>(freqSpin_->value()));
    gen_->setLevelDb(static_cast<float>(lastAcceptedLevel_));
    gen_->setChannelMask(currentMask());
    gen_->setRunning(running_);
}

int GeneratorPanel::maxLevelDb() const
{
    // The level is the RMS of the signal on the full-scale-sine scale. Noise has
    // higher peaks than a sine (pink noise about 4x its RMS), so above these
    // levels its peaks would clip and the spectrum would be wrong.
    switch (static_cast<ap::dsp::Signal>(signalCombo_->currentData().toInt())) {
    case ap::dsp::Signal::PinkNoise:
        return kMaxPinkDb;
    case ap::dsp::Signal::WhiteNoise:
        return kMaxWhiteDb;
    default:
        return 0;
    }
}

void GeneratorPanel::limitLevelToSignal()
{
    const int top = maxLevelDb();
    const QSignalBlocker b(levelSlider_);
    levelSlider_->setMaximum(top);
    if (lastAcceptedLevel_ > top) {
        lastAcceptedLevel_ = top;
        levelSlider_->setValue(top);
        updateLevelLabel();
    }
}

void GeneratorPanel::onLevelChanged(int value)
{
    if (value > kLoudLevelDb && !loudConfirmed_) {
        // Hold at the safe limit and ask once.
        {
            const QSignalBlocker b(levelSlider_);
            levelSlider_->setValue(kLoudLevelDb);
        }
        lastAcceptedLevel_ = kLoudLevelDb;
        updateLevelLabel();
        applyToGenerator();
        QTimer::singleShot(0, this, [this, value] {
            const auto answer = QMessageBox::warning(
                this, tr("Loud output"),
                tr("You are about to raise the generator above %1 dBFS.\n\n"
                   "This can be very loud through an amplifier and can damage hearing and "
                   "loudspeakers. Turn the amplifier down first.\n\nRaise the level?")
                    .arg(kLoudLevelDb),
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
            if (answer == QMessageBox::Yes) {
                loudConfirmed_ = true;
                levelSlider_->setValue(value);
            }
        });
        return;
    }
    lastAcceptedLevel_ = value;
    updateLevelLabel();
    applyToGenerator();
}

QString GeneratorPanel::reportLine() const
{
    if (!running_)
        return tr("Signal generator: stopped");
    QString signal = signalCombo_->currentText();
    if (freqWidget_->isVisibleTo(this))
        signal += QStringLiteral(" %1 Hz").arg(freqSpin_->value());
    QStringList outs;
    for (QAction *b : outputActions_)
        if (b->isChecked())
            outs << b->text();
    return tr("Signal generator: %1 · %2 dBFS · outputs %3")
        .arg(signal)
        .arg(lastAcceptedLevel_)
        .arg(outs.isEmpty() ? tr("none") : outs.join(QStringLiteral(", ")));
}

void GeneratorPanel::updateOutputsText()
{
    // "Out 1, Out 2 ▾", or why there is none.
    if (outputActions_.isEmpty() || !gen_) {
        outputsButton_->setText(tr("No output"));
        theme::fitText(outputsButton_, 56);
        outputsButton_->setToolTip(tr("No output is available. Choose an output device in I/O setup."));
        return;
    }
    // On the button only the numbers of the outputs in use: 1/2/3.
    QStringList numbers, names;
    for (int i = 0; i < outputActions_.size(); ++i)
        if (outputActions_[i]->isChecked()) {
            numbers << QString::number(i + 1);
            names << outputActions_[i]->text();
        }
    outputsButton_->setText(numbers.isEmpty() ? tr("No output chosen") : numbers.join(QLatin1Char('/')));
    theme::fitText(outputsButton_, 56);
    outputsButton_->setToolTip(names.isEmpty() ? tr("No output chosen")
                                               : tr("Output to: %1").arg(names.join(QStringLiteral(", "))));
}

void GeneratorPanel::updateLevelLabel()
{
    levelValue_->setText(tr("%1 dBFS").arg(lastAcceptedLevel_));
}

void GeneratorPanel::updateRunButton()
{
    runButton_->setText(running_ ? tr("■  Stop") : tr("▶  Generate"));
}

void GeneratorPanel::retranslateUi()
{
    signalCombo_->setToolTip(tr("Signal"));
    freqSpin_->setToolTip(tr("Frequency"));
    updateOutputsText();
    levelSlider_->setToolTip(tr("Output level. 0 dBFS is the loudest the interface can play."));

    const QSignalBlocker b(signalCombo_);
    const int current = signalCombo_->currentIndex();
    signalCombo_->clear();
    signalCombo_->addItem(tr("Pink noise"), static_cast<int>(ap::dsp::Signal::PinkNoise));
    signalCombo_->addItem(tr("White noise"), static_cast<int>(ap::dsp::Signal::WhiteNoise));
    signalCombo_->addItem(tr("Sine wave"), static_cast<int>(ap::dsp::Signal::Sine));
    signalCombo_->setCurrentIndex(current < 0 ? 0 : current);
    const bool sine = signalCombo_->currentData().toInt() == static_cast<int>(ap::dsp::Signal::Sine);
    freqWidget_->setVisible(sine);
    signalCombo_->setItemData(0, tr("Equal energy in every octave. The usual signal for measuring loudspeakers and rooms."), Qt::ToolTipRole);
    signalCombo_->setItemData(1, tr("Equal energy at every frequency. Sounds brighter than pink noise."), Qt::ToolTipRole);
    signalCombo_->setItemData(2, tr("A single tone."), Qt::ToolTipRole);

    updateLevelLabel();
    updateRunButton();
}

void GeneratorPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QFrame::changeEvent(event);
}

}  // namespace ap::app
