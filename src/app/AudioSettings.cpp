// SPDX-License-Identifier: GPL-3.0-only
#include "app/AudioSettings.h"
#include "app/Theme.h"

#include "audio/AudioSystem.h"
#include "audio/DeviceIdentity.h"

#include <QCoreApplication>
#include <QSettings>
#include <QUrl>

namespace ap::app {
namespace {

// QSettings treats '/' as a group separator: encode device names.
QString deviceKey(const QString &device)
{
    return QString::fromLatin1(QUrl::toPercentEncoding(device));
}

}  // namespace

QString InputChannel::displayName(int index) const
{
    return customName.isEmpty() ? QCoreApplication::translate("ap::app::AudioSettings", "In %1").arg(index + 1) : customName;
}

ap::audio::StreamRequest AudioConfig::toRequest() const
{
    ap::audio::StreamRequest r;
    r.apiId = apiId.toStdString();
    r.inputDeviceName = inputDevice.toStdString();
    r.outputDeviceName = outputDevice.toStdString();
    r.sampleRate = sampleRate;
    r.bufferFrames = bufferFrames;
    return r;
}

bool AudioConfig::sameHardware() const
{
    if (inputDevice.isEmpty() || outputDevice.isEmpty() || inputDevice == outputDevice)
        return true;
    ap::audio::ApiInfo api;
    for (const auto &a : ap::audio::AudioSystem::availableApis())
        if (QString::fromStdString(a.id) == apiId)
            api = a;
    return ap::audio::sameHardware(api, inputDevice.toStdString(), outputDevice.toStdString());
}

AudioConfig AudioSettings::load()
{
    QSettings s;
    AudioConfig c;
    c.apiId = s.value(QStringLiteral("audio/api")).toString();
    c.inputDevice = s.value(QStringLiteral("audio/inputDevice")).toString();
    c.outputDevice = s.value(QStringLiteral("audio/outputDevice")).toString();
    c.sampleRate = s.value(QStringLiteral("audio/sampleRate"), 48000).toUInt();
    c.bufferFrames = s.value(QStringLiteral("audio/bufferFrames"), 512).toUInt();
    return c;
}

void AudioSettings::save(const AudioConfig &c)
{
    QSettings s;
    s.setValue(QStringLiteral("audio/api"), c.apiId);
    s.setValue(QStringLiteral("audio/inputDevice"), c.inputDevice);
    s.setValue(QStringLiteral("audio/outputDevice"), c.outputDevice);
    s.setValue(QStringLiteral("audio/sampleRate"), c.sampleRate);
    s.setValue(QStringLiteral("audio/bufferFrames"), c.bufferFrames);
}

QColor InputChannel::shownColor(int index) const
{
    return color.isValid() ? color : theme::channelColor(index);
}

QList<InputChannel> AudioSettings::inputChannels(const QString &device, int count)
{
    QSettings s;
    s.beginGroup(QStringLiteral("inputs/") + deviceKey(device));
    QList<InputChannel> list;
    for (int i = 0; i < count; ++i) {
        InputChannel ch;
        const QString n = QString::number(i + 1);
        ch.customName = s.value(n + QStringLiteral("/name")).toString();
        const InputRole def = i == 0 ? InputRole::Mic : (i == 1 ? InputRole::Reference : InputRole::Off);
        ch.role = static_cast<InputRole>(s.value(n + QStringLiteral("/role"), static_cast<int>(def)).toInt());
        ch.color = QColor(s.value(n + QStringLiteral("/color")).toString());  // empty: automatic
        list.append(ch);
    }
    return list;
}

void AudioSettings::saveInputChannels(const QString &device, const QList<InputChannel> &channels)
{
    QSettings s;
    s.beginGroup(QStringLiteral("inputs/") + deviceKey(device));
    for (int i = 0; i < channels.size(); ++i) {
        const QString n = QString::number(i + 1);
        s.setValue(n + QStringLiteral("/name"), channels[i].customName);
        s.setValue(n + QStringLiteral("/role"), static_cast<int>(channels[i].role));
        s.setValue(n + QStringLiteral("/color"), channels[i].color.isValid() ? channels[i].color.name() : QString());
    }
}

QStringList AudioSettings::outputNames(const QString &device, int count)
{
    QSettings s;
    s.beginGroup(QStringLiteral("outputs/") + deviceKey(device));
    QStringList names;
    for (int i = 0; i < count; ++i)
        names << s.value(QString::number(i + 1) + QStringLiteral("/name")).toString();
    return names;
}

void AudioSettings::saveOutputNames(const QString &device, const QStringList &names)
{
    QSettings s;
    s.beginGroup(QStringLiteral("outputs/") + deviceKey(device));
    for (int i = 0; i < names.size(); ++i)
        s.setValue(QString::number(i + 1) + QStringLiteral("/name"), names[i]);
}

QString AudioSettings::outputDisplayName(const QStringList &names, int index)
{
    const QString n = index < names.size() ? names[index] : QString();
    return n.isEmpty() ? QCoreApplication::translate("ap::app::AudioSettings", "Out %1").arg(index + 1) : n;
}

quint64 AudioSettings::generatorOutputs(const QString &device, int count)
{
    QSettings s;
    s.beginGroup(QStringLiteral("outputs/") + deviceKey(device));
    const quint64 all = count >= 64 ? ~quint64(0) : ((quint64(1) << count) - 1);
    return s.value(QStringLiteral("generator"), quint64(0x3)).toULongLong() & all;
}

void AudioSettings::saveGeneratorOutputs(const QString &device, quint64 mask)
{
    QSettings s;
    s.beginGroup(QStringLiteral("outputs/") + deviceKey(device));
    s.setValue(QStringLiteral("generator"), mask);
}

int AudioSettings::recalibrationMonths()
{
    return QSettings().value(QStringLiteral("calibration/remindMonths"), 12).toInt();
}

void AudioSettings::setRecalibrationMonths(int months)
{
    QSettings().setValue(QStringLiteral("calibration/remindMonths"), months);
}

bool AudioSettings::firstRunDone()
{
    return QSettings().value(QStringLiteral("ui/firstRunDone"), false).toBool();
}

void AudioSettings::setFirstRunDone(bool done)
{
    QSettings().setValue(QStringLiteral("ui/firstRunDone"), done);
}

QString AudioSettings::splMethodName(SplMethod method)
{
    switch (method) {
    case SplMethod::Calibrator: return QCoreApplication::translate("ap::app::AudioSettings", "Sound calibrator");
    case SplMethod::Sensitivity: return QCoreApplication::translate("ap::app::AudioSettings", "Calculated from the sensitivity (guide)");
    case SplMethod::SoundLevelMeter: return QCoreApplication::translate("ap::app::AudioSettings", "Matched to a sound level meter (guide)");
    case SplMethod::None:
    default: return QCoreApplication::translate("ap::app::AudioSettings", "Not calibrated");
    }
}

InputCalibration AudioSettings::inputCalibration(const QString &device, int index)
{
    QSettings s;
    s.beginGroup(QStringLiteral("inputs/") + deviceKey(device) + QLatin1Char('/') + QString::number(index + 1));
    InputCalibration c;
    c.micId = s.value(QStringLiteral("mic")).toString();
    bool ok = false;
    const double offset = s.value(QStringLiteral("splOffset")).toDouble(&ok);
    c.splOffsetDb = ok && s.contains(QStringLiteral("splOffset")) ? offset : NAN;
    c.splMethod = static_cast<SplMethod>(s.value(QStringLiteral("splMethod"), 0).toInt());
    c.splDate = QDateTime::fromString(s.value(QStringLiteral("splDate")).toString(), Qt::ISODate);
    if (!c.splCalibrated())
        c.splMethod = SplMethod::None;
    return c;
}

void AudioSettings::saveInputCalibration(const QString &device, int index, const InputCalibration &c)
{
    QSettings s;
    s.beginGroup(QStringLiteral("inputs/") + deviceKey(device) + QLatin1Char('/') + QString::number(index + 1));
    s.setValue(QStringLiteral("mic"), c.micId);
    if (c.splCalibrated()) {
        s.setValue(QStringLiteral("splOffset"), c.splOffsetDb);
        s.setValue(QStringLiteral("splMethod"), static_cast<int>(c.splMethod));
        s.setValue(QStringLiteral("splDate"), c.splDate.toUTC().toString(Qt::ISODate));
    } else {
        s.remove(QStringLiteral("splOffset"));
        s.remove(QStringLiteral("splMethod"));
        s.remove(QStringLiteral("splDate"));
    }
}

namespace {

// Calls `f` inside the settings group of every input that uses `micId`.
template <typename F>
int forEachInputWithMic(const QString &micId, F f)
{
    if (micId.isEmpty())
        return 0;
    QSettings s;
    s.beginGroup(QStringLiteral("inputs"));
    int count = 0;
    for (const QString &device : s.childGroups()) {
        s.beginGroup(device);
        for (const QString &input : s.childGroups()) {
            s.beginGroup(input);
            if (s.value(QStringLiteral("mic")).toString() == micId) {
                ++count;
                f(s);
            }
            s.endGroup();
        }
        s.endGroup();
    }
    return count;
}

}  // namespace

int AudioSettings::inputsUsingMic(const QString &micId)
{
    return forEachInputWithMic(micId, [](QSettings &) {});
}

void AudioSettings::forgetMic(const QString &micId)
{
    forEachInputWithMic(micId, [](QSettings &s) {
        for (const char *key : {"mic", "splOffset", "splMethod", "splDate"})
            s.remove(QLatin1String(key));
    });
}

QString AudioSettings::roleName(InputRole role)
{
    switch (role) {
    case InputRole::Mic: return QCoreApplication::translate("ap::app::AudioSettings", "Measurement mic");
    case InputRole::Reference: return QCoreApplication::translate("ap::app::AudioSettings", "Reference signal");
    case InputRole::Off:
    default: return QCoreApplication::translate("ap::app::AudioSettings", "Not used");
    }
}

}  // namespace ap::app
