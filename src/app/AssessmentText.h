// SPDX-License-Identifier: GPL-3.0-only
// AudioProbe - the findings of an assessment in words: what the numbers say
// about the measurement and the space, and what to do about it. Shown in the
// report and next to the impulse response's table.
#pragma once

#include "analysis/Assessment.h"
#include "analysis/LevelAdvisor.h"
#include "dsp/Averager.h"

#include <QCoreApplication>
#include <QList>
#include <QString>
#include <QStringList>

namespace ap::app {

struct Finding {
    enum Kind { Heading, Good, Note, Problem, Info };
    Kind kind = Info;
    QString text;
};

class AssessmentText {
    Q_DECLARE_TR_FUNCTIONS(AssessmentText)
public:
    static QList<Finding> transfer(const analysis::TransferAssessment &a);
    static QList<Finding> room(const analysis::RoomAssessment &a);

    struct SplReadings {
        QString name;
        bool overload = false;
        bool calibrated = false;
        double seconds = 0;  // measuring time
        double laeq = NAN, lceq = NAN, lcpeak = NAN;
    };
    static QList<Finding> spl(const SplReadings &r);

    // Spectrum (RTA). What the generator plays decides what is judged.
    enum class Playing { Nothing, PinkNoise, WhiteNoise, Sine };
    static Finding spectrumPlaying(Playing playing);
    static QList<Finding> noiseResponse(const analysis::NoiseResponseAssessment &a, bool white);
    // With the generator stopped: the background noise (or what else sounds).
    // nr: -1 = not known (not calibrated); lcMinusLa: NaN = not known.
    static QList<Finding> stoppedSound(int nr, double lcMinusLa, const std::vector<analysis::TonalComponent> &tones,
                                       bool calibrated);
    static QList<Finding> spread(const analysis::SpreadAssessment &s, int mics);
    // Input level of a measurement mic (the gain advice of the moment).
    static QList<Finding> inputLevel(const QString &name, analysis::LevelAdvisor::Advice advice, double playingDb,
                                     double backgroundDb);

    // Which time the values come from: the averaging of a spectrum or transfer
    // function (hopSeconds: between frames; windowSeconds: one frame).
    static Finding averagingPeriod(dsp::AverageMode mode, double amount, std::size_t frames, double hopSeconds,
                                   double windowSeconds);
    static Finding splPeriod(double seconds);
    static Finding impulsePeriod();
    static QString duration(double seconds);

    // "[Good] ..." lines for the report, and HTML for the screen.
    static QStringList lines(const QList<Finding> &findings);
    static QString html(const QList<Finding> &findings);
    static QString title();    // "Assessment from the measured values"
    static QString caveat();   // judged by rules: a guide
    static QString hz(double hz);
};

}  // namespace ap::app
