// SPDX-License-Identifier: GPL-3.0-only
// Safety of the generator controls (runs without a screen: QT_QPA_PLATFORM=offscreen).
#include "app/GeneratorPanel.h"
#include "check.h"
#include "dsp/Generator.h"

#include <QAbstractButton>
#include <QApplication>
#include <QMessageBox>
#include <QPushButton>
#include <QComboBox>
#include <QSlider>
#include <QTimer>

using ap::app::GeneratorPanel;

namespace {
// Answers the next "Loud output" question with the given button.
void answerNextQuestion(QMessageBox::StandardButton answer, bool *asked)
{
    QTimer::singleShot(50, [answer, asked] {
        for (QWidget *w : QApplication::topLevelWidgets()) {
            if (auto *box = qobject_cast<QMessageBox *>(w); box && box->isVisible()) {
                *asked = true;
                box->button(answer)->click();
                return;
            }
        }
        answerNextQuestion(answer, asked);  // not shown yet: try again
    });
}

void settle(int ms)
{
    QEventLoop loop;
    QTimer::singleShot(ms, &loop, &QEventLoop::quit);
    loop.exec();
}
}  // namespace

int main(int argc, char *argv[])
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);

    ap::dsp::Generator gen;
    GeneratorPanel panel;
    panel.attach(&gen, {QStringLiteral("Out 1"), QStringLiteral("Out 2")}, 0x3);
    auto *slider = panel.findChild<QSlider *>();
    auto *run = panel.findChild<QPushButton *>(QStringLiteral("generatorRun"));
    CHECK(slider && run);

    // Starts stopped, at a low level.
    CHECK(!gen.isRunning());
    CHECK(gen.levelDb() <= -30.0f);
    CHECK(gen.channelMask() == 0x3);

    // Pink noise (the default) stops below the level where its peaks clip.
    auto *signal = panel.findChild<QComboBox *>();
    CHECK(signal && signal->currentData().toInt() == static_cast<int>(ap::dsp::Signal::PinkNoise));
    CHECK(slider->maximum() == GeneratorPanel::kMaxPinkDb);
    // The sine wave can go to 0 dBFS.
    signal->setCurrentIndex(signal->findData(static_cast<int>(ap::dsp::Signal::Sine)));
    CHECK(slider->maximum() == 0);

    // Above the loud limit: held at the limit, and "No" keeps it there.
    bool asked = false;
    answerNextQuestion(QMessageBox::No, &asked);
    slider->setValue(-3);
    settle(400);
    CHECK(asked);
    CHECK(gen.levelDb() == float(GeneratorPanel::kLoudLevelDb));
    CHECK(slider->value() == GeneratorPanel::kLoudLevelDb);

    // "Yes" allows it, and it is not asked again in this session.
    asked = false;
    answerNextQuestion(QMessageBox::Yes, &asked);
    slider->setValue(-3);
    settle(400);
    CHECK(asked);
    CHECK(gen.levelDb() == -3.0f);
    slider->setValue(-1);
    settle(200);
    CHECK(gen.levelDb() == -1.0f);

    // Start / stop follow the button.
    run->click();
    CHECK(gen.isRunning());
    run->click();
    CHECK(!gen.isRunning());

    // Re-attaching (new stream) always comes back stopped.
    run->click();
    panel.attach(&gen, {QStringLiteral("Out 1")}, 0x1);
    CHECK(!gen.isRunning());
    CHECK(!run->isChecked());

    // No output device: the start button is disabled.
    panel.attach(nullptr, {}, 0);
    CHECK(!run->isEnabled());

    return testResult("test_generator_panel");
}
