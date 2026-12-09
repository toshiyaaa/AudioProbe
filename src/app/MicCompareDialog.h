// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - comparison calibration (with a calibrated reference
// microphone) and relative calibration (matching one's own microphones):
// measures both microphones at the same place with the transfer function,
// and stores the difference as the response of the microphone calibrated.
#pragma once

#include "analysis/MicCompare.h"

#include <QDialog>
#include <QList>

class QButtonGroup;
class QComboBox;
class QLabel;
class QPushButton;
class QTimer;

namespace ap::app {

class HelpButton;
class MicLibrary;
class SpectrumView;
class TransferPanel;

class MicCompareDialog : public QDialog {
    Q_OBJECT
public:
    struct Input {
        int input = 0;
        QString name;
    };
    // inputs: the inputs set to "Measurement mic".
    MicCompareDialog(MicLibrary *mics, TransferPanel *transfer, const QList<Input> &inputs, QWidget *parent = nullptr);

protected:
    void changeEvent(QEvent *event) override;

private:
    enum class Target { Reference, Calibrated, Both };
    void retranslateUi();
    void fillMics();
    void updateUi();
    void startMeasuring(Target target);
    void step();
    void clearTakes();
    void computeResult();
    void save();
    bool simultaneous() const;
    bool comparison() const;

    MicLibrary *mics_;
    TransferPanel *transfer_;
    QList<Input> inputs_;

    std::vector<analysis::TransferTake> refTakes_, targetTakes_;
    analysis::CompareResult result_;
    bool haveResult_ = false;

    // Measuring: several snapshots of the running average make one take.
    QTimer *timer_ = nullptr;
    Target measuring_ = Target::Reference;
    bool busy_ = false;
    int ticks_ = 0;
    std::vector<analysis::TransferTake> sumRef_, sumTarget_;  // one element each: running sums
    int snapshots_ = 0;

    QLabel *guide_ = nullptr;
    QLabel *methodLabel_ = nullptr;
    QComboBox *method_ = nullptr;
    QLabel *refMicLabel_ = nullptr;
    QComboBox *refMic_ = nullptr;
    QLabel *targetMicLabel_ = nullptr;
    QComboBox *targetMic_ = nullptr;
    QLabel *arrangeLabel_ = nullptr;
    QComboBox *arrange_ = nullptr;
    QLabel *refInputLabel_ = nullptr;
    QComboBox *refInput_ = nullptr;
    QLabel *targetInputLabel_ = nullptr;
    QComboBox *targetInput_ = nullptr;
    QWidget *targetInputField_ = nullptr;
    QLabel *gateLabel_ = nullptr;
    QComboBox *gate_ = nullptr;
    QPushButton *measureRef_ = nullptr;
    QPushButton *measureTarget_ = nullptr;
    QPushButton *measureBoth_ = nullptr;
    QWidget *sequentialBox_ = nullptr;
    QWidget *bothBox_ = nullptr;
    QPushButton *clearButton_ = nullptr;
    QLabel *status_ = nullptr;
    QLabel *warning_ = nullptr;
    SpectrumView *graph_ = nullptr;
    QPushButton *saveButton_ = nullptr;
    QPushButton *closeButton_ = nullptr;
};

}  // namespace ap::app
