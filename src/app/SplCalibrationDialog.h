// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - sound pressure calibration of the measurement mic inputs.
//
// Finds the level in dB SPL that 0 dBFS stands for, on each input:
//  - with a sound calibrator (most exact),
//  - from the microphone's sensitivity and the interface's input level and gain (a guide),
//  - by matching a sound level meter (a guide).
// The result is only right while the input gain stays where it was.
#pragma once

#include "app/AudioSettings.h"
#include "dsp/SoundLevel.h"

#include <QDialog>
#include <QList>

#include <deque>

class QButtonGroup;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;
class QTimer;

namespace ap::app {

class HelpButton;
class MicLibrary;

class SplCalibrationDialog : public QDialog {
    Q_OBJECT
public:
    struct Input {
        int input = 0;  // 0-based
        QString name;
    };
    SplCalibrationDialog(const QList<Input> &inputs, const QString &device, double sampleRate,
                         const MicLibrary *mics, QWidget *parent = nullptr);

    // Live audio (interleaved, totalChannels per frame).
    void feed(const float *interleaved, std::size_t frames, int totalChannels);

signals:
    void calibrationChanged();

private:
    void selectInput(int index);
    void setMethod(int method);
    void refresh();
    void updateState();
    void updateSensitivityResult();
    double leq(int weighting, int intervals) const;  // dBFS over the last intervals (100 ms each)
    bool steady(int weighting) const;
    void apply(double offset, SplMethod method);
    void clearCalibration();
    void retranslateUi();

    QList<Input> inputs_;
    QString device_;
    double sampleRate_ = 48000.0;
    const MicLibrary *mics_ = nullptr;
    int inputIndex_ = -1;
    dsp::SoundLevelMeter meter_;
    std::deque<dsp::SoundLevelMeter::Interval> history_;  // 100 ms each, newest last
    dsp::SoundLevelMeter::Interval pending_;
    std::size_t pendingSamples_ = 0;
    bool receiving_ = false;

    QLabel *inputLabel_ = nullptr, *stateLabel_ = nullptr, *guide_ = nullptr, *gainNote_ = nullptr;
    QComboBox *inputCombo_ = nullptr;
    QButtonGroup *methods_ = nullptr;
    QPushButton *calibratorTab_ = nullptr, *sensitivityTab_ = nullptr, *meterTab_ = nullptr;
    HelpButton *methodHelp_ = nullptr;
    QStackedWidget *panels_ = nullptr;
    // Calibrator.
    QLabel *calLevelLabel_ = nullptr, *calReading_ = nullptr, *calSteady_ = nullptr;
    QComboBox *calLevel_ = nullptr;
    QPushButton *calApply_ = nullptr;
    // Sensitivity.
    QLabel *sensLabel_ = nullptr, *maxLabel_ = nullptr, *gainLabel_ = nullptr, *sensResult_ = nullptr;
    QLineEdit *sens_ = nullptr, *maxLevel_ = nullptr, *gain_ = nullptr;
    QComboBox *sensUnit_ = nullptr, *maxUnit_ = nullptr;
    QPushButton *sensApply_ = nullptr;
    // Sound level meter.
    QLabel *slmValueLabel_ = nullptr, *slmWeightLabel_ = nullptr, *slmReading_ = nullptr, *slmSteady_ = nullptr;
    QLineEdit *slmValue_ = nullptr;
    QComboBox *slmWeight_ = nullptr;
    QPushButton *slmApply_ = nullptr;
    QPushButton *clearButton_ = nullptr, *closeButton_ = nullptr;
    QTimer *timer_ = nullptr;
};

}  // namespace ap::app
