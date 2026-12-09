// SPDX-License-Identifier: GPL-3.0-only
#include "app/PurposeDialog.h"

#include "app/HelpButton.h"
#include "app/Theme.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace ap::app {

PurposeDialog::PurposeDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle(tr("What do you want to measure?"));
    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(20, 18, 20, 16);
    v->setSpacing(12);
    auto *intro = new QLabel(tr("Choose a purpose: the measurement and its settings are prepared for it. "
                                "The signal generator is not started; you start it when you are ready."),
                             this);
    intro->setWordWrap(true);
    v->addWidget(intro);

    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(12);
    struct Item {
        Purpose purpose;
        QString title, text;
        HelpTopic help;
    };
    const Item items[] = {
        {Purpose::Speaker, tr("Frequency response of a loudspeaker"),
         tr("Transfer function with pink noise. Needs one input set to \"Reference signal\" (the generator output "
            "connected back to an input). Then: start the signal generator."),
         HelpTopic::PurposeSpeaker},
        {Purpose::Delay, tr("Align two sounds (delay)"),
         tr("Transfer function with pink noise and automatic delay: shows how late the sound of each loudspeaker "
            "arrives. Needs a reference signal input. Then: start the signal generator."),
         HelpTopic::PurposeDelay},
        {Purpose::SoundLevel, tr("Sound level"),
         tr("Sound level meters (A-weighted, Fast) and Leq. For dB SPL, calibrate the microphone first (Settings → "
            "SPL calibration)."),
         HelpTopic::PurposeSoundLevel},
        {Purpose::Room, tr("Reverberation of a space"),
         tr("Impulse response with a sweep: reverberation time, clarity and STI. Then: press ● Measure with a sweep."),
         HelpTopic::PurposeRoom},
    };
    int row = 0;
    int widest = 0;
    QList<QPushButton *> buttons;
    for (const Item &it : items) {
        auto *b = new QPushButton(it.title, this);
        theme::secondary(b);
        b->setProperty("accent", true);
        buttons << b;
        widest = std::max(widest, b->sizeHint().width());
        auto *text = new QLabel(it.text, this);
        text->setWordWrap(true);
        theme::caption(text);
        // Wrapped text: reserve its full height at the narrowest width.
        text->setMinimumWidth(420);
        text->setMinimumHeight(text->heightForWidth(420) + 4);
        grid->addWidget(b, row, 0);
        grid->addWidget(new HelpButton(it.help, this), row, 1, Qt::AlignVCenter);
        grid->addWidget(text, row, 2);
        const Purpose p = it.purpose;
        connect(b, &QPushButton::clicked, this, [this, p] {
            chosen_ = p;
            accept();
        });
        ++row;
    }
    for (QPushButton *b : buttons)
        b->setMinimumWidth(widest);
    grid->setColumnStretch(2, 1);
    v->addLayout(grid);

    auto *bottom = new QHBoxLayout;
    bottom->addStretch(1);
    auto *cancel = new QPushButton(tr("Cancel"), this);
    theme::secondary(cancel);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    bottom->addWidget(cancel);
    v->addLayout(bottom);
    resize(820, sizeHint().height());
}

}  // namespace ap::app
