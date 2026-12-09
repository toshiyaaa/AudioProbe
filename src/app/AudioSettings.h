// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - saved audio choices (device, sample rate, channel names and roles).
//
// Stored with QSettings. Channel settings are kept per device name, so that
// switching between interfaces keeps each one's names and roles.
#pragma once

#include "audio/AudioEngine.h"

#include <QColor>
#include <QDateTime>
#include <QList>
#include <QString>
#include <QtGlobal>

#include <cmath>

namespace ap::app {

enum class InputRole { Off = 0, Mic = 1, Reference = 2 };

struct InputChannel {
    QString customName;          // empty = default name ("In 1")
    InputRole role = InputRole::Off;
    QColor color;                // invalid = automatic (by input number)
    QString displayName(int index) const;
    // The colour on every screen: the chosen one, or the automatic one.
    QColor shownColor(int index) const;
};

// Sound pressure calibration of one input: the level in dB SPL that 0 dBFS
// stands for. It is only right as long as the input gain is not changed.
enum class SplMethod { None = 0, Calibrator = 1, Sensitivity = 2, SoundLevelMeter = 3 };

struct InputCalibration {
    QString micId;               // microphone profile on this input (empty = none)
    double splOffsetDb = NAN;    // dB SPL at 0 dBFS; NaN = not calibrated
    SplMethod splMethod = SplMethod::None;
    QDateTime splDate;
    bool splCalibrated() const { return std::isfinite(splOffsetDb); }
};

struct AudioConfig {
    QString apiId;
    QString inputDevice;
    QString outputDevice;        // empty = no output
    unsigned sampleRate = 48000;
    unsigned bufferFrames = 512;

    bool isValid() const { return !apiId.isEmpty() && (!inputDevice.isEmpty() || !outputDevice.isEmpty()); }
    // Input and output on one piece of hardware (one word clock), or only one
    // of them used. AudioProbe does not measure across two devices.
    bool sameHardware() const;
    ap::audio::StreamRequest toRequest() const;
};

class AudioSettings {
public:
    static AudioConfig load();
    static void save(const AudioConfig &config);

    // Channel roles/names for one input device. Missing entries get defaults:
    // input 1 = measurement mic, input 2 = reference, others not used.
    static QList<InputChannel> inputChannels(const QString &device, int count);
    static void saveInputChannels(const QString &device, const QList<InputChannel> &channels);

    // Output names (empty = default "Out 1").
    static QStringList outputNames(const QString &device, int count);
    static void saveOutputNames(const QString &device, const QStringList &names);
    static QString outputDisplayName(const QStringList &names, int index);

    // Which outputs carry the generator signal (bit n = output n+1). Default: 1 and 2.
    static quint64 generatorOutputs(const QString &device, int count);
    static void saveGeneratorOutputs(const QString &device, quint64 mask);

    static bool firstRunDone();
    static void setFirstRunDone(bool done);

    // After how many months a calibration should be done again (0 = never remind).
    static int recalibrationMonths();
    static void setRecalibrationMonths(int months);

    static QString roleName(InputRole role);
    static QString splMethodName(SplMethod method);

    // Microphone and sound pressure calibration per input (index 0-based).
    static InputCalibration inputCalibration(const QString &device, int index);
    static void saveInputCalibration(const QString &device, int index, const InputCalibration &calibration);
    // Inputs (on any interface) that use the microphone `micId`.
    static int inputsUsingMic(const QString &micId);
    // Takes the microphone off every input that uses it, with the sound
    // pressure calibration made with it.
    static void forgetMic(const QString &micId);
};

}  // namespace ap::app
