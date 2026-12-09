// SPDX-License-Identifier: GPL-3.0-only
#include "app/AudioSettingsDialog.h"

#include "app/HelpButton.h"

#include "app/DevicePicker.h"
#include "app/MicProfile.h"
#include "app/Theme.h"

#include <QComboBox>

#include <algorithm>

#include <QDialogButtonBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

namespace ap::app {
namespace {
QFont boldFont(QFont f)
{
    f.setBold(true);
    return f;
}
}  // namespace

AudioSettingsDialog::AudioSettingsDialog(const AudioConfig &config, const MicLibrary *mics, QWidget *parent)
    : QDialog(parent), mics_(mics)
{
    auto *layout = new QVBoxLayout(this);

    deviceTitle_ = new QLabel(this);
    deviceTitle_->setFont(boldFont(deviceTitle_->font()));
    layout->addWidget(deviceTitle_);
    picker_ = new DevicePicker(true, this);
    picker_->setConfig(config.isValid() ? config : DevicePicker::defaultConfig());
    layout->addWidget(picker_);
    lockedNote_ = new QLabel(this);
    lockedNote_->setWordWrap(true);
    theme::caption(lockedNote_);
    lockedNote_->hide();
    layout->addWidget(lockedNote_);
    connect(picker_, &DevicePicker::driverPanelRequested, this, [this](const QString &api, const QString &device) {
        QString error;
        if (driverPanel_ && !driverPanel_(api, device, &error))
            QMessageBox::warning(this, tr("Driver settings"),
                                 tr("The settings window of \"%1\" could not be opened: %2").arg(device, error));
    });

    inputsTitle_ = new QLabel(this);
    inputsTitle_->setFont(boldFont(inputsTitle_->font()));
    layout->addSpacing(8);
    {
        // Title, then one "?" per column of the table.
        auto *h = new QHBoxLayout;
        h->setSpacing(6);
        h->addWidget(inputsTitle_, 1);
        inName_ = new QLabel(this);
        inUse_ = new QLabel(this);
        inMic_ = new QLabel(this);
        h->addWidget(captionRow(this, inName_, new HelpButton(HelpTopic::IoInputName, this)));
        h->addSpacing(8);
        h->addWidget(captionRow(this, inUse_, new HelpButton(HelpTopic::IoRole, this)));
        h->addSpacing(8);
        h->addWidget(captionRow(this, inMic_, new HelpButton(HelpTopic::IoMic, this)));
        layout->addLayout(h);
    }
    inputs_ = new QTableWidget(this);
    inputs_->setColumnCount(3);
    inputs_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    inputs_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    inputs_->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    layout->addWidget(inputs_, 2);

    outputsTitle_ = new QLabel(this);
    outputsTitle_->setFont(boldFont(outputsTitle_->font()));
    {
        auto *h = new QHBoxLayout;
        h->setSpacing(6);
        h->addWidget(outputsTitle_, 1);
        outName_ = new QLabel(this);
        h->addWidget(captionRow(this, outName_, new HelpButton(HelpTopic::IoOutputName, this)));
        layout->addLayout(h);
    }
    outputs_ = new QTableWidget(this);
    outputs_->setColumnCount(1);
    outputs_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    layout->addWidget(outputs_, 1);

    buttons_ = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons_, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons_, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons_);

    connect(picker_, &DevicePicker::changed, this, &AudioSettingsDialog::rebuildTables);
    connect(picker_, &DevicePicker::changed, this, &AudioSettingsDialog::updateOkButton);
    retranslateUi();
    rebuildTables();
    updateOkButton();
    theme::resizeWithinScreen(this, 640, 640);
}

AudioConfig AudioSettingsDialog::config() const
{
    return picker_->config();
}

void AudioSettingsDialog::rebuildTables()
{
    const AudioConfig c = picker_->config();
    if (c.inputDevice != tableInputDevice_ || inputs_->rowCount() != picker_->inputChannelCount()) {
        tableInputDevice_ = c.inputDevice;
        const auto channels = AudioSettings::inputChannels(c.inputDevice, picker_->inputChannelCount());
        inputs_->setRowCount(channels.size());
        for (int i = 0; i < channels.size(); ++i) {
            auto *name = new QTableWidgetItem(channels[i].customName);
            name->setData(Qt::ToolTipRole, tr("Leave empty to use \"%1\".").arg(InputChannel{}.displayName(i)));
            inputs_->setItem(i, 0, name);
            auto *role = new QComboBox(inputs_);
            for (InputRole r : {InputRole::Mic, InputRole::Reference, InputRole::Off})
                role->addItem(AudioSettings::roleName(r), static_cast<int>(r));
            role->setCurrentIndex(role->findData(static_cast<int>(channels[i].role)));
            inputs_->setCellWidget(i, 1, role);
            // Microphone on this input (measurement mics only).
            auto *mic = new QComboBox(inputs_);
            mic->addItem(tr("None"), QString());
            if (mics_)
                for (const MicProfile &m : mics_->mics())
                    mic->addItem(m.name, m.id);
            const QString current = AudioSettings::inputCalibration(c.inputDevice, i).micId;
            mic->setCurrentIndex(std::max(0, mic->findData(current)));
            mic->setEnabled(channels[i].role == InputRole::Mic);
            connect(role, &QComboBox::currentIndexChanged, mic, [role, mic] {
                mic->setEnabled(static_cast<InputRole>(role->currentData().toInt()) == InputRole::Mic);
            });
            inputs_->setCellWidget(i, 2, mic);
        }
        QStringList labels;
        for (int i = 0; i < channels.size(); ++i)
            labels << InputChannel{}.displayName(i);
        inputs_->setVerticalHeaderLabels(labels);
    }
    if (c.outputDevice != tableOutputDevice_ || outputs_->rowCount() != picker_->outputChannelCount()) {
        tableOutputDevice_ = c.outputDevice;
        const QStringList names = AudioSettings::outputNames(c.outputDevice, picker_->outputChannelCount());
        outputs_->setRowCount(names.size());
        QStringList labels;
        for (int i = 0; i < names.size(); ++i) {
            outputs_->setItem(i, 0, new QTableWidgetItem(names[i]));
            labels << AudioSettings::outputDisplayName({}, i);
        }
        outputs_->setVerticalHeaderLabels(labels);
    }
}

void AudioSettingsDialog::saveAll() const
{
    const AudioConfig c = picker_->config();
    AudioSettings::save(c);

    QList<InputChannel> channels;
    for (int i = 0; i < inputs_->rowCount(); ++i) {
        InputChannel ch;
        ch.customName = inputs_->item(i, 0) ? inputs_->item(i, 0)->text().trimmed() : QString();
        if (auto *combo = qobject_cast<QComboBox *>(inputs_->cellWidget(i, 1)))
            ch.role = static_cast<InputRole>(combo->currentData().toInt());
        channels.append(ch);
    }
    if (!c.inputDevice.isEmpty()) {
        AudioSettings::saveInputChannels(c.inputDevice, channels);
        for (int i = 0; i < inputs_->rowCount(); ++i)
            if (auto *combo = qobject_cast<QComboBox *>(inputs_->cellWidget(i, 2))) {
                InputCalibration cal = AudioSettings::inputCalibration(c.inputDevice, i);
                cal.micId = combo->currentData().toString();
                AudioSettings::saveInputCalibration(c.inputDevice, i, cal);
            }
    }

    QStringList names;
    for (int i = 0; i < outputs_->rowCount(); ++i)
        names << (outputs_->item(i, 0) ? outputs_->item(i, 0)->text().trimmed() : QString());
    if (!c.outputDevice.isEmpty())
        AudioSettings::saveOutputNames(c.outputDevice, names);
}

void AudioSettingsDialog::retranslateUi()
{
    setWindowTitle(tr("I/O setup"));
    deviceTitle_->setText(tr("Audio interface"));
    inputsTitle_->setText(tr("Inputs: name and use of each input (names may be left empty)"));
    outputsTitle_->setText(tr("Outputs: name of each output"));
    inputs_->setHorizontalHeaderLabels({tr("Name"), tr("Use"), tr("Microphone")});
    outputs_->setHorizontalHeaderLabels({tr("Name")});
    inName_->setText(tr("Name"));
    inUse_->setText(tr("Use"));
    inMic_->setText(tr("Microphone"));
    outName_->setText(tr("Name"));
    lockedNote_->setText(tr("The measurement is running. To change these settings, stop the measurement (■ Stop) "
                            "first."));
}

void AudioSettingsDialog::setLocked(bool locked)
{
    lockedNote_->setVisible(locked);
    picker_->setEnabled(!locked);
    inputs_->setEnabled(!locked);
    outputs_->setEnabled(!locked);
    buttons_->setStandardButtons(locked ? QDialogButtonBox::Close
                                        : QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    updateOkButton();
}

void AudioSettingsDialog::updateOkButton()
{
    // Two different devices are not accepted (different word clocks).
    if (QPushButton *ok = buttons_->button(QDialogButtonBox::Ok))
        ok->setEnabled(picker_->sameHardware());
}

}  // namespace ap::app
