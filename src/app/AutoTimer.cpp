// SPDX-License-Identifier: GPL-3.0-only
#include "app/AutoTimer.h"

#include <QCoreApplication>
#include <QDir>
#include <QLocale>
#include <QStandardPaths>
#include <QTimer>

#include <algorithm>

namespace ap::app {

AutoTimer::AutoTimer(Hooks hooks, QObject *parent) : QObject(parent), hooks_(std::move(hooks))
{
    timer_ = new QTimer(this);
    timer_->setInterval(250);
    connect(timer_, &QTimer::timeout, this, &AutoTimer::tick);
}

QString AutoTimer::targetName(TimerTarget target)
{
    switch (target) {
    case TimerTarget::Spectrum: return tr("Spectrum");
    case TimerTarget::Transfer: return tr("Transfer function");
    case TimerTarget::SoundLevel: return tr("Sound level");
    case TimerTarget::Impulse: return tr("Impulse response");
    }
    return QString();
}

QString AutoTimer::defaultBase()
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
        .filePath(QStringLiteral("AudioProbe timer"));
}

QString AutoTimer::folderFor(const QString &base, TimerTarget target)
{
    static const char *const slugs[] = {"spectrum", "transfer", "sound-level", "impulse"};
    return QDir(base).filePath(QStringLiteral("%1 %2")
                                   .arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HHmmss")),
                                        QLatin1String(slugs[static_cast<int>(target)])));
}

QString AutoTimer::durationText(qint64 seconds)
{
    seconds = std::max<qint64>(seconds, 0);
    const qint64 h = seconds / 3600, m = seconds / 60 % 60, s = seconds % 60;
    if (h > 0)
        return QStringLiteral("%1:%2:%3").arg(h).arg(m, 2, 10, QLatin1Char('0')).arg(s, 2, 10, QLatin1Char('0'));
    return QStringLiteral("%1:%2").arg(m).arg(s, 2, 10, QLatin1Char('0'));
}

bool AutoTimer::start(const TimerPlan &plan, QString *error)
{
    auto fail = [&](const QString &why) {
        if (error)
            *error = why;
        return false;
    };
    if (isRunning())
        return fail(tr("The timer is already running."));
    const QDateTime now = QDateTime::currentDateTime();
    if (plan.target == TimerTarget::SoundLevel) {
        if (!plan.logStart.isValid() || !plan.logEnd.isValid() || plan.logEnd <= plan.logStart)
            return fail(tr("The end must be later than the start."));
        if (plan.logEnd <= now)
            return fail(tr("The end time has already passed."));
    } else {
        if (plan.count < 1 || plan.intervalSeconds < 1)
            return fail(tr("Choose an interval and a number of times."));
        if (plan.folder.isEmpty() || !QDir().mkpath(plan.folder))
            return fail(tr("The folder could not be made: %1").arg(plan.folder));
    }
    plan_ = plan;
    done_ = 0;
    message_.clear();
    state_ = State::Waiting;
    switch (plan_.target) {
    case TimerTarget::Spectrum:
    case TimerTarget::Transfer:
        // The first capture after one interval: the averages need time to fill.
        next_ = now.addSecs(plan_.intervalSeconds);
        break;
    case TimerTarget::Impulse:
        next_ = now;  // the first measurement right away
        break;
    case TimerTarget::SoundLevel:
        next_ = std::max(plan_.logStart, now);
        break;
    }
    timer_->start();
    emit changed();
    tick();
    return true;
}

void AutoTimer::stop(const QString &reason)
{
    if (!isRunning())
        return;
    if (state_ == State::Logging && hooks_.stopLog)
        hooks_.stopLog();
    state_ = State::Stopped;
    timer_->stop();
    message_ = reason.isEmpty() ? tr("Stopped after %n time(s).", nullptr, done_) : reason;
    if (plan_.target == TimerTarget::SoundLevel && reason.isEmpty())
        message_ = tr("Stopped.");
    emit changed();
}

void AutoTimer::tick()
{
    const QDateTime now = QDateTime::currentDateTime();
    if (state_ == State::Waiting && now >= next_)
        runOnce();
    else if (state_ == State::Logging && now >= plan_.logEnd) {
        if (hooks_.stopLog)
            hooks_.stopLog();
        state_ = State::Stopped;
        timer_->stop();
        message_ = tr("Finished: the log was recorded until %1. Open it with Logs… on the Sound level tab.")
                       .arg(QLocale().toString(plan_.logEnd, QLocale::ShortFormat));
    }
    emit changed();
}

void AutoTimer::runOnce()
{
    QString error;
    switch (plan_.target) {
    case TimerTarget::Spectrum:
    case TimerTarget::Transfer: {
        if (!hooks_.capture || !hooks_.capture(plan_.target, done_ + 1, plan_.folder, &error)) {
            stop(tr("Stopped: %1").arg(error));
            return;
        }
        ++done_;
        if (done_ >= plan_.count) {
            state_ = State::Stopped;
            timer_->stop();
            message_ = tr("Finished: %n capture(s).", nullptr, done_);
            return;
        }
        next_ = next_.addSecs(plan_.intervalSeconds);
        const QDateTime now = QDateTime::currentDateTime();
        if (next_ < now)  // the computer was busy: keep the interval from now
            next_ = now.addSecs(plan_.intervalSeconds);
        return;
    }
    case TimerTarget::Impulse:
        if (!hooks_.startImpulse || !hooks_.startImpulse(&error)) {
            stop(tr("Stopped: %1").arg(error));
            return;
        }
        state_ = State::Measuring;
        // The next measurement one interval after this one started.
        next_ = QDateTime::currentDateTime().addSecs(plan_.intervalSeconds);
        return;
    case TimerTarget::SoundLevel:
        if (!hooks_.startLog || !hooks_.startLog(&error)) {
            stop(tr("Stopped: %1").arg(error));
            return;
        }
        state_ = State::Logging;
        return;
    }
}

void AutoTimer::impulseEnded(bool ok)
{
    if (state_ != State::Measuring)
        return;
    if (!ok) {
        state_ = State::Waiting;  // nothing to save
        stop(tr("Stopped: the impulse response measurement was stopped or recorded nothing."));
        return;
    }
    QString error;
    if (!hooks_.saveImpulse || !hooks_.saveImpulse(done_ + 1, plan_.folder, &error)) {
        state_ = State::Waiting;
        stop(tr("Stopped: the results could not be saved: %1").arg(error));
        return;
    }
    ++done_;
    if (done_ >= plan_.count) {
        state_ = State::Stopped;
        timer_->stop();
        message_ = tr("Finished: %n measurement(s).", nullptr, done_);
        emit changed();
        return;
    }
    state_ = State::Waiting;
    next_ = std::max(next_, QDateTime::currentDateTime());
    emit changed();
}

QString AutoTimer::statusText() const
{
    const QDateTime now = QDateTime::currentDateTime();
    switch (state_) {
    case State::Stopped:
        return QString();
    case State::Measuring:
        return tr("%1 / %2 · measuring").arg(done_ + 1).arg(plan_.count);
    case State::Logging:
        return tr("Logging until %1").arg(QLocale().toString(plan_.logEnd.time(), QLocale::ShortFormat));
    case State::Waiting:
        if (plan_.target == TimerTarget::SoundLevel)
            return tr("Log starts at %1").arg(QLocale().toString(next_.time(), QLocale::ShortFormat));
        return tr("%1 / %2 · next in %3")
            .arg(done_)
            .arg(plan_.count)
            .arg(durationText(std::max<qint64>(0, now.secsTo(next_))));
    }
    return QString();
}

}  // namespace ap::app
