// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - I/O setup: device, sample rate, buffer, channel names and roles.
#pragma once

#include "app/AudioSettings.h"

#include <QDialog>

#include <functional>

class QDialogButtonBox;
class QLabel;
class QTableWidget;

namespace ap::app {

class DevicePicker;
class MicLibrary;

class AudioSettingsDialog : public QDialog {
    Q_OBJECT
public:
    AudioSettingsDialog(const AudioConfig &config, const MicLibrary *mics, QWidget *parent = nullptr);

    // Saves the device choice and the channel tables.
    void saveAll() const;
    AudioConfig config() const;

    // Opens a driver's own settings window (given by the main window, which knows the running stream).
    using DriverPanelHandler = std::function<bool(const QString &apiId, const QString &device, QString *error)>;
    void setDriverPanelHandler(DriverPanelHandler handler) { driverPanel_ = std::move(handler); }

    // While measuring: everything can be seen but not changed (one Close button).
    void setLocked(bool locked);

private:
    void rebuildTables();
    void updateOkButton();
    void retranslateUi();

    const MicLibrary *mics_ = nullptr;
    DevicePicker *picker_ = nullptr;
    QLabel *deviceTitle_ = nullptr;
    QLabel *inputsTitle_ = nullptr;
    QLabel *outputsTitle_ = nullptr;
    QLabel *inName_ = nullptr, *inUse_ = nullptr, *inMic_ = nullptr, *outName_ = nullptr;
    QTableWidget *inputs_ = nullptr;
    QTableWidget *outputs_ = nullptr;
    QDialogButtonBox *buttons_ = nullptr;
    QString tableInputDevice_;
    QString tableOutputDevice_;
    DriverPanelHandler driverPanel_;
    QLabel *lockedNote_ = nullptr;
};

}  // namespace ap::app
