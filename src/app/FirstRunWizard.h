// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - setup guide, from the cables to a calibrated microphone:
// 1. language, 2. what you need, 3. audio interface, 4. connections (mic,
// reference, outputs, with a drawing), 5. check the signals, 6. microphone
// and sound level calibration, 7. ready.
#pragma once

#include "app/AudioSettings.h"

#include <QWizard>

namespace ap::audio {
class AudioEngine;
}

namespace ap::app {

class Language;
class MicLibrary;

class FirstRunWizard : public QWizard {
    Q_OBJECT
public:
    FirstRunWizard(Language *language, ap::audio::AudioEngine *engine, MicLibrary *mics, QWidget *parent = nullptr);

    AudioConfig config() const;
    // Saves the device, the inputs' uses, the generator's outputs and the
    // microphone profile. Call after the guide was accepted.
    void saveResult() const;
    // The sound level calibration should open after the guide.
    bool wantsSplCalibration() const;

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    class LanguagePage *languagePage_ = nullptr;
    class NeedsPage *needsPage_ = nullptr;
    class DevicePage *devicePage_ = nullptr;
    class ConnectPage *connectPage_ = nullptr;
    class CheckPage *checkPage_ = nullptr;
    class CalibrationPage *calibrationPage_ = nullptr;
    class ReadyPage *readyPage_ = nullptr;
};

}  // namespace ap::app
