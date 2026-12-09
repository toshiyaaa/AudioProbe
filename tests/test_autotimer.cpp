// SPDX-License-Identifier: GPL-3.0-only
// The timer: captures at the interval and the number of times, the impulse
// response one after another, a log started and stopped at its times, and
// stopping with the reason when a step fails.
#include "check.h"
#include "app/AutoTimer.h"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QTemporaryDir>
#include <QTimer>

using namespace ap::app;

namespace {

// Runs the event loop until the timer stops (or the time is up).
void waitStopped(AutoTimer &t, int maxMs)
{
    QElapsedTimer clock;
    clock.start();
    while (t.isRunning() && clock.elapsed() < maxMs)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
}

void captures()
{
    QTemporaryDir dir;
    QList<int> runs;
    QList<qint64> times;
    QElapsedTimer clock;
    AutoTimer::Hooks h;
    h.capture = [&](TimerTarget target, int run, const QString &folder, QString *) {
        CHECK(target == TimerTarget::Transfer);
        CHECK(QDir(folder).exists());
        runs << run;
        times << clock.elapsed();
        return true;
    };
    AutoTimer t(h);
    TimerPlan p;
    p.target = TimerTarget::Transfer;
    p.intervalSeconds = 1;
    p.count = 3;
    p.folder = AutoTimer::folderFor(dir.path(), p.target);
    QString error;
    clock.start();
    CHECK(t.start(p, &error));
    CHECK(t.isRunning());
    CHECK(!t.statusText().isEmpty());
    waitStopped(t, 6000);
    CHECK(!t.isRunning());
    CHECK((runs == QList<int>{1, 2, 3}));
    CHECK(t.done() == 3);
    // The first capture one interval after the start, then one per interval.
    if (times.size() == 3) {
        CHECK_NEAR(times[0], 1000, 400);
        CHECK_NEAR(times[1] - times[0], 1000, 400);
        CHECK_NEAR(times[2] - times[1], 1000, 400);
    }
    CHECK(!t.lastMessage().isEmpty());
}

void captureFails()
{
    QTemporaryDir dir;
    AutoTimer::Hooks h;
    h.capture = [&](TimerTarget, int, const QString &, QString *error) {
        *error = QStringLiteral("no result");
        return false;
    };
    AutoTimer t(h);
    TimerPlan p;
    p.target = TimerTarget::Spectrum;
    p.intervalSeconds = 1;
    p.count = 5;
    p.folder = AutoTimer::folderFor(dir.path(), p.target);
    QString error;
    CHECK(t.start(p, &error));
    waitStopped(t, 4000);
    CHECK(!t.isRunning());
    CHECK(t.done() == 0);
    CHECK(t.lastMessage().contains(QStringLiteral("no result")));
}

void impulse()
{
    QTemporaryDir dir;
    int started = 0;
    QList<int> saved;
    AutoTimer *timer = nullptr;
    AutoTimer::Hooks h;
    h.startImpulse = [&](QString *) {
        ++started;
        // The measurement takes 300 ms, then ends with a result.
        QTimer::singleShot(300, [&] { timer->impulseEnded(true); });
        return true;
    };
    h.saveImpulse = [&](int run, const QString &, QString *) {
        saved << run;
        return true;
    };
    AutoTimer t(h);
    timer = &t;
    TimerPlan p;
    p.target = TimerTarget::Impulse;
    p.intervalSeconds = 1;
    p.count = 2;
    p.folder = AutoTimer::folderFor(dir.path(), p.target);
    QString error;
    CHECK(t.start(p, &error));
    CHECK(started == 1);  // the first one at once
    CHECK(t.state() == AutoTimer::State::Measuring);
    waitStopped(t, 5000);
    CHECK(started == 2);
    CHECK((saved == QList<int>{1, 2}));
    CHECK(!t.isRunning());
}

void impulseStopped()
{
    QTemporaryDir dir;
    AutoTimer *timer = nullptr;
    AutoTimer::Hooks h;
    h.startImpulse = [&](QString *) {
        QTimer::singleShot(100, [&] { timer->impulseEnded(false); });
        return true;
    };
    h.saveImpulse = [&](int, const QString &, QString *) {
        CHECK(false);  // nothing to save
        return true;
    };
    AutoTimer t(h);
    timer = &t;
    TimerPlan p;
    p.target = TimerTarget::Impulse;
    p.intervalSeconds = 1;
    p.count = 3;
    p.folder = AutoTimer::folderFor(dir.path(), p.target);
    QString error;
    CHECK(t.start(p, &error));
    waitStopped(t, 3000);
    CHECK(!t.isRunning());
    CHECK(t.done() == 0);
}

void soundLevelLog()
{
    int starts = 0, stops = 0;
    QElapsedTimer clock;
    qint64 startedAt = -1, stoppedAt = -1;
    AutoTimer::Hooks h;
    h.startLog = [&](QString *) {
        ++starts;
        startedAt = clock.elapsed();
        return true;
    };
    h.stopLog = [&] {
        ++stops;
        stoppedAt = clock.elapsed();
    };
    AutoTimer t(h);
    TimerPlan p;
    p.target = TimerTarget::SoundLevel;
    const QDateTime now = QDateTime::currentDateTime();
    p.logStart = now.addMSecs(700);
    p.logEnd = now.addMSecs(1700);
    QString error;
    clock.start();
    CHECK(t.start(p, &error));
    CHECK(t.state() == AutoTimer::State::Waiting);
    waitStopped(t, 4000);
    CHECK(starts == 1);
    CHECK(stops == 1);
    CHECK_NEAR(startedAt, 700, 350);
    CHECK_NEAR(stoppedAt, 1700, 350);

    // Stopping by hand while logging stops the log; a start in the past starts at once.
    starts = stops = 0;
    p.logStart = QDateTime::currentDateTime().addSecs(-60);
    p.logEnd = QDateTime::currentDateTime().addSecs(60);
    CHECK(t.start(p, &error));
    CHECK(starts == 1);
    CHECK(t.state() == AutoTimer::State::Logging);
    t.stop();
    CHECK(stops == 1);
    CHECK(!t.isRunning());

    // Wrong times are refused.
    p.logEnd = p.logStart.addSecs(-1);
    CHECK(!t.start(p, &error));
    CHECK(!error.isEmpty());
}

void refused()
{
    AutoTimer t(AutoTimer::Hooks{});
    TimerPlan p;
    p.target = TimerTarget::Transfer;
    p.count = 0;
    QString error;
    CHECK(!t.start(p, &error));
    CHECK(!t.isRunning());
    CHECK(AutoTimer::durationText(65) == QStringLiteral("1:05"));
    CHECK(AutoTimer::durationText(3725) == QStringLiteral("1:02:05"));
}

}  // namespace

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    captures();
    captureFails();
    impulse();
    impulseStopped();
    soundLevelLog();
    refused();
    return testResult("test_autotimer");
}
