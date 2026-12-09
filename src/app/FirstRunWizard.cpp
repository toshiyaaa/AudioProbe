// SPDX-License-Identifier: GPL-3.0-only
#include "app/FirstRunWizard.h"

#include "app/ChannelPanel.h"
#include "app/DevicePicker.h"
#include "app/HelpButton.h"
#include "app/Language.h"
#include "app/MicDialog.h"
#include "app/MicProfile.h"
#include "app/Theme.h"
#include "audio/AudioEngine.h"
#include "dsp/Generator.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QSignalBlocker>
#include <QElapsedTimer>
#include <QEvent>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QTimer>
#include <QVBoxLayout>
#include <QWizardPage>

#include <cmath>

namespace ap::app {

namespace {
constexpr int kSteps = 7;
constexpr float kTestLevelDb = -30.0f;  // the quiet test signal on the reference cable only

QString stepText(int n)
{
    return QCoreApplication::translate("ap::app::FirstRunWizard", "Step %1 of %2").arg(n).arg(kSteps);
}

QLabel *wrapLabel(QWidget *parent)
{
    auto *l = new QLabel(parent);
    l->setWordWrap(true);
    l->setTextFormat(Qt::RichText);
    return l;
}

// A text and its "?" side by side.
QHBoxLayout *withHelp(QWidget *w, HelpButton *help)
{
    auto *h = new QHBoxLayout;
    h->addWidget(w, 1);
    h->addWidget(help, 0, Qt::AlignTop);
    return h;
}

// Base: retranslates on a language change.
class GuidePage : public QWizardPage {
public:
    using QWizardPage::QWizardPage;
    virtual void retranslate() = 0;

protected:
    void changeEvent(QEvent *e) override
    {
        if (e->type() == QEvent::LanguageChange)
            retranslate();
        QWizardPage::changeEvent(e);
    }
};
}  // namespace

// ---- 1. Language ----
class LanguagePage : public GuidePage {
    Q_OBJECT
public:
    LanguagePage(Language *language, QWidget *parent) : GuidePage(parent), language_(language)
    {
        auto *layout = new QVBoxLayout(this);
        text_ = wrapLabel(this);
        layout->addLayout(withHelp(text_, new HelpButton(HelpTopic::WizardLanguage, this)));
        layout->addSpacing(12);
        group_ = new QButtonGroup(this);
        for (const auto &opt : Language::options()) {
            auto *b = new QRadioButton(opt.nativeName, this);  // never translated
            b->setProperty("code", opt.code);
            b->setChecked(opt.code == language_->current());
            QFont f = b->font();
            f.setPointSizeF(f.pointSizeF() * 1.2);
            b->setFont(f);
            group_->addButton(b);
            layout->addWidget(b);
        }
        layout->addStretch(1);
        connect(group_, &QButtonGroup::buttonClicked, this,
                [this](QAbstractButton *b) { language_->apply(b->property("code").toString()); });
        retranslate();
    }
    void retranslate() override
    {
        setTitle(tr("Welcome to AudioProbe"));
        setSubTitle(stepText(1) + QStringLiteral(" · ") + tr("Language"));
        text_->setText(tr("This wizard shows, step by step, how to get ready for a measurement: which cable goes "
                          "where, how to check that the signals arrive, and how to calibrate the microphone.<br><br>"
                          "It is a guide: everything can also be set directly in <b>I/O setup</b>, and changed there "
                          "at any time. At the end you choose whether the connections shown here are used.<br><br>"
                          "First, choose the language. You can change it later in Settings."));
    }

private:
    Language *language_;
    QLabel *text_;
    QButtonGroup *group_;
};

// ---- 2. What you need ----
class NeedsPage : public GuidePage {
    Q_OBJECT
public:
    explicit NeedsPage(QWidget *parent) : GuidePage(parent)
    {
        auto *layout = new QVBoxLayout(this);
        text_ = wrapLabel(this);
        layout->addLayout(withHelp(text_, new HelpButton(HelpTopic::WizardNeeds, this)));
        layout->addStretch(1);
        retranslate();
    }
    void retranslate() override
    {
        setTitle(tr("What you need"));
        setSubTitle(stepText(2) + QStringLiteral(" · ") + tr("Equipment"));
        text_->setText(
            tr("<b>1. An audio interface</b> with at least two inputs and two outputs, connected to this computer "
               "by USB (install its driver first, if the maker offers one).<br><br>"
               "<b>2. A measurement microphone</b> (an omnidirectional microphone made for measuring) and a "
               "microphone cable (XLR). Most measurement microphones need <b>phantom power (+48V)</b> from the "
               "interface.<br><br>"
               "<b>3. A short cable for the reference</b>: from an output of the interface back to one of its inputs "
               "(for example TRS–TRS or XLR). It lets AudioProbe compare what it sends with what the microphone "
               "hears.<br><br>"
               "<b>4. A cable to the sound system</b>: from another output of the interface to the mixer (a line "
               "input) or to the loudspeaker's amplifier.<br><br>"
               "Only want to read levels (spectrum, sound level)? Then 1 and 2 are enough."));
    }

private:
    QLabel *text_;
};

// ---- 3. Audio interface ----
class DevicePage : public GuidePage {
    Q_OBJECT
public:
    explicit DevicePage(QWidget *parent) : GuidePage(parent)
    {
        auto *layout = new QVBoxLayout(this);
        text_ = wrapLabel(this);
        layout->addLayout(withHelp(text_, new HelpButton(HelpTopic::WizardDevice, this)));
        layout->addSpacing(12);
        picker_ = new DevicePicker(false, this);
        picker_->setConfig(DevicePicker::defaultConfig());
        layout->addWidget(picker_);
        layout->addStretch(1);
        connect(picker_, &DevicePicker::changed, this, &QWizardPage::completeChanged);
        retranslate();
    }
    bool isComplete() const override { return picker_->inputChannelCount() > 0 && picker_->sameHardware(); }
    DevicePicker *picker() const { return picker_; }
    void retranslate() override
    {
        setTitle(tr("Choose your audio interface"));
        setSubTitle(stepText(3) + QStringLiteral(" · ") + tr("Audio interface"));
        text_->setText(tr("Connect the audio interface to this computer and switch it on, then choose it here, as the "
                          "<b>input device</b> and as the <b>output device</b>.<br>"
                          "The outputs send the test signal (pink noise or a sweep) to the sound system and to the "
                          "reference cable."));
    }

private:
    QLabel *text_;
    DevicePicker *picker_;
};

// ---- 4. Connections ----
// The drawing: the interface, the microphone on its input, the reference cable
// from an output back to an input, and an output to the mixer or amplifier.
class ConnectionDrawing : public QWidget {
public:
    explicit ConnectionDrawing(QWidget *parent) : QWidget(parent) { setMinimumHeight(230); }
    void set(int inputs, int outputs, int mic, int ref, int sys, int loop)
    {
        inputs_ = std::clamp(inputs, 1, 8);
        outputs_ = std::clamp(outputs, 0, 8);
        mic_ = mic;
        ref_ = ref;
        sys_ = sys;
        loop_ = loop;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const double W = width(), H = height();
        const QColor line = theme::color::border, text = theme::color::text;
        const QColor micCol = theme::channelColor(0), refCol = theme::channelColor(1), sysCol = theme::color::warning;
        auto box = [&](const QRectF &r, const QString &label, const QColor &edge) {
            p.setPen(QPen(edge, 2));
            p.setBrush(theme::color::field);
            p.drawRoundedRect(r, 10, 10);
            p.setPen(text);
            p.drawText(r.adjusted(6, 4, -6, -4), Qt::AlignCenter | Qt::TextWordWrap, label);
        };
        // The interface in the middle: inputs on its left edge, outputs on its right edge.
        // Room below it for the reference cable.
        const QRectF dev(W * 0.36, 10, W * 0.28, H - 58);
        box(dev, QString(), line);
        p.setPen(text);
        QFont bf = font();
        bf.setBold(true);
        p.setFont(bf);
        p.drawText(QRectF(dev.left(), dev.top() + 4, dev.width(), 22), Qt::AlignCenter,
                   QCoreApplication::translate("ap::app::FirstRunWizard", "Audio interface"));
        p.setFont(font());
        auto jackY = [&](int i, int n) { return dev.top() + 36 + (dev.height() - 46) * (i + 0.5) / std::max(n, 1); };
        auto jack = [&](double x, double y, const QString &label, bool right, const QColor &c) {
            p.setPen(QPen(c, 2));
            p.setBrush(theme::color::plot);
            p.drawEllipse(QPointF(x, y), 7, 7);
            p.setPen(text);
            const QRectF tr = right ? QRectF(x - 66, y - 9, 56, 18) : QRectF(x + 10, y - 9, 56, 18);
            p.drawText(tr, (right ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter, label);
        };
        for (int i = 0; i < inputs_; ++i) {
            const QColor c = i == mic_ ? micCol : i == ref_ ? refCol : line;
            jack(dev.left(), jackY(i, inputs_), QStringLiteral("IN %1").arg(i + 1), false, c);
        }
        for (int i = 0; i < outputs_; ++i) {
            const QColor c = i == sys_ ? sysCol : i == loop_ ? refCol : line;
            jack(dev.right(), jackY(i, outputs_), QStringLiteral("OUT %1").arg(i + 1), true, c);
        }
        // The microphone on the left.
        if (mic_ >= 0 && mic_ < inputs_) {
            const double y = jackY(mic_, inputs_);
            const QRectF m(8, y - 22, W * 0.22, 44);
            box(m, QCoreApplication::translate("ap::app::FirstRunWizard", "Measurement mic (+48V)"), micCol);
            p.setPen(QPen(micCol, 3));
            p.drawLine(QPointF(m.right(), y), QPointF(dev.left() - 8, y));
        }
        // The system on the right: mixer or amplifier, then the loudspeaker.
        if (sys_ >= 0 && sys_ < outputs_) {
            const double y = jackY(sys_, outputs_);
            const QRectF s(W - 8 - W * 0.24, y - 24, W * 0.24, 48);
            box(s, QCoreApplication::translate("ap::app::FirstRunWizard", "Mixer or amplifier → loudspeaker"), sysCol);
            p.setPen(QPen(sysCol, 3));
            p.drawLine(QPointF(dev.right() + 8, y), QPointF(s.left(), y));
        }
        // The reference cable: from an output, around the bottom, back to an input.
        if (ref_ >= 0 && ref_ < inputs_ && loop_ >= 0 && loop_ < outputs_) {
            const double yo = jackY(loop_, outputs_), yi = jackY(ref_, inputs_);
            const double low = H - 6;
            QPainterPath path(QPointF(dev.right() + 8, yo));
            path.cubicTo(QPointF(dev.right() + 60, yo), QPointF(dev.right() + 60, low), QPointF(dev.center().x(), low));
            path.cubicTo(QPointF(dev.left() - 60, low), QPointF(dev.left() - 60, yi), QPointF(dev.left() - 8, yi));
            p.setPen(QPen(refCol, 3, Qt::SolidLine, Qt::RoundCap));
            p.setBrush(Qt::NoBrush);
            p.drawPath(path);
            p.setPen(refCol);
            p.drawText(QRectF(dev.left(), low - 22, dev.width(), 18), Qt::AlignCenter,
                       QCoreApplication::translate("ap::app::FirstRunWizard", "reference cable"));
        }
    }

private:
    int inputs_ = 2, outputs_ = 2, mic_ = 0, ref_ = 1, sys_ = 0, loop_ = 1;
};

class ConnectPage : public GuidePage {
    Q_OBJECT
public:
    ConnectPage(DevicePage *devicePage, QWidget *parent) : GuidePage(parent), devicePage_(devicePage)
    {
        auto *outer = new QVBoxLayout(this);
        outer->setContentsMargins(0, 0, 0, 0);
        auto *scroll = new QScrollArea(this);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto *content = new QWidget(scroll);
        auto *layout = new QVBoxLayout(content);
        scroll->setWidget(content);
        outer->addWidget(scroll);

        auto *grid = new QGridLayout;
        grid->setHorizontalSpacing(10);
        grid->setVerticalSpacing(6);
        auto row = [&](int r, QLabel *&label, QComboBox *&combo, HelpTopic topic) {
            label = new QLabel(content);
            combo = new QComboBox(content);
            combo->setMinimumWidth(200);
            grid->addWidget(label, r, 0);
            grid->addWidget(combo, r, 1);
            grid->addWidget(new HelpButton(topic, content), r, 2);
            connect(combo, &QComboBox::currentIndexChanged, this, [this] { changed(); });
        };
        row(0, micLabel_, micCombo_, HelpTopic::WizardMic);
        row(1, refLabel_, refCombo_, HelpTopic::WizardReference);
        row(2, sysLabel_, sysCombo_, HelpTopic::WizardOutputs);
        row(3, loopLabel_, loopCombo_, HelpTopic::WizardOutputs);
        grid->setColumnStretch(3, 1);
        layout->addLayout(grid);
        drawing_ = new ConnectionDrawing(content);
        layout->addWidget(drawing_);
        steps_ = wrapLabel(content);
        layout->addWidget(steps_);
        layout->addStretch(1);
        retranslate();
    }

    void initializePage() override
    {
        const AudioConfig c = devicePage_->picker()->config();
        inputs_ = devicePage_->picker()->inputChannelCount();
        outputs_ = c.outputDevice.isEmpty() ? 0 : devicePage_->picker()->outputChannelCount();
        const auto saved = AudioSettings::inputChannels(c.inputDevice, inputs_);
        int mic = 0, ref = inputs_ > 1 ? 1 : -1;
        for (int i = 0; i < inputs_; ++i) {
            if (saved[i].role == InputRole::Mic && mic == 0)
                mic = i;
            if (saved[i].role == InputRole::Reference)
                ref = i;
        }
        filling_ = true;
        micCombo_->clear();
        refCombo_->clear();
        sysCombo_->clear();
        loopCombo_->clear();
        refCombo_->addItem(tr("None (spectrum and sound level only)"), -1);
        for (int i = 0; i < inputs_; ++i) {
            micCombo_->addItem(QStringLiteral("IN %1").arg(i + 1), i);
            refCombo_->addItem(QStringLiteral("IN %1").arg(i + 1), i);
        }
        loopCombo_->addItem(tr("None"), -1);
        for (int i = 0; i < outputs_; ++i) {
            sysCombo_->addItem(QStringLiteral("OUT %1").arg(i + 1), i);
            loopCombo_->addItem(QStringLiteral("OUT %1").arg(i + 1), i);
        }
        micCombo_->setCurrentIndex(std::max(0, micCombo_->findData(mic)));
        refCombo_->setCurrentIndex(std::max(0, refCombo_->findData(ref == mic ? -1 : ref)));
        sysCombo_->setCurrentIndex(0);
        loopCombo_->setCurrentIndex(std::max(0, loopCombo_->findData(outputs_ > 1 ? 1 : -1)));
        sysCombo_->setEnabled(outputs_ > 0);
        loopCombo_->setEnabled(outputs_ > 1);
        filling_ = false;
        changed();
    }
    bool isComplete() const override
    {
        // The mic and the reference on different inputs; the two outputs different.
        if (micInput() >= 0 && micInput() == refInput())
            return false;
        if (systemOutput() >= 0 && systemOutput() == loopOutput())
            return false;
        return true;
    }
    int micInput() const { return micCombo_->currentData().toInt(); }
    int refInput() const { return refCombo_->currentData().toInt(); }
    int systemOutput() const { return sysCombo_->count() ? sysCombo_->currentData().toInt() : -1; }
    int loopOutput() const { return refInput() >= 0 ? loopCombo_->currentData().toInt() : -1; }

    void retranslate() override
    {
        setTitle(tr("Connect the cables"));
        setSubTitle(stepText(4) + QStringLiteral(" · ") + tr("Connections"));
        micLabel_->setText(tr("Measurement mic is on:"));
        refLabel_->setText(tr("Reference cable arrives on:"));
        sysLabel_->setText(tr("To the mixer or amplifier from:"));
        loopLabel_->setText(tr("Reference cable leaves from:"));
        if (!filling_ && micCombo_->count())
            changed();
    }

private:
    void changed()
    {
        if (filling_)
            return;
        const int mic = micInput(), ref = refInput(), sys = systemOutput(), loop = loopOutput();
        loopCombo_->setEnabled(outputs_ > 1 && ref >= 0);
        drawing_->set(inputs_, outputs_, mic, ref, sys, loop);
        QStringList s;
        s << tr("<b>1.</b> Connect the measurement microphone to <b>IN %1</b> with the microphone cable. "
                "Switch on <b>+48V</b> (phantom power) for this input, and set the input to <b>mic</b> (not line or "
                "instrument).")
                 .arg(mic + 1);
        if (sys >= 0)
            s << tr("<b>2.</b> Connect <b>OUT %1</b> to a line input of the mixer (or to the amplifier of the "
                    "loudspeaker). Keep the mixer channel or the amplifier <b>turned down</b> for now.")
                     .arg(sys + 1);
        if (ref >= 0 && loop >= 0)
            s << tr("<b>3.</b> Connect <b>OUT %1</b> to <b>IN %2</b> with the short cable: this is the reference. "
                    "<b>Do not</b> switch on +48V for IN %2, and set it to <b>line</b> if the interface asks.")
                     .arg(loop + 1)
                     .arg(ref + 1);
        else if (ref >= 0)
            s << tr("<b>3.</b> Bring the signal that goes to the sound system back into <b>IN %1</b> (for example "
                    "from a spare output of the mixer). <b>Do not</b> switch on +48V for IN %1.")
                     .arg(ref + 1);
        else
            s << tr("<b>3.</b> No reference: the spectrum and the sound level work; the transfer function and the "
                    "delay need a reference.");
        s << tr("The test signal goes out of both outputs together: the same signal reaches the sound system and, "
                "through the short cable, the reference input.");
        if (mic >= 0 && mic == ref)
            s << QStringLiteral("<span style=\"color:%1\">%2</span>")
                     .arg(theme::color::error.name(), tr("The microphone and the reference must be on different inputs."));
        if (sys >= 0 && sys == loop)
            s << QStringLiteral("<span style=\"color:%1\">%2</span>")
                     .arg(theme::color::error.name(), tr("Use two different outputs: one to the system, one for the reference cable."));
        if (outputs_ == 0)
            s << tr("No output device is chosen: go back to choose one, or measure only the spectrum and the sound "
                    "level.");
        steps_->setText(s.join(QStringLiteral("<br><br>")));
        emit completeChanged();
    }

    DevicePage *devicePage_;
    QLabel *micLabel_, *refLabel_, *sysLabel_, *loopLabel_;
    QComboBox *micCombo_, *refCombo_, *sysCombo_, *loopCombo_;
    ConnectionDrawing *drawing_;
    QLabel *steps_;
    int inputs_ = 0, outputs_ = 0;
    bool filling_ = false;
};

// ---- 5. Check the signals ----
class CheckPage : public GuidePage {
    Q_OBJECT
public:
    CheckPage(ap::audio::AudioEngine *engine, DevicePage *devicePage, ConnectPage *connect, QWidget *parent)
        : GuidePage(parent), engine_(engine), devicePage_(devicePage), connect_(connect)
    {
        auto *layout = new QVBoxLayout(this);
        text_ = wrapLabel(this);
        layout->addLayout(withHelp(text_, new HelpButton(HelpTopic::WizardCheck, this)));
        meters_ = new ChannelPanel(this);
        layout->addWidget(meters_);
        micStatus_ = wrapLabel(this);
        layout->addWidget(micStatus_);
        auto *testRow = new QHBoxLayout;
        testButton_ = new QPushButton(this);
        theme::secondary(testButton_);
        testButton_->setCheckable(true);
        testRow->addWidget(testButton_);
        testRow->addWidget(new HelpButton(HelpTopic::WizardTestSignal, this), 0, Qt::AlignVCenter);
        testRow->addStretch(1);
        layout->addLayout(testRow);
        refStatus_ = wrapLabel(this);
        layout->addWidget(refStatus_);
        layout->addStretch(1);
        timer_ = new QTimer(this);
        timer_->setInterval(33);
        QObject::connect(timer_, &QTimer::timeout, this, [this] { poll(); });
        QObject::connect(testButton_, &QPushButton::toggled, this, [this](bool on) { setTest(on); });
        retranslate();
    }

    void initializePage() override
    {
        const AudioConfig c = devicePage_->picker()->config();
        std::string detail;
        const auto err = engine_->start(c.toRequest(), &detail);
        started_ = err == ap::audio::StartError::None;
        QList<ChannelEntry> entries;
        shown_.clear();
        for (int input : {connect_->micInput(), connect_->refInput()}) {
            if (input < 0)
                continue;
            ChannelEntry e;
            e.input = input;
            e.name = QStringLiteral("IN %1").arg(input + 1);
            e.role = AudioSettings::roleName(input == connect_->micInput() ? InputRole::Mic : InputRole::Reference);
            e.color = theme::channelColor(input == connect_->micInput() ? 0 : 1);
            e.showToggle = false;
            entries.append(e);
            shown_.append(input);
        }
        meters_->setEntries(entries);
        testButton_->setVisible(connect_->refInput() >= 0 && connect_->loopOutput() >= 0);
        {
            const QSignalBlocker b(testButton_);
            testButton_->setChecked(false);
        }
        micSoundMs_ = refSoundMs_ = clipMs_ = testStartMs_ = -1;
        clock_.start();
        micStatus_->setText(started_ ? QString()
                                     : tr("The audio interface could not be opened. Go back and choose another one, "
                                          "or check that it is connected.") +
                                           (detail.empty() ? QString() : QStringLiteral("<br>") + QString::fromStdString(detail)));
        refStatus_->clear();
        retranslate();
        timer_->start();
    }
    void cleanupPage() override { stop(); }
    void stop()
    {
        setTest(false);
        timer_->stop();
        engine_->stop();
    }
    bool validatePage() override
    {
        stop();
        return true;
    }

    void retranslate() override
    {
        setTitle(tr("Check the signals"));
        setSubTitle(stepText(5) + QStringLiteral(" · ") + tr("Levels"));
        text_->setText(tr("<b>Microphone:</b> speak or clap near the microphone. Its meter should move. Turn the "
                          "input gain up until a normal voice reaches the <b>lighter band</b> of the meter "
                          "(−20 to −6 dBFS, the good range for measuring), and never the red end.<br>"
                          "The white line is the recent peak, the dot at the right end lights red when the input "
                          "clips.<br><br>"
                          "<b>Reference:</b> press the button below. A quiet test signal goes <b>only</b> into the "
                          "reference cable (not to the sound system), and the reference meter should move."));
        testButton_->setText(testButton_->isChecked() ? tr("■ Stop the test signal")
                                                      : tr("▶ Test the reference cable (OUT %1 only, quiet)")
                                                            .arg(connect_->loopOutput() + 1));
        theme::fitText(testButton_);
    }

private:
    void setTest(bool on)
    {
        auto &g = engine_->processor().generator();
        if (on && started_ && engine_->info().outputChannels > 0 && connect_->loopOutput() >= 0) {
            g.setSignal(ap::dsp::Signal::PinkNoise);
            g.setLevelDb(kTestLevelDb);
            g.setChannelMask(std::uint64_t(1) << connect_->loopOutput());
            g.setRunning(true);
            testStartMs_ = clock_.elapsed();
            refSoundMs_ = -1;
        } else {
            g.setRunning(false);
            testStartMs_ = -1;
            if (testButton_->isChecked()) {
                const QSignalBlocker b(testButton_);
                testButton_->setChecked(false);
            }
        }
        retranslate();
    }
    void poll()
    {
        if (!started_)
            return;
        auto &m = engine_->processor().inputMeters();
        const qint64 now = clock_.elapsed();
        for (int k = 0; k < shown_.size(); ++k) {
            const int input = shown_[k];
            const auto r = m.take(static_cast<unsigned>(input));
            meters_->setReading(k, r.peak, r.rms, r.clipped);
            if (input == connect_->micInput()) {
                if (r.peak > 0.003f)  // above about -50 dBFS
                    micSoundMs_ = now;
                if (r.clipped)
                    clipMs_ = now;
            } else if (testStartMs_ >= 0 && r.peak > 0.003f) {
                refSoundMs_ = now;
            }
        }
        if (clipMs_ >= 0 && now - clipMs_ < 2000)
            micStatus_->setText(tr("⚠ The microphone input is clipping (too loud). Turn its input gain down."));
        else if (micSoundMs_ >= 0)
            micStatus_->setText(tr("✔ Sound arrives from the microphone."));
        else if (now > 3000)
            micStatus_->setText(tr("No sound from the microphone yet. Check the cable, that it is on IN %1, the input "
                                   "gain, and +48V (phantom power).")
                                    .arg(connect_->micInput() + 1));
        if (testStartMs_ >= 0) {
            if (refSoundMs_ >= 0)
                refStatus_->setText(tr("✔ The reference arrives on IN %1. Press the button again to stop the test "
                                       "signal.")
                                        .arg(connect_->refInput() + 1));
            else if (now - testStartMs_ > 2000)
                refStatus_->setText(tr("No signal on IN %1. Check the short cable from OUT %2 to IN %1, and the input "
                                       "gain of IN %1.")
                                        .arg(connect_->refInput() + 1)
                                        .arg(connect_->loopOutput() + 1));
        }
    }

    ap::audio::AudioEngine *engine_;
    DevicePage *devicePage_;
    ConnectPage *connect_;
    QLabel *text_, *micStatus_, *refStatus_;
    ChannelPanel *meters_;
    QPushButton *testButton_;
    QTimer *timer_;
    QElapsedTimer clock_;
    QList<int> shown_;
    qint64 micSoundMs_ = -1, refSoundMs_ = -1, clipMs_ = -1, testStartMs_ = -1;
    bool started_ = false;
};

// ---- 6. Microphone and sound level calibration ----
class CalibrationPage : public GuidePage {
    Q_OBJECT
public:
    CalibrationPage(MicLibrary *mics, DevicePage *devicePage, ConnectPage *connectPage, QWidget *parent)
        : GuidePage(parent), mics_(mics), devicePage_(devicePage), connect_(connectPage)
    {
        auto *layout = new QVBoxLayout(this);
        profileText_ = wrapLabel(this);
        layout->addWidget(profileText_);
        auto *row = new QHBoxLayout;
        profileLabel_ = new QLabel(this);
        profileCombo_ = new QComboBox(this);
        profileCombo_->setMinimumWidth(260);
        addButton_ = new QPushButton(this);
        theme::secondary(addButton_);
        row->addWidget(profileLabel_);
        row->addWidget(profileCombo_, 1);
        row->addWidget(new HelpButton(HelpTopic::WizardMicProfile, this), 0, Qt::AlignVCenter);
        row->addWidget(addButton_);
        layout->addLayout(row);
        layout->addSpacing(16);
        splText_ = wrapLabel(this);
        layout->addWidget(splText_);
        layout->addSpacing(6);
        auto *splRow = new QHBoxLayout;
        splCheck_ = new QCheckBox(this);
        splRow->addWidget(splCheck_);
        splRow->addWidget(new HelpButton(HelpTopic::WizardSpl, this), 0, Qt::AlignVCenter);
        splRow->addStretch(1);
        layout->addLayout(splRow);
        layout->addStretch(1);
        connect(addButton_, &QPushButton::clicked, this, [this] {
            MicDialog dlg(mics_, this);
            dlg.exec();
            fill(profileCombo_->currentData().toString());
        });
        retranslate();
    }
    void initializePage() override
    {
        const AudioConfig c = devicePage_->picker()->config();
        fill(AudioSettings::inputCalibration(c.inputDevice, connect_->micInput()).micId);
    }
    QString micId() const { return profileCombo_->currentData().toString(); }
    bool wantsSpl() const { return splCheck_->isChecked(); }

    void retranslate() override
    {
        setTitle(tr("Calibrate the microphone"));
        setSubTitle(stepText(6) + QStringLiteral(" · ") + tr("Calibration"));
        profileText_->setText(
            tr("<b>Frequency response:</b> every measurement microphone hears some frequencies a little louder or "
               "softer. Its maker often supplies a <b>calibration file</b> (download it with the serial number). "
               "Choose the microphone here, or press <b>Add a microphone…</b> to load its file. Without one, the "
               "measurements still work, only less exactly at the highest and lowest frequencies."));
        profileLabel_->setText(tr("Microphone:"));
        addButton_->setText(tr("Add a microphone…"));
        theme::fitText(addButton_);
        splText_->setText(
            tr("<b>Sound pressure level (dB SPL):</b> to read real sound levels (for example 95 dB A), AudioProbe "
               "needs to know how loud 0 dBFS is. The usual way is a <b>sound calibrator</b>: put it on the microphone; "
               "it plays a tone of exactly 94 dB (or 114 dB). If you have no calibrator, the microphone's sensitivity "
               "or a sound level meter can be used instead.<br>"
               "Set the input gain <b>first</b>: after calibrating, the gain of the microphone input must not change."));
        splCheck_->setText(tr("After the wizard, open the sound level calibration"));
        if (profileCombo_->count())
            profileCombo_->setItemText(0, tr("Not chosen (response not corrected)"));
    }

private:
    void fill(const QString &select)
    {
        profileCombo_->clear();
        profileCombo_->addItem(tr("Not chosen (response not corrected)"), QString());
        for (const MicProfile &m : mics_->mics())
            profileCombo_->addItem(m.name, m.id);
        profileCombo_->setCurrentIndex(std::max(0, profileCombo_->findData(select)));
    }

    MicLibrary *mics_;
    DevicePage *devicePage_;
    ConnectPage *connect_;
    QLabel *profileText_, *profileLabel_, *splText_;
    QComboBox *profileCombo_;
    QPushButton *addButton_;
    QCheckBox *splCheck_;
};

// ---- 7. Ready ----
class ReadyPage : public GuidePage {
    Q_OBJECT
public:
    ReadyPage(ConnectPage *connectPage, QWidget *parent) : GuidePage(parent), connect_(connectPage)
    {
        auto *layout = new QVBoxLayout(this);
        text_ = wrapLabel(this);
        layout->addLayout(withHelp(text_, new HelpButton(HelpTopic::WizardReady, this)));
        layout->addSpacing(16);
        auto *applyRow = new QHBoxLayout;
        applyCheck_ = new QCheckBox(this);
        applyCheck_->setChecked(true);
        applyRow->addWidget(applyCheck_);
        applyRow->addWidget(new HelpButton(HelpTopic::WizardApply, this), 0, Qt::AlignVCenter);
        applyRow->addStretch(1);
        layout->addLayout(applyRow);
        applyNote_ = wrapLabel(this);
        layout->addWidget(applyNote_);
        layout->addStretch(1);
        connect(applyCheck_, &QCheckBox::toggled, this, [this] { retranslate(); });
        retranslate();
    }
    void initializePage() override { retranslate(); }
    bool apply() const { return applyCheck_->isChecked(); }
    void retranslate() override
    {
        setTitle(tr("Ready to measure"));
        setSubTitle(stepText(7) + QStringLiteral(" · ") + tr("Next steps"));
        QStringList setup;
        setup << tr("Measurement mic: IN %1").arg(connect_->micInput() + 1);
        if (connect_->refInput() >= 0)
            setup << tr("Reference: IN %1").arg(connect_->refInput() + 1) +
                         (connect_->loopOutput() >= 0 ? tr(" (from OUT %1)").arg(connect_->loopOutput() + 1) : QString());
        if (connect_->systemOutput() >= 0)
            setup << tr("To the system: OUT %1").arg(connect_->systemOutput() + 1);
        text_->setText(
            QStringLiteral("<b>") + setup.join(QStringLiteral(" · ")) + QStringLiteral("</b><br><br>") +
            tr("Press <b>Finish</b>. Then:<br>"
               "<b>1.</b> Press <b>▶ Measure</b> at the top right.<br>"
               "<b>2.</b> Choose what to measure with <b>Choose by purpose…</b>, or one of the tabs.<br>"
               "<b>3.</b> For the transfer function or the impulse response, start the signal generator "
               "(<b>▶ Generate</b>, pink noise) at a <b>low level</b>, then slowly raise the mixer or the amplifier "
               "until the sound is clearly louder than the room.<br><br>"
               "You can run this wizard again at any time: <b>Settings → Setup wizard</b>."));
        applyCheck_->setText(tr("Use these connections in the I/O setup"));
        applyNote_->setText(applyCheck_->isChecked()
                                ? tr("The audio interface, the uses of the inputs above, the generator's outputs and the "
                                     "microphone chosen here are set. Other inputs and settings stay as they are.")
                                : tr("Nothing is changed: set the inputs and outputs yourself in <b>I/O setup</b>."));
    }

private:
    ConnectPage *connect_;
    QLabel *text_, *applyNote_ = nullptr;
    QCheckBox *applyCheck_ = nullptr;
};

FirstRunWizard::FirstRunWizard(Language *language, ap::audio::AudioEngine *engine, MicLibrary *mics, QWidget *parent)
    : QWizard(parent)
{
    setWizardStyle(QWizard::ModernStyle);
    setOption(QWizard::NoBackButtonOnStartPage, true);
    languagePage_ = new LanguagePage(language, this);
    needsPage_ = new NeedsPage(this);
    devicePage_ = new DevicePage(this);
    connectPage_ = new ConnectPage(devicePage_, this);
    checkPage_ = new CheckPage(engine, devicePage_, connectPage_, this);
    calibrationPage_ = new CalibrationPage(mics, devicePage_, connectPage_, this);
    readyPage_ = new ReadyPage(connectPage_, this);
    for (QWizardPage *p : std::initializer_list<QWizardPage *>{languagePage_, needsPage_, devicePage_, connectPage_,
                                                               checkPage_, calibrationPage_, readyPage_})
        addPage(p);
    setPixmap(QWizard::LogoPixmap, QPixmap(QStringLiteral(":/assets/icon/audioprobe_64.png")));
    connect(this, &QDialog::finished, this, [this] { checkPage_->stop(); });
    retranslateUi();
    theme::resizeWithinScreen(this, 800, 780);
}

AudioConfig FirstRunWizard::config() const
{
    return devicePage_->picker()->config();
}

bool FirstRunWizard::wantsSplCalibration() const
{
    return calibrationPage_->wantsSpl();
}

void FirstRunWizard::saveResult() const
{
    // The wizard is a guide: its connections are used only when asked for,
    // and inputs it did not mention keep their settings.
    if (!readyPage_->apply())
        return;
    const AudioConfig c = config();
    AudioSettings::save(c);
    auto channels = AudioSettings::inputChannels(c.inputDevice, devicePage_->picker()->inputChannelCount());
    const int mic = connectPage_->micInput(), ref = connectPage_->refInput();
    if (mic >= 0 && mic < channels.size())
        channels[mic].role = InputRole::Mic;
    if (ref >= 0 && ref < channels.size())
        channels[ref].role = InputRole::Reference;
    AudioSettings::saveInputChannels(c.inputDevice, channels);
    // The generator plays on the system output and on the reference cable's output.
    if (!c.outputDevice.isEmpty()) {
        quint64 mask = 0;
        if (connectPage_->systemOutput() >= 0)
            mask |= quint64(1) << connectPage_->systemOutput();
        if (connectPage_->loopOutput() >= 0)
            mask |= quint64(1) << connectPage_->loopOutput();
        if (mask)
            AudioSettings::saveGeneratorOutputs(c.outputDevice, mask);
    }
    if (mic >= 0 && !calibrationPage_->micId().isEmpty()) {
        InputCalibration cal = AudioSettings::inputCalibration(c.inputDevice, mic);
        cal.micId = calibrationPage_->micId();
        AudioSettings::saveInputCalibration(c.inputDevice, mic, cal);
    }
}

void FirstRunWizard::retranslateUi()
{
    setWindowTitle(tr("Setup wizard"));
    // QWizard does not retranslate its own buttons when the language changes.
    setButtonText(QWizard::BackButton, tr("< &Back"));
    setButtonText(QWizard::NextButton, tr("&Next >"));
    setButtonText(QWizard::FinishButton, tr("&Finish"));
    setButtonText(QWizard::CancelButton, tr("Cancel"));
}

void FirstRunWizard::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWizard::changeEvent(event);
}

}  // namespace ap::app

#include "FirstRunWizard.moc"
