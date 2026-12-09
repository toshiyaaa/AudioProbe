// SPDX-License-Identifier: GPL-3.0-only
#include "app/TimerDialog.h"

#include "app/HelpButton.h"
#include "app/Theme.h"

#include <QComboBox>
#include <QDateTimeEdit>
#include <QDesktopServices>
#include <QDir>
#include <QEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QStackedWidget>
#include <QUrl>
#include <QVBoxLayout>

namespace ap::app {
namespace {
QString key(const char *name) { return QStringLiteral("timer/") + QLatin1String(name); }
constexpr int kIntervals[] = {10, 30, 60, 120, 300, 600, 900, 1800, 3600};
}  // namespace

TimerDialog::TimerDialog(AutoTimer *timer, StartFunction startPlan, QWidget *parent)
    : QDialog(parent), timer_(timer), startPlan_(std::move(startPlan))
{
    auto *v = new QVBoxLayout(this);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(14);

    // What.
    targetLabel_ = new QLabel(this);
    targetCombo_ = new QComboBox(this);
    v->addWidget(inlineField(this, targetLabel_, new HelpButton(HelpTopic::TimerTarget, this), targetCombo_));
    targetNote_ = new QLabel(this);
    targetNote_->setWordWrap(true);
    theme::caption(targetNote_);
    v->addWidget(targetNote_);

    // When: interval and count, or the times of a log.
    pages_ = new QStackedWidget(this);
    auto page = [&] {
        auto *f = new QFrame(pages_);
        theme::card(f);
        auto *g = new QGridLayout(f);
        g->setContentsMargins(18, 14, 18, 14);
        g->setHorizontalSpacing(10);
        g->setVerticalSpacing(10);
        g->setColumnStretch(3, 1);
        pages_->addWidget(f);
        return g;
    };
    {
        QGridLayout *g = page();
        QWidget *p = g->parentWidget();
        intervalLabel_ = new QLabel(p);
        intervalCombo_ = new QComboBox(p);
        countLabel_ = new QLabel(p);
        countSpin_ = new QSpinBox(p);
        countSpin_->setRange(1, 9999);
        countSpin_->setMinimumWidth(110);
        countSpin_->setMinimumHeight(theme::kControlHeight);
        g->addWidget(intervalLabel_, 0, 0);
        g->addWidget(new HelpButton(HelpTopic::TimerInterval, p), 0, 1);
        g->addWidget(intervalCombo_, 0, 2);
        g->addWidget(countLabel_, 1, 0);
        g->addWidget(new HelpButton(HelpTopic::TimerCount, p), 1, 1);
        g->addWidget(countSpin_, 1, 2);
    }
    {
        QGridLayout *g = page();
        QWidget *p = g->parentWidget();
        startLabel_ = new QLabel(p);
        endLabel_ = new QLabel(p);
        startEdit_ = new QDateTimeEdit(p);
        endEdit_ = new QDateTimeEdit(p);
        for (QDateTimeEdit *e : {startEdit_, endEdit_}) {
            e->setCalendarPopup(true);
            e->setDisplayFormat(QStringLiteral("yyyy-MM-dd  HH:mm"));
            e->setMinimumHeight(theme::kControlHeight);
            e->setMinimumWidth(190);
        }
        g->addWidget(startLabel_, 0, 0);
        g->addWidget(new HelpButton(HelpTopic::TimerLogTimes, p), 0, 1);
        g->addWidget(startEdit_, 0, 2);
        g->addWidget(endLabel_, 1, 0);
        g->addWidget(new HelpButton(HelpTopic::TimerLogTimes, p), 1, 1);
        g->addWidget(endEdit_, 1, 2);
    }
    v->addWidget(pages_);

    // Where.
    folderLabel_ = new QLabel(this);
    folderEdit_ = new QLineEdit(this);
    folderEdit_->setReadOnly(true);
    folderEdit_->setMinimumWidth(320);
    folderEdit_->setMinimumHeight(theme::kControlHeight);
    folderButton_ = new QPushButton(this);
    theme::secondary(folderButton_);
    connect(folderButton_, &QPushButton::clicked, this, &TimerDialog::chooseFolder);
    folderRow_ = new QWidget(this);
    {
        auto *h = new QHBoxLayout(folderRow_);
        h->setContentsMargins(0, 0, 0, 0);
        h->setSpacing(8);
        h->addWidget(folderLabel_);
        h->addWidget(new HelpButton(HelpTopic::TimerFolder, folderRow_));
        h->addWidget(folderEdit_, 1);
        h->addWidget(folderButton_);
    }
    v->addWidget(folderRow_);

    // Now.
    auto *state = new QFrame(this);
    theme::card(state);
    auto *sv = new QVBoxLayout(state);
    sv->setContentsMargins(18, 12, 18, 12);
    sv->setSpacing(8);
    auto *sh = new QHBoxLayout;
    sh->setSpacing(10);
    stateTitle_ = new QLabel(state);
    stateLabel_ = new QLabel(state);
    stateLabel_->setObjectName(QStringLiteral("valueChip"));
    stateLabel_->setMinimumHeight(theme::kControlHeight);
    sh->addWidget(stateTitle_);
    sh->addWidget(new HelpButton(HelpTopic::TimerState, state));
    sh->addWidget(stateLabel_, 1);
    sv->addLayout(sh);
    messageLabel_ = new QLabel(state);
    messageLabel_->setWordWrap(true);
    messageLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    sv->addWidget(messageLabel_);
    v->addWidget(state);

    auto *buttons = new QHBoxLayout;
    buttons->setSpacing(8);
    openFolderButton_ = new QPushButton(this);
    theme::secondary(openFolderButton_);
    openFolderButton_->setProperty("tall", true);  // same height as ▶ Start in this row
    connect(openFolderButton_, &QPushButton::clicked, this, [this] {
        const QString f = timer_->plan().folder;
        if (!f.isEmpty() && QFileInfo(f).isDir())
            QDesktopServices::openUrl(QUrl::fromLocalFile(f));
    });
    buttons->addWidget(openFolderButton_);
    buttons->addWidget(new HelpButton(HelpTopic::TimerOpenFolder, this));
    buttons->addStretch(1);
    startButton_ = new QPushButton(this);
    theme::primary(startButton_);
    startButton_->setCheckable(true);
    connect(startButton_, &QPushButton::clicked, this, &TimerDialog::startOrStop);
    buttons->addWidget(startButton_);
    buttons->addWidget(new HelpButton(HelpTopic::TimerStart, this), 0, Qt::AlignVCenter);
    buttons->addSpacing(8);
    closeButton_ = new QPushButton(this);
    theme::secondary(closeButton_);
    closeButton_->setProperty("tall", true);
    connect(closeButton_, &QPushButton::clicked, this, &QDialog::close);
    buttons->addWidget(closeButton_);
    v->addLayout(buttons);

    settingWidgets_ = {targetCombo_, intervalCombo_, countSpin_, startEdit_, endEdit_, folderButton_};

    retranslateUi();
    loadSettings();
    connect(targetCombo_, &QComboBox::currentIndexChanged, this, &TimerDialog::targetChanged);
    for (QWidget *w : settingWidgets_)
        if (auto *c = qobject_cast<QComboBox *>(w))
            connect(c, &QComboBox::currentIndexChanged, this, [this] { saveSettings(); });
    connect(countSpin_, &QSpinBox::valueChanged, this, [this] { saveSettings(); });
    ready_ = true;
    targetChanged();
    connect(timer_, &AutoTimer::changed, this, &TimerDialog::updateState);
    updateState();
}

void TimerDialog::fillCombos()
{
    const int target = targetCombo_->currentIndex() >= 0 ? targetCombo_->currentData().toInt() : -1;
    const int interval = intervalCombo_->currentIndex() >= 0 ? intervalCombo_->currentData().toInt() : -1;
    {
        const QSignalBlocker b(targetCombo_);
        targetCombo_->clear();
        targetCombo_->addItem(tr("Transfer function: capture traces"), static_cast<int>(TimerTarget::Transfer));
        targetCombo_->addItem(tr("Spectrum: save the band levels"), static_cast<int>(TimerTarget::Spectrum));
        targetCombo_->addItem(tr("Impulse response: measure again and again"), static_cast<int>(TimerTarget::Impulse));
        targetCombo_->addItem(tr("Sound level: record a log at set times"), static_cast<int>(TimerTarget::SoundLevel));
        const int i = targetCombo_->findData(target);
        targetCombo_->setCurrentIndex(i >= 0 ? i : 0);
        theme::fitCombo(targetCombo_);
    }
    {
        const QSignalBlocker b(intervalCombo_);
        intervalCombo_->clear();
        for (int s : kIntervals)
            intervalCombo_->addItem(s < 60 ? tr("Every %n second(s)", nullptr, s) : s < 3600 ? tr("Every %n minute(s)", nullptr, s / 60)
                                                                                        : tr("Every %n hour(s)", nullptr, s / 3600),
                                    s);
        const int i = intervalCombo_->findData(interval);
        intervalCombo_->setCurrentIndex(i >= 0 ? i : 2);
        theme::fitCombo(intervalCombo_);
    }
}

void TimerDialog::loadSettings()
{
    QSettings s;
    const QSignalBlocker b1(targetCombo_), b2(intervalCombo_), b3(countSpin_);
    int i = targetCombo_->findData(s.value(key("target"), static_cast<int>(TimerTarget::Transfer)).toInt());
    targetCombo_->setCurrentIndex(i >= 0 ? i : 0);
    i = intervalCombo_->findData(s.value(key("interval"), 60).toInt());
    intervalCombo_->setCurrentIndex(i >= 0 ? i : 2);
    countSpin_->setValue(s.value(key("count"), 10).toInt());
    folderEdit_->setText(QDir::toNativeSeparators(s.value(key("folder"), AutoTimer::defaultBase()).toString()));
    // A log by default from the next full hour, for one hour.
    QDateTime start = QDateTime::currentDateTime();
    start = QDateTime(start.date(), QTime(start.time().hour(), 0)).addSecs(3600);
    startEdit_->setDateTime(start);
    endEdit_->setDateTime(start.addSecs(3600));
}

void TimerDialog::saveSettings() const
{
    if (!ready_)
        return;
    QSettings s;
    s.setValue(key("target"), targetCombo_->currentData().toInt());
    s.setValue(key("interval"), intervalCombo_->currentData().toInt());
    s.setValue(key("count"), countSpin_->value());
}

TimerTarget TimerDialog::target() const { return static_cast<TimerTarget>(targetCombo_->currentData().toInt()); }

void TimerDialog::targetChanged()
{
    const TimerTarget t = target();
    pages_->setCurrentIndex(t == TimerTarget::SoundLevel ? 1 : 0);
    updateState();  // the last message belongs to the measurement it was about
    folderRow_->setVisible(t != TimerTarget::SoundLevel);
    switch (t) {
    case TimerTarget::Transfer:
        targetNote_->setText(tr("Every time, the present result of every shown measurement mic is added to the traces "
                                "and saved as CSV. The first capture is one interval after the start."));
        break;
    case TimerTarget::Spectrum:
        targetNote_->setText(tr("Every time, the 1/3 octave and octave band levels of every input are saved as one "
                                "CSV file. The first one is one interval after the start."));
        break;
    case TimerTarget::Impulse:
        targetNote_->setText(tr("The impulse response is measured with the settings of its tab: the sweep (or noise) "
                                "comes out of the loudspeakers every time. Each result is saved as WAV, and its values "
                                "are added to one table (CSV). The first measurement starts at once."));
        break;
    case TimerTarget::SoundLevel:
        targetNote_->setText(tr("A sound level log, with the interval chosen on the Sound level tab, is started and "
                                "stopped at these times. Open it afterwards with Logs… on that tab."));
        break;
    }
    saveSettings();
    adjustSize();
}

void TimerDialog::chooseFolder()
{
    const QString dir = QFileDialog::getExistingDirectory(this, tr("Folder for the timer"),
                                                          QDir::fromNativeSeparators(folderEdit_->text()));
    if (dir.isEmpty())
        return;
    folderEdit_->setText(QDir::toNativeSeparators(dir));
    QSettings().setValue(key("folder"), dir);
}

void TimerDialog::startOrStop()
{
    if (timer_->isRunning()) {
        timer_->stop();
        return;
    }
    TimerPlan plan;
    plan.target = target();
    plan.intervalSeconds = intervalCombo_->currentData().toInt();
    plan.count = countSpin_->value();
    plan.logStart = startEdit_->dateTime();
    plan.logEnd = endEdit_->dateTime();
    if (plan.target != TimerTarget::SoundLevel)
        plan.folder = AutoTimer::folderFor(QDir::fromNativeSeparators(folderEdit_->text()), plan.target);
    QString error;
    const bool started = startPlan_(plan, &error);
    updateState();
    if (!started && !error.isEmpty()) {  // why it could not start
        messageLabel_->setText(error);
        messageLabel_->show();
    }
}

void TimerDialog::updateState()
{
    const bool running = timer_->isRunning();
    for (QWidget *w : settingWidgets_)
        w->setEnabled(!running);
    startButton_->setChecked(running);
    startButton_->setText(running ? tr("■  Stop") : tr("▶  Start"));
    stateLabel_->setText(running ? AutoTimer::targetName(timer_->plan().target) + QStringLiteral("  ·  ") +
                                       timer_->statusText()
                                 : tr("Not running"));
    if (running)
        messageLabel_->setText(timer_->plan().target != TimerTarget::SoundLevel
                                   ? tr("Saving in: %1").arg(QDir::toNativeSeparators(timer_->plan().folder))
                                   : timer_->lastMessage());
    else if (timer_->plan().target == target())
        messageLabel_->setText(timer_->lastMessage());
    else
        messageLabel_->clear();
    messageLabel_->setVisible(!messageLabel_->text().isEmpty());
    const QString folder = timer_->plan().folder;
    openFolderButton_->setEnabled(!folder.isEmpty() && QFileInfo(folder).isDir());
}

void TimerDialog::retranslateUi()
{
    setWindowTitle(tr("Timer"));
    targetLabel_->setText(tr("Measurement"));
    intervalLabel_->setText(tr("Interval"));
    countLabel_->setText(tr("Number of times"));
    countSpin_->setSuffix(tr(" times"));
    startLabel_->setText(tr("Start"));
    endLabel_->setText(tr("End"));
    folderLabel_->setText(tr("Folder"));
    folderButton_->setText(tr("Change…"));
    stateTitle_->setText(tr("Now"));
    openFolderButton_->setText(tr("Open the folder"));
    closeButton_->setText(tr("Close"));
    fillCombos();
    if (pages_->count() == 2)  // after construction
        targetChanged();
    updateState();
}

void TimerDialog::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange && closeButton_)
        retranslateUi();
    QDialog::changeEvent(event);
}

}  // namespace ap::app
