// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - signal generator controls.
//
// Safety: always starts stopped at a low level; the output fades in; levels
// above kLoudLevelDb ask for confirmation once per session.
#pragma once

#include <QFrame>
#include <QList>

#include "dsp/Generator.h"

class QComboBox;
class QHBoxLayout;
class QLabel;
class QPushButton;
class QSlider;
class QSpinBox;

namespace ap::dsp {
class Generator;
}

namespace ap::app {

class HelpButton;

class GeneratorPanel : public QFrame {
    Q_OBJECT
public:
    static constexpr int kLoudLevelDb = -12;
    static constexpr int kMinSliderDb = -60;
    // Highest levels without clipping the noise peaks.
    static constexpr int kMaxPinkDb = static_cast<int>(ap::dsp::Generator::kMaxPinkNoiseDb);
    static constexpr int kMaxWhiteDb = static_cast<int>(ap::dsp::Generator::kMaxWhiteNoiseDb);

    explicit GeneratorPanel(QWidget *parent = nullptr);

    // Connects to the running stream's generator (nullptr = no output device).
    // outputNames: display names of the output channels; mask: outputs in use.
    void attach(ap::dsp::Generator *generator, const QStringList &outputNames, quint64 mask);
    void stopGenerator();
    void setSignal(int signal);
    // One line for the report: running or stopped, signal, level, outputs.
    QString reportLine() const;  // a dsp::Signal value; leaves the generator stopped or running as it is

signals:
    void outputMaskChanged(quint64 mask);

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    void onLevelChanged(int value);
    int maxLevelDb() const;
    void limitLevelToSignal();
    void updateLevelLabel();
    void updateRunButton();
    void applyToGenerator();
    quint64 currentMask() const;

    ap::dsp::Generator *gen_ = nullptr;
    bool loudConfirmed_ = false;
    bool running_ = false;
    int lastAcceptedLevel_ = -40;

    HelpButton *signalHelp_ = nullptr;
    HelpButton *levelHelp_ = nullptr;
    QPushButton *runButton_ = nullptr;
    QComboBox *signalCombo_ = nullptr;
    QSpinBox *freqSpin_ = nullptr;
    QWidget *freqWidget_ = nullptr;
    QSlider *levelSlider_ = nullptr;
    QLabel *levelValue_ = nullptr;
    // The outputs: a button with a menu (the row stays short with many outputs).
    QPushButton *outputsButton_ = nullptr;
    QList<QAction *> outputActions_;
    void updateOutputsText();
};

}  // namespace ap::app
