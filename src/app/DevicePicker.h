// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - choose the audio system, input/output device, sample rate and
// buffer size. Used by the first-run guide (simple) and I/O setup (full).
#pragma once

#include "app/AudioSettings.h"
#include "audio/AudioTypes.h"

#include <QWidget>

#include <vector>

class QComboBox;
class QFormLayout;
class QLabel;
class QPushButton;

namespace ap::app {

class DevicePicker : public QWidget {
    Q_OBJECT
public:
    // showAdvanced = also show audio system, sample rate and buffer size.
    explicit DevicePicker(bool showAdvanced, QWidget *parent = nullptr);

    // Fills the lists and selects the given config (or sensible defaults).
    void setConfig(const AudioConfig &config);
    AudioConfig config() const;

    int inputChannelCount() const;
    int outputChannelCount() const;
    bool hasDevices() const;
    // Input and output are one piece of hardware (or one of them is not used).
    // The dialogs accept only such a choice.
    bool sameHardware() const;

    // A complete config with the system's default devices, or invalid if none.
    static AudioConfig defaultConfig();

    // The name of an audio system on screen (translated).
    static QString apiName(const ap::audio::ApiInfo &api);

signals:
    void changed();
    // The driver's own settings window for this device was asked for.
    void driverPanelRequested(const QString &apiId, const QString &device);

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    void fillApis();
    void fillDevices(const QString &wantInput, const QString &wantOutput, bool useDefaults);
    void fillRates(unsigned want);
    void updateBufferControl();
    const ap::audio::DeviceInfo *device(const QString &name, bool input) const;
    const ap::audio::ApiInfo *currentApi() const;

    bool advanced_;
    std::vector<ap::audio::ApiInfo> apis_;
    std::vector<ap::audio::DeviceInfo> devices_;
    unsigned wantBuffer_ = 512;

    QFormLayout *form_ = nullptr;
    QLabel *apiLabel_ = nullptr;
    QLabel *inputLabel_ = nullptr;
    QLabel *outputLabel_ = nullptr;
    QLabel *rateLabel_ = nullptr;
    QLabel *bufferLabel_ = nullptr;
    QComboBox *apiCombo_ = nullptr;
    QComboBox *inputCombo_ = nullptr;
    QComboBox *outputCombo_ = nullptr;
    QComboBox *rateCombo_ = nullptr;
    QComboBox *bufferCombo_ = nullptr;
    QPushButton *driverPanelButton_ = nullptr;
    QLabel *noteLabel_ = nullptr;
    QLabel *mismatchLabel_ = nullptr;
    void updateMismatch();
};

}  // namespace ap::app
