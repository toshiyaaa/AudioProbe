// SPDX-License-Identifier: GPL-3.0-only
#include "app/DevicePicker.h"

#include "app/HelpButton.h"
#include "app/Theme.h"

#include "audio/AudioSystem.h"
#include "audio/DeviceIdentity.h"


#include <QComboBox>
#include <QEvent>
#include <QFormLayout>
#include <QLabel>
#include <QLocale>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSignalBlocker>
#include <QVBoxLayout>

#include <algorithm>

namespace ap::app {
namespace {
const unsigned kBufferSizes[] = {64, 128, 256, 512, 1024, 2048, 4096};
const unsigned kFallbackRates[] = {44100, 48000, 88200, 96000, 192000};
}  // namespace

DevicePicker::DevicePicker(bool showAdvanced, QWidget *parent)
    : QWidget(parent), advanced_(showAdvanced)
{
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    form_ = new QFormLayout;
    outer->addLayout(form_);

    apiLabel_ = new QLabel(this);
    inputLabel_ = new QLabel(this);
    outputLabel_ = new QLabel(this);
    rateLabel_ = new QLabel(this);
    bufferLabel_ = new QLabel(this);
    apiCombo_ = new QComboBox(this);
    inputCombo_ = new QComboBox(this);
    outputCombo_ = new QComboBox(this);
    rateCombo_ = new QComboBox(this);
    bufferCombo_ = new QComboBox(this);
    for (QComboBox *c : {apiCombo_, inputCombo_, outputCombo_, rateCombo_, bufferCombo_}) {
        c->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    }

    auto label = [this](QLabel *l, HelpTopic t) { return captionRow(this, l, new HelpButton(t, this)); };
    if (advanced_)
        form_->addRow(label(apiLabel_, HelpTopic::IoApi), apiCombo_);
    form_->addRow(label(inputLabel_, HelpTopic::IoInputDevice), inputCombo_);
    form_->addRow(label(outputLabel_, HelpTopic::IoOutputDevice), outputCombo_);
    if (advanced_) {
        form_->addRow(label(rateLabel_, HelpTopic::IoRate), rateCombo_);
        // The buffer size, and the driver's own settings window where it decides it.
        auto *bufferRow = new QWidget(this);
        auto *bh = new QHBoxLayout(bufferRow);
        bh->setContentsMargins(0, 0, 0, 0);
        bh->setSpacing(8);
        bh->addWidget(bufferCombo_);
        driverPanelButton_ = new QPushButton(bufferRow);
        theme::secondary(driverPanelButton_);
        bh->addWidget(driverPanelButton_);
        bh->addWidget(new HelpButton(HelpTopic::IoDriverPanel, bufferRow));
        bh->addStretch(1);
        connect(driverPanelButton_, &QPushButton::clicked, this, [this] {
            const QString device = inputCombo_->currentData().toString().isEmpty()
                                       ? outputCombo_->currentData().toString()
                                       : inputCombo_->currentData().toString();
            emit driverPanelRequested(apiCombo_->currentData().toString(), device);
        });
        form_->addRow(label(bufferLabel_, HelpTopic::IoBuffer), bufferRow);
    } else {
        rateLabel_->hide();
        rateCombo_->hide();
        bufferLabel_->hide();
        bufferCombo_->hide();
        apiLabel_->hide();
        apiCombo_->hide();
    }

    noteLabel_ = new QLabel(this);
    noteLabel_->setWordWrap(true);
    outer->addWidget(noteLabel_);
    mismatchLabel_ = new QLabel(this);
    mismatchLabel_->setWordWrap(true);
    theme::alert(mismatchLabel_);
    mismatchLabel_->hide();
    outer->addWidget(mismatchLabel_);

    connect(apiCombo_, &QComboBox::currentIndexChanged, this, [this] {
        fillDevices(QString(), QString(), true);
        fillRates(48000);
        updateBufferControl();
        emit changed();
    });
    connect(inputCombo_, &QComboBox::currentIndexChanged, this, [this] {
        fillRates(rateCombo_->currentData().toUInt());
        updateMismatch();
        emit changed();
    });
    connect(outputCombo_, &QComboBox::currentIndexChanged, this, [this] {
        updateMismatch();
        emit changed();
    });
    connect(rateCombo_, &QComboBox::currentIndexChanged, this, [this] { emit changed(); });
    connect(bufferCombo_, &QComboBox::currentIndexChanged, this, [this] { emit changed(); });

    retranslateUi();
}

AudioConfig DevicePicker::defaultConfig()
{
    AudioConfig c;
    for (const auto &api : ap::audio::AudioSystem::availableApis()) {
        const auto devs = ap::audio::AudioSystem::devices(api);
        if (devs.empty())
            continue;
        c.apiId = QString::fromStdString(api.id);
        for (const auto &d : devs) {
            if (d.isDefaultInput && d.inputChannels > 0 && c.inputDevice.isEmpty())
                c.inputDevice = QString::fromStdString(d.name);
            if (d.isDefaultOutput && d.outputChannels > 0 && c.outputDevice.isEmpty())
                c.outputDevice = QString::fromStdString(d.name);
        }
        for (const auto &d : devs) {  // no default marked: take the first
            if (c.inputDevice.isEmpty() && d.inputChannels > 0)
                c.inputDevice = QString::fromStdString(d.name);
            if (c.outputDevice.isEmpty() && d.outputChannels > 0)
                c.outputDevice = QString::fromStdString(d.name);
        }
        // Different hardware for the default input and output: use the
        // output of the input's hardware, or none.
        if (!c.inputDevice.isEmpty() && !ap::audio::sameHardware(api, c.inputDevice.toStdString(), c.outputDevice.toStdString())) {
            c.outputDevice.clear();
            for (const auto &d : devs)
                if (d.outputChannels > 0 && ap::audio::sameHardware(api, c.inputDevice.toStdString(), d.name)) {
                    c.outputDevice = QString::fromStdString(d.name);
                    break;
                }
        }
        break;
    }
    return c;
}

void DevicePicker::setConfig(const AudioConfig &config)
{
    const QSignalBlocker b1(apiCombo_), b2(inputCombo_), b3(outputCombo_), b4(rateCombo_), b5(bufferCombo_);
    fillApis();
    int apiIndex = apiCombo_->findData(config.apiId);
    if (apiIndex < 0)
        apiIndex = 0;
    apiCombo_->setCurrentIndex(apiIndex);
    const bool useDefaults = config.inputDevice.isEmpty() && config.outputDevice.isEmpty();
    fillDevices(config.inputDevice, config.outputDevice, useDefaults);
    fillRates(config.sampleRate);
    wantBuffer_ = config.bufferFrames;
    updateBufferControl();
}

AudioConfig DevicePicker::config() const
{
    AudioConfig c;
    c.apiId = apiCombo_->currentData().toString();
    c.inputDevice = inputCombo_->currentData().toString();
    c.outputDevice = outputCombo_->currentData().toString();
    c.sampleRate = rateCombo_->currentData().toUInt();
    if (c.sampleRate == 0)
        c.sampleRate = 48000;
    c.bufferFrames = bufferCombo_->isEnabled() ? bufferCombo_->currentData().toUInt() : wantBuffer_;
    if (c.bufferFrames == 0)
        c.bufferFrames = 512;
    return c;
}

int DevicePicker::inputChannelCount() const
{
    const auto *d = device(inputCombo_->currentData().toString(), true);
    return d ? static_cast<int>(std::min(d->inputChannels, ap::audio::kMaxChannels)) : 0;
}

int DevicePicker::outputChannelCount() const
{
    const auto *d = device(outputCombo_->currentData().toString(), false);
    return d ? static_cast<int>(std::min(d->outputChannels, ap::audio::kMaxChannels)) : 0;
}

bool DevicePicker::hasDevices() const
{
    return !devices_.empty();
}

bool DevicePicker::sameHardware() const
{
    const QString in = inputCombo_->currentData().toString();
    const QString out = outputCombo_->currentData().toString();
    if (in.isEmpty() || out.isEmpty() || in == out)
        return true;
    const auto *api = currentApi();
    return api && ap::audio::sameHardware(*api, in.toStdString(), out.toStdString());
}

void DevicePicker::updateMismatch()
{
    const bool mismatch = !sameHardware();
    mismatchLabel_->setText(mismatch ? tr("The input and the output are different devices. Choose the same device for "
                                          "both: two devices run on different word clocks, and the measurement would "
                                          "drift. To measure without the signal generator, choose \"(No output)\".")
                                     : QString());
    mismatchLabel_->setVisible(mismatch);
}

const ap::audio::DeviceInfo *DevicePicker::device(const QString &name, bool input) const
{
    if (name.isEmpty())
        return nullptr;
    for (const auto &d : devices_)
        if (QString::fromStdString(d.name) == name && (input ? d.inputChannels : d.outputChannels) > 0)
            return &d;
    return nullptr;
}

const ap::audio::ApiInfo *DevicePicker::currentApi() const
{
    const QString id = apiCombo_->currentData().toString();
    for (const auto &a : apis_)
        if (QString::fromStdString(a.id) == id)
            return &a;
    return nullptr;
}

QString DevicePicker::apiName(const ap::audio::ApiInfo &api)
{
    using ap::audio::ApiKind;
    switch (api.kind) {
    case ApiKind::Asio:
        return tr("Manufacturer's driver (lowest latency)");
    case ApiKind::WasapiExclusive:
        return tr("Windows audio, exclusive (device directly)");
    case ApiKind::Wasapi:
        return tr("Windows audio, shared (through the Windows mixer)");
    case ApiKind::DirectSound:
        return tr("DirectSound (older Windows audio)");
    default:
        return QString::fromStdString(api.displayName);
    }
}

void DevicePicker::fillApis()
{
    apis_ = ap::audio::AudioSystem::availableApis();
    apiCombo_->clear();
    for (const auto &a : apis_)
        apiCombo_->addItem(apiName(a), QString::fromStdString(a.id));
}

void DevicePicker::fillDevices(const QString &wantInput, const QString &wantOutput, bool useDefaults)
{
    const QSignalBlocker b1(inputCombo_), b2(outputCombo_);
    devices_.clear();
    inputCombo_->clear();
    outputCombo_->clear();
    std::string error;
    if (const auto *api = currentApi())
        devices_ = ap::audio::AudioSystem::devices(*api, &error);

    outputCombo_->addItem(tr("(No output)"), QString());
    int inSel = -1, outSel = 0;
    for (const auto &d : devices_) {
        const QString name = QString::fromStdString(d.name);
        if (d.inputChannels > 0) {
            inputCombo_->addItem(tr("%1  (%n input(s))", nullptr, int(d.inputChannels)).arg(name), name);
            if ((useDefaults && d.isDefaultInput) || (!useDefaults && name == wantInput))
                inSel = inputCombo_->count() - 1;
        }
        if (d.outputChannels > 0) {
            outputCombo_->addItem(tr("%1  (%n output(s))", nullptr, int(d.outputChannels)).arg(name), name);
            if ((useDefaults && d.isDefaultOutput) || (!useDefaults && name == wantOutput))
                outSel = outputCombo_->count() - 1;
        }
    }
    // A saved device that is not connected now: keep it visible, marked.
    if (!useDefaults && !wantInput.isEmpty() && inSel < 0) {
        inputCombo_->addItem(tr("%1  (not found)").arg(wantInput), wantInput);
        inSel = inputCombo_->count() - 1;
    }
    if (!useDefaults && !wantOutput.isEmpty() && outSel == 0 && outputCombo_->findData(wantOutput) < 0) {
        outputCombo_->addItem(tr("%1  (not found)").arg(wantOutput), wantOutput);
        outSel = outputCombo_->count() - 1;
    }
    if (inSel < 0 && inputCombo_->count() > 0)
        inSel = 0;
    inputCombo_->setCurrentIndex(inSel);
    outputCombo_->setCurrentIndex(outSel);
    // A new choice of defaults: prefer the output of the input's own hardware.
    if (useDefaults && !sameHardware()) {
        const QString in = inputCombo_->currentData().toString();
        int same = 0;  // (No output) when the input's hardware has no output
        if (const auto *api = currentApi())
            for (int i = 1; i < outputCombo_->count() && same == 0; ++i)
                if (ap::audio::sameHardware(*api, in.toStdString(), outputCombo_->itemData(i).toString().toStdString()))
                    same = i;
        outputCombo_->setCurrentIndex(same);
    }
    updateMismatch();

    if (devices_.empty())
        noteLabel_->setText(error.empty()
                                ? tr("No audio devices were found. Connect your audio interface and "
                                     "check that its driver is installed.")
                                : tr("This audio system is not available: %1").arg(QString::fromStdString(error)));
    else
        noteLabel_->clear();
    noteLabel_->setVisible(!noteLabel_->text().isEmpty());
}

void DevicePicker::fillRates(unsigned want)
{
    const QSignalBlocker b(rateCombo_);
    rateCombo_->clear();
    std::vector<unsigned> rates;
    unsigned preferred = 0;
    if (const auto *d = device(inputCombo_->currentData().toString(), true)) {
        rates = d->sampleRates;
        preferred = d->preferredSampleRate;
    }
    if (rates.empty())
        rates.assign(std::begin(kFallbackRates), std::end(kFallbackRates));
    for (unsigned r : rates)
        if (r >= 44100)
            rateCombo_->addItem(tr("%1 kHz").arg(QLocale().toString(r / 1000.0, 'g', 4)), r);
    int idx = rateCombo_->findData(want);
    if (idx < 0)
        idx = rateCombo_->findData(48000u);
    if (idx < 0)
        idx = rateCombo_->findData(preferred);
    rateCombo_->setCurrentIndex(idx < 0 ? 0 : idx);
}

void DevicePicker::updateBufferControl()
{
    const QSignalBlocker b(bufferCombo_);
    bufferCombo_->clear();
    for (unsigned n : kBufferSizes)
        bufferCombo_->addItem(tr("%1 samples").arg(n), n);
    const int idx = bufferCombo_->findData(wantBuffer_);
    bufferCombo_->setCurrentIndex(idx < 0 ? bufferCombo_->findData(512u) : idx);
    const auto *api = currentApi();
    const bool fromDriver = api && api->caps.bufferSizeFromDriver;
    bufferCombo_->setEnabled(!fromDriver);
    bufferCombo_->setToolTip(fromDriver ? tr("This audio system sets the buffer size itself.") : QString());
    if (driverPanelButton_)
        driverPanelButton_->setVisible(api && api->caps.hasDriverControlPanel);
}

void DevicePicker::retranslateUi()
{
    apiLabel_->setText(tr("Audio system:"));
    inputLabel_->setText(tr("Input device:"));
    outputLabel_->setText(tr("Output device:"));
    rateLabel_->setText(tr("Sample rate:"));
    bufferLabel_->setText(tr("Buffer size:"));
    if (driverPanelButton_) {
        driverPanelButton_->setText(tr("Driver settings…"));
        driverPanelButton_->setToolTip(tr("Opens the settings window of the manufacturer's driver (buffer size, "
                                          "clock, sample rate)."));
    }
    bufferCombo_->setWhatsThis(tr("Larger buffers are safer against dropouts. Smaller buffers react faster."));
    if (!apis_.empty()) {
        const AudioConfig c = config();
        setConfig(c);
    }
}

void DevicePicker::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

}  // namespace ap::app
