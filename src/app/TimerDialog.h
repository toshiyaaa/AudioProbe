// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the timer screen: what to capture, how often and how many
// times (or when a sound level log starts and ends), where the files go, and
// what the timer is doing now. Not modal: the timer keeps running when the
// screen is closed.
#pragma once

#include "app/AutoTimer.h"

#include <QDialog>

#include <functional>

class QComboBox;
class QDateTimeEdit;
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QStackedWidget;

namespace ap::app {

class HelpButton;

class TimerDialog : public QDialog {
    Q_OBJECT
public:
    // startPlan: checks and starts a plan (the main window knows whether the
    // measurement can run); false with the reason when it cannot.
    using StartFunction = std::function<bool(const TimerPlan &, QString *error)>;
    TimerDialog(AutoTimer *timer, StartFunction startPlan, QWidget *parent = nullptr);

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    void fillCombos();
    void loadSettings();
    void saveSettings() const;
    TimerTarget target() const;
    void targetChanged();
    void chooseFolder();
    void startOrStop();
    void updateState();

    AutoTimer *timer_;
    StartFunction startPlan_;

    QLabel *targetLabel_ = nullptr;
    QComboBox *targetCombo_ = nullptr;
    QLabel *targetNote_ = nullptr;
    QStackedWidget *pages_ = nullptr;
    QLabel *intervalLabel_ = nullptr;
    QComboBox *intervalCombo_ = nullptr;
    QLabel *countLabel_ = nullptr;
    QSpinBox *countSpin_ = nullptr;
    QLabel *startLabel_ = nullptr;
    QDateTimeEdit *startEdit_ = nullptr;
    QLabel *endLabel_ = nullptr;
    QDateTimeEdit *endEdit_ = nullptr;
    QWidget *folderRow_ = nullptr;
    QLabel *folderLabel_ = nullptr;
    QLineEdit *folderEdit_ = nullptr;
    QPushButton *folderButton_ = nullptr;
    QLabel *stateTitle_ = nullptr;
    QLabel *stateLabel_ = nullptr;
    QLabel *messageLabel_ = nullptr;
    QPushButton *startButton_ = nullptr;
    QPushButton *openFolderButton_ = nullptr;
    QPushButton *closeButton_ = nullptr;
    QList<QWidget *> settingWidgets_;  // disabled while the timer runs
    bool ready_ = false;  // settings are saved only after they were loaded
};

}  // namespace ap::app
