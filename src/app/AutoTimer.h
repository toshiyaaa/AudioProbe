// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the timer: captures a measurement at a fixed interval and
// number of times, or starts and stops a sound level log at chosen times.
//
// The timer only decides *when*; the main window does the work through the
// hooks (capture, start an impulse response, start or stop a log), so this
// class has no knowledge of the panels and runs without a screen.
#pragma once

#include <QDateTime>
#include <QObject>
#include <QString>

#include <functional>

class QTimer;

namespace ap::app {

enum class TimerTarget {
    Spectrum = 0,   // band levels saved as CSV
    Transfer = 1,   // traces captured (and saved as CSV)
    SoundLevel = 2, // a log started and stopped at chosen times
    Impulse = 3,    // the measurement repeated (WAV and a table of values)
};

struct TimerPlan {
    TimerTarget target = TimerTarget::Transfer;
    int intervalSeconds = 60;  // Spectrum, Transfer, Impulse
    int count = 10;            // Spectrum, Transfer, Impulse
    QDateTime logStart;        // SoundLevel
    QDateTime logEnd;          // SoundLevel
    QString folder;            // where the files go (not used for SoundLevel)
};

class AutoTimer : public QObject {
    Q_OBJECT
public:
    // Each hook returns false with a reason to stop the timer.
    struct Hooks {
        // Spectrum or Transfer: capture number `run` (1-based) into `folder`.
        std::function<bool(TimerTarget, int run, const QString &folder, QString *error)> capture;
        // Impulse: start a measurement; impulseEnded() is called when it ends.
        std::function<bool(QString *error)> startImpulse;
        // Impulse: save the results of measurement `run`.
        std::function<bool(int run, const QString &folder, QString *error)> saveImpulse;
        std::function<bool(QString *error)> startLog;
        std::function<void()> stopLog;
    };

    enum class State { Stopped, Waiting, Measuring, Logging };

    explicit AutoTimer(Hooks hooks, QObject *parent = nullptr);

    // Starts the plan (the folder is created). False with the reason when the
    // plan cannot start.
    bool start(const TimerPlan &plan, QString *error);
    // Stops; `reason` is kept as the last message (empty = stopped by the user).
    void stop(const QString &reason = QString());
    // The impulse response measurement started by the timer has ended.
    void impulseEnded(bool ok);

    bool isRunning() const { return state_ != State::Stopped; }
    State state() const { return state_; }
    const TimerPlan &plan() const { return plan_; }
    int done() const { return done_; }
    QDateTime nextAt() const { return next_; }
    // What happened last (a finished plan, an error, ...), for the screen.
    QString lastMessage() const { return message_; }
    // Short status for the header and the web viewer, e.g. "3 / 10 · next in 0:42".
    QString statusText() const;

    // Where the timer folders go by default: Documents/AudioProbe timer.
    static QString defaultBase();
    // A new folder for one plan inside base: "<date> <time> <target>".
    static QString folderFor(const QString &base, TimerTarget target);
    static QString targetName(TimerTarget target);
    // "1:05", "12:00:00"...
    static QString durationText(qint64 seconds);

signals:
    void changed();

private:
    void tick();
    void runOnce();

    Hooks hooks_;
    TimerPlan plan_;
    State state_ = State::Stopped;
    int done_ = 0;
    QDateTime next_;
    QString message_;
    QTimer *timer_ = nullptr;
};

}  // namespace ap::app
