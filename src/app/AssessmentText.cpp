// SPDX-License-Identifier: GPL-3.0-only
#include "app/AssessmentText.h"

#include "app/Theme.h"

#include <cmath>

namespace ap::app {

namespace {
QString pct(double v) { return QString::number(std::lround(v * 100.0)); }
QString db1(double v) { return QString::number(v, 'f', 1); }
QString signedDb(double v) { return (v > 0 ? QStringLiteral("+") : QString()) + QString::number(v, 'f', 1); }
}  // namespace

QString AssessmentText::hz(double f)
{
    if (f >= 1000.0) {
        QString s = QString::number(f / 1000.0, 'f', f >= 10000.0 ? 0 : 1);
        if (s.endsWith(QStringLiteral(".0")))
            s.chop(2);
        return s + QStringLiteral(" kHz");
    }
    return QString::number(std::lround(f)) + QStringLiteral(" Hz");
}

QString AssessmentText::title() { return tr("Assessment from the measured values"); }

QString AssessmentText::caveat()
{
    return tr("Judged by fixed rules from the numbers: a guide, not a verdict. The values hold for this mic position; "
              "confirm with the graphs, your ears and measurements at other positions.");
}

// ------------------------------------------------------------- transfer

QList<Finding> AssessmentText::transfer(const analysis::TransferAssessment &a)
{
    QList<Finding> out;
    if (!std::isfinite(a.coherence)) {
        out << Finding{Finding::Info, tr("Not enough measured data to assess.")};
        return out;
    }
    // How reliable the measurement is, and what the conditions were.
    const QString better = tr("To raise it: make the test signal louder (at least 20 dB above the background noise), "
                              "choose a longer averaging, or move the mic closer to the loudspeaker.");
    if (a.coherence >= 0.9)
        out << Finding{Finding::Good, tr("Coherence (how much of the measured sound the reference explains): %1 % "
                                         "(median, 100 Hz–10 kHz). Enough: little background noise and few "
                                         "reflections at this position. The result can be trusted.")
                                          .arg(pct(a.coherence))};
    else if (a.coherence >= 0.8)
        out << Finding{Finding::Good, tr("Coherence (how much of the measured sound the reference explains): %1 % "
                                         "(median, 100 Hz–10 kHz). Good: the result can be read.")
                                          .arg(pct(a.coherence))};
    else if (a.coherence >= 0.6)
        out << Finding{Finding::Note, tr("Coherence (how much of the measured sound the reference explains): %1 % "
                                         "(median, 100 Hz–10 kHz). A little low: background noise or reflections "
                                         "reach the mic. The shape of the lines can be read, but do not trust small "
                                         "details. %2")
                                          .arg(pct(a.coherence), better)};
    else
        out << Finding{Finding::Problem, tr("Coherence (how much of the measured sound the reference explains): %1 % "
                                            "(median, 100 Hz–10 kHz). Low: background noise or reflections are strong "
                                            "compared with the test signal. Measure again before reading the result. %2")
                                             .arg(pct(a.coherence), better)};
    if (std::isfinite(a.coherenceLow) && std::isfinite(a.coherenceHigh)) {
        if (a.coherenceHigh < a.coherenceLow - 0.15)
            out << Finding{Finding::Info,
                           tr("The coherence falls at high frequencies (100 Hz–1 kHz: %1 %, 2–10 kHz: %2 %). The test "
                              "signal is weak there compared with the noise, or the mic is far from the loudspeaker "
                              "(more reflections, and the air absorbs high frequencies over a distance). Raise the "
                              "signal level, or move the mic closer.")
                               .arg(pct(a.coherenceLow), pct(a.coherenceHigh))};
        else if (a.coherenceLow < a.coherenceHigh - 0.15)
            out << Finding{Finding::Info,
                           tr("The coherence falls at low frequencies (100 Hz–1 kHz: %1 %, 2–10 kHz: %2 %). Background "
                              "noise (air conditioning, traffic) is mostly low, and the space's resonances are strongest "
                              "there. A larger FFT size and a longer averaging help.")
                               .arg(pct(a.coherenceLow), pct(a.coherenceHigh))};
    }
    if (a.usableLowHz > 0)
        out << Finding{Finding::Info, tr("Reliable range (coherence 50 % or more): %1 – %2. The values outside it are "
                                         "drawn faint: do not read them.")
                                          .arg(hz(a.usableLowHz), hz(a.usableHighHz))};

    // Delay.
    if (!a.delayJudged) {
        if (a.usableHighHz < 8000.0)
            out << Finding{Finding::Note, tr("Delay: cannot be judged. It is read from the phase at high frequencies "
                                             "(from 4 kHz), and those are not reliable here. Raise the coherence there "
                                             "first (louder signal, mic closer), then press Find delay again.")};
        else
            out << Finding{Finding::Note, tr("Delay: cannot be judged. The phase at high frequencies is irregular "
                                             "(reflections or noise). Move the mic closer to the loudspeaker.")};
    } else if (a.delayAligned) {
        out << Finding{Finding::Good, tr("Delay: matched. The phase at %1 – %2 is nearly flat (it changes %3° over "
                                         "that range).")
                                          .arg(hz(a.fitLowHz), hz(a.fitHighHz))
                                          .arg(std::lround(a.phaseChangeDeg))};
    } else {
        const QString crossover = tr("If a crossover of the loudspeaker lies in this range, the phase slopes even "
                                     "with a matched delay.");
        if (a.residualDelayMs > 0)
            out << Finding{Finding::Problem,
                           tr("Delay: the measured sound arrives about %1 ms later than the delay set (the phase falls "
                              "to the right: %2° over %3 – %4). The delay is set too short. Turn on Auto, or press "
                              "Find delay. %5")
                               .arg(QString::number(a.residualDelayMs, 'f', 2))
                               .arg(std::lround(a.phaseChangeDeg))
                               .arg(hz(a.fitLowHz), hz(a.fitHighHz), crossover)};
        else
            out << Finding{Finding::Problem,
                           tr("Delay: the measured sound arrives about %1 ms earlier than the delay set (the phase "
                              "rises to the right: +%2° over %3 – %4). The delay is set too long. Turn on Auto, or "
                              "press Find delay. %5")
                               .arg(QString::number(-a.residualDelayMs, 'f', 2))
                               .arg(std::lround(a.phaseChangeDeg))
                               .arg(hz(a.fitLowHz), hz(a.fitHighHz), crossover)};
    }
    if (a.polarityDoubt)
        out << Finding{Finding::Note, tr("Polarity: the phase at high frequencies is near ±180° (mean %1°). The "
                                         "polarity may be inverted somewhere in the chain (a cable, a processor "
                                         "setting). Some loudspeakers invert a unit by design: check its data.")
                                          .arg(std::lround(a.meanPhaseDeg))};

    // Magnitude.
    if (std::isfinite(a.maxDeviationDb)) {
        const double worst = std::max(std::abs(a.maxDeviationDb), std::abs(a.minDeviationDb));
        const QString range = tr("Within %1 – %2 it stays within %3 / %4 dB of the middle (median of 500 Hz–4 kHz, "
                                 "1/3 octave bands).")
                                  .arg(hz(a.rangeLowHz), hz(a.rangeHighHz), signedDb(a.maxDeviationDb),
                                       signedDb(a.minDeviationDb));
        if (worst <= 3.0)
            out << Finding{Finding::Good, tr("Magnitude: very even. %1").arg(range)};
        else if (worst <= 6.0)
            out << Finding{Finding::Good, tr("Magnitude: fairly even. %1").arg(range)};
        else
            out << Finding{Finding::Note, tr("Magnitude: uneven. %1 See the peaks and dips below.").arg(range)};
    }
    for (const auto &f : a.peaks) {
        if (f.hz < 300.0)
            out << Finding{Finding::Note,
                           tr("Peak at %1: %2 dB (coherence %3 %). The value is reliable, but below 300 Hz peaks often "
                              "come from the space (its resonances, a near wall or floor): check at other positions "
                              "before cutting it with an equalizer.")
                               .arg(hz(f.hz), signedDb(f.deviationDb), pct(f.coherence))};
        else
            out << Finding{Finding::Note, tr("Peak at %1: %2 dB (coherence %3 %). The value is reliable: a candidate for "
                                             "cutting with an equalizer.")
                                              .arg(hz(f.hz), signedDb(f.deviationDb), pct(f.coherence))};
    }
    for (const auto &f : a.dips) {
        if (f.lowCoherence)
            out << Finding{Finding::Note,
                           tr("Dip at %1: %2 dB, and the coherence falls there too (%3 %). Most likely sound cancelled "
                              "by a reflection (floor, wall) or by another loudspeaker. Boosting it with an equalizer "
                              "does not fill it and only uses up headroom. Move the mic by 0.5–1 m: if the dip moves or "
                              "changes, it comes from the position; change the loudspeaker's aim or position instead.")
                               .arg(hz(f.hz), signedDb(f.deviationDb), pct(f.coherence))};
        else
            out << Finding{Finding::Note,
                           tr("Dip at %1: %2 dB (coherence %3 %). It may be the loudspeaker itself or a wide "
                              "cancellation. Measure at another position before boosting it; boost gently if it stays.")
                               .arg(hz(f.hz), signedDb(f.deviationDb), pct(f.coherence))};
    }
    return out;
}

// ----------------------------------------------------------------- room

QList<Finding> AssessmentText::room(const analysis::RoomAssessment &a)
{
    using R = analysis::RoomAssessment;
    QList<Finding> out;
    // The measurement itself.
    const QString dr = QString::number(std::lround(a.dynamicRangeDb));
    if (a.dynamicRangeDb >= 45.0)
        out << Finding{Finding::Good, tr("Measurement: the decay is %1 dB above the background noise: enough for T30 "
                                         "(45 dB needed).")
                                          .arg(dr)};
    else if (a.dynamicRangeDb >= 35.0)
        out << Finding{Finding::Note, tr("Measurement: the decay is %1 dB above the background noise: enough for T20, "
                                         "not for T30 (45 dB needed). For T30, measure with a louder signal or a longer "
                                         "sweep, or when the space is quieter.")
                                          .arg(dr)};
    else if (a.dynamicRangeDb >= 20.0)
        out << Finding{Finding::Problem, tr("Measurement: the decay is only %1 dB above the background noise: only EDT "
                                            "can be trusted (T20 needs 35 dB). Measure again with a louder signal, a "
                                            "longer sweep, or when the space is quieter.")
                                             .arg(dr)};
    else
        out << Finding{Finding::Problem, tr("Measurement: the decay is only %1 dB above the background noise: too little "
                                            "for any reverberation time. Measure again with a louder signal, a longer "
                                            "sweep, or when the space is quieter.")
                                             .arg(dr)};
    if (a.unreliableValues > 0)
        out << Finding{Finding::Info, tr("%n value(s) in parentheses in the table are not reliable (too little decay "
                                         "above the noise, or a decay that is not straight): do not use them.",
                                         nullptr, a.unreliableValues)};
    if (a.filterLimitedBands > 0)
        out << Finding{Finding::Info, tr("In %n low band(s), the reverberation is shorter than twice the band filter's "
                                         "own ringing: the true value is that short or shorter.",
                                         nullptr, a.filterLimitedBands)};

    // Reverberation and the character of the space.
    if (a.rtSeconds > 0) {
        QString from;
        switch (a.rtFrom) {
        case R::RtFrom::MidT30: from = tr("mean of T30 at 500 Hz and 1 kHz"); break;
        case R::RtFrom::MidT20: from = tr("mean of T20 at 500 Hz and 1 kHz"); break;
        case R::RtFrom::BroadT30: from = tr("T30, all frequencies"); break;
        case R::RtFrom::BroadT20: from = tr("T20, all frequencies"); break;
        case R::RtFrom::None: break;
        }
        QString what;
        switch (a.rtClass) {
        case R::RtClass::Dry:
            what = tr("A dry space with little reverberation (like a meeting room, a studio or a room with much "
                      "absorption). Speech is very clear; music sounds dry. Sound reinforcement is easy: the "
                      "reverberation hardly blurs the sound.");
            break;
        case R::RtClass::Short:
            what = tr("Somewhat short reverberation (like a classroom, a lecture hall or a small theatre). Good for "
                      "speech; music sounds rather dry.");
            break;
        case R::RtClass::Medium:
            what = tr("Medium reverberation (like a multi-purpose hall or a theatre): a balance between speech and "
                      "music. For speech, aim the loudspeakers at the audience and keep sound off the walls and the "
                      "ceiling.");
            break;
        case R::RtClass::Long:
            what = tr("Long reverberation (like a concert hall). Rich for music; speech becomes less clear. Aim the "
                      "loudspeakers at the audience, and keep the level no higher than needed.");
            break;
        case R::RtClass::VeryLong:
            what = tr("Very long reverberation (like a large church or a sports hall). Speech is hard to understand: "
                      "use directional loudspeakers close to the listeners, aimed away from walls and ceiling. "
                      "Absorption added to the space helps most.");
            break;
        case R::RtClass::None: break;
        }
        out << Finding{Finding::Info, tr("Reverberation time: %1 s (%2). %3 These values are for the space as measured; "
                                         "an audience absorbs sound and shortens it.")
                                          .arg(QString::number(a.rtSeconds, 'f', 2), from, what)};
    }
    if (std::isfinite(a.bassRatio)) {
        const QString br = QString::number(a.bassRatio, 'f', 2);
        if (a.bassRatio > 1.3)
            out << Finding{Finding::Note,
                           tr("Bass ratio %1: the low frequencies ring much longer than the middle (longest: %2 s at "
                              "%3). Low sound builds up and can sound boomy: keep the low frequencies of the loudspeakers "
                              "(and the subwoofer level) modest, and do not boost them with an equalizer. Absorbers for "
                              "low frequencies help.")
                               .arg(br, QString::number(a.lowT, 'f', 2), hz(a.lowTHz))};
        else if (a.bassRatio >= 0.9)
            out << Finding{Finding::Good, tr("Bass ratio %1: low and middle frequencies ring about equally (a normal "
                                             "balance).")
                                              .arg(br)};
        else
            out << Finding{Finding::Info, tr("Bass ratio %1: the low frequencies ring shorter than the middle. Music may "
                                             "sound thin (little warmth); speech is not affected.")
                                              .arg(br)};
    }
    if (a.broadbandBentByLows)
        out << Finding{Finding::Info, tr("The decay curve for all frequencies bends (T30 is %1 % longer than T20) "
                                         "because the low frequencies ring longer (%2 s at %3), not because of the "
                                         "shape of the space. Look at the bands one by one.")
                                          .arg(std::lround(a.broadbandCurvaturePercent))
                                          .arg(QString::number(a.lowT, 'f', 2), hz(a.lowTHz))};
    if (std::isfinite(a.curvaturePercent) && a.curvaturePercent > 10.0)
        out << Finding{Finding::Note, tr("The decay at %1 is not straight (T30 is %2 % longer than T20). Parts of the "
                                         "space may ring differently (a stage house, a coupled room), or the mic gets "
                                         "strong direct sound. The reverberation time is less certain.")
                                          .arg(hz(a.curvatureHz))
                                          .arg(std::lround(a.curvaturePercent))};
    if (std::isfinite(a.edtRatio) && a.edtRatio < 0.75)
        out << Finding{Finding::Info, tr("EDT is clearly shorter than T30 (ratio %1): strong direct and early sound at "
                                         "this position, the mic is close to the loudspeaker. Listeners farther away "
                                         "hear more reverberation: measure at audience positions too.")
                                          .arg(QString::number(a.edtRatio, 'f', 2))};
    if (std::isfinite(a.drrDb)) {
        if (a.drrDb >= 0)
            out << Finding{Finding::Info, tr("Direct-to-reverberant ratio %1 dB: the direct sound is louder than the "
                                             "reverberation here (inside the critical distance).")
                                              .arg(signedDb(a.drrDb))};
        else
            out << Finding{Finding::Note, tr("Direct-to-reverberant ratio %1 dB: the reverberation is louder than the "
                                             "direct sound here (outside the critical distance). How clear speech stays "
                                             "depends on how fast the reverberation decays (see STI and D50). If it is "
                                             "not clear enough, bring a loudspeaker closer to this area (for example a "
                                             "delay loudspeaker) or aim one here.")
                                              .arg(signedDb(a.drrDb))};
    }
    if (a.stiClass != R::StiClass::None) {
        QString cls;
        Finding::Kind kind = Finding::Good;
        switch (a.stiClass) {
        case R::StiClass::Excellent: cls = tr("excellent"); break;
        case R::StiClass::Good: cls = tr("good"); break;
        case R::StiClass::Fair: cls = tr("fair"); kind = Finding::Note; break;
        case R::StiClass::Poor: cls = tr("poor"); kind = Finding::Problem; break;
        case R::StiClass::Bad: cls = tr("bad"); kind = Finding::Problem; break;
        case R::StiClass::None: break;
        }
        out << Finding{kind, tr("STI %1: %2 speech intelligibility, from the reverberation alone. Background noise is "
                                "not included: with noise, the real value is lower.")
                                 .arg(QString::number(a.sti, 'f', 2), cls)};
    }
    if (std::isfinite(a.d50)) {
        if (a.d50 >= 0.5)
            out << Finding{Finding::Good, tr("D50 %1 %: more than half of the sound energy arrives within 50 ms: good "
                                             "for speech.")
                                              .arg(pct(a.d50))};
        else
            out << Finding{Finding::Note, tr("D50 %1 %: less than half of the sound energy arrives within 50 ms: speech "
                                             "is less clear.")
                                              .arg(pct(a.d50))};
    }
    return out;
}

// ------------------------------------------------------------------ SPL

QList<Finding> AssessmentText::spl(const SplReadings &r)
{
    QList<Finding> out;
    out << Finding{Finding::Heading, r.name};
    if (r.overload)
        out << Finding{Finding::Problem, tr("The input overloaded during the measurement: the readings are not correct. "
                                            "Lower the input gain, calibrate again and measure again.")};
    if (!r.calibrated) {
        out << Finding{Finding::Info, tr("Not calibrated: the values are dBFS (level in the computer), not sound "
                                         "pressure. Calibrate with SPL calibration to read dB SPL.")};
        return out;
    }
    if (std::isfinite(r.laeq) && std::isfinite(r.lceq)) {
        const double d = r.lceq - r.laeq;
        if (d > 10.0)
            out << Finding{Finding::Note, tr("LCeq − LAeq = %1 dB: much low-frequency sound (over 10 dB, the low "
                                             "frequencies dominate). Look at the band levels; the A-weighted value "
                                             "understates how loud the bass is.")
                                              .arg(db1(d))};
        else
            out << Finding{Finding::Info, tr("LCeq − LAeq = %1 dB: the low frequencies do not dominate.").arg(db1(d))};
    }
    if (std::isfinite(r.laeq) && r.laeq >= 100.0)
        out << Finding{Finding::Note, tr("LAeq %1 dB: louder than the international guide for safe listening at venues "
                                         "(100 dB LAeq over 15 minutes). Offer hearing protection, or lower the level.")
                                          .arg(db1(r.laeq))};
    if (std::isfinite(r.lcpeak) && r.lcpeak >= 135.0)
        out << Finding{Finding::Note, tr("LCpeak %1 dB: at or over 135 dB(C), where common workplace noise rules require "
                                         "hearing protection for staff (upper value 137 dB, limit 140 dB).")
                                          .arg(db1(r.lcpeak))};
    return out;
}

// ------------------------------------------------------------- spectrum

Finding AssessmentText::spectrumPlaying(Playing playing)
{
    switch (playing) {
    case Playing::PinkNoise:
        return {Finding::Info, tr("The signal generator plays pink noise: the spectrum shows the response of the "
                                  "loudspeaker and the space (pink noise is flat in 1/3 octave bands).")};
    case Playing::WhiteNoise:
        return {Finding::Info, tr("The signal generator plays white noise: it rises 3 dB per octave by itself; this is "
                                  "taken off before judging the response.")};
    case Playing::Sine:
        return {Finding::Info, tr("The signal generator plays a sine wave: the response is not judged (use pink noise, "
                                  "or the transfer function).")};
    case Playing::Nothing: break;
    }
    return {Finding::Info, tr("The signal generator is stopped: the spectrum shows what sounds in the space now "
                              "(the background noise, or music and voices). The judgement below is for background "
                              "noise; for music or voices it only describes that sound.")};
}

QList<Finding> AssessmentText::noiseResponse(const analysis::NoiseResponseAssessment &a, bool white)
{
    QList<Finding> out;
    if (!std::isfinite(a.referenceDb)) {
        out << Finding{Finding::Info, tr("Not enough bands to judge the response.")};
        return out;
    }
    const double worst = std::max(std::abs(a.maxDeviationDb), std::abs(a.minDeviationDb));
    const QString range = tr("Within %1 – %2 the 1/3 octave bands stay within %3 / %4 dB of the middle (median of "
                             "500 Hz–4 kHz)%5.")
                              .arg(hz(a.rangeLowHz), hz(a.rangeHighHz), signedDb(a.maxDeviationDb),
                                   signedDb(a.minDeviationDb),
                                   white ? tr(", after taking off the white noise's own slope") : QString());
    if (worst <= 3.0)
        out << Finding{Finding::Good, tr("Response: very even. %1").arg(range)};
    else if (worst <= 6.0)
        out << Finding{Finding::Good, tr("Response: fairly even. %1").arg(range)};
    else
        out << Finding{Finding::Note, tr("Response: uneven. %1").arg(range)};
    // Where it falls by 6 dB.
    QString low = a.low6AtEdge ? tr("down to %1 (the lowest band assessed)").arg(hz(a.low6Hz))
                               : tr("down to %1").arg(hz(a.low6Hz));
    QString high = a.high6AtEdge ? tr("up to %1 (the highest band assessed)").arg(hz(a.high6Hz))
                                 : tr("up to %1").arg(hz(a.high6Hz));
    if (a.low6AtEdge && a.high6AtEdge)
        out << Finding{Finding::Good, tr("Range within 6 dB of the middle: the whole range assessed (%1 – %2).")
                                          .arg(hz(a.low6Hz), hz(a.high6Hz))};
    else
    out << Finding{Finding::Info, tr("Range within 6 dB of the middle: %1 and %2. Below and above, the loudspeaker "
                                     "(or the subwoofer) no longer reaches the level of the middle.")
                                      .arg(low, high)};
    for (const auto &f : a.peaks)
        out << Finding{Finding::Note,
                       tr("Peak at %1: %2 dB. Without a reference, the spectrum cannot tell whether it comes from the "
                          "loudspeaker or from the space: check it with the transfer function (and its coherence) "
                          "before cutting it with an equalizer.")
                           .arg(hz(f.hz), signedDb(f.deviationDb))};
    for (const auto &f : a.dips)
        out << Finding{Finding::Note,
                       tr("Dip at %1: %2 dB. Often a cancellation by a reflection or by another loudspeaker, which an "
                          "equalizer cannot fill. Move the mic by 0.5–1 m, and check it with the transfer function "
                          "(a dip where the coherence falls is a cancellation).")
                           .arg(hz(f.hz), signedDb(f.deviationDb))};
    return out;
}

QList<Finding> AssessmentText::stoppedSound(int nr, double lcMinusLa, const std::vector<analysis::TonalComponent> &tones,
                                            bool calibrated)
{
    QList<Finding> out;
    if (!calibrated) {
        out << Finding{Finding::Info, tr("Not calibrated: the levels are dBFS, so the background noise cannot be rated. "
                                         "Calibrate with SPL calibration to get the noise rating.")};
    } else if (nr >= 0) {
        QString what;
        Finding::Kind kind = Finding::Info;
        if (nr <= 20)
            what = tr("Quiet enough even for a concert hall or a recording studio (about NR 15–20).");
        else if (nr <= 25)
            what = tr("Quiet enough for a theatre (about NR 20–25); a little noisy for a concert hall or a studio.");
        else if (nr <= 30)
            what = tr("Quiet enough for a lecture hall or a classroom (about NR 25–30); too noisy for a theatre or a "
                      "concert hall.");
        else if (nr <= 35)
            what = tr("About right for a meeting room or an office (about NR 30–35); too noisy for a hall.");
        else {
            what = tr("Noisy for any room for listening or speech. Look for the source (air conditioning, machines, "
                      "traffic) and quiet it, or plan a higher sound level.");
            kind = Finding::Note;
        }
        out << Finding{kind, tr("Noise rating NR %1 (if this was the background noise, from the unweighted octave "
                                "bands 63 Hz–8 kHz). %2")
                                 .arg(nr)
                                 .arg(what)};
    }
    if (calibrated && std::isfinite(lcMinusLa)) {
        if (lcMinusLa > 10.0)
            out << Finding{Finding::Note, tr("C-weighted minus A-weighted level: %1 dB. Much low-frequency sound "
                                             "(air conditioning, machines, traffic, or bass in music); the A-weighted "
                                             "value understates it.")
                                              .arg(db1(lcMinusLa))};
        else
            out << Finding{Finding::Info, tr("C-weighted minus A-weighted level: %1 dB: the low frequencies do not "
                                             "dominate.")
                                              .arg(db1(lcMinusLa))};
    }
    if (tones.empty()) {
        out << Finding{Finding::Good, tr("No tonal components stand out (no 1/3 octave band is clearly above both "
                                         "neighbours).")};
    } else {
        for (const auto &t : tones) {
            if (t.mains)
                out << Finding{Finding::Note,
                               tr("Tone at %1 (%2 dB above the neighbouring bands): a multiple of the mains frequency, "
                                  "most likely hum. Check the grounding and the cables (balanced connections, a ground "
                                  "loop), dimmers and power supplies.")
                                   .arg(hz(t.hz), db1(t.prominenceDb))};
            else
                out << Finding{Finding::Note,
                               tr("Tone at %1 (%2 dB above the neighbouring bands). If nothing is playing: a machine, "
                                  "fan or air conditioning. With a microphone open on the system: it may be the start "
                                  "of feedback; lower that frequency or the gain. In music: a held note.")
                                   .arg(hz(t.hz), db1(t.prominenceDb))};
        }
    }
    return out;
}

QList<Finding> AssessmentText::spread(const analysis::SpreadAssessment &s, int mics)
{
    QList<Finding> out;
    if (!std::isfinite(s.shapeMedianDb))
        return out;
    out << Finding{Finding::Info, tr("%1 mics (seats): their overall levels differ by %2 dB.")
                                      .arg(mics)
                                      .arg(db1(s.levelSpreadDb))};
    if (s.shapeMedianDb <= 3.0)
        out << Finding{Finding::Good, tr("With the overall level taken off, the 1/3 octave bands of 125 Hz–8 kHz differ "
                                         "by %1 dB (median); the most at %2 (%3 dB). The tonal balance is much the same "
                                         "at these seats.")
                                          .arg(db1(s.shapeMedianDb), hz(s.shapeMaxHz), db1(s.shapeMaxDb))};
    else
        out << Finding{Finding::Note, tr("With the overall level taken off, the 1/3 octave bands of 125 Hz–8 kHz differ "
                                         "by %1 dB (median); the most at %2 (%3 dB). The sound differs between these "
                                         "seats: an equalizer cannot fix it for all of them. Check the aim and coverage "
                                         "of the loudspeakers (or add fill loudspeakers).")
                                          .arg(db1(s.shapeMedianDb), hz(s.shapeMaxHz), db1(s.shapeMaxDb))};
    return out;
}

QList<Finding> AssessmentText::inputLevel(const QString &name, analysis::LevelAdvisor::Advice advice, double playingDb,
                                          double backgroundDb)
{
    using A = analysis::LevelAdvisor::Advice;
    QList<Finding> out;
    switch (advice) {
    case A::None:
        out << Finding{Finding::Good, tr("%1: the input level is fine (no clipping, well above the background noise as "
                                         "far as known).")
                                          .arg(name)};
        break;
    case A::NearClip:
        out << Finding{Finding::Problem, tr("%1: the input is close to clipping (peaks above −3 dBFS). Lower the gain of "
                                            "the mic preamp, and calibrate again if it was calibrated.")
                                             .arg(name)};
        break;
    case A::TooLow:
        out << Finding{Finding::Note, tr("%1: the input is low while the generator plays (%2 dBFS). Raise the gain of the "
                                         "mic preamp or the output level.")
                                          .arg(name, db1(playingDb))};
        break;
    case A::Buried:
        out << Finding{Finding::Note, tr("%1: the test signal is only %2 dB above the background noise (20 dB or more "
                                         "is needed). Raise the output level.")
                                          .arg(name, db1(playingDb - backgroundDb))};
        break;
    case A::GainChanged:
        out << Finding{Finding::Problem, tr("%1: the background noise level moved as if the gain had been turned: the SPL "
                                            "calibration may no longer hold. Calibrate again.")
                                             .arg(name)};
        break;
    }
    return out;
}

QString AssessmentText::duration(double s)
{
    if (s < 1.0)
        return tr("%1 s").arg(QString::number(s, 'f', 2));
    if (s < 120.0)
        return tr("%1 s").arg(QString::number(s, 'f', s < 10.0 ? 1 : 0));
    if (s < 7200.0)
        return tr("%1 min").arg(QString::number(s / 60.0, 'f', 0));
    return tr("%1 h %2 min").arg(static_cast<int>(s / 3600.0)).arg(static_cast<int>(std::fmod(s, 3600.0) / 60.0));
}

Finding AssessmentText::averagingPeriod(dsp::AverageMode mode, double amount, std::size_t frames, double hop,
                                        double window)
{
    switch (mode) {
    case dsp::AverageMode::None:
        return {Finding::Info, tr("Time of the values: the last single frame (%1) at the moment of the report (no "
                                  "averaging).")
                                   .arg(duration(window))};
    case dsp::AverageMode::Exponential:
        return {Finding::Info, tr("Time of the values: the moment of the report, averaged over the time just before it "
                                  "(exponential averaging with a time constant of %1: mostly the last %2; older sound "
                                  "has almost no weight).")
                                   .arg(duration(amount), duration(3.0 * amount))};
    case dsp::AverageMode::Fixed: {
        const double n = std::min<double>(amount, static_cast<double>(frames));
        return {Finding::Info, tr("Time of the values: the mean of the last %1 frames before the report (about %2).")
                                   .arg(static_cast<int>(n))
                                   .arg(duration(std::max(0.0, n - 1.0) * hop + window))};
    }
    case dsp::AverageMode::Infinite:
        return {Finding::Info, tr("Time of the values: the mean of everything since the measurement started, the "
                                  "average was reset or a setting changed: %1 frames (about %2).")
                                   .arg(frames)
                                   .arg(duration(static_cast<double>(frames) * hop))};
    }
    return {};
}

Finding AssessmentText::splPeriod(double seconds)
{
    return {Finding::Info, tr("Time of the values: Leq, maximum, minimum and peak cover the whole time since ▶ Measure "
                              "or Reset (%1). Fast, Slow and the band levels are the values at the moment of the "
                              "report.")
                               .arg(duration(seconds))};
}

Finding AssessmentText::impulsePeriod()
{
    return {Finding::Info, tr("Time of the values: the last impulse response measurement (one sweep or noise "
                              "recording), or the WAV file opened.")};
}

// --------------------------------------------------------------- output

QStringList AssessmentText::lines(const QList<Finding> &findings)
{
    QStringList out;
    for (const Finding &f : findings) {
        switch (f.kind) {
        case Finding::Heading: out << f.text; break;
        case Finding::Good: out << tr("[Good] %1").arg(f.text); break;
        case Finding::Note: out << tr("[Check] %1").arg(f.text); break;
        case Finding::Problem: out << tr("[Problem] %1").arg(f.text); break;
        case Finding::Info: out << tr("[Info] %1").arg(f.text); break;
        }
    }
    return out;
}

QString AssessmentText::html(const QList<Finding> &findings)
{
    QString s;
    for (const Finding &f : findings) {
        QColor c = theme::color::text;
        QString tag;
        switch (f.kind) {
        case Finding::Heading:
            s += QStringLiteral("<p><b>%1</b></p>").arg(f.text.toHtmlEscaped());
            continue;
        case Finding::Good: c = theme::color::accent; tag = tr("Good"); break;
        case Finding::Note: c = theme::color::warning; tag = tr("Check"); break;
        case Finding::Problem: c = theme::color::error; tag = tr("Problem"); break;
        case Finding::Info: c = theme::color::info; tag = tr("Info"); break;
        }
        s += QStringLiteral("<p style=\"margin:0 0 6px 0\"><span style=\"color:%1\"><b>%2</b></span>&nbsp; %3</p>")
                 .arg(c.name(), tag.toHtmlEscaped(), f.text.toHtmlEscaped());
    }
    return s;
}

}  // namespace ap::app
