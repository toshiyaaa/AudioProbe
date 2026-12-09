// SPDX-License-Identifier: GPL-3.0-only
#include "app/HelpTexts.h"

#include <QCoreApplication>

namespace ap::app {
HelpContent helpContent(HelpTopic topic)
{
    switch (topic) {
    case HelpTopic::ModeSpectrum:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Spectrum: what it is"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A spectrum shows which frequencies are in the sound and how loud eac"
        "h one is. Low sounds (bass, the hum of a room) are on the left, high sounds (cymbals, the "
        "'s' of a voice) on the right. It looks at one input at a time; it does not compare it with"
        " anything.<br><br><b>When to use it</b><br>• Look at the sound of music, a voice or a nois"
        "e.<br>• Find feedback (howling) or hum: a single sharp peak that stays.<br>• Check that a "
        "loudspeaker plays all frequencies, using pink noise.<br>• Check background noise in a room"
        " before an event.<br><br><b>How to start</b><br>1. Press <b>▶ Measure</b> at the top right"
        ".<br>2. Speak, play music or press <b>▶ Generate</b> in the signal generator.<br>3. Read t"
        "he graph. Point at it with the mouse to read the values.<br><br><b>Spectrum or transfer fu"
        "nction?</b><br>The spectrum shows the sound itself, so it changes with every piece of musi"
        "c. To see what the loudspeaker and the room do to the sound, use the <b>Transfer function<"
        "/b>.")};
    case HelpTopic::ModeTransfer:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Transfer function: what it is"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A transfer function compares two signals: the signal sent into the s"
        "ound system (the <b>reference signal</b>) and the sound picked up by the <b>measurement mi"
        "c</b>. The difference between them is what the mixer, amplifier, loudspeaker and room do t"
        "o the sound. Because it is a comparison, the result does not depend on what is played: mus"
        "ic works as well as noise.<br><br><b>What you get</b><br>• <b>Magnitude</b>: which frequen"
        "cies come out louder or softer.<br>• <b>Phase</b>: which frequencies come out earlier or l"
        "ater.<br>• <b>Coherence</b>: how much you can trust the two above.<br><br><b>Connections</"
        "b><br>• Send the signal (generator output or the mixer output) to the system.<br>• Bring t"
        "he same signal back into one input: for example a cable from the output of the interface, "
        "or from a mixer output, to an input. In <b>I/O setup</b>, set that input to <b>Reference s"
        "ignal</b>.<br>• Connect the measurement mic to another input and set it to <b>Measurement "
        "mic</b>.<br>• Use inputs of the same audio interface for both, so their clocks are the sam"
        "e.<br><br><b>How to start</b><br>1. Press <b>▶ Measure</b>.<br>2. Press <b>▶ Generate</b> "
        "(pink noise) and raise the level until the sound is clearly above the room noise.<br>3. Th"
        "e <b>Delay</b> is found automatically.<br>4. Check that <b>Coherence</b> is high, then rea"
        "d magnitude and phase.<br>5. Press <b>＋ Capture</b> to keep the result, change something ("
        "EQ, position), and compare.<br><br><b>Common mistakes</b><br>• The reference input is not "
        "connected or set to Not used: nothing is shown.<br>• The mic gain is too low: coherence is"
        " low everywhere.<br>• The reference comes from a different device: the curve drifts slowly"
        ".")};
    case HelpTopic::Inputs:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Inputs: how to read the cards"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>One card for each input in use. The colour of the dot is the colour "
        "of its line in the graphs.<br><br><b>The parts of a card</b><br>• <b>Name</b> and <b>use</"
        "b> (Measurement mic, Reference signal). Both are set in <b>I/O setup</b>.<br>• <b>Level ba"
        "r</b>: how loud the input is right now. Green is fine, yellow is loud, red is close to the"
        " maximum.<br>• <b>White mark</b>: the highest level of the last moment (peak hold).<br>• <"
        "b>Lighter band</b> (−20 to −6 dBFS): the good range for the peaks while measuring.<br>• <b"
        ">Dot on the right</b>: lights red when the input clips (the signal is too large and is cut"
        " off).<br>• <b>Number</b>: the peak level in dBFS. 0 dBFS is the largest value the interfa"
        "ce can record.<br>• <b>Show</b>: shows or hides this input in the graphs.<br><br><b>Good l"
        "evels</b><br>• Aim for peaks in the lighter band (−20 to −6 dBFS) while the signal generat"
        "or plays.<br>• If the red dot lights: turn the input gain down on the interface.<br>• If t"
        "he bar hardly moves: check the cable, the input number, the gain, and phantom power (48 V)"
        " for condenser mics.<br><br><b>Automatic checks (measurement mics)</b><br>AudioProbe watch"
        "es the level of each measurement mic and tells you in the message bar:<br>• <b>Close to cl"
        "ipping</b>: peaks above −3 dBFS. Turn the gain down a little.<br>• <b>Too low</b>: while t"
        "he generator plays, the level stays below −50 dBFS. Turn the gain or the output level up.<"
        "br>• <b>Close to the background noise</b>: the measuring sound is less than 20 dB above th"
        "e noise heard while the generator was stopped. Results become noisy: raise the output leve"
        "l. (Play the generator once with enough level, and stop it once, so both can be heard.)<br"
        ">• <b>Background noise changed suddenly</b> (only for an SPL-calibrated mic): the noise fl"
        "oor moved by more than 6 dB and stayed there, usually because the gain knob was turned. Ca"
        "librate the SPL again.<br>The checks wait 2 seconds after the generator starts or stops.")};
    case HelpTopic::Traces:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Traces: what they are"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A trace is a measurement result that you kept with <b>＋ Capture</b>."
        " Traces are saved automatically and stay after restarting the application.<br><br><b>How t"
        "o use them</b><br>• <b>Compare before and after</b>: capture, change the EQ, and compare t"
        "he live line with the trace.<br>• <b>Compare places</b>: capture at several seats, then sh"
        "ow them together to see how even the sound is.<br>• <b>Compare loudspeakers</b>: capture t"
        "he main and the subwoofer separately to align them.<br><br><b>The parts of a row</b><br>• "
        "<b>Colour dot</b>: its colour in the graphs. Traces are drawn thinner and lighter than the"
        " live measurement.<br>• <b>Name</b>: click it to rename, e.g. \"Seat 12, before EQ\". Good"
        " names save time later.<br>• <b>Show</b>: shows or hides it in the graphs.<br>• <b>Delete<"
        "/b>: removes it for good.<br>• Point at a row to see when it was measured, with which mic,"
        " and its delay.")};
    case HelpTopic::RtaGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How to read the spectrum graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Horizontal axis: frequency (Hz)</b><br>Low on the left (20 Hz), high on the right (20k "
        "= 20,000 Hz). Each labelled step doubles (50 → 100 → 200): equal distances are equal music"
        "al intervals (octaves). Rough guide: 20–60 Hz deep bass, 60–250 Hz bass, 250 Hz–2 kHz midd"
        "le (voice), 2–6 kHz presence, 6–20 kHz brilliance.<br><br><b>Vertical axis: level (dBFS)</"
        "b><br>0 at the top is the largest value the interface can record. Lower numbers are quiete"
        "r. 6 dB is about twice (or half) the signal; 10 dB sounds about twice as loud.<br><br><b>B"
        "ars and lines</b><br>• With 1/1 or 1/3 octave, each bar is one band (like a graphic equali"
        "ser).<br>• With finer resolutions and FFT, a line is drawn.<br>• Each input has its own co"
        "lour; a thick white line is the average of the measurement mics.<br><br><b>What the shape "
        "tells you</b><br>• Pink noise through a good loudspeaker gives roughly level bars.<br>• A "
        "narrow peak that stays: feedback, hum (50/60 Hz and multiples) or a resonance.<br>• Bars t"
        "hat are all low: little signal; check the level on the input card.<br>• Music changes the "
        "shape all the time; use averaging to see the trend.<br><br><b>Reading values</b><br>Point "
        "at the graph with the mouse: the frequency and the level of every input are shown.<br><br>"
        "<b>Zooming in</b><br>• <b>Wheel</b> over the graph: the horizontal axis. <b>Shift + wheel<"
        "/b>: the vertical axis. Over the numbers of an axis: that axis only.<br>• <b>Drag a rectan"
        "gle</b> with the left button: shows just that part.<br>• <b>Drag with the right button</b>"
        ": moves the view.<br>• <b>Double-click</b>: the whole range again.<br>• The icons next to "
        "the graph's title do the same: the magnifiers with <b>− / +</b> and a <b>horizontal arrow<"
        "/b> zoom the horizontal axis, those with a <b>vertical arrow</b> the vertical axis, and th"
        "e <b>magnifier in four corners</b> shows the whole range again. Hold the mouse over an ico"
        "n to see what it does.<br>Zooming only changes the view; the measurement goes on unchanged"
        ".<br><br><b>In a window of its own</b><br>The <b>window icon</b> (a window with an arrow o"
        "ut of it, at the end of the title row) moves this graph into a separate window, to see it "
        "large or on another screen. It keeps measuring there, also while another measurement is sh"
        "own in the main window, and <b>❚❚ Pause</b> freezes it as well. To put it back, close that"
        " window (×), or press <b>Put it back here</b> in its place in the main window.<br>• The ic"
        "on with a <b>wavy line between two bars</b> fits the vertical axis to the lines shown now "
        "(when they go off the top or the bottom). The magnifier in four corners goes back to the w"
        "hole range.")};
    case HelpTopic::RtaResolution:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Resolution"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How finely the frequency range is divided. An <b>octave</b> is a dou"
        "bling of frequency (e.g. 500 → 1000 Hz). \"1/3 octave\" divides each octave into three ban"
        "ds.<br><br><b>Which one to choose</b><br>• <b>1/1 octave</b>: 11 wide bands (16 Hz to 16 k"
        "Hz). A quick overview.<br>• <b>1/3 octave</b>: the standard for sound systems; matches gra"
        "phic equalisers (31 bands, 20 Hz to 20 kHz). Start here.<br>• <b>1/6–1/48 octave</b>: fine"
        "r detail, drawn as a line. Useful for narrow problems such as a single resonance.<br>• <b>"
        "FFT</b>: every frequency the analysis gives, equally spaced. Best for exact frequencies of"
        " single tones and hum.<br><br><b>Note</b><br>Finer is not always better: fine resolutions "
        "move more and are harder to read. The level of a band is the total of all frequencies insi"
        "de it, so wide bands read higher than narrow ones for noise.")};
    case HelpTopic::RtaAverage:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Averaging (spectrum)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Sound, especially music and noise, changes all the time, so the grap"
        "h jumps. Averaging combines the recent results to show a steady picture.<br><br><b>The cho"
        "ices</b><br>• <b>None</b>: each new result as it is. Very lively.<br>• <b>Short (0.25 s) /"
        " Medium (1 s) / Long (4 s)</b>: newer results count more; older ones fade out over about t"
        "hat time. Medium suits most work. (These are not the Fast and Slow of a sound level meter."
        ")<br>• <b>Last 8 / 32 frames</b>: the plain mean of the last results.<br>• <b>Until reset<"
        "/b>: everything since you pressed <b>Restart average</b>. Use it for a careful, quiet meas"
        "urement, e.g. background noise.<br><br><b>Tip</b><br>Use Short to catch short events (a si"
        "ngle drum hit, a feedback burst), Long to see the overall tone of a song.")};
    case HelpTopic::RtaSpectrogramToggle:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Spectrogram"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A second graph under the spectrum that shows its history: how the so"
        "und changed over the last seconds.<br><br><b>When to use it</b><br>• Find feedback that ap"
        "pears for a moment, or a noise that comes and goes.<br>• See which frequencies a voice or "
        "an instrument uses over time.<br><br><b>Settings</b><br>It shows one input at a time; choo"
        "se which one in <b>Details</b> (Spectrogram input). Turn it off to give the spectrum more "
        "room.")};
    case HelpTopic::RtaSpectrogramGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How to read the spectrogram"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Axes</b><br>• <b>Horizontal: frequency</b>, low on the left, high on the right, at the "
        "same places as in the spectrum above, so you can read both together. Zooming the frequenci"
        "es here or in the spectrum moves both.<br>• <b>Vertical: time</b>. The newest moment is th"
        "e bottom line (<b>now</b>); older sound moves up.<br>• <b>Colour: level</b>. Dark = quiet,"
        " then blue, teal, lavender, pink; near white = loudest. The colour scale at the top right "
        "gives the level of each colour (dB SPL for a calibrated input, otherwise dBFS); its range "
        "is the level range of the spectrum.<br><br><b>Typical patterns</b><br>• <b>Vertical line t"
        "hat stays</b>: a steady tone, e.g. hum, a fan, or feedback starting.<br>• <b>Horizontal st"
        "ripe</b>: a short, broadband sound, e.g. a clap or a drum hit.<br>• <b>Vertical lines side"
        " by side at harmonic spacing</b>: a voice or an instrument (a note and its harmonics).<br>"
        "• <b>Bright area across the whole width</b>: noise (pink noise, air conditioning).<br><br>"
        "<b>Tip</b><br>Feedback shows as a vertical line that becomes brighter quickly. Its frequen"
        "cy is the same place in the spectrum right above (point at it to read the value) and cut i"
        "t with an equaliser.<br><br><b>Zooming in</b><br>• <b>Wheel</b> over the graph: the horizo"
        "ntal axis. <b>Shift + wheel</b>: the vertical axis. Over the numbers of an axis: that axis"
        " only.<br>• <b>Drag a rectangle</b> with the left button: shows just that part.<br>• <b>Dr"
        "ag with the right button</b>: moves the view.<br>• <b>Double-click</b>: the whole range ag"
        "ain.<br>• The icons next to the graph's title do the same: the magnifiers with <b>− / +</b"
        "> and a <b>horizontal arrow</b> zoom the horizontal axis, those with a <b>vertical arrow</"
        "b> the vertical axis, and the <b>magnifier in four corners</b> shows the whole range again"
        ". Hold the mouse over an icon to see what it does.<br>Zooming only changes the view; the m"
        "easurement goes on unchanged.<br><br><b>In a window of its own</b><br>The <b>window icon</"
        "b> (a window with an arrow out of it, at the end of the title row) moves this graph into a"
        " separate window, to see it large or on another screen. It keeps measuring there, also whi"
        "le another measurement is shown in the main window, and <b>❚❚ Pause</b> freezes it as well"
        ". To put it back, close that window (×), or press <b>Put it back here</b> in its place in "
        "the main window.")};
    case HelpTopic::RtaWindow:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Window function"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The analysis cuts the sound into short pieces. Cutting abruptly woul"
        "d create false frequencies (\"leakage\"), so each piece is faded in and out first. The sha"
        "pe of this fade is the window.<br><br><b>Which one to choose</b><br>• <b>Hann</b>: the sta"
        "ndard. Use it unless you have a reason not to.<br>• <b>Blackman-Harris</b>: shows a quiet "
        "tone right next to a loud one.<br>• <b>Flat top</b>: reads the exact level of a single ton"
        "e (e.g. a 1 kHz test tone).<br>• <b>Rectangular</b>: no fade. Only for special signals mad"
        "e to fit the analysis exactly.")};
    case HelpTopic::RtaWeighting:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Frequency weighting"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The ear does not hear all frequencies equally: at normal levels, low"
        " and very high frequencies sound quieter than the middle. Weighting adjusts the levels to "
        "match the ear.<br><br><b>The choices</b><br>• <b>Z</b> (zero): no weighting, the true sign"
        "al. Use it for adjusting a sound system.<br>• <b>A</b>: like the ear at moderate levels; l"
        "ow frequencies count much less. Used for noise regulations and \"dB(A)\" values.<br>• <b>C"
        "</b>: like the ear at loud levels; low frequencies count almost fully. Used for loud conce"
        "rts and bass.<br><br><b>Note</b><br>Weighting changes the numbers, not the sound. Always s"
        "tate the weighting when you report a level, e.g. \"85 dB(A)\".")};
    case HelpTopic::RtaFft:
        return {QCoreApplication::translate("ap::app::HelpTexts", "FFT size (spectrum)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>FFT is the calculation that splits sound into frequencies. The FFT s"
        "ize is how many samples go into one calculation.<br><br><b>Effect</b><br>• <b>Larger</b> ("
        "e.g. 32768): finer frequency detail, especially in the bass, but slower to react.<br>• <b>"
        "Smaller</b> (e.g. 4096): reacts quickly, but low frequencies are coarse.<br>• At 48 kHz, 1"
        "6384 samples is about 0.34 s and separates frequencies about 3 Hz apart.<br><br><b>Reading"
        " levels</b><br>• In <b>FFT</b> resolution each line is scaled so that a <b>tone</b> shows "
        "its true level. <b>Noise</b> spreads over many lines, so each line shows much less than th"
        "e total, and that value drops by 3 dB every time the FFT size doubles. To read the level o"
        "f noise, use the 1/1 or 1/3 octave bands.<br>• Bands narrower than the FFT can resolve (fi"
        "ne resolutions in the bass, or high sample rates) are drawn faint and dashed: there a tone"
        " reads too low. In the lowest solid bands (below about 50 Hz at the default size) a single"
        " tone can still read up to about 1 dB low; noise reads right. For tones in the bass, use a"
        " larger FFT size.<br><br><b>Tip</b><br>Keep the default (16384) unless you need very fine "
        "bass detail or a very fast display. At 96 kHz or 192 kHz, use a 2 or 4 times larger size f"
        "or the same detail.")};
    case HelpTopic::RtaRange:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Level range"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The lowest level shown at the bottom of the graph. The top is always"
        " 0 dBFS.<br><br><b>Which one to choose</b><br>• <b>−100 dB</b>: the usual choice.<br>• <b>"
        "−80 / −60 dB</b>: zooms in on loud signals.<br>• <b>−120 / −140 dB</b>: shows very quiet s"
        "ounds, e.g. the noise floor of the equipment.")};
    case HelpTopic::TfSmoothing:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Smoothing"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A raw transfer function is full of tiny ripples caused by reflection"
        "s in the room. Smoothing averages neighbouring frequencies so that the important shape is "
        "easier to see. The number says how wide the averaging is: 1/3 octave is wide, 1/48 octave "
        "is narrow.<br><br><b>Which one to choose</b><br>• <b>1/3 octave</b>: the overall tonal bal"
        "ance, close to what you hear. Good for setting an equaliser broadly.<br>• <b>1/6–1/12 octa"
        "ve</b>: a good middle; 1/12 is the default.<br>• <b>1/24–1/48 octave</b>: fine detail such"
        " as narrow peaks, dips and comb filtering.<br><br><b>Note</b><br>Smoothing changes only th"
        "e display, not the measurement. The magnitude is the mean power within the smoothing width"
        " (the level you hear); the coherence is the mean of the coherence of each frequency, so sm"
        "oothing does not make it worse. Stored traces are smoothed in exactly the same way, so com"
        "parisons stay fair. Do not use an equaliser to fill narrow dips you only see with fine smo"
        "othing.")};
    case HelpTopic::TfAverage:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Averaging (transfer function)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The measurement is repeated many times per second. Averaging combine"
        "s these results, which removes the influence of noise and gives a steadier, more reliable "
        "curve.<br><br><b>The choices</b><br>• <b>None</b>: no averaging. Coherence is always 100 %"
        " and means nothing; avoid it.<br>• <b>Short / Medium / Long</b>: older results fade out ov"
        "er 0.25 / 1 / 4 s. Medium (1 s) suits most work. With the largest FFT size (65536) one res"
        "ult alone is 1.4 s long, so Short barely averages; use Medium or Long.<br>• <b>Last 8 / 32"
        " frames</b>: mean of the last results.<br>• <b>Until reset</b>: everything since <b>Restar"
        "t average</b>. The most accurate; use it in a noisy room or for a final check.<br><br><b>T"
        "ip</b><br>After moving the mic or changing the EQ, press <b>Restart average</b> so old res"
        "ults do not mix in.")};
    case HelpTopic::TfDelay:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Delay"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The reference signal arrives in the computer at once, but the sound "
        "from the loudspeaker needs time to reach the mic: about 2.9 ms per metre (sound travels 34"
        "3 m per second). To compare the two correctly, the reference is held back by exactly this "
        "time. If it is not, phase and coherence are wrong, especially at high frequencies.<br><br>"
        "<b>The buttons</b><br>• <b>Value</b>: the delay in milliseconds. With several mics, one va"
        "lue per mic.<br>• <b>Auto</b> (on by default): the delay is found by itself and followed w"
        "hen the mic or a loudspeaker is moved.<br>• <b>Find delay</b>: measures it once, now. Use "
        "it when Auto is off.<br><br><b>Useful facts</b><br>• Distance: delay (ms) × 0.343 = metres"
        ". 10 ms ≈ 3.4 m.<br>• The value includes the delay of digital equipment (mixers, processor"
        "s), often 1–3 ms.<br>• For aligning loudspeakers, the difference in delay between two loud"
        "speakers is the delay to set on the closer one.<br><br><b>If it says \"not found\"</b><br>"
        "The signal is too quiet, the reference input is not connected, or the room is very reverbe"
        "rant. Raise the generator level and check the connections.")};
    case HelpTopic::TfCapture:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Capture"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Keeps the current result (magnitude, phase and coherence, with the c"
        "onditions it was measured with) as a <b>trace</b>. It appears in <b>Traces</b> on the left"
        " and is saved automatically.<br><br><b>A typical workflow</b><br>1. Measure and wait until"
        " the curve is steady.<br>2. Press <b>＋ Capture</b> and give the trace a clear name (\"Seat"
        " 12, before EQ\").<br>3. Make a change (EQ, delay, position).<br>4. Compare the live line "
        "with the trace.<br><br><b>Note</b><br>With several mics, one trace is captured for each mi"
        "c that is shown.")};
    case HelpTopic::TfFft:
        return {QCoreApplication::translate("ap::app::HelpTexts", "FFT size (transfer function)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How many samples go into one calculation. It sets how finely low fre"
        "quencies can be seen and how quickly the display follows changes.<br><br><b>Which one to c"
        "hoose</b><br>• <b>16384</b> (default): good from about 30 Hz up at 44.1/48 kHz.<br>• <b>32"
        "768 / 65536</b>: more detail in the deep bass (subwoofers), slower.<br>• <b>8192</b>: quic"
        "ker, for the mid and high range only.<br><br><b>Note</b><br>Changing it restarts the avera"
        "ge.")};
    case HelpTopic::TfMagnitude:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How to read the magnitude graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Horizontal axis: frequency (Hz)</b><br>Low on the left (20 Hz), high on the right (20k "
        "= 20,000 Hz). Each labelled step doubles (50 → 100 → 200).<br><br><b>Vertical axis: level "
        "compared with the reference (dB)</b><br>0 dB means the frequency arrives exactly as strong"
        " as it was sent. +6 dB is about twice the signal, −6 dB about half. The height of the whol"
        "e curve depends on the input gains and the distance, so look at the <b>shape</b>, not the "
        "absolute height.<br><br><b>Lines</b><br>Thick: the live measurement (same colour as its in"
        "put card). Thin and light: stored traces. Names at the top right.<br><br><b>What the shape"
        " tells you</b><br>• <b>Flat</b>: neutral, natural sound.<br>• <b>Broad peak</b> (a hill ov"
        "er an octave or more): too much of that range, e.g. boomy bass around 100–200 Hz, harshnes"
        "s around 2–4 kHz. An equaliser works well here.<br>• <b>Narrow, deep dip</b>: usually two "
        "sound paths cancelling (a reflection, or two loudspeakers). An equaliser cannot fill it; m"
        "oving the mic or the loudspeaker changes it.<br>• <b>Falling at the left end</b>: the lowe"
        "st notes the loudspeaker can play.<br>• <b>Falling at the right end</b>: highs lost with d"
        "istance, angle or air.<br><br><b>Before you trust it</b><br>Check the coherence graph: whe"
        "re coherence is low, this line is not reliable.<br><br><b>Zooming in</b><br>• <b>Wheel</b>"
        " over the graph: the horizontal axis. <b>Shift + wheel</b>: the vertical axis. Over the nu"
        "mbers of an axis: that axis only.<br>• <b>Drag a rectangle</b> with the left button: shows"
        " just that part.<br>• <b>Drag with the right button</b>: moves the view.<br>• <b>Double-cl"
        "ick</b>: the whole range again.<br>• The icons next to the graph's title do the same: the "
        "magnifiers with <b>− / +</b> and a <b>horizontal arrow</b> zoom the horizontal axis, those"
        " with a <b>vertical arrow</b> the vertical axis, and the <b>magnifier in four corners</b> "
        "shows the whole range again. Hold the mouse over an icon to see what it does.<br>Zooming o"
        "nly changes the view; the measurement goes on unchanged.<br><br><b>In a window of its own<"
        "/b><br>The <b>window icon</b> (a window with an arrow out of it, at the end of the title r"
        "ow) moves this graph into a separate window, to see it large or on another screen. It keep"
        "s measuring there, also while another measurement is shown in the main window, and <b>❚❚ P"
        "ause</b> freezes it as well. To put it back, close that window (×), or press <b>Put it bac"
        "k here</b> in its place in the main window.<br>• The icon with a <b>wavy line between two "
        "bars</b> fits the vertical axis to the lines shown now (when they go off the top or the bo"
        "ttom). The magnifier in four corners goes back to the whole range.<br><br><b>Faint parts o"
        "f the line</b><br>Where the <b>coherence</b> is below 50 %, the line is drawn thin and fai"
        "nt: there the mic did not hear mainly the reference signal (noise, reverberation, or no si"
        "gnal), so the value is not reliable. Judge the response by the bright parts.")};
    case HelpTopic::TfPhase:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How to read the phase graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Horizontal axis: frequency</b><br>The same as the magnitude graph.<br><br><b>Vertical a"
        "xis: timing compared with the reference (degrees)</b><br>360° is one full cycle of that fr"
        "equency. 0° = in time with the reference. The top (+180°) and the bottom (−180°) are the s"
        "ame point: a line that leaves at the top comes back at the bottom. This jump is normal, no"
        "t a fault.<br><br><b>What the shape tells you</b><br>• <b>Flat around 0°</b>: all frequenc"
        "ies arrive together. Ideal.<br>• <b>A gentle slope</b>: the normal behaviour of loudspeake"
        "rs and crossover filters.<br>• <b>Steep slope with many jumps</b>, getting worse towards t"
        "he right: the delay is not set correctly. Press <b>Find delay</b>.<br>• <b>Ragged, scatter"
        "ed line</b>: reflections or noise; coherence is low there too.<br><br><b>Aligning two loud"
        "speakers</b><br>(e.g. subwoofer and main)<br>1. Measure each loudspeaker alone and capture"
        " it.<br>2. Look at the range where both play (the crossover, e.g. 80–120 Hz).<br>3. Adjust"
        " the delay (and polarity) of one until the two phase lines lie close together there.<br>Cl"
        "ose lines add up (louder, cleaner bass); lines 180° apart cancel (a hole in the response)."
        "<br><br><b>Zooming in</b><br>• <b>Wheel</b> over the graph: the horizontal axis. <b>Shift "
        "+ wheel</b>: the vertical axis. Over the numbers of an axis: that axis only.<br>• <b>Drag "
        "a rectangle</b> with the left button: shows just that part.<br>• <b>Drag with the right bu"
        "tton</b>: moves the view.<br>• <b>Double-click</b>: the whole range again.<br>• The icons "
        "next to the graph's title do the same: the magnifiers with <b>− / +</b> and a <b>horizonta"
        "l arrow</b> zoom the horizontal axis, those with a <b>vertical arrow</b> the vertical axis"
        ", and the <b>magnifier in four corners</b> shows the whole range again. Hold the mouse ove"
        "r an icon to see what it does.<br>Zooming only changes the view; the measurement goes on u"
        "nchanged.<br><br><b>In a window of its own</b><br>The <b>window icon</b> (a window with an"
        " arrow out of it, at the end of the title row) moves this graph into a separate window, to"
        " see it large or on another screen. It keeps measuring there, also while another measureme"
        "nt is shown in the main window, and <b>❚❚ Pause</b> freezes it as well. To put it back, cl"
        "ose that window (×), or press <b>Put it back here</b> in its place in the main window.<br>"
        "<br><b>Faint parts of the line</b><br>Where the <b>coherence</b> is below 50 %, the line i"
        "s drawn thin and faint: there the mic did not hear mainly the reference signal (noise, rev"
        "erberation, or no signal), so the value is not reliable. Judge the response by the bright "
        "parts.")};
    case HelpTopic::TfCoherence:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How to read the coherence graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Horizontal axis: frequency</b><br>The same as the magnitude graph.<br><br><b>Vertical a"
        "xis: reliability (%)</b><br>How much of the sound at the mic really comes from the referen"
        "ce signal at that frequency. 100 % = all of it; 0 % = nothing in common.<br><br><b>How to "
        "judge</b><br>• <b>Above about 80 %</b>: magnitude and phase can be trusted.<br>• <b>50–80 "
        "%</b>: use with care.<br>• <b>Below about 50 %</b>: do not make decisions from magnitude a"
        "nd phase there.<br><br><b>Why it drops</b><br>• Noise in the room: air conditioning, peopl"
        "e, traffic.<br>• Strong reverberation: common for high frequencies in large halls and for "
        "the bass in small rooms.<br>• A deep dip in the magnitude: little sound arrives, so noise "
        "dominates.<br>• No signal at that frequency (e.g. music without deep bass).<br><br><b>If i"
        "t is low everywhere</b><br>Raise the generator level, move the mic closer, check the cable"
        "s and the input settings (reference signal and measurement mic), and use longer averaging."
        "<br><br><b>Zooming in</b><br>• <b>Wheel</b> over the graph: the horizontal axis. <b>Shift "
        "+ wheel</b>: the vertical axis. Over the numbers of an axis: that axis only.<br>• <b>Drag "
        "a rectangle</b> with the left button: shows just that part.<br>• <b>Drag with the right bu"
        "tton</b>: moves the view.<br>• <b>Double-click</b>: the whole range again.<br>• The icons "
        "next to the graph's title do the same: the magnifiers with <b>− / +</b> and a <b>horizonta"
        "l arrow</b> zoom the horizontal axis, those with a <b>vertical arrow</b> the vertical axis"
        ", and the <b>magnifier in four corners</b> shows the whole range again. Hold the mouse ove"
        "r an icon to see what it does.<br>Zooming only changes the view; the measurement goes on u"
        "nchanged.<br><br><b>In a window of its own</b><br>The <b>window icon</b> (a window with an"
        " arrow out of it, at the end of the title row) moves this graph into a separate window, to"
        " see it large or on another screen. It keeps measuring there, also while another measureme"
        "nt is shown in the main window, and <b>❚❚ Pause</b> freezes it as well. To put it back, cl"
        "ose that window (×), or press <b>Put it back here</b> in its place in the main window.")};
    case HelpTopic::Generator:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Signal generator"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Sends a test signal from the outputs of the audio interface, e.g. in"
        "to a mixer input or directly to an amplifier. Measurements of loudspeakers and rooms need "
        "a known signal; this is it.<br><br><b>Safe start</b><br>1. Turn the amplifier or the mixer"
        " channel down first.<br>2. Choose the outputs under <b>Output to</b>.<br>3. Press <b>▶ Gen"
        "erate</b>; the sound fades in gently.<br>4. Raise the <b>Output level</b> and the system s"
        "lowly to a comfortable measuring level (clearly above the room noise, usually 75–85 dB SPL"
        " at the listening position).<br><br><b>For a transfer function</b><br>The same signal must"
        " also reach the input set as <b>Reference signal</b> (loop a cable from the output, or tak"
        "e a mixer output back).<br><br><b>Safety</b><br>It always starts stopped and quiet. Very l"
        "oud noise can damage hearing and tweeters; wear hearing protection near loudspeakers at hi"
        "gh levels.")};
    case HelpTopic::GenSignal:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Signal"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Pink noise: the everyday signal</b><br>Sounds like a soft, even \"shhh\" (like a waterf"
        "all). It has the same energy in every octave, so in a 1/3-octave spectrum through a flat s"
        "ystem it shows as bars of equal height. Its spread of energy is close to music, so it is t"
        "he standard signal for loudspeakers and rooms.<br>• <b>Spectrum check of a system and a ro"
        "om</b>: 1. Choose pink noise and the output to the mixer. 2. Press <b>▶ Generate</b> and r"
        "aise the level to about 75–85 dB SPL at the listening place. 3. In <b>Spectrum</b>, use 1/"
        "3 octave and Normal or Slow averaging. 4. Bars that stand out are frequencies the system o"
        "r room makes too loud; dips are missing frequencies. Move the mic to a few seats to see wh"
        "at is the room and what is the loudspeaker.<br>• <b>Transfer function</b>: send pink noise"
        " to the system and wire the same output back to the <b>Reference signal</b> input. The res"
        "ult does not depend on the shape of the noise, but pink noise gives good coherence at all "
        "frequencies.<br>• <b>Setting levels</b>: play pink noise through each loudspeaker in turn "
        "and set the amplifier or processor so that each gives the same level at the listening plac"
        "e.<br>• <b>SPL calibration with a sound level meter</b>: 1. Put the sound level meter and "
        "the measurement mic side by side, as close as possible. 2. Play pink noise at a steady, mo"
        "derate level (e.g. 80–90 dB). 3. Open <b>Settings → SPL calibration</b>, choose the <b>Sou"
        "nd level meter</b> way, enter the value the meter shows with the same weighting, and press"
        " <b>Match the meter</b>.<br><br><b>White noise: for equipment</b><br>Sounds like a bright,"
        " sharp \"ssss\" (like radio static). It has the same energy at every frequency, so each oc"
        "tave upward contains twice as much energy as the one below. That is why it sounds bright a"
        "nd why its bars in a 1/3-octave spectrum rise by 3 dB per octave towards the treble. This "
        "is normal, not a fault.<br>• Use it to test electronic equipment (mixers, processors, cabl"
        "es) on its own, without loudspeakers, e.g. with the transfer function or an FFT view.<br>•"
        " Avoid it through loudspeakers at high level: much of its energy goes to the tweeters.<br>"
        "<br><b>Sine wave: one frequency</b><br>A single pure tone, like a tuning fork. In the spec"
        "trum it is one sharp peak. Set its pitch in <b>Frequency</b>.<br>• <b>Checking one frequen"
        "cy</b>: e.g. what level arrives at 63 Hz in the back row.<br>• <b>Finding rattles and buzz"
        "es</b>: 1. Start at about 30 Hz at a low level. 2. Raise the frequency slowly with the mou"
        "se wheel. 3. When something buzzes, stop there and walk around to find it: panels, lights,"
        " ceiling tiles, loose screws.<br>• <b>Checking each driver or band</b>: play a low, a midd"
        "le and a high tone (e.g. 100 Hz, 1 kHz, 8 kHz) and listen to each loudspeaker: woofer, mid"
        "range and tweeter must each sound clean.<br>• <b>Level and gain checks with 1 kHz</b>: pla"
        "y 1 kHz and follow it through the chain; at each stage the meters should show the expected"
        " level, e.g. to set equal gain on all channels.<br><br><b>Safety</b><br>• Always start wit"
        "h the system turned down and raise slowly.<br>• Keep sine waves low above 2 kHz and very l"
        "ow below 40 Hz; a continuous loud tone can destroy a tweeter.<br>• Use hearing protection "
        "near loud loudspeakers.")};
    case HelpTopic::GenLevel:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Output level"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The level of the test signal leaving the interface, in dBFS. 0 dBFS "
        "is the largest the interface can send; −6 dBFS is half of that, −20 dBFS a tenth.<br><br><"
        "b>How to set it</b><br>• It starts at −40 dBFS (quiet) for safety.<br>• Usually set the in"
        "terface output around −20 to −12 dBFS and adjust the loudness on the mixer or amplifier.<b"
        "r>• Above −12 dBFS you are asked to confirm once, to protect hearing and loudspeakers.<br>"
        "• Noise has higher peaks than a sine, so it goes up to −10 dBFS (pink) or −2 dBFS (white) "
        "only; above that its peaks would clip and the measurement would be wrong. The level is the"
        " RMS, the same as a sine of that level.<br><br><b>Note</b><br>The loudness in the room dep"
        "ends on the whole system; the same value can be quiet or very loud. Always raise it slowly"
        ".")};
    case HelpTopic::Mics:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Microphones: why register them?"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Every microphone hears some frequencies a little louder or quieter t"
        "han others, and gives a different voltage for the same sound. Registering a microphone tel"
        "ls AudioProbe how it hears, so that measurements show the sound itself, not the microphone"
        ".<br><br><b>What to register</b><br>• <b>Maker and model</b> (the name is filled in from t"
        "hem).<br>• <b>Frequency response</b>: from the maker's calibration file, traced from the d"
        "ata sheet graph, or made from the specifications.<br>• <b>Sensitivity</b> (from the data s"
        "heet): used to calculate the sound pressure when there is no calibrator.<br><br><b>Then</b"
        "><br>1. In <b>I/O setup</b>, choose the microphone for the input it is plugged into (colum"
        "n \"Microphone\").<br>2. In <b>SPL calibration</b>, calibrate that input to read dB SPL.<b"
        "r>The input card shows how exact the measurement is, e.g. \"Maker calibration · Sound cali"
        "brator\".<br><br><b>Sharing</b><br><b>Export</b> saves a microphone as a file (.apmic) to "
        "use on another computer or give to a colleague; <b>Import</b> reads it.")};
    case HelpTopic::MicSpec:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Specifications: when there is no graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>If the maker gives no calibration file and no response graph, the da"
        "ta sheet still has a few numbers. From them AudioProbe makes a rough response, good enough"
        " to use the microphone for measurements (as a guide).<br><br><b>What to enter (from the da"
        "ta sheet)</b><br>• <b>Type</b> and <b>polar pattern</b>: for your record; they also remind"
        " you how exact the result can be.<br>• <b>Frequency range</b>: e.g. \"50 – 15,000 Hz\" → 5"
        "0 and 15000.<br>• <b>Tolerance</b>: e.g. \"±3 dB\" → 3. Leave empty if not given (3 dB is "
        "assumed).<br>• <b>Sensitivity</b>: e.g. \"-56.0 dBV/Pa (1.6 mV)\" → -56.0 dBV/Pa, or 1.6 m"
        "V/Pa.<br>• <b>Rise in the highs</b>: only if the data sheet mentions one (e.g. \"+4 dB at "
        "5 kHz\").<br><br><b>What is made</b><br>Flat inside the range, falling off outside it like"
        " a gentle filter (the response is down by the tolerance at the ends of the range). Press <"
        "b>Make the response from these specifications</b>, then check and adjust it with <b>Trace "
        "the data sheet graph / edit</b> if you like.<br><br><b>Limits</b><br>This is only a rough "
        "guide: the real response has bumps the numbers do not show. Microphones for voice (dynamic"
        ", cardioid) also change with distance and angle. For exact work use a calibration file or "
        "a comparison with a calibrated microphone.")};
    case HelpTopic::MicResponse:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Frequency response of the microphone"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The graph shows how the microphone hears each frequency, compared wi"
        "th a perfect microphone (0 dB). +2 dB at 8 kHz means it hears 8 kHz 2 dB too loud. AudioPr"
        "obe subtracts this from every measurement with this microphone, in the spectrum and in the"
        " transfer function.<br><br><b>Three ways to get it</b><br>1. <b>Read calibration file</b>:"
        " the file from the maker (text with frequency and dB on each line; .txt, .cal, .frd, .csv)"
        ". The most exact. Some makers give two files: <b>0°</b> (microphone pointing at the loudsp"
        "eaker) and <b>90°</b> (pointing up, for diffuse sound); use the one that matches how you p"
        "oint the microphone.<br>2. <b>Trace the data sheet graph</b>: open a picture of the respon"
        "se graph (a screenshot of the data sheet is enough), line it up, and trace it (automatical"
        "ly, then by hand). A guide.<br>3. <b>From the specifications</b>: when there is no graph. "
        "Rough.<br><br><b>Check it</b><br>• The curve should be flat in the middle and fall at the "
        "ends. A curve that is upside down means the file holds corrections instead of the response"
        ": tick \"reverse the sign\" when reading it.<br>• To see the correction at work: connect a"
        "n output to the input directly (loopback), choose this microphone for the input, and measu"
        "re a transfer function with pink noise: the curve appears, upside down.")};
    case HelpTopic::MicMethod:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How the response was made"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Why it matters</b><br>It tells how far you can trust measurements with this microphone."
        " It is shown on the input card and saved with every result.<br><br><b>From most to least e"
        "xact</b><br>• <b>Maker calibration</b>: measured by the maker for this very microphone.<br"
        ">• <b>Comparison calibration</b>: measured against a calibrated microphone at the same pla"
        "ce.<br>• <b>Relative calibration</b>: matched to another of your microphones (they agree w"
        "ith each other, not necessarily with the truth).<br>• <b>Traced from the data sheet</b>: t"
        "he typical response of the model; each microphone differs a little. A guide.<br>• <b>Typic"
        "al response</b>: a typical curve for the model. A guide.<br>• <b>From the specifications</"
        "b>: only the range is known. Rough.<br>• <b>No correction</b>: the microphone's own colour"
        " stays in the measurement.<br><br><b>Date</b><br>Microphones change slowly with age, knock"
        "s and humidity. Calibrate again from time to time (often once a year).")};
    case HelpTopic::TraceAlign:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Lining up the graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Why?</b><br>A data sheet graph has its own size, margins and scale. To read it, AudioPr"
        "obe needs to know where two known points of its grid are. Then it moves and stretches the "
        "picture so that its grid lies exactly on the editor's grid.<br><br><b>How</b><br>1. Find t"
        "he lowest-left and the highest-right corners of the graph's grid (where frequency and dB l"
        "ines cross and the values are printed).<br>2. Drag the pink marker <b>A</b> onto the lower"
        " left corner and the teal marker <b>B</b> onto the upper right corner. A magnifier appears"
        " while you drag.<br>3. Enter the values printed there, e.g. A = 20 Hz, -20 dB and B = 20 k"
        "Hz, +20 dB.<br>4. Go to step 2 and check that the picture's lines lie on the editor's line"
        "s.<br><br><b>Tips</b><br>• Turn the wheel to zoom in on a corner, hold the right button to"
        " move the picture.<br>• Any two crossing points work, as long as they are far apart (e.g. "
        "50 Hz, -10 dB and 10 kHz, +10 dB).<br>• If the frequency axis is not logarithmic (equal st"
        "eps for 20, 200, 2000), the picture cannot be lined up exactly.")};
    case HelpTopic::TraceDraw:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Tracing the response"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>How</b><br>1. Press <b>Trace automatically</b>: AudioProbe looks for the response line "
        "in the picture and sets every point to it.<br>2. Correct by hand: press the mouse button a"
        "nd drag along the curve. Every point you pass over follows the pointer, so a whole stretch"
        " can be drawn in one stroke.<br>3. Points outside the printed curve (e.g. below 50 Hz when"
        " the graph starts there) keep the nearest value; correct them if you know better.<br>4. Pr"
        "ess <b>Use this response</b>.<br><br><b>Settings</b><br>• <b>Points</b>: 1/6 octave is eno"
        "ugh for most data sheets; 1/12 for curves with narrow dips.<br>• <b>Range</b>: the dB scal"
        "e of the editor; ±20 dB suits most graphs.<br>• <b>Picture</b>: how strongly the picture s"
        "hows.<br>• <b>Hide faint marks</b>: hides grid lines and text so that the thick response l"
        "ine stands out.<br>• <b>Set 1 kHz to 0 dB</b>: many graphs are drawn relative to 1 kHz; th"
        "is moves the curve so.<br><br><b>Good to know</b><br>Automatic tracing follows the thickes"
        "t dark (or coloured) line. When the graph has several curves (e.g. near and far), check th"
        "at it took the right one.")};
    case HelpTopic::SplCalibration:
        return {QCoreApplication::translate("ap::app::HelpTexts", "SPL calibration"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The interface measures voltage, in dBFS (0 dBFS = the loudest it can"
        " take). To show sound pressure in <b>dB SPL</b>, AudioProbe must know which SPL 0 dBFS sta"
        "nds for on this input. That number depends on the microphone's sensitivity <i>and</i> the "
        "input gain, so it is found for each input.<br><br><b>Three ways</b><br>• <b>Sound calibrat"
        "or</b> (most exact): a small device that fits over the microphone and makes a known sound "
        "(94 dB or 114 dB at 1 kHz). Put it on, wait until the level is steady, choose its level, p"
        "ress Calibrate.<br>• <b>From the sensitivity</b> (guide): enter the microphone's sensitivi"
        "ty (data sheet), the interface's input level at 0 dBFS (its manual, e.g. \"max input +4 dB"
        "u\") and the gain set on the knob. Knob scales are rough, so the result may be a few dB of"
        "f.<br>• <b>Sound level meter</b> (guide): play steady pink noise, hold the meter next to t"
        "he microphone, enter what the meter shows with the same weighting, press Match.<br><br><b>"
        "Important</b><br>• <b>Do not touch the input gain</b> after calibrating; if you do, calibr"
        "ate again.<br>• Microphones that need <b>phantom power (48 V)</b> must have it on before c"
        "alibrating.<br>• The spectrum shows dB SPL only when every measurement mic is calibrated; "
        "otherwise it stays in dBFS.<br>• For legal or standard measurements (noise limits), use a "
        "calibrator.")};
    case HelpTopic::ModeSpl:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Sound level: what it is"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A sound level meter on the screen. It shows how loud the sound is at"
        " each measurement mic, as one number, in <b>dB SPL</b> (when the input is calibrated) or d"
        "BFS. Every measurement mic is measured at the same time.<br><br><b>When to use it</b><br>•"
        " Check the level of a concert or a speech (for example the 15-minute average for the audie"
        "nce).<br>• Check the background noise of a room.<br>• Set the level of a loudspeaker syste"
        "m with pink noise.<br><br><b>How to start</b><br>1. Calibrate the microphone: <b>Settings "
        "→ SPL calibration</b>. Without it the numbers are in dBFS and say nothing about the real l"
        "oudness.<br>2. Press <b>▶ Measure</b>.<br>3. Press <b>Reset</b> when the part you want to "
        "measure starts: the equivalent level (Leq), the maximum and the peak start again.<br><br><"
        "b>Good to know</b><br>• The levels keep being measured while the spectrum or the transfer "
        "function is shown.<br>• The meters do not include the frequency correction of the micropho"
        "ne (the spectrum does). With a measurement microphone this makes little difference.<br>• F"
        "or measurements required by law or rules, use a certified sound level meter. AudioProbe gi"
        "ves values for checking and setting up.")};
    case HelpTopic::SplMeters:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Meters: which reading to show"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Each card shows one reading of one input. Choose which readings you "
        "need, their order and their size. <b>＋ Add a meter</b> adds a card; <b>Edit</b> on a card "
        "changes, moves, enlarges or removes it.<br><br><b>The readings</b><br>• <b>Fast</b> (L<sub"
        ">AF</sub>): the level now, following quick changes (time constant 0.125 s). The usual read"
        "ing.<br>• <b>Slow</b> (L<sub>AS</sub>): the same, calmer (1 s). Easier to read with music."
        "<br>• <b>Leq</b> (L<sub>Aeq</sub>): the equivalent level, the average energy over a time: "
        "<b>since the start</b> (since Reset) or over the <b>last</b> 1 s … 1 h (moving). Used to j"
        "udge loudness over a concert or a working day.<br>• <b>Maximum / Minimum (Fast)</b> (L<sub"
        ">AFmax</sub>, L<sub>AFmin</sub>): the highest and lowest Fast level since Reset.<br>• <b>P"
        "eak</b> (L<sub>Cpeak</sub>): the highest instantaneous value since Reset, without time wei"
        "ghting. Used to check sudden loud sounds (hearing protection); usually with C weighting.<b"
        "r><br><b>Weighting</b><br>• <b>A</b>: as the ear hears at moderate levels; low and very hi"
        "gh sounds count less. The usual choice (dB(A)).<br>• <b>C</b>: almost flat; keeps the low "
        "frequencies. For loud music, bass and peaks.<br>• <b>Z</b>: no weighting.<br><br><b>Common"
        " mistakes</b><br>• Comparing an A-weighted value with a C-weighted one: they differ a lot "
        "when there is much bass.<br>• Forgetting to press Reset before the part to be measured: Le"
        "q, maximum and peak then include what happened before.<br>• <b>Overload</b> shown: the inp"
        "ut is at its limit and the values are too low. Lower the input gain and calibrate again.<b"
        "r><br><b>In a window of its own</b><br>The <b>window icon</b> (a window with an arrow out "
        "of it, at the end of the title row) moves this graph into a separate window, to see it lar"
        "ge or on another screen. It keeps measuring there, also while another measurement is shown"
        " in the main window, and <b>❚❚ Pause</b> freezes it as well. To put it back, close that wi"
        "ndow (×), or press <b>Put it back here</b> in its place in the main window.")};
    case HelpTopic::SplReset:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Reset"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Starts a new measurement: <b>Leq since the start</b>, the <b>maximum"
        "</b>, the <b>minimum</b>, the <b>peak</b>, the overload warning and the measuring time sta"
        "rt again from zero. Fast, Slow and the Leq over the last minutes are not affected (they al"
        "ways follow the sound).<br><br><b>When to press it</b><br>Just before the part you want to"
        " measure: when the concert starts, when the noise source is switched on, and so on.")};
    case HelpTopic::SplGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Level over time and octave bands"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Level over time</b><br>The Fast level of each measurement mic over the last minutes (ch"
        "oose 1 min … 1 h), with the chosen weighting. Shows when it was loud and for how long. The"
        " colours are those of the input cards.<br><br><b>Octave bands</b><br>The level in each oct"
        "ave (1/1) or third octave (1/3) band, averaged over about one second (similar to Slow). Sh"
        "ows which frequency range makes the level: for example whether a high C-weighted level com"
        "es from the bass. The microphone's frequency correction is included.<br><br><b>Units</b><b"
        "r>dB SPL when every measurement mic is calibrated, otherwise dBFS.<br><br><b>In a window o"
        "f its own</b><br>The <b>window icon</b> (a window with an arrow out of it, at the end of t"
        "he title row) moves this graph into a separate window, to see it large or on another scree"
        "n. It keeps measuring there, also while another measurement is shown in the main window, a"
        "nd <b>❚❚ Pause</b> freezes it as well. To put it back, close that window (×), or press <b>"
        "Put it back here</b> in its place in the main window.")};
    case HelpTopic::SplFast:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Fast (LAF): the level now"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What the number means</b><br>How loud the sound is <b>right now</b>. The meter follows "
        "changes quickly: its time constant is 0.125 s, so a short sound (a clap, a word) shows alm"
        "ost at its full level. This is the reading most sound level meters show first.<br><br><b>H"
        "ow to read it</b><br>The number moves all the time with the sound. Read the typical value,"
        " not single jumps. Rough examples (A-weighted): quiet room 30–40 dB, normal conversation a"
        "bout 60 dB, busy street about 70–80 dB, loud concert 95–105 dB.<br><br><b>When to use it</"
        "b><br>Watching the level live: setting the volume, finding which sound is loudest, followi"
        "ng the level during a show.<br><br><b>Weighting (the letter after L)</b><br><b>A</b>: as t"
        "he ear hears at moderate levels (dB(A)); the usual one. <b>C</b>: keeps the low frequencie"
        "s (bass, loud music). <b>Z</b>: no weighting.<br><br><b>Good to know</b><br>If the number "
        "jumps too much to read, use <b>Slow</b>. For the level over a whole piece or a whole day, "
        "use <b>Leq</b>.")};
    case HelpTopic::SplSlow:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Slow (LAS): the level now, calmer"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What the number means</b><br>How loud the sound is now, like Fast, but the meter moves "
        "<b>slowly</b> (time constant 1 s). Short sounds are smoothed out, so the number is calmer "
        "and easier to read with music or changing noise.<br><br><b>How to read it</b><br>Read it a"
        "s the level of the last second or two. A short loud sound shows lower on Slow than on Fast"
        "; that is normal.<br><br><b>When to use it</b><br>Setting the level of music or pink noise"
        ", reading the level of a steady noise (air conditioning, a machine), or when Fast is too n"
        "ervous to read.<br><br><b>Weighting (the letter after L)</b><br><b>A</b>: as the ear hears"
        " at moderate levels (dB(A)); the usual one. <b>C</b>: keeps the low frequencies (bass, lou"
        "d music). <b>Z</b>: no weighting.")};
    case HelpTopic::SplLeq:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Leq since the start (LAeq): the average level"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What the number means</b><br>The <b>equivalent continuous level</b>: the steady level t"
        "hat would carry the same sound energy as everything measured <b>since Reset</b>. It is an "
        "energy average, so loud moments count much more than quiet ones: one minute at 100 dB weig"
        "hs as much as ten minutes at 90 dB.<br><br><b>How to read it</b><br>The number settles mor"
        "e and more as time goes on. It answers \"how loud was it on the whole?\" for the time show"
        "n in <b>Measuring for</b>. Press <b>Reset</b> at the start of the part you want (a concert"
        ", a working shift); everything before is then left out.<br><br><b>When to use it</b><br>Ju"
        "dging the loudness of a whole concert or event, noise over a working day, comparing two si"
        "tuations of different length fairly.<br><br><b>Weighting (the letter after L)</b><br><b>A<"
        "/b>: as the ear hears at moderate levels (dB(A)); the usual one. <b>C</b>: keeps the low f"
        "requencies (bass, loud music). <b>Z</b>: no weighting.<br><br><b>Common mistakes</b><br>Fo"
        "rgetting to press Reset (the setup and sound check are counted too); stopping the measurem"
        "ent (▶ Measure / ■ Stop) also starts it again.")};
    case HelpTopic::SplLeqMoving:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Leq over the last minutes (LAeq,T)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What the number means</b><br>The equivalent level (energy average) of the <b>last</b> 1"
        " s … 1 h only, for example the last 15 minutes. The window moves on with time: older sound"
        " drops out, so the number follows the recent situation. Shortly after starting, fewer seco"
        "nds are available and the average covers only those; the tile then says <b>Filling</b> and"
        " how much time it holds so far.<br><br><b>How to read it</b><br>\"How loud was it over the"
        " last N minutes?\" The time is shown in the symbol (L<sub>Aeq,15 min</sub>). Short windows"
        " (1 s, 10 s) move like a calm level meter; long windows (15 min, 1 h) change slowly.<br><b"
        "r><b>When to use it</b><br>Keeping an event within a limit given over a time (for example "
        "15 or 60 minutes), watching whether the recent level is rising or falling.<br><br><b>Weigh"
        "ting (the letter after L)</b><br><b>A</b>: as the ear hears at moderate levels (dB(A)); th"
        "e usual one. <b>C</b>: keeps the low frequencies (bass, loud music). <b>Z</b>: no weightin"
        "g.<br><br><b>Good to know</b><br>Reset does not change this value; it always covers the la"
        "st N minutes.")};
    case HelpTopic::SplMaxMin:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Maximum / minimum (LAFmax, LAFmin)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What the number means</b><br><b>Maximum</b>: the highest Fast level since Reset. <b>Min"
        "imum</b>: the lowest Fast level since Reset. They stay until Reset is pressed, so you can "
        "see them after the event.<br><br><b>How to read it</b><br>The maximum tells how loud the l"
        "oudest moment was (for example the loudest song or a shout). The minimum tells how quiet i"
        "t became; in a room without people it is close to the background noise.<br><br><b>When to "
        "use it</b><br>Checking that the loudest moment stayed below a limit; finding the backgroun"
        "d noise of a room (minimum over some minutes).<br><br><b>Weighting (the letter after L)</b"
        "><br><b>A</b>: as the ear hears at moderate levels (dB(A)); the usual one. <b>C</b>: keeps"
        " the low frequencies (bass, loud music). <b>Z</b>: no weighting.<br><br><b>Good to know</b"
        "><br>The maximum is not the peak: it is time-weighted (Fast), so it is lower than the <b>P"
        "eak</b> of the same sound.")};
    case HelpTopic::SplPeak:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Peak (LCpeak): the highest instantaneous value"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What the number means</b><br>The highest <b>instantaneous</b> sound pressure since Rese"
        "t, without time weighting: the very top of the sound wave. Very short sounds (a gunshot, a"
        " dropped microphone, a kick drum) give peaks far above their Fast level.<br><br><b>How to "
        "read it</b><br>The value stays until Reset. On the scale used here a steady sine reads 3 d"
        "B above its level. Peaks of 135–140 dB (C-weighted) are levels at which hearing can be har"
        "med even by a single sound.<br><br><b>When to use it</b><br>Hearing protection (short, ver"
        "y loud sounds), checking that a system is not driven into distortion.<br><br><b>Weighting<"
        "/b><br>Usually <b>C</b> (L<sub>Cpeak</sub>), or <b>Z</b> (no weighting). A is not usual fo"
        "r peaks.<br><br><b>Good to know</b><br>If <b>Overload</b> was shown, the real peak was hig"
        "her than the value: the interface reached its limit.")};
    case HelpTopic::SplGraphWeighting:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Weighting (graph)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The frequency weighting of the graph below (level over time or octav"
        "e bands). It does not change the meters; each meter has its own weighting.<br><br><b>Which"
        " one?</b><br>• <b>A</b>: as the ear hears at moderate levels. Low sounds (below about 200 "
        "Hz) and very high sounds count less. The usual choice for noise and for judging loudness.<"
        "br>• <b>C</b>: almost flat, only the lowest and highest ends are reduced. Shows the bass o"
        "f loud music.<br>• <b>Z</b>: no weighting; the sound as the microphone picks it up.<br><br"
        "><b>Tip</b><br>In the octave bands, switch between A and Z: the difference shows how much "
        "of the sound is bass. If the C-weighted level is much higher than the A-weighted one, the "
        "low frequencies dominate.")};
    case HelpTopic::SplSpan:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Time shown"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How far back the <b>level over time</b> graph reaches: the last 1, 5"
        " or 15 minutes, or the last hour. The right edge is now; the graph moves to the left as ti"
        "me passes.<br><br><b>Which one?</b><br>• <b>1 min</b>: to see single events (a song's loud"
        " part, a door, a shout).<br>• <b>5 min / 15 min</b>: to follow a speech or a set of songs."
        "<br>• <b>1 h</b>: to see the course of a whole event or of background noise.<br><br><b>Goo"
        "d to know</b><br>The levels of the last hour are always kept; changing the time does not l"
        "ose anything. One point is drawn every 0.1 s.")};
    case HelpTopic::SplBands:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Bands"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How finely the sound is divided into frequency bands.<br>• <b>1/1 oc"
        "tave</b>: 11 wide bands (16 Hz, 31.5 Hz, 63 Hz … 16 kHz). Each band covers one octave (the"
        " top frequency is twice the bottom one). Easy to read; the usual one for noise and for roo"
        "m equipment.<br>• <b>1/3 octave</b>: 31 narrower bands from 20 Hz to 20 kHz (each octave i"
        "n three). Shows more detail, for example a single strong resonance or a hum.<br><br><b>Goo"
        "d to know</b><br>A narrower band holds less sound energy, so 1/3-octave bars are lower (ab"
        "out 5 dB) than 1/1-octave bars for the same noise. Compare bands only with bands of the sa"
        "me width.")};
    case HelpTopic::SplHistoryGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How to read the level over time"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it shows</b><br>The Fast level of each measurement mic (one line per input, in the"
        " colour of its card) over the chosen time. Left = earlier, right edge = now. Up = louder.<"
        "br><br><b>How to read it</b><br>• A steady line: steady sound (air conditioning, pink nois"
        "e).<br>• Short spikes: single loud sounds (a clap, a door, a drum hit).<br>• Steps: someth"
        "ing was switched on or off, or the level was changed.<br>• Two lines far apart: the places"
        " of the microphones are louder or quieter than each other.<br><br><b>Units</b><br>dB SPL w"
        "hen every measurement mic is calibrated, otherwise dBFS. The weighting is shown in the tit"
        "le (L<sub>AF</sub> = A-weighted, Fast).")};
    case HelpTopic::SplBandsGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How to read the octave bands"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it shows</b><br>One bar per frequency band: how loud the sound is in that band. Le"
        "ft = low frequencies (bass), right = high frequencies. The bars are averaged over about on"
        "e second, so they move calmly. Each input has its own colour.<br><br><b>How to read it</b>"
        "<br>• The highest bars are the frequencies that make the level. For example, if the bars a"
        "t 63–125 Hz stand out, the bass is what makes the level high.<br>• Pink noise from a good "
        "loudspeaker gives bars of about the same height in 1/1 or 1/3 octaves (with Z weighting).<"
        "br>• A single bar far above its neighbours: a resonance, a hum or a tone.<br><br><b>Good t"
        "o know</b><br>The microphone's frequency correction is included here (unlike the meters). "
        "The total level is not the sum of the bar heights: levels in dB are added as energies.<br>"
        "<br><b>Zooming in</b><br>• <b>Wheel</b> over the graph: the horizontal axis. <b>Shift + wh"
        "eel</b>: the vertical axis. Over the numbers of an axis: that axis only.<br>• <b>Drag a re"
        "ctangle</b> with the left button: shows just that part.<br>• <b>Drag with the right button"
        "</b>: moves the view.<br>• <b>Double-click</b>: the whole range again.<br>• The icons next"
        " to the graph's title do the same: the magnifiers with <b>− / +</b> and a <b>horizontal ar"
        "row</b> zoom the horizontal axis, those with a <b>vertical arrow</b> the vertical axis, an"
        "d the <b>magnifier in four corners</b> shows the whole range again. Hold the mouse over an"
        " icon to see what it does.<br>Zooming only changes the view; the measurement goes on uncha"
        "nged.<br>• The icon with a <b>wavy line between two bars</b> fits the vertical axis to the"
        " lines shown now (when they go off the top or the bottom). The magnifier in four corners g"
        "oes back to the whole range.")};
    case HelpTopic::Measure:
        return {QCoreApplication::translate("ap::app::HelpTexts", "▶ Measure / ■ Stop"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The main switch of the application. <b>▶ Measure</b> opens the audio"
        " interface and starts all measurement: the input level bars, the spectrum, the transfer fu"
        "nction and the sound level meters all work only while measuring. When it is running, the b"
        "utton shows <b>■ Stop</b>.<br><br><b>How to use it</b><br>1. Connect the audio interface a"
        "nd the measurement mic.<br>2. Press <b>▶ Measure</b>. The bar at the top shows the interfa"
        "ce, the sample rate and the buffer size in use.<br>3. Check the input cards: the level bar"
        "s must move when there is sound.<br>4. To finish, press <b>■ Stop</b>.<br>The measurement "
        "also starts by itself when the application starts (after the first setup).<br><br><b>What "
        "stopping does</b><br>• The signal generator stops (it fades out) and the interface is rele"
        "ased for other programs.<br>• Averages in the spectrum and the transfer function are clear"
        "ed, and so is the spectrogram.<br>• The delay of the transfer function is found again at t"
        "he next start.<br>• Sound level: Leq since the start, maximum, minimum, peak and the level"
        " history start again from zero.<br>• What is kept: your settings, the meters you added, an"
        "d the traces you captured.<br><br><b>Common mistakes</b><br>• Pressing <b>■ Stop</b> in th"
        "e middle of a long Leq measurement: the result is lost. Write the value down first.<br>• T"
        "he generator is always stopped after a new start. Press <b>▶ Generate</b> again if you nee"
        "d it.<br>• If the interface cannot be opened, a message with an <b>I/O setup…</b> button a"
        "ppears. Check the cable and that no other program uses the interface.")};
    case HelpTopic::FullScreen:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Full screen"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Shows the application on the whole screen, without the window frame "
        "and the task bar. The graphs become as large as possible.<br><br><b>How to use it</b><br>•"
        " Press the full-screen icon (four corners) in the bar at the top, or the F11 key.<br>• To "
        "go back: press the same icon, F11 again, or Esc.<br>• The same switch is also in the <b>Vi"
        "ew</b> menu.<br><br><b>When it helps</b><br>• On a small laptop screen, to read fine detai"
        "ls of the graphs.<br>• When you show the sound level to others, together with <b>Show larg"
        "e</b> on a meter.<br>• When you walk around the room and look at the screen from a distanc"
        "e.<br><br><b>Note</b><br>Full screen changes only the view. The measurement and all settin"
        "gs stay as they are.")};
    case HelpTopic::IoSetupButton:
        return {QCoreApplication::translate("ap::app::HelpTexts", "I/O setup"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Opens the settings of the audio interface: which device is used, and"
        " what is connected to each input and output. Most problems with \"no sound\" are solved he"
        "re.<br><br><b>What is inside</b><br>• <b>Audio interface</b>: the audio system of the comp"
        "uter, the <b>Input device</b> and the <b>Output device</b> (or <b>(No output)</b>), the <b"
        ">Sample rate</b> (48 kHz is the usual choice) and the <b>Buffer size</b>.<br>• <b>Inputs</"
        "b>: for each input a <b>Name</b> (e.g. \"Mic FOH\"), its <b>Use</b> (<b>Measurement mic</b"
        ">, <b>Reference signal</b> or <b>Not used</b>) and the <b>Microphone</b> connected to it ("
        "from the measurement mic settings).<br>• <b>Outputs</b>: a name for each output (e.g. \"To"
        " mixer ch 1\"). The names appear in <b>Output to</b> of the signal generator.<br><br><b>Wh"
        "en to open it</b><br>• The first time, or when you connect a different interface.<br>• Whe"
        "n you move a cable to another input, or add a second mic.<br>• When a message says the int"
        "erface was not found, or that dropouts happened (choose a larger buffer, e.g. 1024 samples"
        ").<br><br><b>Good to know</b><br>• Pressing <b>OK</b> saves everything and restarts the me"
        "asurement, so averages and Leq start again and the generator stops.<br>• Set inputs that a"
        "re not connected to <b>Not used</b>: they then do not appear in the graphs.<br>• For a tra"
        "nsfer function you need one input set to <b>Reference signal</b> and at least one to <b>Me"
        "asurement mic</b>, on the same interface.")};
    case HelpTopic::InputShow:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Show (input)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Shows or hides the line of this input in the graphs. When the button"
        " is lit, the input is drawn; when it is dark, it is hidden. The input is still measured ei"
        "ther way.<br><br><b>Where it acts</b><br>• <b>Spectrum</b>: the line (or bars) of this inp"
        "ut.<br>• <b>Transfer function</b>: the result of this measurement mic.<br>• The sound leve"
        "l meters are not affected.<br>• With two or more measurement mics, the <b>Mic average</b> "
        "card has its own <b>Show</b> button for the white average line in the spectrum.<br><br><b>"
        "Typical use</b><br>• At first, measurement mics are shown and the reference signal is hidd"
        "en. Show the reference to check that the generator signal really arrives at the input.<br>"
        "• With several mics, hide all but one to look at one place at a time.<br>• Hide the live l"
        "ine while you compare two stored traces.<br><br><b>Good to know</b><br>The choice is remem"
        "bered for each input, also after restarting. If a graph stays empty although sound arrives"
        ", check that <b>Show</b> is on.<br><br><b>Colour</b><br>Each input has its own colour, the"
        " same on every screen (the graphs, the meters, the sound level and the impulse response). "
        "It is chosen automatically from the input number. Click the round colour dot on the left o"
        "f the card to choose another one; <b>Automatic (by input number)</b> goes back to the auto"
        "matic colour. The colour is kept for this audio interface.")};
    case HelpTopic::GenRun:
        return {QCoreApplication::translate("ap::app::HelpTexts", "▶ Generate / ■ Stop"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Starts and stops the test signal of the signal generator. The signal"
        " goes to the outputs chosen in <b>Output to</b>, with the chosen <b>Signal</b> and <b>Outp"
        "ut level</b>.<br><br><b>Built-in safety</b><br>• The sound never starts suddenly: after <b"
        ">▶ Generate</b> it rises smoothly from silence, about 40 dB per second, so it takes one to"
        " two seconds to reach the set level.<br>• <b>■ Stop</b> fades out quickly (well under a se"
        "cond), without a click.<br>• Changes of the output level are also smoothed.<br>• After sta"
        "rting the application, after <b>■ Stop</b> of the measurement and after closing <b>I/O set"
        "up</b>, the generator is always stopped.<br><br><b>How to use it</b><br>1. Turn the amplif"
        "ier or the mixer channel down.<br>2. Check <b>Output to</b> and the <b>Output level</b> (s"
        "tarts at −40 dBFS).<br>3. Press <b>▶ Generate</b> and listen.<br>4. Raise the system volum"
        "e slowly until the sound is clearly above the room noise.<br><br><b>Cautions</b><br>• The "
        "button works only while measuring and when an output device is chosen in <b>I/O setup</b>."
        "<br>• Warn people in the room before you start: noise at high level is unpleasant and can "
        "damage hearing.<br>• If something sounds wrong (distortion, crackling), press <b>■ Stop</b"
        "> at once.")};
    case HelpTopic::GenFrequency:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Frequency (sine wave)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The pitch of the sine wave, in Hz. It appears only when <b>Sine wave"
        "</b> is chosen. Range: 10 Hz to 20,000 Hz; the start value is 1000 Hz (1 kHz). The tone ch"
        "anges at once when you change the number.<br><br><b>How to change it</b><br>• Type a numbe"
        "r and press Enter.<br>• Use the arrow buttons or the arrow keys; hold them down and the st"
        "eps get faster.<br>• Turn the mouse wheel over the field for slow, smooth sweeps.<br><br><"
        "b>Typical values</b><br>• <b>1 kHz</b>: the standard reference tone for level and gain che"
        "cks.<br>• <b>40–100 Hz</b>: subwoofer and bass checks.<br>• <b>Sweeping by hand</b> from a"
        "bout 30 Hz up to a few hundred Hz: finds rattling panels, loose screws, buzzing ceiling ti"
        "les and doors.<br>• <b>About 100 Hz / 1 kHz / 8 kHz</b>: one each for the woofer, the midr"
        "ange and the tweeter, to check that each driver plays.<br><br><b>Cautions</b><br>• Very lo"
        "w tones (below about 30 Hz) can make large cone movements with little audible sound: keep "
        "the level low.<br>• High tones (above 2 kHz) are tiring and can damage tweeters at high le"
        "vel.<br>• A tone is more annoying than noise for people nearby; keep tests short.")};
    case HelpTopic::GenOutputs:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Output to"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The outputs the signal goes to. The button shows the outputs chosen "
        "now; click it for a list of all outputs of the audio interface and tick the ones to use. T"
        "he others stay silent. You can choose one, several or all of them.<br><br><b>How to use it"
        "</b><br>• Click the button and tick or untick an output in the list (OUT1, OUT2…), also wh"
        "ile the generator is running. The button shows the numbers of the outputs in use, for exam"
        "ple <b>1/2</b>.<br>• The names come from <b>Outputs</b> in <b>I/O setup</b> (e.g. \"To mix"
        "er ch 1\"). Without a name, they are called <b>Out 1</b>, <b>Out 2</b> and so on.<br>• The"
        " first time, outputs 1 and 2 are on. Your choice is remembered for each interface.<br><br>"
        "<b>Typical setups</b><br>• One output to the mixer (or the processor) to drive the system,"
        " and the same output wired back to the input set to <b>Reference signal</b>.<br>• To test "
        "one loudspeaker at a time, light only the output that feeds it.<br><br><b>Common mistakes<"
        "/b><br>• The button shows <b>No output chosen</b>: nothing comes out, even after <b>▶ Gene"
        "rate</b>.<br>• If it shows <b>No output</b>, no output device is chosen in <b>I/O setup</b"
        ">.<br>• An output that goes directly to a power amplifier: start with the amplifier turned"
        " down.")};
    case HelpTopic::RtaReset:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Restart average"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Throws away the averaged results and starts collecting again from no"
        "w. It acts on all inputs of the spectrum at once.<br><br><b>When it appears</b><br>Only wi"
        "th the averaging choices that keep collecting: <b>Last 8 frames</b>, <b>Last 32 frames</b>"
        " and <b>Until reset</b>. With None, Fast, Normal and Slow, old results fade out by themsel"
        "ves, so the button is hidden.<br><br><b>When to press it</b><br>• After you move the mic t"
        "o another place.<br>• After you change the EQ, the level or the loudspeaker.<br>• Before a"
        " careful measurement with <b>Until reset</b>, e.g. background noise: press it, wait quietl"
        "y 10–30 s, then read.<br><br><b>Common mistake</b><br>Forgetting to press it with <b>Until"
        " reset</b>: the result then still contains sound from before the change, and the change se"
        "ems smaller than it is.")};
    case HelpTopic::Details:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Details"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Opens a row of less-used settings under the everyday controls. It is"
        " closed at first so the screen stays simple. Whether it is open is remembered separately f"
        "or each screen, also after restarting.<br><br><b>On the Spectrum screen</b><br>• <b>FFT si"
        "ze</b>: fine frequency detail against speed.<br>• <b>Window</b>: the window function of th"
        "e analysis.<br>• <b>Weighting</b>: A, C or none for the display.<br>• <b>Level range</b>: "
        "how much of the vertical scale is shown.<br>• <b>Spectrogram input</b>: which input the sp"
        "ectrogram shows.<br><br><b>On the Transfer function screen</b><br>• <b>FFT size</b>.<br>• "
        "<b>Magnitude range</b>: the height of the magnitude graph.<br>• <b>Graphs</b>: show or hid"
        "e <b>Phase</b> and <b>Coherence</b>.<br><br><b>Tip</b><br>The default values suit most wor"
        "k. Open the details when a \"?\" or a task tells you to change one of them, and close them"
        " again afterwards.")};
    case HelpTopic::RtaSpectroInput:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Spectrogram input"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The spectrogram shows the history of one input only. Here you choose"
        " which one. The list contains all inputs in use, with the names from <b>I/O setup</b>. The"
        " graph title shows the input, e.g. \"Spectrogram: Mic 1\".<br><br><b>How to choose</b><br>"
        "• Usually the measurement mic you are looking at. At first the first measurement mic is ch"
        "osen.<br>• Choose the reference signal to check what is sent into the system, e.g. to see "
        "whether the feedback is already in the mixer signal.<br><br><b>Good to know</b><br>• When "
        "you change the input, the spectrogram is cleared and starts again.<br>• The choice is reme"
        "mbered, also after restarting.<br>• The spectrogram itself is switched on and off with the"
        " <b>Spectrogram</b> button.")};
    case HelpTopic::TfReset:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Restart average (transfer function)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Throws away the averaged transfer function and starts collecting aga"
        "in from now, for all measurement mics at once. The delay is kept.<br><br><b>When it appear"
        "s</b><br>Only with <b>Last 8 frames</b>, <b>Last 32 frames</b> and <b>Until reset</b>. Wit"
        "h the other choices, old results fade out by themselves and the button is hidden.<br><br><"
        "b>When to press it</b><br>• After moving the mic, or changing the EQ, a delay or the louds"
        "peaker position.<br>• Before a careful measurement with <b>Until reset</b>: press it, let "
        "the pink noise run 10–20 s, then press <b>＋ Capture</b>.<br>The average also starts again "
        "by itself each time you switch to the transfer function screen.<br><br><b>Common mistake</"
        "b><br>Capturing without restarting after a change: the trace is a mix of before and after.")};
    case HelpTopic::TfAutoDelay:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Auto (delay)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>When <b>Auto</b> is lit (the default), the delay between the referen"
        "ce signal and each mic is checked about once a second and followed when it changes, for ex"
        "ample when you move the mic or a loudspeaker. A new value is taken only when it is seen tw"
        "ice in a row, so single wrong readings are ignored.<br><br><b>When to switch it off</b><br"
        ">• To keep one fixed delay while you compare several mic positions or loudspeakers, e.g. t"
        "o see the arrival-time difference in the phase.<br>• In very reverberant rooms or with lit"
        "tle signal, when the value jumps.<br>When it is off, the <b>Find delay</b> button appears."
        " Even then, the delay is found once at the start if it is not known yet.<br><br><b>Good to"
        " know</b><br>• After a mic move, the new delay appears after about two seconds.<br>• The c"
        "hoice is remembered.")};
    case HelpTopic::TfFindDelay:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Find delay"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Measures the delay between the reference signal and each measurement"
        " mic once, right now, and uses it. The button is shown only when <b>Auto</b> is off.<br><b"
        "r><b>How to use it</b><br>1. Let pink noise play at a clear level for a few seconds.<br>2."
        " Put the mic where you want it.<br>3. Press <b>Find delay</b>. The value (in ms) appears n"
        "ext to <b>Delay</b>; with several mics, one value per mic.<br>4. The delay now stays fixed"
        " until you press the button again.<br><br><b>If it says \"not found\"</b><br>The compariso"
        "n found no clear arrival: the generator is off or too quiet, the reference input is not co"
        "nnected, or the room is very reverberant. Raise the level, check the cables, and press aga"
        "in. The previous value is kept meanwhile.")};
    case HelpTopic::TfRange:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Magnitude range"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The height of the magnitude graph: how many dB above and below 0 dB "
        "are shown. Choices: <b>±15 dB</b>, <b>±30 dB</b> (the default) and <b>±60 dB</b>. Only the"
        " view changes; the measurement is the same.<br><br><b>Which to choose</b><br>• <b>±15 dB</"
        "b>: for fine EQ work; a 3 dB bump becomes easy to see.<br>• <b>±30 dB</b>: the usual view "
        "for loudspeakers in a room.<br>• <b>±60 dB</b>: when the curve is far from 0 dB, e.g. with"
        " a large gain difference between reference and mic, or to see deep dips and filter slopes."
        "<br><br><b>Good to know</b><br>If the curve runs off the top or bottom, choose a larger ra"
        "nge, or bring the levels closer (mic gain, output level). The choice is remembered.")};
    case HelpTopic::TfShowPhase:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Phase graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Shows or hides the phase graph under the magnitude graph. It is show"
        "n at first.<br><br><b>When to show it</b><br>• Aligning a subwoofer with the main loudspea"
        "kers: the phase of both should run together around the crossover.<br>• Checking polarity: "
        "a sudden 180° difference between two loudspeakers.<br>• Setting a delay: the phase gets fl"
        "atter when the delay is right.<br><br><b>When to hide it</b><br>For plain EQ work, magnitu"
        "de and coherence are often enough. Hiding the phase gives the magnitude graph more room.<b"
        "r><br><b>Good to know</b><br>The choice is remembered. The frequency scale is always drawn"
        " under the lowest graph shown.")};
    case HelpTopic::TfShowCoherence:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Coherence graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Shows or hides the coherence graph at the bottom. It is shown at fir"
        "st. Coherence tells how far you can trust the result at each frequency: 100 % is fully rel"
        "iable, low values mean noise, reverberation or missing signal.<br><br><b>Why keep it on</b"
        "><br>• Before you change the EQ at a frequency, check that coherence is high there (roughl"
        "y above 80 %). Do not correct dips where coherence is low: they are often reflections that"
        " EQ cannot fix.<br>• Low coherence everywhere: the generator is too quiet, the mic gain is"
        " too low, or the delay is wrong.<br><br><b>When to hide it</b><br>Only when you need more "
        "room for the other graphs and you already know the measurement is good. The choice is reme"
        "mbered.")};
    case HelpTopic::TraceRow:
        return {QCoreApplication::translate("ap::app::HelpTexts", "A stored trace"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>One row is one result kept with <b>＋ Capture</b>. The newest is at t"
        "he top. Traces are saved on the computer as files in the application's data folder, so the"
        "y stay after restarting. They are drawn thinner and lighter than the live measurement.<br>"
        "<br><b>The parts</b><br>• <b>Colour dot</b>: its colour in the graphs.<br>• <b>Name</b>: a"
        "t first the mic name and the time, e.g. \"Mic 1 14:32:05\". Click it, type a new name, and"
        " press Enter or click elsewhere.<br>• <b>Show</b>: shows or hides it in the graphs. Hidden"
        " traces are kept.<br>• <b>Export…</b>: saves it as a file for another program or a spreads"
        "heet: <b>CSV</b> (frequency, dB, phase in degrees, coherence, with a header row) or <b>Tex"
        "t</b> (frequency, dB and phase separated by tabs; lines starting with * are comments).<br>"
        "• <b>Delete</b>: removes it after a question. This cannot be undone.<br>• Point at the row"
        " to see the date and time, the mic and the delay.<br><br><b>Good habits</b><br>• Rename ri"
        "ght after capturing: place, mic, what was changed (\"Row 10 centre, EQ off\").<br>• Show o"
        "nly two or three traces at once; more lines are hard to read.<br>• Delete test captures yo"
        "u do not need, so the list stays short.")};
    case HelpTopic::TraceImport:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Import a trace"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Reads a frequency response saved by another program (or by hand) and"
        " adds it to the list as a trace, to compare with your measurements.<br><br><b>Which files?"
        "</b><br>Text or CSV files with one frequency per line: <b>frequency (Hz)</b>, <b>level (dB"
        ")</b> and, if present, <b>phase (degrees)</b>. Separators may be spaces, tabs, commas or s"
        "emicolons. Lines that are not numbers (titles, comments) are skipped. Files exported with "
        "<b>Export…</b> can be read back.<br><br><b>Good to know</b><br>• Without a phase column, t"
        "he phase is shown as 0°.<br>• The level is used as written: a file from a different measur"
        "ement chain may be offset by a fixed number of dB. Compare the shape, or move it with the "
        "difference.<br>• The name is the file name; click it to rename.")};
    case HelpTopic::TraceMath:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Average / difference"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Makes a new trace from stored traces.<br><br><b>The two choices</b><"
        "br>• <b>Average</b>: tick two or more traces. The levels (dB) are averaged frequency by fr"
        "equency. Use it for several mic positions in the audience area: one measurement can show a"
        " dip that is only at that seat; the average shows what most listeners hear.<br>• <b>Differ"
        "ence</b>: choose two traces. The result shows how much the first is above (+) or below (−)"
        " the second at each frequency. Use it to see what a change did (EQ before / after), or how"
        " two loudspeakers differ. 0 dB = the same.<br><br><b>Good to know</b><br>• The result is a"
        "dded to the list like a captured trace; rename it.<br>• The phase of the average is the me"
        "an direction; with positions far apart it means little.<br>• The coherence is the mean (av"
        "erage) or the lower one (difference).")};
    case HelpTopic::SplEdit:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Edit (meter)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Opens a small menu for this meter.<br><br><b>The choices</b><br>• <b"
        ">Change…</b>: opens the meter settings: <b>Input</b>, <b>Reading</b>, <b>Weighting</b>, <b"
        ">Leq time</b>, <b>Show large</b>.<br>• <b>Move earlier</b> / <b>Move later</b>: moves the "
        "meter one place forward or back in the order (left to right, then the next line). Not avai"
        "lable at the first or last place.<br>• <b>Show large</b>: makes the number bigger and the "
        "meter twice as wide.<br>• <b>Remove</b>: removes the meter, after asking once. Add it agai"
        "n with <b>＋ Add a meter</b> if needed.<br><br><b>Good to know</b><br>• Changing a meter do"
        "es not interrupt the measurement. All readings are calculated all the time, so a changed m"
        "eter shows its value at once (e.g. Leq since the start keeps its time).<br>• The meters an"
        "d their order are remembered.<br>• Put the most important reading first and show it large."
        "<br><br><b>Quick switches</b><br>The buttons at the bottom of each meter change it at once"
        ": <b>A / C / Z</b> the frequency weighting, <b>Fast / Slow / Leq</b> what it shows. The ba"
        "r shows the level, and <b>Max</b> the highest Fast level since the last reset (same weight"
        "ing).")};
    case HelpTopic::SplMeterInput:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Input (meter)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Which measurement mic this meter shows. The list contains the inputs"
        " set to <b>Measurement mic</b> in <b>I/O setup</b>, with their names. The meter's dot has "
        "the colour of that input.<br><br><b>How to use it</b><br>• With one mic, there is only one"
        " choice.<br>• With several mics (e.g. one at the mixing position and one at the stage edge"
        "), add a meter for each and choose the input here.<br><br><b>Good to know</b><br>• Only ca"
        "librated mics show dB SPL; others show dBFS and \"SPL not calibrated\".<br>• If an input i"
        "s later set to something else, its meter shows \"Not a measurement mic now\" until you cha"
        "nge the input back or choose another one.")};
    case HelpTopic::SplMeterWeighting:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Weighting (meter)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How the frequencies are counted in this reading. The ear hears low a"
        "nd very high sounds less well at normal levels; weighting copies this.<br><br><b>The choic"
        "es</b><br>• <b>A</b>: as the ear hears. The usual choice for Fast, Slow and Leq, for noise"
        " limits, background noise and audience exposure. Shown as dB(A), e.g. L<sub>Aeq</sub>.<br>"
        "• <b>C</b>: keeps the low frequencies. Use it for <b>Peak</b> (L<sub>Cpeak</sub>) and for "
        "watching the bass of loud music (L<sub>Ceq</sub>).<br>• <b>Z</b>: no weighting, all freque"
        "ncies equally. For technical checks, e.g. comparing with an instrument set to Z.<br><br><b"
        ">Typical pairs</b><br>• Event level: L<sub>Aeq</sub> and L<sub>Ceq</sub> side by side. A l"
        "arge difference (more than about 10 dB) means there is a lot of bass.<br>• Hearing protect"
        "ion: L<sub>Aeq</sub> over time and L<sub>Cpeak</sub>.<br><br><b>Common mistake</b><br>Comp"
        "aring an A value with a C or Z value. Always compare readings with the same weighting, als"
        "o with other sound level meters.")};
    case HelpTopic::SplMeterLeqTime:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Leq time"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Over which time the Leq (equivalent level) of this meter is averaged"
        ". It can be chosen only when <b>Reading</b> is <b>Leq</b>.<br><br><b>The choices</b><br>• "
        "<b>Since the start</b>: from the start of the measurement (or the last <b>Reset</b>) until"
        " now. The time is shown on the screen. Use it for the level of a whole show, a rehearsal o"
        "r a working day.<br>• <b>Last 1 s</b> to <b>Last 1 h</b> (1 s, 10 s, 1 min, 5 min, 10 min,"
        " 15 min, 30 min, 1 h): a moving window; it always shows the most recent time span and keep"
        "s moving.<br><br><b>Typical choices</b><br>• <b>Last 15 min</b>: a common rule at concerts"
        " and events; watch it during the show and keep it under the agreed limit.<br>• <b>Last 1 h"
        "</b>: for noise limits given per hour, and for audience exposure.<br>• <b>Last 1 min</b>: "
        "quick feedback for the mixing engineer: \"am I getting louder?\"<br>• <b>Last 1 s / 10 s</"
        "b>: a calm version of Fast.<br><br><b>Good to know</b><br>Until the window is full (e.g. t"
        "he first 15 minutes after starting), the value covers only the time measured so far. The <"
        "b>Reset</b> button does not clear the moving windows; <b>■ Stop</b> does.")};
    case HelpTopic::SplMeterLarge:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Show large"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Makes this meter stand out: the number is about one and a half times"
        " bigger, and the meter takes two places in the row (when the window is wide enough for two"
        " meters side by side).<br><br><b>How to use it</b><br>• In the meter settings: tick <b>Sho"
        "w large</b>.<br>• Or quickly from <b>Edit</b> → <b>Show large</b> (click again to switch b"
        "ack).<br><br><b>When it helps</b><br>• The one reading everybody must watch, e.g. L<sub>Ae"
        "q</sub> over the last 15 minutes during a concert.<br>• Reading the screen from a distance"
        "; combine it with <b>Full screen</b>.<br><br><b>Tip</b><br>Show only one or two meters lar"
        "ge; if all are large, none stands out. Move the large one to the first place with <b>Move "
        "earlier</b>.")};
    case HelpTopic::IoApi:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Audio system"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The audio system is the way AudioProbe talks to the audio interface "
        "through the computer. The list shows only the systems that work on this computer, best cho"
        "ice first.<br><br><b>On Windows</b><br>• <b>Manufacturer's driver (lowest latency)</b>: th"
        "e driver that came with the interface (install it from the manufacturer's web page). It is"
        " the most direct way: all inputs and outputs of the interface appear as one device on one "
        "clock, and nothing of Windows is in between. The driver decides the buffer size and often "
        "the sample rate; change them with <b>Driver settings…</b>.<br>• <b>Windows audio, exclusiv"
        "e (device directly)</b>: Windows' own way, with the device used directly: no Windows volum"
        "e, sound effects or sample-rate conversion. Other programs cannot play or record on that d"
        "evice while AudioProbe measures.<br>• <b>Windows audio, shared</b>: through the Windows mi"
        "xer, as ordinary programs use it. Windows may change the level and the sample rate: use it"
        " only when the other two do not work.<br>• <b>DirectSound</b>: an older Windows way, only "
        "for very old devices.<br><br><b>On Linux</b><br><b>PipeWire / PulseAudio</b> (usual), <b>J"
        "ACK</b> (the server decides the buffer size) and <b>ALSA</b> (the device directly).<br><br"
        "><b>Which one to choose</b><br>• Usually keep the first one in the list. It is chosen for "
        "you at the start.<br>• If the interface has a manufacturer's driver, use it. If not, use t"
        "he exclusive Windows audio.<br>• Change the audio system only when the interface does not "
        "appear in <b>Input device</b>, or when it cannot be opened.<br><br><b>When you change it</"
        "b><br>The device lists are filled again, and the sample rate goes back to 48 kHz. Check th"
        "e input and output devices once more.<br><br><b>Common problems</b><br>• <b>No audio devic"
        "es were found</b>: the interface is not connected, or its driver is not installed.<br>• <b"
        ">This audio system is not available</b>: the system is not running on this computer. Choos"
        "e another one.<br>• With the manufacturer's driver and with JACK, use the same interface f"
        "or input and output.<br>• Exclusive mode: \"used by another program\" means another progra"
        "m holds the device exclusively; close it. Exclusive mode can also be turned off for a devi"
        "ce in the Windows sound settings (device properties → Advanced).")};
    case HelpTopic::IoDriverPanel:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Driver settings"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Opens the settings window of the manufacturer's driver. There you se"
        "t what the driver decides itself: the <b>buffer size</b>, often the <b>sample rate</b> and"
        " the <b>clock source</b> (internal, or from another device). The window belongs to the dri"
        "ver, so it looks different for every manufacturer and is not translated by AudioProbe.<br>"
        "<br><b>How to use</b><br>1. Stop the measurement (<b>■ Stop</b>): while measuring, I/O set"
        "up can only be looked at.<br>2. Choose the manufacturer's driver in <b>Audio system</b>.<b"
        "r>3. Press <b>Driver settings…</b> and change what you need in the driver's window.<br>4. "
        "Close it and press <b>OK</b>, then start the measurement (<b>▶ Measure</b>) with the new s"
        "ettings.<br>If the driver's settings are changed by another program while measuring, the d"
        "river restarts the stream; AudioProbe then starts again automatically.<br><br><b>Good to k"
        "now</b><br>• Some drivers open a separate program (a mixer or control software) instead of"
        " a small window.<br>• Only one manufacturer's driver can be used at a time: while its wind"
        "ow is open, another program may not be able to use the interface.")};
    case HelpTopic::IoInputDevice:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Input device"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The audio interface that the measurement mic (and the reference sign"
        "al) is connected to. Each entry shows the name and the number of inputs, e.g. \"… (8 input"
        "s)\". Only devices with inputs are listed.<br><br><b>How to choose</b><br>• Choose your au"
        "dio interface, not the built-in microphone of the computer.<br>• If the list has several e"
        "ntries for one interface, choose the one with the number of inputs you expect.<br>• After "
        "choosing, the <b>Inputs</b> table below shows one row per input. Names and uses are rememb"
        "ered separately for each device.<br><br><b>Messages</b><br>• <b>(not found)</b> after the "
        "name: the saved device is not connected now. Connect it, or choose another one.<br>• If th"
        "e interface is missing: check the cable and power, then reopen <b>I/O setup</b>. If it sti"
        "ll does not appear, try another <b>Audio system</b>.<br><br><b>Caution</b><br>• For the tr"
        "ansfer function, the measurement mic and the reference signal must come into the same inpu"
        "t device.<br>• The input and the output must be the same device (or choose <b>(No output)<"
        "/b>). Two different devices run on different word clocks: the test signal and the recordin"
        "g drift apart, and the results become wrong. AudioProbe does not accept two different devi"
        "ces: a message appears and <b>OK</b> stays unavailable.")};
    case HelpTopic::IoOutputDevice:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Output device"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The device that plays the test signals of the <b>signal generator</b"
        "> (pink noise, sine and so on). Each entry shows the name and the number of outputs.<br><b"
        "r><b>How to choose</b><br>• Choose the same audio interface as the input device. A differe"
        "nt device is not accepted: two devices run on different word clocks, and the measurement w"
        "ould drift. For the transfer function, the reference signal is easiest to take from one of"
        " its outputs.<br>• <b>(No output)</b>: nothing is played. Choose it when you only listen ("
        "spectrum of music, sound level) or when another device makes the test signal. The generato"
        "r cannot be used then.<br>• After choosing, the <b>Outputs</b> table shows one row per out"
        "put.<br><br><b>Cautions</b><br>• <b>(not found)</b> after the name: the saved device is no"
        "t connected now.<br>• Before you press <b>▶ Generate</b>, check where this output goes. Tu"
        "rn the amplifier or mixer down first; a test signal can be very loud.")};
    case HelpTopic::IoRate:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Sample rate"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How many times per second the input is measured (sampled). The highe"
        "st frequency that can be measured is half of it: 48 kHz reaches 24 kHz, 44.1 kHz reaches a"
        "bout 22 kHz. The graphs show up to 20 kHz at most.<br><br><b>Which one to choose</b><br>• "
        "<b>48 kHz</b> (the default) is right for almost all sound work.<br>• 44.1 kHz is fine too."
        " 88.2 kHz and higher only make the computer work harder; they do not add anything inside t"
        "he hearing range.<br>• The list shows the rates the input device offers.<br><br><b>Match t"
        "he other settings</b><br>• Set the same rate on the interface, in its own settings, and on"
        " the mixer or processor connected digitally.<br>• If the device cannot use the chosen rate"
        ", it runs at its own rate instead. The rate actually in use is shown at the top of the mai"
        "n window, e.g. \"48 kHz · buffer 512\".<br><br><b>Common mistakes</b><br>A different rate "
        "in the interface or the system settings can cause clicks, dropouts, or no sound at all. Wh"
        "en changing it, check the top bar after pressing <b>OK</b>.")};
    case HelpTopic::IoBuffer:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Buffer size"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How many samples are handed over between the interface and AudioProb"
        "e at a time. A larger buffer gives the computer more time, so the sound is not interrupted"
        "; a smaller one reacts faster. The waiting time is buffer ÷ sample rate: 512 samples at 48"
        " kHz ≈ 10.7 ms.<br><br><b>Which one to choose</b><br>• <b>512 samples</b> (the default) su"
        "its most computers.<br>• For measuring, a small delay does not matter: the transfer functi"
        "on finds the delay by itself. Safe is better than fast.<br>• Choose 1024 or 2048 on a slow"
        " or busy computer.<br>• 64–128 only when the computer is fast and nothing else is running."
        "<br><br><b>Dropouts</b><br>If the buffer is too small, parts of the sound are lost. A mess"
        "age appears: <b>Audio dropouts happened. If this repeats, choose a larger buffer size in I"
        "/O setup.</b> Lost sound makes spectra and transfer functions wrong, so make the buffer la"
        "rger, then measure again.<br><br><b>Note</b><br>With the manufacturer's driver and with JA"
        "CK, the driver or server sets the buffer size, and this list is greyed out. Change it with"
        " <b>Driver settings…</b> (or in the JACK server). The size in use is shown at the top of t"
        "he main window.")};
    case HelpTopic::IoInputName:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Input name"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A name for this input, shown on its card, in the graphs, in traces a"
        "nd in messages. The row header on the left (In 1, In 2 …) is the input number of the inter"
        "face.<br><br><b>How to use it</b><br>• Click the cell and type. Leave it empty to use the "
        "number, e.g. \"In 1\".<br>• Use names that say what is connected: \"Mic FOH\", \"Mic stage"
        " left\", \"Ref L\".<br>• Names are saved for each input device, so they come back when you"
        " connect the same interface again.<br><br><b>Caution</b><br>The name is only a label. The "
        "input number is what counts: check that the mic is really plugged into that number on the "
        "interface. A wrong number is a very common reason for \"no sound\".")};
    case HelpTopic::IoRole:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Use of the input"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>What this input is used for. At the start, In 1 is <b>Measurement mi"
        "c</b>, In 2 is <b>Reference signal</b>, and the others are <b>Not used</b>.<br><br><b>The "
        "choices</b><br>• <b>Measurement mic</b>: a microphone that picks up the sound in the room."
        " Its mic profile and sound level calibration are used.<br>• <b>Reference signal</b>: the s"
        "ignal sent into the sound system, brought back to this input by cable. It is the \"before"
        "\" in the transfer function.<br>• <b>Not used</b>: the input is ignored. It gets no card a"
        "nd is not analysed.<br><br><b>How the screens use them</b><br>• <b>Spectrum</b>: shows eve"
        "ry input in use. Mics are shown at the start and the reference is hidden; the white averag"
        "e line uses the mics only.<br>• <b>Transfer function</b>: needs one reference and at least"
        " one mic. Each mic is compared with the reference and gets its own curve. If several input"
        "s are set to Reference signal, only the first one is used.<br>• <b>Sound level</b>: uses t"
        "he measurement mics only.<br><br><b>Common mistakes</b><br>• Leaving unused inputs as Meas"
        "urement mic: the warning \"No sound from …\" keeps appearing. Set them to Not used.<br>• S"
        "etting the reference to Not used: the transfer function shows nothing.")};
    case HelpTopic::IoMic:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Microphone on this input"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Which registered measurement mic is plugged into this input. Mics ar"
        "e registered in <b>Measurement mic settings</b>. It can be chosen only when the use is <b>"
        "Measurement mic</b>.<br><br><b>What it does</b><br>• If the mic has a frequency response, "
        "the measurements of this input are corrected with it, so the mic's own colour is removed.<"
        "br>• The input card shows how exact the measurement is, e.g. \"Maker calibration · Sound c"
        "alibrator\" or \"Response not corrected · SPL not calibrated\".<br>• The mic name is store"
        "d with every trace, so you know later which mic was used.<br><br><b>How to use it</b><br>•"
        " Register the mic first, then choose it here.<br>• <b>None</b>: no correction. Fine for a "
        "quick check, but the high frequencies may be off by several dB.<br>• If you move a mic to "
        "another input, change this setting too.<br><br><b>Note</b><br>The sound level calibration "
        "(<b>SPL calibration</b>) belongs to the input, not to the mic. After changing the mic or t"
        "he input gain, calibrate again.")};
    case HelpTopic::IoOutputName:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Output name"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A name for this output of the output device. The row header on the l"
        "eft (Out 1, Out 2 …) is the output number of the interface. The name is shown where you ch"
        "oose the outputs of the <b>signal generator</b>.<br><br><b>How to use it</b><br>• Click th"
        "e cell and type. Leave it empty to use the number, e.g. \"Out 1\".<br>• Name outputs after"
        " what they feed: \"Main L\", \"Sub\", \"Loop to In 2\".<br>• Names are saved for each outp"
        "ut device.<br><br><b>Why it helps</b><br>With clear names you do not send pink noise to th"
        "e wrong loudspeaker by mistake. Still, check the cabling: the name does not change where t"
        "he signal goes.")};
    case HelpTopic::WizardLanguage:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Setup wizard"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A guide in seven short steps, from the cables to the first measureme"
        "nt: language, what you need, the audio interface, the connections (with a drawing), checki"
        "ng the signals, the microphone's calibration, and the next steps.<br><br><b>Later</b><br>•"
        " The language can be changed at any time in <b>Settings → Language</b>.<br>• The wizard ca"
        "n be run again from <b>Settings → Setup wizard…</b>, for example with another interface.<b"
        "r>• <b>Cancel</b> changes nothing.<br><br><b>A guide</b><br>The wizard shows how to connec"
        "t and check everything. The same settings can be made directly in <b>I/O setup</b>; at the"
        " end of the wizard you choose whether its connections are used.")};
    case HelpTopic::WizardDevice:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Audio interface"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>How to use it</b><br>• <b>Input device</b>: the interface with the measurement mic.<br>"
        "• <b>Output device</b>: usually the same interface; it sends the test signal.<br>• <b>Next"
        "</b> becomes available when an input device is chosen.<br><br><b>Set for you</b><br>The au"
        "dio driver, the sample rate (48 kHz) and the buffer size are chosen automatically; change "
        "them later in <b>I/O setup</b> if needed.<br><br><b>If the interface is not in the list</b"
        "><br>Connect it and switch it on, install its driver, then run the wizard again from <b>Se"
        "ttings → Setup wizard…</b>. Do not use the computer's built-in microphone for measuring.")};
    case HelpTopic::WizardMic:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Measurement mic input"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The input of the interface the measurement microphone is plugged int"
        "o (the number printed next to the socket, for example IN 1).<br><br><b>On the interface</b"
        "><br>• Switch on <b>+48V</b> (phantom power) for this input: most measurement microphones "
        "need it.<br>• Set the input to <b>mic</b> (not line, not instrument/Hi-Z).<br>• The gain i"
        "s set in the next step, while you watch the meter.")};
    case HelpTopic::MicNew:
        return {QCoreApplication::translate("ap::app::HelpTexts", "New microphone"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Starts an empty form for a new microphone. The list on the left"
        " shows it as \"(new)\" until you save it. Today's date is filled in, and the cursor waits "
        "in <b>Maker</b>.<br><br><b>How to use it</b><br>1. Press <b>＋ New microphone</b>.<br>2. En"
        "ter the maker and the model (the name is made from them).<br>3. Add what you know: serial "
        "number, specifications, sensitivity, frequency response.<br>4. Press <b>Save</b>. Only the"
        "n is the microphone kept and can be chosen in <b>I/O setup</b>.<br><br><b>Good to know</b>"
        "<br>• Register each microphone once, then reuse it in every measurement.<br>• Two micropho"
        "nes of the same model should be two entries, each with its own serial number and calibrati"
        "on.<br>• If the form of another microphone has unsaved changes, you are asked first whethe"
        "r to save them.")};
    case HelpTopic::MicImport:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Import a microphone"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Reads a microphone file (<b>.apmic</b>) and adds it to the list"
        ". The file holds everything about one microphone: maker, model, serial number, sensitivity"
        ", specifications and frequency response.<br><br><b>When to use it</b><br>• You registered "
        "the microphone on another computer and exported it there.<br>• A colleague gives you the f"
        "ile of a microphone you borrow from them.<br>• You kept a copy as a backup.<br><br><b>How "
        "to use it</b><br>1. Press <b>Import…</b> and choose the .apmic file.<br>2. The microphone "
        "is added and saved at once; no need to press Save.<br>3. Choose it in <b>I/O setup</b> for"
        " the input it is plugged into.<br><br><b>Common mistakes</b><br>• Importing the same file "
        "twice makes two entries. Delete the one you do not need.<br>• A maker's calibration file ("
        ".txt, .cal, .frd …) is not a microphone file. Read it with <b>Read calibration file…</b> i"
        "nside a microphone instead.")};
    case HelpTopic::MicExport:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Export a microphone"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Saves the selected microphone as one file (<b>.apmic</b>), with"
        " everything registered for it. The file name is taken from the microphone's name.<br><br><"
        "b>When to use it</b><br>• To use the same microphone on another computer (then <b>Import…<"
        "/b> it there).<br>• To give the calibration of a microphone to a colleague who uses it.<br"
        ">• To keep a backup, for example on a USB stick or a shared folder.<br><br><b>Good to know"
        "</b><br>• The button works only for a saved microphone. If there are unsaved changes, you "
        "are asked to save them first, so that the file holds the latest state.<br>• The file is pl"
        "ain text (JSON). It can be opened later by newer versions of AudioProbe.<br>• After calibr"
        "ating a microphone again, export it again so that other computers get the new values.")};
    case HelpTopic::MicDelete:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Delete a microphone"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Removes the selected microphone from the list, after asking onc"
        "e. Its file in the application's data folder is deleted. A new microphone that was never s"
        "aved is simply dropped.<br><br><b>Before you delete</b><br>• It cannot be undone. If you m"
        "ay need it again, <b>Export…</b> it first.<br>• Inputs in <b>I/O setup</b> that used this "
        "microphone will have no microphone, and their <b>SPL calibration</b> made with it is remov"
        "ed too (the question says how many inputs use it). Choose another microphone there, and ca"
        "librate again.<br><br><b>When to delete</b><br>• A microphone you no longer have, or a dup"
        "licate made by importing twice.<br>• Do not delete a microphone only to calibrate it again"
        ": open it, read the new calibration file, and save. The old values are replaced.")};
    case HelpTopic::MicMaker:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Maker"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The company that made the microphone, as printed on its body, box or"
        " data sheet.<br><br><b>How to use it</b><br>• Type the name as the maker writes it, always"
        " the same way, so that the list stays easy to read.<br>• Together with <b>Model</b>, it fi"
        "lls in the <b>Name</b> automatically.<br><br><b>Good to know</b><br>Maker and model are ke"
        "pt with the microphone and in exported files. They help you later to find the right data s"
        "heet or calibration file.")};
    case HelpTopic::MicModel:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Model"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The model name or number of the microphone, as printed on it or in t"
        "he data sheet.<br><br><b>How to use it</b><br>• Copy it exactly, including letters and hyp"
        "hens. Models with almost the same name can sound very different.<br>• Together with <b>Mak"
        "er</b>, it fills in the <b>Name</b> automatically.<br><br><b>Common mistakes</b><br>Many m"
        "odels exist in versions (for example a newer edition with a letter added). A data sheet of"
        " the wrong version gives a wrong response and sensitivity, so check the exact model before"
        " using its graph or numbers.")};
    case HelpTopic::MicName:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Name"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The name shown in the microphone list, in the \"Microphone\" column "
        "of <b>I/O setup</b>, and on the input card while measuring.<br><br><b>How it is filled in<"
        "/b><br>• As you type <b>Maker</b> and <b>Model</b>, the name follows them (e.g. maker + mo"
        "del).<br>• When you type your own name, it no longer changes by itself.<br>• If you leave "
        "it empty, maker + model are used when saving.<br><br><b>Good names</b><br>With several mic"
        "rophones of the same model, add something that tells them apart, for example \"… #1\", \"…"
        " #2\" or the last digits of the serial number. Then you can see at a glance which one is o"
        "n which input.")};
    case HelpTopic::MicSerial:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Serial number"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The number that identifies this one microphone, printed on its body "
        "(often near the connector) and on its calibration sheet.<br><br><b>Why it matters</b><br>A"
        " maker's calibration file belongs to one single microphone, not to the model. Two micropho"
        "nes of the same model differ by a few dB at some frequencies. The serial number tells you "
        "which file and which entry belong to which microphone.<br><br><b>How to use it</b><br>• Co"
        "py it from the microphone and check that it matches the number in the calibration file or "
        "sheet.<br>• Label the microphone case with the same name you use here.<br><br><b>Common mi"
        "stakes</b><br>Using the calibration file of another microphone of the same model. The meas"
        "urement then shows that microphone's small bumps instead of the sound.")};
    case HelpTopic::MicType:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Type"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How the microphone works. It is kept for your record; it does not ch"
        "ange the calculations.<br><br><b>The choices</b><br>• <b>Measurement microphone</b>: small"
        " omnidirectional condenser made for measuring; flat response, usually with a calibration f"
        "ile. The best choice.<br>• <b>Condenser</b>: needs phantom power (48 V); used for vocals a"
        "nd instruments.<br>• <b>Electret condenser</b>: a condenser type with a built-in charge; m"
        "ost small measurement microphones and many lapel microphones.<br>• <b>Dynamic</b>: no powe"
        "r needed, robust, typical for stage vocals; low sensitivity, not flat.<br>• <b>Not known</"
        "b> / <b>Other</b>.<br><br><b>Why record it</b><br>It reminds you how far to trust the resu"
        "lts. A measurement microphone with a calibration file is exact; a dynamic vocal microphone"
        " only gives a rough picture, even with a response entered. Condenser and electret types ne"
        "ed phantom power: switch it on before measuring or calibrating.")};
    case HelpTopic::MicPattern:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Polar pattern"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>From which directions the microphone picks up sound. It is kept for "
        "your record; it does not change the calculations.<br><br><b>The choices</b><br>• <b>Omnidi"
        "rectional</b>: from all directions equally. Measurement microphones are omnidirectional.<b"
        "r>• <b>Cardioid</b>: mainly from the front, little from behind. Most vocal microphones.<br"
        ">• <b>Supercardioid</b> / <b>Hypercardioid</b>: narrower at the front, with a small pickup"
        " behind.<br>• <b>Figure-8</b>: front and back, not the sides.<br><br><b>How to aim for mea"
        "suring</b><br>• Omnidirectional measurement microphone: point it at the loudspeaker (0°) w"
        "hen its calibration is for 0°; point it up (90°) when you use a 90° calibration file.<br>•"
        " Directional microphone: point it straight at the loudspeaker. Its response changes with a"
        "ngle and, close up, the bass rises (proximity effect), so keep at least about 1 m away.<br"
        "><br><b>Common mistake</b><br>Using a cardioid vocal microphone to measure a room: it hear"
        "s the reflections from behind much less, so the result looks drier and different from what"
        " the audience hears.")};
    case HelpTopic::MicRange:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Frequency range"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The lowest and highest frequency the microphone picks up within its "
        "tolerance, from the data sheet. Enter the low end in the first field and the high end in t"
        "he second, in Hz.<br><br><b>How to enter it</b><br>• \"50 Hz – 15 kHz\" → 50 and 15000 (wr"
        "ite kHz as Hz: 15 kHz = 15000).<br>• \"20 – 20,000 Hz ±1 dB\" → 20 and 20000, and 1 in <b>"
        "Tolerance</b>.<br>• If only one end is given, enter only that one.<br><br><b>Typical value"
        "s</b><br>• Measurement microphone: 20 Hz – 20 kHz, often more.<br>• Vocal dynamic micropho"
        "ne: about 50 Hz – 15 kHz.<br>• Vocal condenser: about 40 Hz – 18 kHz.<br><br><b>What it is"
        " used for</b><br><b>Make the response from these specifications</b> needs at least one end"
        ". Outside the range the made response falls, so measurements there are raised to make up f"
        "or it. Do not trust results far outside the range: the microphone hears almost nothing the"
        "re.")};
    case HelpTopic::MicTolerance:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Tolerance"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How far the real response may differ from flat inside the frequency "
        "range, from the data sheet. \"±3 dB\" means: between the two ends, each frequency is withi"
        "n 3 dB above or below.<br><br><b>How to enter it</b><br>• \"±3 dB\" → 3. Enter only the nu"
        "mber; the sign does not matter.<br>• Not given → leave it empty (\"none\"); 3 dB is then a"
        "ssumed.<br><br><b>Typical values</b><br>• Measurement microphone: ±1 to ±2 dB.<br>• Vocal "
        "and instrument microphones: often not given, or ±3 dB.<br><br><b>What it is used for</b><b"
        "r>When the response is made from the specifications, it is down by this amount at the two "
        "ends of the range. A smaller tolerance means a microphone you can trust more, but the made"
        " response is still only a rough guide.")};
    case HelpTopic::MicSensitivity:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Sensitivity"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How much voltage the microphone gives for a sound of 1 pascal (94 dB"
        " SPL). A higher number means a stronger signal for the same sound.<br><br><b>Units</b><br>"
        "• <b>mV/Pa</b>: millivolts per pascal.<br>• <b>dBV/Pa</b>: the same in decibels re 1 V; al"
        "ways negative. dBV/Pa = 20 × log<sub>10</sub>(mV/Pa ÷ 1000).<br>• Examples: −56 dBV/Pa = 1"
        ".6 mV/Pa, −40 dBV/Pa = 10 mV/Pa, −34 dBV/Pa ≈ 20 mV/Pa, −26 dBV/Pa ≈ 50 mV/Pa.<br>• Changi"
        "ng the unit converts the number. In dBV/Pa you may leave out the minus sign; it is always "
        "read as negative.<br><br><b>Typical values</b><br>• Measurement microphone: about 10–50 mV"
        "/Pa.<br>• Vocal condenser: about 5–25 mV/Pa.<br>• Dynamic vocal microphone: about 1–3 mV/P"
        "a (about −60 to −50 dBV/Pa).<br><br><b>Where it is used</b><br>In <b>SPL calibration</b> →"
        " <b>From the sensitivity</b>, the value is filled in for the input this microphone is on, "
        "to calculate dB SPL without a calibrator. When a calibration file contains a sensitivity, "
        "it is filled in here if the field is empty. Some data sheets give it in dB re 1 V/µbar: th"
        "ose numbers are 20 dB lower; add 20 to get dBV/Pa.")};
    case HelpTopic::MicPresence:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Rise in the highs"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Many vocal microphones have a broad bump in the upper middle (the \""
        "presence peak\") to make the voice clearer. Some data sheets give it as a number, e.g. \"+"
        "4 dB at 5 kHz\".<br><br><b>How to enter it</b><br>• First field: the height in dB (e.g. 4)"
        ". Second field: the centre frequency in Hz (e.g. 5000).<br>• Both are needed; otherwise it"
        " is ignored.<br>• A negative height makes a dip instead.<br>• Leave both empty when the da"
        "ta sheet does not mention it.<br><br><b>Typical values</b><br>Vocal microphones: about +3 "
        "to +6 dB, centred between 3 and 8 kHz. Measurement microphones: none.<br><br><b>What it is"
        " used for</b><br><b>Make the response from these specifications</b> adds a smooth bell abo"
        "ut one and a half octaves wide at that frequency. If the data sheet has a graph, tracing i"
        "t is better than this number.")};
    case HelpTopic::MicFromSpec:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Make the response from these specifications"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Makes a frequency response from the numbers in the specificatio"
        "ns: flat inside the <b>Frequency range</b>, falling gently outside it (down by the <b>Tole"
        "rance</b> at each end), plus the <b>Rise in the highs</b> if entered. The curve appears in"
        " the graph below.<br><br><b>How to use it</b><br>1. Enter at least one end of the frequenc"
        "y range.<br>2. Enter the tolerance and the rise in the highs if the data sheet gives them."
        "<br>3. Press the button. If the microphone already has a response, you are asked before it"
        " is replaced.<br>4. <b>How it was made</b> is set to \"From the specifications (rough)\" a"
        "nd the date to today.<br>5. Press <b>Save</b>.<br><br><b>When to use it</b><br>Only when t"
        "here is no calibration file and no response graph. It is the least exact way. The ends of "
        "the range are what it corrects most; the bumps in between are not known.<br><br><b>Common "
        "mistake</b><br>Pressing it for a microphone that has a calibration file: the exact respons"
        "e is replaced by a rough one. If that happens, press <b>Close</b> and do not save, or read"
        " the file again.")};
    case HelpTopic::MicCalFile:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Read calibration file"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Reads the maker's calibration file of this microphone: a text f"
        "ile with a frequency and a dB value on each line (sometimes also phase). Accepted: .txt, ."
        "cal, .frd, .csv, .mic, or any text file. Header and comment lines are skipped; a sensitivi"
        "ty written in the header (mV/Pa or dBV) is read too.<br><br><b>Where to get it</b><br>• Ma"
        "ny makers publish the file on their website: enter the <b>serial number</b> of your microp"
        "hone on the support or download page, and download the file. Some send it with the microph"
        "one (paper, USB stick or e-mail).<br>• Several files may be offered: <b>0°</b> (microphone"
        " pointing at the loudspeaker) and <b>90°</b> (pointing up). Choose the one for the way you"
        " will point the microphone.<br>• If the maker offers only one curve for the model (not for"
        " your serial number), read it all the same and set <b>How it was made</b> to \"Typical res"
        "ponse (guide)\".<br>• No file at all: use <b>Trace the data sheet graph / edit</b>, or <b>"
        "Comparison and relative calibration</b> with a calibrated microphone.<br><br><b>The check "
        "window</b><br>Before the file is used, a window shows what was found:<br>• The file name, "
        "the number of points and the frequency range, and the sensitivity if the file has one.<br>"
        "• <b>Frequency</b>, <b>Response (dB)</b>, <b>Phase</b>: which column holds what. They are "
        "guessed; change them if the curve looks wrong.<br>• <b>Values are corrections to add (reve"
        "rse the sign)</b>: tick it when the curve is upside down, i.e. the file lists the correcti"
        "on instead of the response.<br>• The graph: it should be flat in the middle and fall at th"
        "e ends.<br>Press <b>Use this file</b>.<br><br><b>What changes</b><br>The response is repla"
        "ced, <b>How it was made</b> becomes \"Maker calibration\", <b>Source</b> becomes the file "
        "name, and <b>Date</b> the date of the file. The sensitivity is filled in only if its field"
        " is empty. Press <b>Save</b> afterwards.<br><br><b>Common mistakes</b><br>• Using the 90° "
        "file while pointing the microphone at the loudspeaker (or the other way round): the highs "
        "are wrong by several dB.<br>• Using the file of another microphone of the same model: chec"
        "k the serial number.<br>• If the file is a typical response, not one for this microphone, "
        "change <b>How it was made</b> to \"Typical response (guide)\".")};
    case HelpTopic::MicTraceButton:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Trace the data sheet graph / edit"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Opens a window where you can trace the response graph from a pi"
        "cture of the data sheet, or draw and correct the response by hand. The present response is"
        " loaded into it, so you can also use it only to fix a few points.<br><br><b>How to use it<"
        "/b><br>1. Press <b>Open a picture of the data sheet…</b> and choose the picture.<br>2. In "
        "<b>1 Line up the graph</b>, put the markers A and B on two grid corners and enter their va"
        "lues.<br>3. In <b>2 Trace</b>, press <b>Trace automatically</b>, then correct by dragging "
        "along the curve.<br>4. Press <b>Use this response</b>, then <b>Save</b> in this window.<br"
        "><br><b>What changes</b><br>If you traced a picture, <b>How it was made</b> becomes \"Trac"
        "ed from the data sheet (guide)\", <b>Source</b> the picture's file name and <b>Date</b> to"
        "day. If you only edited by hand, these stay as they were. <b>Cancel</b> keeps the old resp"
        "onse.<br><br><b>Good to know</b><br>The editor works from 20 Hz to 20 kHz at the chosen nu"
        "mber of points, without phase. Changing a response read from a calibration file here makes"
        " it coarser and drops the phase; for maker files, it is better not to edit. Only looking, "
        "then pressing <b>Use this response</b> without changes, keeps the file as it was.")};
    case HelpTopic::MicDate:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Date"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The date the frequency response was made: the calibration date, or t"
        "he day you traced or made it.<br><br><b>How it is filled in</b><br>• <b>Read calibration f"
        "ile…</b>: the date of the file.<br>• Tracing a picture or <b>Make the response from these "
        "specifications</b>: today.<br>• You can change it by hand; press the arrow to pick it from"
        " a calendar. Enter the date printed on the calibration sheet if it differs.<br><br><b>Why "
        "it matters</b><br>Microphones change slowly with age, knocks, heat and humidity. A calibra"
        "tion that is several years old may be a little off. Many people calibrate measurement micr"
        "ophones again about once a year.")};
    case HelpTopic::MicSource:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Source"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Where the frequency response came from, as a note for yourself and o"
        "thers: the calibration file name, the data sheet name, or who calibrated it.<br><br><b>How"
        " it is filled in</b><br>• <b>Read calibration file…</b>: the file name.<br>• Tracing a pic"
        "ture: the picture's file name.<br>• <b>Make the response from these specifications</b>: \""
        "Specifications\", if empty.<br>• You can type anything, e.g. \"Calibration sheet 2026-03, "
        "serial 1234\" or \"Data sheet rev. B, page 2\".<br><br><b>Why it matters</b><br>Months lat"
        "er, it tells you which document the correction is based on, and whether it is time to look"
        " for a newer one.")};
    case HelpTopic::MicSave:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Save"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Keeps the microphone as it is in the form: information, specifi"
        "cations, sensitivity, frequency response, how it was made, date and source. The button lig"
        "hts up when there are unsaved changes.<br><br><b>Where it is saved</b><br>One file (.apmic"
        ") per microphone in the application's data folder (folder \"mics\"). Saved microphones are"
        " available in <b>I/O setup</b> and in <b>SPL calibration</b>, and stay after restarting.<b"
        "r><br><b>Unsaved changes</b><br>When you choose another microphone, press <b>＋ New microph"
        "one</b>, <b>Import…</b>, <b>Export…</b> or close the window with unsaved changes, you are "
        "asked: <b>Save</b>, <b>Discard</b> (go back to the saved state) or <b>Cancel</b> (stay her"
        "e).<br><br><b>Common mistakes</b><br>• Nothing can be saved without a name: enter the make"
        "r and model, or a name.<br>• After reading a calibration file or tracing a graph, the new "
        "response is not kept until you press Save.")};
    case HelpTopic::TraceOpen:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Open a picture of the data sheet"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Opens a picture of the frequency response graph, to trace it. P"
        "ictures only: PNG, JPEG, BMP or WebP. A PDF data sheet cannot be opened directly; take a s"
        "creenshot of the graph instead. That is enough.<br><br><b>A good picture</b><br>• As large"
        " and sharp as you can: zoom in on the PDF before taking the screenshot.<br>• Straight: a s"
        "can or screenshot, not a photo taken at an angle. The picture is only moved and stretched,"
        " not turned or straightened.<br>• The whole grid with its frequency and dB numbers must be"
        " in the picture. Extra margins do not matter.<br><br><b>After opening</b><br>The window go"
        "es to <b>1 Line up the graph</b> and places the markers A and B near the corners. Transpar"
        "ent parts of the picture are shown as white paper.<br><br><b>Common mistakes</b><br>• A gr"
        "aph whose frequency axis is not logarithmic cannot be lined up exactly.<br>• A blurred pho"
        "to makes automatic tracing pick up noise; correct it by hand.")};
    case HelpTopic::TraceMarkers:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Markers A and B"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What are they?</b><br>Two points on the picture whose frequency and dB you know. <b>A ("
        "lower left)</b> is pink, <b>B (upper right)</b> is teal. From them, AudioProbe knows the s"
        "cale of the picture and lays its grid on the editor's grid.<br><br><b>How to use them</b><"
        "br>1. Drag A onto a grid crossing near the lower left, B onto one near the upper right. Cl"
        "icking anywhere moves the nearer marker there. A 4× magnifier appears while you drag.<br>2"
        ". Enter the values printed there: Hz in the Hz field (20 kHz = 20000), dB in the dB field."
        " Start values: A = 20 Hz, −20 dB; B = 20000 Hz, +20 dB.<br>3. Go to <b>2 Trace</b> and che"
        "ck that the lines lie on each other.<br><br><b>Rules</b><br>• The two points must be clear"
        "ly apart in both directions. <b>Trace automatically</b> stays off until the frequencies di"
        "ffer enough (more than about a third of an octave), the dB values differ, and the markers "
        "are not on top of each other.<br>• Put the markers on grid crossings with printed values, "
        "not on the curve.<br><br><b>Common mistakes</b><br>• Entering 20 for 20 kHz: B must be 200"
        "00.<br>• Graphs in absolute dB (e.g. −40 to −60 dBV/Pa): the editor shows only ±30 dB arou"
        "nd 0. Enter the values relative to the level at 1 kHz: if the curve is at −50 at 1 kHz, a "
        "line printed −40 is entered as +10 and −60 as −10.")};
    case HelpTopic::TraceZoom:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Zoom and move the picture"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>In <b>1 Line up the graph</b>, you can enlarge the picture to place "
        "the markers exactly on the grid lines.<br><br><b>How to use it</b><br>• <b>Mouse wheel</b>"
        ": zoom in or out around the pointer, up to 12×.<br>• <b>Right button</b> (or middle button"
        ") held down: move the picture.<br>• Zoom all the way out to see the whole picture centred "
        "again.<br>• While a marker is dragged, a round <b>magnifier</b> shows the spot 4× larger w"
        "ith a cross, so that you can see the exact crossing.<br><br><b>Good to know</b><br>Zooming"
        " changes only the view, not the alignment. In <b>2 Trace</b> the wheel does nothing; the p"
        "icture there always follows the editor's grid.")};
    case HelpTopic::TracePoints:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Points"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How many points the response has: one point per 1/3, 1/6, 1/12 or 1/"
        "24 octave, from 20 Hz to 20 kHz. 1/6 octave means 6 points for every doubling of frequency"
        ", about 60 points in all.<br><br><b>Which to choose</b><br>• <b>1/6 octave</b> (default): "
        "enough for most data sheet graphs.<br>• <b>1/12 octave</b>: for curves with narrow peaks o"
        "r dips, e.g. in the highs.<br>• <b>1/24 octave</b>: only for very detailed graphs; harder "
        "to correct by hand.<br>• <b>1/3 octave</b>: for very smooth curves, or quick drawing by ha"
        "nd.<br><br><b>Good to know</b><br>Changing it keeps the shape of the present curve: the ne"
        "w points are read from the old curve. Going from fine to coarse loses detail, and going ba"
        "ck does not bring it back. Choose it before tracing.")};
    case HelpTopic::TraceRange:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Range"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The dB scale of the editor: ±10, ±20 or ±30 dB around 0.<br><br><b>W"
        "hich to choose</b><br>• Choose it so that the whole curve fits, with a little room.<br>• <"
        "b>±20 dB</b> (default) suits most microphone graphs.<br>• <b>±10 dB</b>: for flat curves ("
        "measurement microphones), to draw small differences more exactly.<br>• <b>±30 dB</b>: for "
        "curves that fall a lot at the ends.<br><br><b>Good to know</b><br>• Points cannot be drawn"
        " beyond the range, and <b>Trace automatically</b> searches only within it: a curve that go"
        "es outside is cut at the edge.<br>• The range does not have to match the data sheet: the p"
        "icture is lined up by the markers, not by the range.")};
    case HelpTopic::TraceOpacity:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Picture"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How strongly the data sheet picture shows behind the curve in <b>2 T"
        "race</b>, from 0 (hidden) to full. It starts at 70%.<br><br><b>How to use it</b><br>• Turn"
        " it up to see the printed curve clearly while correcting.<br>• Turn it down, or to 0, to c"
        "heck your own curve without the picture.<br><br><b>Good to know</b><br>It changes only the"
        " view: the response and automatic tracing are not affected. In <b>1 Line up the graph</b> "
        "the picture is always shown fully.")};
    case HelpTopic::TraceFaint:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Hide faint marks"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The picture is shown on the dark editor with the paper removed: blac"
        "k lines become white, coloured lines keep their colour. This slider hides faint marks (thi"
        "n grid lines, small text, light grey), so that the thick response line stands out.<br><br>"
        "<b>How to use it</b><br>• Move it right until the grid and text fade but the response line"
        " stays clear. It starts at 40.<br>• If the response line itself starts to break up, move i"
        "t back to the left.<br>• Light-coloured curves (e.g. pale blue) may vanish early: keep the"
        " slider low for them.<br><br><b>Good to know</b><br>It changes only how the picture looks."
        " <b>Trace automatically</b> always reads the original picture, so this slider does not cha"
        "nge its result.")};
    case HelpTopic::TraceNormalize:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Set 1 kHz to 0 dB"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Moves the whole curve up or down so that it is exactly 0 dB at "
        "1 kHz. The shape does not change.<br><br><b>When to use it</b><br>• Most microphone graphs"
        " are drawn relative to 1 kHz. If your markers were slightly off, the curve may sit a littl"
        "e above or below 0 at 1 kHz; this puts it back.<br>• After drawing by hand, to make sure t"
        "he curve is relative to 1 kHz.<br><br><b>Why it matters</b><br>The response should describ"
        "e only how the microphone hears frequencies relative to each other. Its overall level belo"
        "ngs to the <b>Sensitivity</b> and the <b>SPL calibration</b>. An offset left in the curve "
        "would shift every measurement by that amount.")};
    case HelpTopic::TraceFlat:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Make flat"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Sets every point to 0 dB: a straight line.<br><br><b>When to us"
        "e it</b><br>• To start drawing by hand from zero.<br>• To throw away a bad automatic trace"
        " and begin again.<br><br><b>Good to know</b><br>• It cannot be undone in this window. If y"
        "ou pressed it by mistake, press <b>Cancel</b>: the response you had before opening the win"
        "dow is kept.<br>• A flat response corrects nothing. To use a microphone without correction"
        ", it is clearer to set <b>How it was made</b> to \"No correction\".")};
    case HelpTopic::TraceUse:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Use this response"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Closes the window and puts the curve into the microphone form. "
        "The graph there shows it at once.<br><br><b>What changes</b><br>• If you changed the curve"
        " (traced, dragged, <b>Make flat</b>, <b>Set 1 kHz to 0 dB</b>), the response becomes the p"
        "oints of this editor (20 Hz – 20 kHz, at the chosen number of points, without phase). Outs"
        "ide that range the end values are used.<br>• If you changed nothing, the response stays ex"
        "actly as it was, with all its detail and phase.<br>• If a picture was traced: <b>How it wa"
        "s made</b> becomes \"Traced from the data sheet (guide)\", <b>Source</b> the picture's fil"
        "e name, <b>Date</b> today.<br><br><b>Then</b><br>Press <b>Save</b> in the <b>Measurement m"
        "ic settings</b> window. Until then the new response is not kept.<br><br><b>Check before</b"
        "><br>Look at the whole curve once more: the ends (below 50 Hz, above 15 kHz) are where aut"
        "omatic tracing most often goes wrong, and where a wrong value changes the measurement most"
        ".")};
    case HelpTopic::SplCalInput:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Input: which microphone to calibrate"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Chooses the input you calibrate now. Only inputs set to <b>Measureme"
        "nt mic</b> in <b>I/O setup</b> are listed. Each input is calibrated on its own, because ea"
        "ch one has its own microphone and its own gain. The calibration is kept for this audio int"
        "erface and this input number: with another interface, calibrate again.<br><br><b>The state"
        " next to it</b><br>• <b>Not calibrated yet</b>: this input shows dBFS only.<br>• <b>0 dBFS"
        " = 112.4 dB SPL · Sound calibrator · date</b> (example): the result, the method used and t"
        "he day it was done.<br>The first number means: the loudest sound this input can take befor"
        "e clipping is 112.4 dB SPL. With a measurement mic, values between about 100 and 140 dB SP"
        "L are usual. A higher number means less gain (more room for loud sounds, more noise for qu"
        "iet ones).<br><br><b>How to use it</b><br>1. Press <b>▶ Measure</b> first. The window can "
        "only be opened while measuring.<br>2. Choose the input here.<br>3. Calibrate it with one o"
        "f the three methods.<br>4. Choose the next input and repeat.<br>When you change the input,"
        " the level reading below starts again from zero.<br><br><b>Common mistakes</b><br>• The ca"
        "librator is on one microphone but another input is chosen here: the reading stays very low"
        ".<br>• An input is missing from the list: in <b>I/O setup</b> it is not set to Measurement"
        " mic.")};
    case HelpTopic::SplCalLevel:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Calibrator level"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The sound pressure level your sound calibrator produces. It is print"
        "ed on the calibrator or written in its manual. Choose it from the list or type it (40 to 1"
        "60 dB SPL).<br><br><b>Typical values</b><br>• <b>94 dB SPL</b> = 1 pascal (Pa). The most c"
        "ommon level.<br>• <b>114 dB SPL</b> = 10 Pa, 20 dB higher. Useful in noisy places, because"
        " the room noise then hardly changes the reading.<br>• <b>104 / 124 dB SPL</b>: some calibr"
        "ators offer these as well.<br>If the calibrator has a switch for the level, the value here"
        " must match the switch position. Some calibrators come with a certificate that gives the e"
        "xact level (for example 93.9 dB): type that value.<br><br><b>How to use it</b><br>1. Fit t"
        "he calibrator fully over the microphone and switch it on.<br>2. Set this value to the cali"
        "brator's level.<br>3. Wait for <b>Steady</b>, then press <b>Calibrate to this level</b>.<b"
        "r><br><b>Common mistakes</b><br>• The calibrator is set to 114 dB but 94 is chosen here: e"
        "verything reads 20 dB wrong.<br>• The microphone does not fit the calibrator (wrong diamet"
        "er): use the adapter for that size.")};
    case HelpTopic::SplCalApply:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Calibrate to this level"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it does</b><br>Takes the level of the last 2 seconds on this input (in dBFS, witho"
        "ut frequency weighting) and compares it with the calibrator level. The difference is saved"
        " as this input's calibration.<br>Example: the calibrator gives 94.0 dB SPL and the input r"
        "eads −30.0 dBFS. Then 0 dBFS = 94.0 + 30.0 = <b>124.0 dB SPL</b>. From now on, every level"
        " on this input is shown 124.0 dB higher, in dB SPL.<br><br><b>When it can be pressed</b><b"
        "r>• While sound is coming in, between −80 and −1 dBFS.<br>• It is greyed out when the inpu"
        "t is close to clipping (above −1 dBFS) or when there is almost no sound.<br>• It does not "
        "wait for <b>Steady</b>. Press it only after <b>Steady: ready to calibrate</b> is shown, so"
        " that the 2 seconds used are clean.<br><br><b>How to use it</b><br>1. Calibrator on the mi"
        "crophone and switched on.<br>2. Correct <b>Calibrator level</b> chosen.<br>3. <b>Steady</b"
        "> shown: press the button.<br>4. Check the state next to <b>Input</b>: it shows the new va"
        "lue, the method and the date.<br>5. Take the calibrator off carefully. Do not touch the ga"
        "in.<br><br><b>Common mistakes</b><br>• Pressing while the calibrator is being fitted or re"
        "moved: the value is wrong.<br>• Talking or handling noise during the 2 seconds.<br>• Chang"
        "ing the gain afterwards: the calibration is no longer right. Calibrate again.")};
    case HelpTopic::SplCalReading:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Level reading and status"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>The big number</b><br>The level on the chosen input, averaged over the last 2 seconds ("
        "equivalent level, without frequency weighting). It is shown in dBFS. If the input is alrea"
        "dy calibrated, the level in dB SPL follows in brackets, so you can check an old calibratio"
        "n: with the calibrator on, the value in brackets should be the calibrator level.<br><br><b"
        ">The line below</b><br>• <b>Steady: ready to calibrate.</b> The level of the last 3 second"
        "s (checked in half-second steps) stays within 0.3 dB. Good time to press the button.<br>• "
        "<b>Waiting for a steady level…</b> The level still moves: the calibrator is warming up, be"
        "ing fitted, or there is noise. Wait a few seconds.<br>• <b>Too loud</b> (above −1 dBFS): t"
        "he input is close to clipping. Turn the gain down, then calibrate.<br>• <b>Very quiet</b> "
        "(below −70 dBFS): the calibrator is off, on the wrong microphone, or the microphone has no"
        " phantom power (48 V).<br>• <b>Press ▶ Measure first</b>: no sound data is coming in.<br><"
        "br><b>Typical values</b><br>With a 94 dB calibrator and normal gain, a reading between abo"
        "ut −50 and −15 dBFS is usual. The exact number does not matter; it only has to be steady a"
        "nd not too loud.<br><br><b>Common mistakes</b><br>• The calibrator is not pushed fully on:"
        " the level jumps and never becomes steady.<br>• Wind, air conditioning or footsteps: low n"
        "oises make the level move. Use 114 dB in noisy places.")};
    case HelpTopic::SplSensValue:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Microphone sensitivity"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How much voltage the microphone gives for a known sound pressure: 1 "
        "pascal (= 94 dB SPL). It is in the data sheet of the microphone, or on its test sheet.<br>"
        "<br><b>Units</b><br>• <b>mV/Pa</b>: millivolts per pascal, for example 10 mV/Pa.<br>• <b>d"
        "BV/Pa</b>: the same in decibels, for example −40 dBV/Pa (= 10 mV/Pa). This number is alway"
        "s negative; if you type it without the minus sign, it is taken as negative.<br>Conversion:"
        " dBV/Pa = 20 × log<sub>10</sub>(mV/Pa ÷ 1000). 5 mV/Pa = −46, 10 mV/Pa = −40, 20 mV/Pa = −"
        "34 dBV/Pa.<br><br><b>Filled in for you</b><br>If a microphone is assigned to this input in"
        " <b>I/O setup</b> and its sensitivity is entered in <b>Measurement mic settings</b>, the v"
        "alue is filled in automatically (in dBV/Pa).<br><br><b>Common mistakes</b><br>• Choosing t"
        "he wrong unit: 10 typed as dBV/Pa means −10 dBV/Pa, which is 30 dB away from 10 mV/Pa.<br>"
        "• Using the typical value of the model instead of the value measured for your own micropho"
        "ne: a difference of 1–2 dB is common.<br>• Microphones that need phantom power give no sig"
        "nal without it; the sensitivity is only valid with phantom power on.")};
    case HelpTopic::SplMaxInput:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Interface input level at 0 dBFS"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The voltage at the input of the audio interface that makes 0 dBFS (t"
        "he largest value it can record) when the gain is at its lowest setting. In the manual it i"
        "s usually called <b>maximum input level</b> or <b>max input</b>, given in dBu, sometimes i"
        "n dBV. The last value you used is filled in next time.<br><br><b>Where to find it</b><br>•"
        " Look in the specifications of the interface manual, for the input you use.<br>• <b>Mic in"
        "put</b> (XLR): often +4 to +24 dBu, given at the minimum gain.<br>• <b>Line input</b> (jac"
        "k): often +10 to +24 dBu. Line inputs often have no gain knob; then enter 0 for the gain.<"
        "br>• If there are values for several settings (a pad switch, a −10 dBV / +4 dBu switch), u"
        "se the one that matches your setting.<br><br><b>dBu or dBV?</b><br>Both are voltages in de"
        "cibels, with a different reference: 0 dBu = 0.775 V, 0 dBV = 1 V. So <b>0 dBV = +2.2 dBu</"
        "b>. Choose the unit used in the manual; the conversion is done for you. Example: +4 dBu = "
        "+1.8 dBV.<br><br><b>Common mistakes</b><br>• Using the line input value for the mic input "
        "(or the other way round): the result can be 10–30 dB wrong.<br>• Using the maximum <b>outp"
        "ut</b> level instead of the input level.<br>• A pad switch (−10 or −20 dB) is on but not t"
        "aken into account.")};
    case HelpTopic::SplGain:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Input gain"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How many dB you turned up the input gain of the interface, counted f"
        "rom the setting at which the <b>input level at 0 dBFS</b> is given (normally the minimum)."
        " The last value you used is filled in next time.<br><br><b>Where to read it</b><br>• Inter"
        "faces with a display or control software show the gain in dB: read it there. This is the m"
        "ost exact.<br>• On a knob, read the scale printed around it (for example 0 … 60 dB). If th"
        "e scale starts at a value other than 0 (for example +10 dB at minimum), subtract that star"
        "ting value.<br>• Line input without gain knob: enter 0.<br><br><b>Why it is rough</b><br>K"
        "nob scales are printed only every 10 or 20 dB, and the real gain can differ from the marki"
        "ng by a few dB, especially in the middle of the range. A guess between two marks can easil"
        "y be 3 dB off. The positions at the very end (minimum or a printed mark) are the most reli"
        "able.<br><br><b>Common mistakes</b><br>• Turning the knob after entering the value (or aft"
        "er calibrating): the result is no longer right.<br>• Forgetting a pad switch.<br>• Enterin"
        "g the gain of a mixer channel instead of the interface gain.")};
    case HelpTopic::SplSensApply:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Use this value"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>The value shown</b><br>From the three entries the result is calculated and shown as <b>"
        "0 dBFS = … dB SPL</b>. It is updated as you type. The calculation:<br>1. Voltage at 0 dBFS"
        ", at the microphone: input level at 0 dBFS (in dBV) − gain.<br>2. 0 dBFS in dB SPL = 94 + "
        "(that voltage) − sensitivity (dBV/Pa).<br><br><b>Worked example</b><br>• Microphone 10 mV/"
        "Pa = −40 dBV/Pa.<br>• Interface +4 dBu at 0 dBFS = 4 − 2.2 = +1.8 dBV.<br>• Gain 30 dB → 1"
        ".8 − 30 = −28.2 dBV at 0 dBFS.<br>• 1 Pa (94 dB SPL) gives −40 dBV; 0 dBFS is 11.8 dB high"
        "er.<br>• Result: 0 dBFS = 94 + (−28.2) − (−40) = <b>105.8 dB SPL</b>.<br><br><b>What the b"
        "utton does</b><br>Saves the shown value as this input's calibration, marked as <b>Calculat"
        "ed from the sensitivity (guide)</b>. The interface level and the gain are remembered for n"
        "ext time. The button is greyed out until all three entries are numbers.<br><br><b>Check th"
        "e result</b><br>• If you can, check the levels with a sound level meter or a calibrator la"
        "ter. Errors of a few dB are normal with this method.<br>• A result far outside about 100–1"
        "40 dB SPL usually means a wrong unit or the wrong input level (mic or line).")};
    case HelpTopic::SplSlmWeighting:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Weighting on the meter"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The frequency weighting your sound level meter is set to: <b>A</b>, "
        "<b>C</b> or <b>Z</b>. AudioProbe measures the microphone with the same weighting, so that "
        "both values can be compared. The level reading below changes when you change it.<br><br><b"
        ">Which one to use</b><br>• <b>A</b> (dB(A), L<sub>Aeq</sub>): the usual setting of most me"
        "ters.<br>• <b>C</b> (dB(C)): almost flat, keeps the low frequencies.<br>• <b>Z</b>: no wei"
        "ghting (flat). Some meters call it \"flat\" or \"lin\".<br>With pink noise, A and C differ"
        " by several dB, so they must match.<br><br><b>How to use it</b><br>1. Look at the display "
        "of the meter: it shows the weighting (A, C or Z).<br>2. Choose the same here.<br><br><b>Co"
        "mmon mistakes</b><br>• Meter on C, here on A (or the other way round): the calibration is "
        "several dB off, more if there is much bass in the noise.")};
    case HelpTopic::SplSlmValue:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Value on the meter"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The level the sound level meter shows, in dB, measured at the same p"
        "lace and the same time as the microphone. Values from 20 to 160 dB can be entered.<br><br>"
        "<b>How to read the meter</b><br>1. Play steady noise (pink noise) from a loudspeaker, clea"
        "rly louder than the room noise: 10 dB more at least, 20 dB is better. For example 80 dB(A)"
        " in a room with 50 dB(A) background noise.<br>2. Put the meter right next to the microphon"
        "e, at the same height, pointing the same way.<br>3. On the meter, use the equivalent level"
        " <b>Leq</b> (L<sub>Aeq</sub> with A weighting) over about 10 seconds or more. A moving Fas"
        "t or Slow reading is harder to read exactly.<br>4. Enter that value here, while the noise "
        "keeps playing at the same level.<br><br><b>What AudioProbe compares</b><br>AudioProbe uses"
        " its own level of the <b>last 3 seconds</b> (equivalent level, with the weighting chosen a"
        "bove) at the moment you press the button. The big reading below shows that level; wait for"
        " <b>Steady: ready to match</b>.<br><br><b>Common mistakes</b><br>• Meter and microphone at"
        " different places (a step away, or one behind the other): a few dB difference.<br>• Your b"
        "ody between the loudspeaker and the meter, or the meter held close to your body.<br>• The "
        "noise level changed between reading the meter and pressing the button.<br>• Wind or air co"
        "nditioning on the microphone.")};
    case HelpTopic::SplSlmApply:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Match the meter"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it does</b><br>Takes AudioProbe's level of the last 3 seconds (with the chosen wei"
        "ghting) and compares it with the value of the meter. The difference is saved as this input"
        "'s calibration, marked as <b>Matched to a sound level meter (guide)</b>.<br>Example: the m"
        "eter shows 85.0 dB(A), the input reads −25.0 dBFS with A weighting. Then 0 dBFS = 85.0 + 2"
        "5.0 = <b>110.0 dB SPL</b>.<br><br><b>When it can be pressed</b><br>As soon as a level is s"
        "hown. It does not wait for <b>Steady</b>, so check that first. If no sound is coming in, o"
        "r the value on the meter is missing or outside 20–160 dB, a message tells you so.<br><br><"
        "b>How to use it</b><br>1. Same weighting here and on the meter.<br>2. Noise playing, <b>St"
        "eady</b> shown.<br>3. Enter the meter's Leq and press the button while the noise still pla"
        "ys.<br>4. Check: the level in brackets after the dBFS reading should now match the meter.<"
        "br><br><b>How good is it?</b><br>Only as good as the meter and as close as the two are pla"
        "ced: expect about 1 dB with a good meter, more with a simple one. For exact work use a sou"
        "nd calibrator.")};
    case HelpTopic::SplCalRemove:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Remove calibration"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it does</b><br>Deletes the SPL calibration of the input chosen above, after asking"
        " you to confirm. This input then shows dBFS again. Other inputs, and the microphone assign"
        "ed in <b>I/O setup</b> with its frequency correction, are not changed.<br>The button is gr"
        "eyed out when this input is not calibrated.<br><br><b>When to use it</b><br>• You changed "
        "the microphone, the interface setting or the gain, and cannot calibrate again right now: a"
        "n old calibration would show wrong values without warning.<br>• You calibrated by mistake "
        "(wrong input, wrong calibrator level).<br>A new calibration simply replaces the old one, s"
        "o you do not need to remove it first.<br><br><b>Good to know</b><br>The spectrum shows dB "
        "SPL only when every measurement mic is calibrated. After removing one calibration, it goes"
        " back to dBFS.")};
    case HelpTopic::MicRemind:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Suggest calibrating again"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>After how long the application suggests calibrating again. It applie"
        "s to every microphone and every input. When the time has passed, the input card shows a no"
        "te in red, for example \"Response calibrated over 12 months ago: calibrate again.\"<br><br"
        "><b>What is checked</b><br>• <b>The frequency response</b> of the microphone on the input,"
        " when it was measured: from the maker's calibration file, by comparison with a reference m"
        "icrophone, or matched to another microphone. The <b>Date</b> in the form is used.<br>• <b>"
        "The SPL calibration</b> of the input (<b>SPL calibration</b>), from the day it was done.<b"
        "r>• A response traced from a data sheet or made from the specifications is a guide only an"
        "d does not age, so it is not checked.<br><br><b>Which period?</b><br>• <b>After 1 year</b>"
        ": the usual choice. Measurement microphones change slowly with age, temperature, humidity "
        "and knocks; many makers suggest a yearly check.<br>• <b>After 6 months</b>: for microphone"
        "s used outdoors, carried every day, or for work where the level must be exact.<br>• <b>Aft"
        "er 2 years</b>: for microphones kept carefully and used rarely.<br>• <b>Never</b>: no note"
        "s. Use this only if you keep track of calibration yourself.<br><br><b>Good to know</b><br>"
        "• The SPL calibration is also wrong as soon as the input gain or the interface is changed,"
        " whatever the date. Calibrate again then.<br>• A quick check before each job: put the soun"
        "d calibrator on the microphone and look at the sound level reading. If it is within about "
        "0.5 dB, the calibration is still good.")};
    case HelpTopic::SplRecord:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Record (sound level log)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Starts a sound level log: the levels of every measurement mic a"
        "re written down for each interval (see <b>Log every</b>) until you press <b>■ Stop logging"
        "</b>. The time logged so far is shown next to the button.<br><br><b>What is logged</b><br>"
        "For each interval and each measurement mic: the equivalent level (Leq), the highest and lo"
        "west Fast level (LFmax, LFmin) in A, C and Z weighting, the C-weighted peak (LCpeak) and w"
        "hether the input was overloaded. The A-weighted Fast level every 0.1 s is also kept, for t"
        "he statistical levels LAF10, LAF50 and LAF90 of the whole log.<br><br><b>How to use it</b>"
        "<br>1. Calibrate the inputs first (<b>Settings → SPL calibration</b>); otherwise the log i"
        "s in dBFS, not dB SPL.<br>2. Choose <b>Log every</b>.<br>3. Press <b>● Record</b>. Logging"
        " goes on while other tabs are shown.<br>4. Press <b>■ Stop logging</b>, then <b>Logs…</b> "
        "to look at the result, export it or make a report.<br><br><b>Good to know</b><br>• The log"
        " is saved in the application's data folder every minute and when logging stops, so little "
        "is lost if the PC stops.<br>• Logging stops (and the log is saved) when the measurement st"
        "ops or the inputs change (I/O setup, calibration).<br>• <b>Reset</b> of the meters does no"
        "t affect the log.<br>• Do not change the input gain while logging: the calibration would n"
        "o longer be right.")};
    case HelpTopic::SplRecordInterval:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Log every"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The length of one row of the log. Each row holds the Leq, the Fast m"
        "aximum and minimum and the peak of that time.<br><br><b>Which one?</b><br>• <b>1 s</b>: to"
        " see every event (a door, a shout, a drum hit). Long logs get large (3600 rows per hour).<"
        "br>• <b>10 s</b> / <b>1 min</b>: concerts, rehearsals, events; the usual choice.<br>• <b>5"
        " min</b> / <b>15 min</b>: environmental noise over a day or a night.<br><br><b>Good to kno"
        "w</b><br>• The values of the whole log (Leq, maximum, LAF10/50/90) do not depend on the in"
        "terval.<br>• Choose the shortest interval you may need: rows can be combined into longer o"
        "nes later (the report does this), but not split.<br>• It cannot be changed while logging.")};
    case HelpTopic::SplLogOpen:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Logs"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Opens the stored sound level logs: a list of all logs, and for "
        "the chosen one the values of the whole log, a graph of the level over time and a table wit"
        "h every interval. From there you can export a CSV file or save a report (PDF).<br><br><b>G"
        "ood to know</b><br>While logging, the running log can be opened too; it shows the time up "
        "to now.")};
    case HelpTopic::SplLogList:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Logs"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Every sound level log you recorded, newest first. Each entry shows w"
        "hen the log started and how long it is (hours:minutes:seconds). Click one to show it on th"
        "e right.<br><br><b>Good to know</b><br>• Logs are kept in the application's data folder an"
        "d stay after restarting.<br>• To keep a log elsewhere or send it to someone, use <b>Export"
        " CSV…</b> or <b>Save report (PDF)…</b>.")};
    case HelpTopic::SplLogDelete:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Delete a log"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Deletes the chosen log from the data folder, after asking once."
        " It cannot be undone; export it first if you may need it.")};
    case HelpTopic::SplLogWeighting:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Weighting"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The frequency weighting of the Leq, maximum and minimum shown in the"
        " summary, the graph, the table and the report. The peak is always C-weighted (LCpeak), and"
        " LAF10/50/90 are always A-weighted.<br><br><b>Which one?</b><br>• <b>A</b>: how loud it so"
        "unds to people; used for noise limits and for hearing protection (LAeq).<br>• <b>C</b>: in"
        "cludes the low frequencies; shows how much bass there is (LCeq). Event limits often give L"
        "Aeq and LCeq together.<br>• <b>Z</b>: no weighting; the plain level.<br><br><b>Good to kno"
        "w</b><br>All three are logged; changing this only changes what is shown.")};
    case HelpTopic::SplLogSummary:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Whole log"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The values of the whole log, one row per measurement mic.<br><br><b>"
        "The columns</b><br>• <b>Leq</b>: the equivalent level of the whole time: one steady level "
        "with the same energy. The main value for a concert or a day.<br>• <b>LFmax</b> / <b>LFmin<"
        "/b>: the highest and lowest Fast level.<br>• <b>LCpeak</b>: the highest C-weighted peak; l"
        "imits for hearing protection use it (often 135–140 dB).<br>• <b>LAF10</b>: the level excee"
        "ded 10 % of the time; the loud moments.<br>• <b>LAF50</b>: exceeded half the time; the mid"
        "dle.<br>• <b>LAF90</b>: exceeded 90 % of the time; the background noise.<br>• <b>Overload<"
        "/b>: \"Yes\" if the input reached full scale at least once; the values may then be too low"
        ".<br><br><b>Units</b><br>dB SPL for calibrated inputs; dBFS when the input was not calibra"
        "ted while logging.")};
    case HelpTopic::SplLogGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Level over time"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The level of each interval over the time of the log: the bold line i"
        "s the Leq of each row, the faint line above it the Fast maximum. Each measurement mic has "
        "its own colour (the same as its input card). The times along the bottom are the clock time"
        "s.<br><br><b>How to read it</b><br>• A steady bold line: steady noise. Sharp peaks of the "
        "faint line far above it: short loud events.<br>• Compare the bold line with your limit (fo"
        "r example LAeq 100 dB per 15 min at a concert).<br>• For the exact numbers, look at the ta"
        "ble below.")};
    case HelpTopic::SplLogTable:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Every interval"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>One row per interval: the start time, and for each measurement mic t"
        "he Leq, the Fast maximum and minimum (in the chosen weighting), the C-weighted peak and \""
        "Overload\" when the input reached full scale.<br><br><b>Good to know</b><br>• Drag the lin"
        "e between the graph and the table to give the table more room.<br>• To work with the numbe"
        "rs in a spreadsheet, use <b>Export CSV…</b>; it has all weightings.")};
    case HelpTopic::SplLogCsv:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Export CSV"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Saves the log as a CSV file that spreadsheet programs open: one"
        " row per interval with the time, and for each measurement mic the Leq, Fast maximum, Fast "
        "minimum and peak in A, C and Z weighting, and 1 when the input was overloaded.<br><br><b>D"
        "etails</b><br>• The first lines (starting with #) say when the log started, the interval, "
        "and for each input the microphone, the calibration and the unit (dB SPL or dBFS).<br>• Dec"
        "imal point \".\", separator \",\", UTF-8 text.")};
    case HelpTopic::SplLogReport:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Save report (PDF)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Makes a report of the log as a PDF file, ready to print or send"
        ".<br><br><b>What is in it</b><br>• Page 1: start, end and length, the logging interval, th"
        "e audio interface, and for each input the microphone, how it is calibrated and the unit; t"
        "he values of the whole log (Leq, LFmax, LFmin, LCpeak, LAF10/50/90, overload); the graph o"
        "f the level over time.<br>• Next pages: a table of the levels. To keep the report short, r"
        "ows are combined into longer ones (for example 1 min or 5 min) when the log is long.<br><b"
        "r><b>Good to know</b><br>The weighting chosen above is used for the Leq, maximum and minim"
        "um.")};
    case HelpTopic::CmpMethod:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Method"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How the response of your microphone is found.<br><br><b>The two meth"
        "ods</b><br>• <b>Comparison</b>: with a <b>calibrated reference mic</b> (one with the maker"
        "'s calibration file; you can borrow one). Both are measured at the same place; the differe"
        "nce plus the known response of the reference is the response of your microphone. Nearly as"
        " exact as the reference itself.<br>• <b>Relative</b>: with one of <b>your own</b> micropho"
        "nes as the reference. The others are matched to it, so all of them read the same; whether "
        "they are right depends on the reference. Use it when you average several microphones (they"
        " then differ less from each other).<br><br><b>Good to know</b><br>Only the shape of the re"
        "sponse is found (0 dB at 1 kHz). The level (sensitivity) is calibrated separately in <b>SP"
        "L calibration</b>.")};
    case HelpTopic::CmpRefMic:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Reference mic"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The microphone the other one is compared with. For a <b>comparison</"
        "b> only microphones with a measured response (maker's calibration file, or an earlier comp"
        "arison) are listed. For a <b>relative</b> calibration every registered microphone is liste"
        "d.<br><br><b>Good to know</b><br>Register the reference first in <b>Measurement mic settin"
        "gs</b> and read its calibration file.")};
    case HelpTopic::CmpTargetMic:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Mic to calibrate"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The microphone whose response is measured. The result is stored in t"
        "his microphone (<b>Save to the mic to calibrate</b>), with the method, today's date and th"
        "e name of the reference.<br><br><b>Good to know</b><br>Register it first in <b>Measurement"
        " mic settings</b> (a name and the maker and model are enough).")};
    case HelpTopic::CmpArrange:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Arrangement"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>The two ways</b><br>• <b>One after the other, same input</b>: the most exact. Put the r"
        "eference in the stand, measure; take it out, put the mic to calibrate in exactly the same "
        "place, measure. Repeat. Both use the same input and preamp, so the input does not count.<b"
        "r>• <b>Side by side, two inputs</b>: both microphones at the same time, as close together "
        "as possible (capsules touching, pointing the same way). Quicker, but the two places differ"
        " a little, which shows in the highs (above about 5 kHz), and the two inputs must have the "
        "same gain.<br><br><b>Good to know</b><br>For the side-by-side way, measure a second time w"
        "ith the microphones swapped; the average of both is more exact.")};
    case HelpTopic::CmpInput:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Input"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The input the microphone is connected to. Only inputs set to <b>Meas"
        "urement mic</b> in I/O setup are listed. The microphone assigned to the input there does n"
        "ot matter here: the measurement is made without any microphone correction.")};
    case HelpTopic::CmpGate:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Time window"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How much of the sound is used: only the direct sound from the loudsp"
        "eaker, cut off before the first reflection (floor, walls) arrives. Reflections differ betw"
        "een two microphone places and would show as ripples in the result.<br><br><b>Which one?</b"
        "><br>• The window must end before the first reflection. With the loudspeaker 1.5 m from th"
        "e microphone and 1.5 m above the floor, the floor reflection comes about 5 ms after the di"
        "rect sound: choose <b>5 ms</b>.<br>• A shorter window removes more of the room but works o"
        "nly at higher frequencies: below about 1.5 ÷ window (300 Hz for 5 ms) the full sound is us"
        "ed. <b>3 ms</b>: from 500 Hz; <b>10 ms</b>: from 150 Hz.<br>• <b>None</b>: in a very dampe"
        "d room or outdoors.<br><br><b>Good to know</b><br>Most measurement microphones are flat in"
        " the lows; the important part is the highs, where the window works well.")};
    case HelpTopic::CmpMeasure:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Measure"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Measures the transfer function from the loudspeaker to the micr"
        "ophone for about 5 seconds (the first 1.5 s are skipped while the average fills). Each pre"
        "ss adds one measurement.<br><br><b>How to do it</b><br>1. Connect the reference signal (I/"
        "O setup), press <b>▶ Measure</b>, and play <b>pink noise</b> from the generator, 10–20 dB "
        "above the background noise.<br>2. <b>One after the other</b>: put the reference in the sta"
        "nd → <b>Measure the reference mic</b>; put the mic to calibrate in the same place → <b>Mea"
        "sure the mic to calibrate</b>. Repeat 3 times, taking the microphones out and back in each"
        " time.<br>3. <b>Side by side</b>: <b>Measure both</b>, 3 times; swap the two places betwee"
        "n the measurements.<br><br><b>Common mistakes</b><br>• The microphones are not at exactly "
        "the same place (1 cm already changes the highs).<br>• Different angle: point both the same"
        " way at the loudspeaker.<br>• Noise while measuring: talk, steps, air conditioning.")};
    case HelpTopic::CmpClear:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Start again"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Forgets all measurements of this window and the result, to star"
        "t again (for example after moving the loudspeaker). Changing the method, a microphone or a"
        "n input does this too.")};
    case HelpTopic::CmpResult:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Result"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The frequency response of the microphone to calibrate, found from th"
        "e measurements: 0 dB at 1 kHz. Above 0 dB the microphone hears that frequency louder than "
        "at 1 kHz, below 0 dB softer. With several measurements the faint lines show the spread (± "
        "one standard deviation).<br><br><b>How to read it</b><br>• A good measurement microphone s"
        "tays within about ±1 dB up to 10 kHz and may rise or fall a few dB above.<br>• Faint lines"
        " far from the line: the measurements differ (position, angle, noise); measure again.<br>• "
        "Sharp narrow dips and peaks are usually not the microphone but reflections; use a shorter "
        "time window or move away from walls.")};
    case HelpTopic::CmpSave:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Save to the mic to calibrate"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Stores the result as the frequency response of the microphone t"
        "o calibrate, with <b>How it was made</b> = Comparison calibration or Relative calibration,"
        " today's date and the reference as the source. It is used at once for every input this mic"
        "rophone is assigned to.<br><br><b>Good to know</b><br>• A response from the maker's calibr"
        "ation file is replaced only after you confirm.<br>• The date starts the reminder to calibr"
        "ate again.<br>• Export the microphone afterwards (<b>Measurement mic settings → Export…</b"
        ">) to keep a copy.")};
    case HelpTopic::ModeImpulse:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Impulse response: what it is"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How a space (a room, a hall; or a loudspeaker in it) answers one sho"
        "rt click: the direct sound first, then the reflections from floor, walls and ceiling, then"
        " the reverberation dying away. From it come the <b>reverberation time</b>, the <b>clarity<"
        "/b> of speech and music, and the <b>speech transmission index (STI)</b>.<br><br><b>How it "
        "is measured</b><br>Instead of a click (too weak, and noise spoils it) a <b>sweep</b> is pl"
        "ayed: a tone gliding from low to high. The recording is converted back into the answer to "
        "a click. This gives a clean result even with some background noise.<br><br><b>How to start"
        "</b><br>1. Set one input to <b>Measurement mic</b> (I/O setup) and press <b>▶ Measure</b>."
        "<br>2. Choose the loudspeaker output in the signal generator and set the <b>Output level</"
        "b> (the sweep uses it). Start at a low level.<br>3. Press <b>● Measure with a sweep</b> an"
        "d keep quiet until it ends.<br>4. Read the decay and the table. Measure at 2–3 places in t"
        "he space and compare.<br><br><b>Good to know</b><br>• An input set to <b>Reference signal<"
        "/b> (the generator output connected back to an input) is used automatically: the timing be"
        "comes exact.<br>• Nothing needs to be calibrated: the parameters depend only on the shape "
        "of the decay.")};
    case HelpTopic::ImpSignal:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Signal"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The test signal played to measure the impulse response.<br><br><b>Th"
        "e two signals</b><br>• <b>Sweep</b> (usual): a tone gliding from 20 Hz to 20 kHz. Gives th"
        "e most range above the background noise, and distortion of the loudspeaker does not distur"
        "b the result.<br>• <b>Pink noise</b>: a calculated noise in which every frequency is prese"
        "nt at a steady level. In a hall with people it is often <b>more acceptable</b> than a swee"
        "p, and it is less sensitive to a short disturbance (a cough spreads over all of it). Needs"
        " a longer measurement for the same result: choose 10 s or more.<br><br><b>Good to know</b>"
        "<br>Both are played once at the <b>Output level</b> of the signal generator. The result is"
        " calculated in the same way.")};
    case HelpTopic::ImpSweep:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Length"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How long the test signal (sweep or noise) lasts.<br><br><b>Which one"
        "?</b><br>• Longer = more energy at each frequency = less influence of background noise: ea"
        "ch doubling gains about 3 dB.<br>• <b>5 s</b>: the usual choice for a sweep.<br>• <b>10–20"
        " s</b>: noisy places, large halls with long reverberation, or pink noise.<br>• <b>1–2 s</b"
        ">: quick checks in a quiet room.<br><br><b>Common mistakes</b><br>Someone talks or a door "
        "slams during a sweep: the result shows bumps. Measure again.")};
    case HelpTopic::ImpTail:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Decay time"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How long recording continues after the sweep ends, so that the rever"
        "beration can die away. It is also the length of the impulse response.<br><br><b>Which one?"
        "</b><br>Choose at least the reverberation time of the space, better 1.5 times: <b>1 s</b> "
        "small rooms and offices, <b>2 s</b> classrooms and meeting rooms, <b>4 s</b> halls and gym"
        "s, <b>8 s</b> churches and very large spaces.<br><br><b>Common mistakes</b><br>Too short: "
        "the decay is cut off and the reverberation times come out too short or cannot be measured "
        "(shown as —).")};
    case HelpTopic::ImpBands:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Bands"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How the frequencies are divided for the table: <b>Octave</b> (63 Hz "
        "to 8 kHz, 8 bands), <b>1/3 octave</b> (50 Hz to 10 kHz, 24 bands), or <b>Your own</b> band"
        "s.<br><br><b>Which one?</b><br>• <b>Octave</b>: the usual way to report reverberation time"
        "s; easy to read.<br>• <b>1/3 octave</b>: more detail, for example to find one frequency th"
        "at rings too long. The narrow low bands need more decay to be reliable, and they cannot sh"
        "ow reverberation shorter than about 0.3–0.8 s (the band filter itself rings that long).<br"
        ">• <b>Your own…</b>: write the bands as lowest–highest frequency, separated by commas, for"
        " example <b>100-400, 400-1.6k, 1.6k-6.4k</b> (low, mid and high). Useful for a specificati"
        "on that asks for certain bands. Choosing the item again lets you change them.<br><br><b>Go"
        "od to know</b><br>Changing it calculates the current results again; no new measurement is "
        "needed.")};
    case HelpTopic::ImpMeasure:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Measure with a sweep"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Plays the sweep through the outputs of the signal generator at "
        "its <b>Output level</b>, records every measurement mic at the same time, and calculates th"
        "e impulse response and its values. A running noise of the generator is stopped first. Pres"
        "s again to stop.<br><br><b>How to do it</b><br>1. Loudspeaker: a small one pointing into t"
        "he space (for reverberation a loudspeaker that radiates in all directions is best).<br>2. "
        "Microphone: at a listener's place, at ear height, at least 1 m from walls.<br>3. Level: th"
        "e sweep should be clearly louder than the background noise, without the input meter turnin"
        "g red. Try a short sweep first.<br>4. Keep quiet until the end.<br><br><b>Common mistakes<"
        "/b><br>• Input overloaded (red meter): the result is wrong; turn the level or the input ga"
        "in down.<br>• Too soft: <b>Dynamic range</b> in the table below 45 dB: T30 cannot be measu"
        "red (below 35 dB, T20 neither).<br>• The wrong output: check <b>Output to</b> in the signa"
        "l generator.")};
    case HelpTopic::ImpOpen:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Open WAV"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Reads an impulse response saved as a WAV file (by this program "
        "or another one) and calculates its values. A file with several channels gives one result p"
        "er channel.<br><br><b>Good to know</b><br>• The file must be an impulse response, not a re"
        "cording of a sweep or of music.<br>• 16, 24 and 32-bit and floating point files can be rea"
        "d.")};
    case HelpTopic::ImpSave:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Save as WAV"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Saves the impulse response of the selected result as a WAV file"
        " (32-bit floating point, mono). It starts 10 ms before the direct sound.<br><br><b>What fo"
        "r?</b><br>• To keep it with the report of the space.<br>• To open it later here, or in oth"
        "er programs (for example for a convolution reverb or for a simulation).")};
    case HelpTopic::ImpResult:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Result"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Which result is shown: one per measurement mic of the last measureme"
        "nt, or one per channel of an opened file.<br><br><b>Several mics at once</b><br>Every inpu"
        "t set to <b>Measurement mic</b> is recorded at the same time, from the same sweep. With tw"
        "o or more mics, choose <b>All mics (overlaid)</b>: the graph shows the decay curves (or th"
        "e impulse responses) of all mics in their colors, and the table compares the mics for the "
        "band chosen in <b>Band</b>, with their <b>Average</b> (of the reliable values only; values"
        " in parentheses are left out). Averaging several mic positions is the usual way to describ"
        "e a room. The waterfall shows one mic at a time.")};
    case HelpTopic::ImpView:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Show"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>The two views</b><br>• <b>Decay</b>: the energy over time in dB (thin line) and the <b>"
        "decay curve</b> (thick white line), which is the smoothed decay used for the reverberation"
        " times. The dashed line is the background noise.<br>• <b>Waveform</b>: the impulse respons"
        "e itself: the direct sound, then the single reflections, then the dense reverberation.<br>"
        "• <b>Waterfall</b>: the spectrum at successive moments, one line per moment, later ones fu"
        "rther back. Shows which frequencies ring on.<br><br><b>How to read the decay</b><br>• A st"
        "raight decay curve: an even, diffuse reverberation; the reverberation times are dependable"
        ".<br>• Bent (fast first, then slow): two parts of the space decay differently (for example"
        " a stage house and the audience), or the early part is dominated by strong reflections.<br"
        ">• Steps or ripples in the energy: strong single reflections or a flutter echo between two"
        " parallel walls.")};
    case HelpTopic::ImpBand:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Band"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Which frequency band the graph shows, or <b>All frequencies</b>. Cli"
        "cking a column of the table chooses its band too.<br><br><b>Good to know</b><br>Low bands "
        "usually decay more slowly than high ones (air and soft materials absorb the highs). Look a"
        "t the 500 Hz and 1 kHz bands for speech.")};
    case HelpTopic::ImpGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Graph"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The selected result and band, as chosen in <b>Show</b>. Time 0 is th"
        "e arrival of the direct sound.<br><br><b>How to read it</b><br>• <b>Decay</b>: the reverbe"
        "ration time is the time the decay curve needs to fall by 60 dB. A curve that falls 30 dB i"
        "n 0.5 s has a reverberation time of 1 s.<br>• Where the energy meets the dashed line, the "
        "space is as quiet as the background noise: the curve after it is not used.<br>• <b>Wavefor"
        "m</b>: separate spikes after the direct sound are reflections; their delay × 343 m/s is th"
        "e extra path length.")};
    case HelpTopic::ImpTable:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Values per band"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>The values</b><br>• <b>EDT</b> (early decay time): from the first 10 dB of the decay, t"
        "imes 6. Close to what one hears as reverberance.<br>• <b>T20</b>, <b>T30</b>: the reverber"
        "ation time from the decay from −5 to −25 dB (×3) and from −5 to −35 dB (×2). <b>T30</b> is"
        " the usual value to report; T20 when there is less dynamic range.<br>• <b>C50</b>: clarity"
        " for speech: energy of the first 50 ms against the rest, in dB. Above 0 dB is good for spe"
        "ech.<br>• <b>C80</b>: clarity for music, with 80 ms. About −2 to +4 dB is usual for concer"
        "t halls.<br>• <b>D50</b>: definition: share of the energy in the first 50 ms, in %. Above "
        "50 % is good for speech.<br>• <b>Dynamic range</b>: how far the decay falls before the bac"
        "kground noise.<br><br><b>Values in brackets</b><br>Not dependable: the dynamic range is to"
        "o small (T20 needs 35 dB, T30 45 dB), or the decay is not straight, or (in low, narrow ban"
        "ds) the reverberation is shorter than twice the band filter's own ringing, so the value wo"
        "uld mostly show the filter. — means it could not be measured. Measure with a longer sweep,"
        " louder, or more quietly; for short reverberation at low frequencies, use octave bands.<br"
        "><br><b>Typical reverberation times</b><br>Living room 0.4 s · classroom 0.6–0.8 s · meeti"
        "ng room 0.5–0.8 s · concert hall 1.8–2.2 s · church 3–6 s.")};
    case HelpTopic::ImpAssessment:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Assessment"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it shows</b><br>What the values of this result say about the measurement and the s"
        "pace, and what to do. Each line starts with a mark: <b>Good</b> (nothing to do), <b>Check<"
        "/b> (worth a look or an improvement), <b>Problem</b> (measure again or fix first), <b>Info"
        "</b> (how to read it). The same text goes into the PDF report.<br><br><b>The rules</b><br>"
        "• <b>Measurement</b>: the decay above the background noise. T30 needs 45 dB, T20 35 dB.<br"
        ">• <b>Reverberation time</b>: the mean of 500 Hz and 1 kHz (T30, else T20), as is usual fo"
        "r describing a space. Below 0.6 s dry, 0.6–1.0 s somewhat short, 1.0–1.6 s medium, 1.6–2.4"
        " s long, longer: very long.<br>• <b>Bass ratio</b>: (T125 + T250) / (T500 + T1k). Above 1."
        "3 the low frequencies ring much longer (boomy); below 0.9 they ring shorter (thin).<br>• <"
        "b>Straight decay</b>: T30 more than 10 % longer than T20 in the middle bands means a bent "
        "decay. A bent curve for all frequencies often comes only from longer low frequencies: look"
        " at the bands.<br>• <b>EDT / T30</b> below 0.75: strong direct sound, the mic is close to "
        "the loudspeaker.<br>• <b>D/R</b>: above 0 dB the direct sound is louder (inside the critic"
        "al distance).<br>• <b>STI</b>: 0.75 and up excellent, 0.60 good, 0.45 fair, 0.30 poor, bel"
        "ow bad. <b>D50</b>: 50 % or more is good for speech.<br><br><b>Good to know</b><br>These a"
        "re rules applied to numbers: a guide, not a verdict. The values hold for this mic position"
        " and for the space as it is now (an audience absorbs sound and shortens the reverberation)"
        ". Measure at several audience positions and listen.")};
    case HelpTopic::ImpSummary:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Values of the whole response"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>The values</b><br>• <b>STI</b> (speech transmission index): how well speech is understo"
        "od, from 0 (not at all) to 1 (perfectly), calculated from the reverberation in the octave "
        "bands 125 Hz–8 kHz. Rough guide: below 0.45 poor, 0.45–0.60 fair, 0.60–0.75 good, above 0."
        "75 excellent. Public address systems often need at least 0.50.<br>• <b>STIPA</b>: the simp"
        "lified STI (two modulation frequencies per band). Close to the STI.<br>• <b>D/R</b>: direc"
        "t-to-reverberant ratio: the energy of the direct sound (2.5 ms around it) against everythi"
        "ng after it, in dB. Above 0 dB the direct sound dominates (close to the loudspeaker).<br>•"
        " <b>T30</b>: the reverberation time over all frequencies.<br><br><b>Good to know</b><br>Th"
        "e STI here includes the reverberation only: not the background noise, and not the effect o"
        "f the speech level on hearing (the absolute levels are not known). With background noise d"
        "uring use (audience, air conditioning), the real STI is lower.")};
    case HelpTopic::ImpWaterfall:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Waterfall"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The spectrum of the response at successive moments after the direct "
        "sound, all drawn on the same axes. The bright, thick line is the start; each later moment "
        "is darker. The colour scale at the top right gives the time of each colour (ms after the s"
        "tart). Every line is read on the same scales: frequency at the bottom, level on the left. "
        "0 dB is the loudest point of the first line.<br><br><b>How to read it</b><br>• Every frequ"
        "ency should die away at about the same speed: the darker lines sink evenly below the brigh"
        "t one.<br>• A place where the dark lines stay close under the bright one is a frequency th"
        "at rings on: often a <b>room mode</b> in the lows (a standing wave between two walls), hea"
        "rd as boom on certain bass notes.<br>• In the highs, a ridge can be a flutter echo or a re"
        "sonance of a panel.<br><br><b>Good to know</b><br>• The time covered is about half the rev"
        "erberation time, in 12 slices; the length of one slice is in the title. A slice cannot sep"
        "arate frequencies closer than about 1 ÷ its length (50 ms: 20 Hz), so the lowest octave is"
        " coarse.<br>• The lines are smoothed in 1/6 octaves.")};
    case HelpTopic::TfShowImpulse:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Impulse response (transfer function)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Shows or hides a fourth graph under the others: the <b>live imp"
        "ulse response</b>, calculated from the same measurement as the magnitude and phase. The se"
        "lector next to it sets how much time is shown (20–500 ms).<br><br><b>When is it useful?</b"
        "><br>• To check the delay: the direct sound should be at 0 ms. If it is somewhere else, th"
        "e delay is not set right.<br>• To see reflections (a desk, the floor, a wall nearby) and h"
        "ow far away they are.<br>• To compare the arrival of two loudspeakers (each mic has its ow"
        "n colour).")};
    case HelpTopic::TfImpulse:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Impulse response (live)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How the system answers one short click, calculated continuously from"
        " the pink noise: time on the horizontal axis, the strongest peak = 1. Time 0 is the direct"
        " sound after the delay correction; the few milliseconds before it are shown too.<br><br><b"
        ">How to read it</b><br>• One sharp peak at 0 ms: the delay is right.<br>• Smaller peaks la"
        "ter: reflections. Their delay × 343 m/s is the extra path length (1 ms = 34 cm).<br>• Ripp"
        "les before the peak: often the band limit of the measurement or a filter of the loudspeake"
        "r, not a real early sound.<br>• A wide, smeared peak: the delay keeps changing (moving air"
        ", a moving microphone) or the coherence is low.<br><br><b>Good to know</b><br>The longest "
        "time that can be shown is about half the FFT size (<b>FFT size</b> in the detailed setting"
        "s); for a room's reverberation use the <b>Impulse response</b> tab instead.<br><br><b>In a"
        " window of its own</b><br>The <b>window icon</b> (a window with an arrow out of it, at the"
        " end of the title row) moves this graph into a separate window, to see it large or on anot"
        "her screen. It keeps measuring there, also while another measurement is shown in the main "
        "window, and <b>❚❚ Pause</b> freezes it as well. To put it back, close that window (×), or "
        "press <b>Put it back here</b> in its place in the main window.")};
    case HelpTopic::Purpose:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Choose by purpose"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What does it do?</b><br>Opens a short list of common jobs: the frequency response of a "
        "loudspeaker, aligning two sounds (delay), the reverberation of a space, and the sound leve"
        "l. Choosing one opens the right measurement and sets its settings to good values. Measurin"
        "g starts if it was stopped.<br><br><b>Good to know</b><br>• The signal generator is never "
        "started for you: you start it when the amplifier is ready.<br>• If something is missing (f"
        "or example the reference signal input), you are told what to do.<br>• You can change any s"
        "etting afterwards.")};
    case HelpTopic::PurposeSpeaker:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Frequency response of a loudspeaker"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is prepared</b><br>The <b>Transfer function</b> tab, <b>pink noise</b> in the sign"
        "al generator, and the automatic delay.<br><br><b>What you need</b><br>• A measurement mic "
        "in front of the loudspeaker (on its axis, about 1 m for a small one).<br>• An input set to"
        " <b>Reference signal</b>: the signal sent to the loudspeaker, connected back to an input ("
        "a cable from a spare output to a spare input, or the loopback of the interface).<br><br><b"
        ">Then</b><br>Start the signal generator at a low level and raise it until the sound is cle"
        "arly above the background noise. The magnitude graph is the frequency response.")};
    case HelpTopic::PurposeDelay:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Align two sounds (delay)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is prepared</b><br>The <b>Transfer function</b> tab with <b>pink noise</b> and the"
        " automatic delay: the delay field shows how late the sound arrives at the microphone.<br><"
        "br><b>How to align</b><br>1. Play only the main loudspeaker: read the delay.<br>2. Play on"
        "ly the second loudspeaker (for example a delay tower or a subwoofer): read its delay.<br>3"
        ". Set the difference on the processor of the closer loudspeaker, so both arrive together. "
        "Check with the phase graph: where both play, their phase lines should lie on top of each o"
        "ther.<br><br><b>Good to know</b><br>Needs an input set to <b>Reference signal</b>, as for "
        "the frequency response.")};
    case HelpTopic::PurposeRoom:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Reverberation of a space"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is prepared</b><br>The <b>Impulse response</b> tab (5 s sweep, octave bands).<br><"
        "br><b>Then</b><br>1. Choose the loudspeaker output in the signal generator and set a low <"
        "b>Output level</b>.<br>2. Put the microphone at a listener's place.<br>3. Press <b>● Measu"
        "re with a sweep</b> and keep quiet. Raise the level if the dynamic range in the table is b"
        "elow 45 dB.<br>4. Measure at 2–3 places.<br><br><b>Good to know</b><br>No reference signal"
        " input is needed (it is used if there is one).")};
    case HelpTopic::PurposeSoundLevel:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Sound level"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is prepared</b><br>The <b>Sound level</b> tab: a meter per measurement mic with Fa"
        "st, Leq and the maximum.<br><br><b>Before measuring</b><br>Calibrate the microphone (<b>Se"
        "ttings → SPL calibration</b>), otherwise the values are in dBFS and say nothing about the "
        "real loudness.<br><br><b>Then</b><br>Press <b>Reset</b> when the part you want to measure "
        "starts. Press <b>● Record</b> to keep a log.")};
    case HelpTopic::TimerTarget:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Which measurement the timer runs"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The timer repeats a measurement by itself, so you can follow how som"
        "ething changes over time without pressing buttons: a loudspeaker warming up, a space filli"
        "ng with people, the noise of a building through the day.<br><br><b>The four choices</b><br"
        ">• <b>Transfer function: capture traces</b> — at each interval, the present result of ever"
        "y shown measurement mic is added to the traces (as with <b>＋ Capture</b>) and saved as a C"
        "SV file. The signal generator must be on.<br>• <b>Spectrum: save the band levels</b> — at "
        "each interval, the 1/3 octave and octave band levels of every input are saved in one CSV f"
        "ile.<br>• <b>Impulse response: measure again and again</b> — the sweep (or noise) is playe"
        "d and the response measured, with the settings of the Impulse response tab. Each response "
        "is saved as WAV, and its values (T20, T30, C80, STI…) are added to one table.<br>• <b>Soun"
        "d level: record a log at set times</b> — a sound level log is started and stopped at the t"
        "imes you choose, for example during a concert or overnight.<br><br><b>Good to know</b><br>"
        "• The measurement keeps running while you look at another tab.<br>• The averaging and the "
        "other settings of each measurement stay as they are on its tab: set them before starting.<"
        "br>• The impulse response plays a loud signal every time: only use it when nobody is near "
        "the loudspeakers.")};
    case HelpTopic::TimerInterval:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Interval"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How long the timer waits between two captures or measurements (10 se"
        "conds to 1 hour).<br><br><b>How to choose</b><br>• Fast changes (a loudspeaker warming up,"
        " the temperature in a hall changing): 30 seconds to 2 minutes.<br>• Slow changes (a space "
        "through the day): 10 to 60 minutes.<br>• Transfer function and spectrum: the first capture"
        " comes <b>one interval after the start</b>, so that the average has time to fill. With ave"
        "raging \"Until reset\", each capture includes everything since you last reset; an exponent"
        "ial average of a few seconds gives captures that show the moment.<br>• Impulse response: t"
        "he interval counts from the start of one measurement to the start of the next. If a measur"
        "ement takes longer, the next one starts as soon as it is finished.")};
    case HelpTopic::TimerCount:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Number of times"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How many captures or measurements the timer makes before it stops by"
        " itself (1 to 9999).<br><br><b>Example</b><br>Every 5 minutes, 12 times = one hour. The to"
        "tal time is about the interval × the number of times.<br><br><b>Good to know</b><br>You ca"
        "n stop the timer at any time with <b>■ Stop</b>: what has been saved so far is kept.")};
    case HelpTopic::TimerLogTimes:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Start and end of the log"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The date and time at which the sound level log starts, and when it s"
        "tops.<br><br><b>How it works</b><br>• Until the start, the timer waits (the measurement mu"
        "st be running: ▶ Measure).<br>• If the start time has already passed, the log starts at on"
        "ce.<br>• The log uses the interval chosen on the <b>Sound level</b> tab, and is saved ever"
        "y minute like a log started by hand.<br>• When it ends, open it with <b>Logs…</b> on the S"
        "ound level tab: graph, table, CSV and report.<br><br><b>Common mistakes</b><br>• The compu"
        "ter goes to sleep during the night: the log stops. Set the power settings so it stays awak"
        "e.<br>• The microphone is not calibrated: the values are in dBFS, not dB SPL. Calibrate it"
        " first (<b>Settings → SPL calibration</b>).")};
    case HelpTopic::TimerFolder:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Folder"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Where the timer saves its files. Each time you start the timer, a ne"
        "w folder is made inside it, named with the date, the time and the measurement (for example"
        " \"2026-12-08 140500 transfer\"), so runs never mix.<br><br><b>What is saved</b><br>• Tran"
        "sfer function: one CSV per mic and capture (frequency, magnitude, phase, coherence). The t"
        "races also appear in the Traces list.<br>• Spectrum: one CSV per capture with the band lev"
        "el tables.<br>• Impulse response: one WAV per mic and measurement, and <b>impulse-values.c"
        "sv</b> with one row each.<br><br><b>Good to know</b><br>The CSV files open in a spreadshee"
        "t. Choose a folder with enough free space for long runs of WAV files.")};
    case HelpTopic::TimerState:
        return {QCoreApplication::translate("ap::app::HelpTexts", "What the timer is doing"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it shows</b><br>• <b>3 / 10 · next in 0:42</b>: 3 of 10 captures are done, the nex"
        "t one comes in 42 seconds.<br>• <b>measuring</b>: an impulse response measurement is runni"
        "ng now (keep quiet).<br>• <b>Log starts at …</b> / <b>Logging until …</b>: the sound level"
        " log is waiting or recording.<br>• Below: where the files are saved, or why the timer stop"
        "ped.<br><br><b>Good to know</b><br>While the timer runs, a button with its state stays in "
        "the header. Click it to open the timer screen again. Closing the timer screen does not sto"
        "p the timer.<br><br><b>Why it can stop by itself</b><br>The measurement was stopped (■ Sto"
        "p, I/O setup, or the audio interface was disconnected), there was no result to capture (fo"
        "r example the signal generator was off), or a file could not be saved.")};
    case HelpTopic::TimerStart:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Start and stop the timer"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it does</b><br><b>▶ Start</b> checks that the measurement can run (▶ Measure is on"
        ", the inputs needed are set), switches to the tab of the measurement and starts counting. "
        "<b>■ Stop</b> ends it; files already saved are kept, and a running sound level log is save"
        "d.<br><br><b>Before starting</b><br>• Start the measurement (▶ Measure) and, for the trans"
        "fer function, the signal generator.<br>• Set the averaging and the other settings on the m"
        "easurement's tab.<br>• For the impulse response, you are asked to confirm: sound comes out"
        " of the loudspeakers every time, at the output level of the signal generator.")};
    case HelpTopic::TimerOpenFolder:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Open the folder"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it does</b><br>Opens the folder of the present (or last) timer run in the file man"
        "ager, to look at or copy the saved files.")};
    case HelpTopic::WebViewer:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Web viewer"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Shows the measurement in the browser of a phone, tablet or computer "
        "on the same network (the same Wi-Fi or LAN as this computer). Nothing has to be installed "
        "there. Useful to walk around a hall with a phone and read the sound level, or to watch the"
        " transfer function at the mixing desk while the computer stands at the stage.<br><br><b>Wh"
        "at a browser can do</b><br>• See the <b>sound level</b> meters (the same meters as on the "
        "Sound level tab), the <b>spectrum</b> (1/3 octave bands) and the <b>transfer function</b> "
        "(magnitude and coherence).<br>• <b>＋ Capture</b> traces of the transfer function.<br>• Sta"
        "rt and stop the <b>sound level log</b>.<br>• Start and stop the <b>timer</b> (transfer fun"
        "ction and spectrum, with the settings last used on the timer screen).<br><br><b>What only "
        "this computer does</b><br>Starting the measurement, the signal generator, the impulse resp"
        "onse and the timers that play sound or wait for a time. This protects ears and equipment: "
        "nobody starts a loud signal from a phone by mistake.<br><br><b>How to use</b><br>1. Press "
        "<b>▶ Start</b>.<br>2. On the phone, scan the QR code (or type the address in the browser a"
        "nd enter the connection code).<br>3. When you are done, press <b>■ Stop</b>. The web viewe"
        "r also stops when AudioProbe closes, and is off when it starts again.<br><br><b>Good to kn"
        "ow</b><br>• The connection is encrypted (HTTPS) with a certificate this computer made itse"
        "lf. The browser therefore warns the first time (\"not private\", \"not secure\"): open the"
        " details and continue to the page. This is expected here; see <b>Certificate</b>.<br>• On "
        "Windows, the first start may show a firewall question: allow AudioProbe on <b>private netw"
        "orks</b> only, or use the <b>Windows firewall</b> buttons of this screen.<br>• Public Wi-F"
        "i (hotels, venues for guests) often blocks devices from seeing each other: use your own ro"
        "uter or the phone's hotspot.")};
    case HelpTopic::WebPort:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Port"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The number after the colon in the address (for example <b>8765</b> i"
        "n https://192.168.1.20:8765/). Each program that waits for browsers on a computer uses its"
        " own port.<br><br><b>When to change it</b><br>Only when the web viewer cannot start becaus"
        "e another program already uses the port. Choose a number between 1024 and 65535, for examp"
        "le 8766. The address and the QR code change with it.")};
    case HelpTopic::WebCode:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Connection code"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Six digits that a browser has to enter once before it can see anythi"
        "ng. Only people who can see this screen know it, so others on the same network cannot look"
        " or capture.<br><br><b>Good to know</b><br>• A new code is made every time the web viewer "
        "starts. Browsers that were connected before have to enter the new one.<br>• The QR code al"
        "ready contains the code: scanning it connects without typing.<br>• After 5 wrong codes, th"
        "at device has to wait 5 minutes.")};
    case HelpTopic::WebAddress:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Address"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>What to type in the browser of the other device. It contains the net"
        "work address of this computer and the port.<br><br><b>Several addresses?</b><br>A computer"
        " with Wi-Fi and a cable, or with a virtual network, has one address per network. Choose th"
        "e one of the network the phone is on (often it starts with 192.168.); the QR code shows th"
        "e chosen address.<br><br><b>Common mistakes</b><br>• The phone is on another Wi-Fi (or on "
        "mobile data): connect it to the same network.<br>• Typing the address without https:// wor"
        "ks too: AudioProbe sends the browser to the https:// address.")};
    case HelpTopic::WebViewers:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Browsers looking now"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What it shows</b><br>How many browsers asked for the measurement in the last few second"
        "s. While the web viewer is on, a button with this number stays in the header: click it to "
        "see the code or to turn the web viewer off.<br><br><b>Good to know</b><br>While a browser "
        "is looking, every measurement keeps being calculated (also the tabs you do not show), so t"
        "hat the browser can switch between them.")};
    case HelpTopic::WebCertificate:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Certificate"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The web viewer encrypts the connection (HTTPS), so that nobody else "
        "on the network can read the code or the measurement, and because browsers more and more re"
        "fuse plain http:// pages. HTTPS needs a certificate. AudioProbe makes one on this computer"
        " the first time (valid about two years, made again before it expires) and keeps it in its "
        "data folder; on Windows only your user account can read it.<br><br><b>Why the browser warn"
        "s</b><br>A certificate is normally signed by a company that browsers trust. A certificate "
        "made on this computer is not, so the browser cannot tell by itself that it is talking to y"
        "our AudioProbe and warns: \"Your connection is not private\", \"This connection is not sec"
        "ure\" or similar. Open <b>Advanced</b> or <b>Show details</b> and choose to continue to th"
        "e address. The browser usually remembers this for this address.<br><br><b>How to be sure</"
        "b><br>The line shows the <b>SHA-256 fingerprint</b>. In the browser's warning, the certifi"
        "cate details show the same numbers when the page really comes from this computer. Compare "
        "the first and last groups.<br><br><b>Common mistakes</b><br>• Continuing on a network you "
        "do not know without checking the fingerprint.<br>• Deleting the data folder: a new certifi"
        "cate is made, and browsers warn again once.")};
    case HelpTopic::WebFirewall:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Windows firewall"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Windows' firewall stops connections from other devices unless a rule"
        " lets them in. Without a rule, browsers cannot reach the web viewer, even with the right a"
        "ddress.<br><br><b>The buttons</b><br>• <b>Allow for now</b>: lets browsers in on any netwo"
        "rk until the web viewer stops (or AudioProbe closes). Good for a venue whose network Windo"
        "ws calls \"public\".<br>• <b>Always allow</b>: lets browsers in from now on, but only on n"
        "etworks Windows calls \"private\" (or a company domain). Good for your own studio or offic"
        "e.<br>• <b>Remove permission</b>: removes the rule of AudioProbe.<br>Every button asks Win"
        "dows for administrator rights: Windows shows its question, and nothing changes if you say "
        "no. A temporary permission asks once more when it is removed.<br><br><b>Good to know</b><b"
        "r>• If Windows already asked when the web viewer started and you allowed it, you do not ne"
        "ed these buttons.<br>• If you once chose to block AudioProbe in Windows' question, that bl"
        "ocking rule wins: remove it in Windows' firewall settings.<br>• Only the web viewer of Aud"
        "ioProbe listens for connections; the rule does not open other programs.")};
    case HelpTopic::Pause:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Pause / resume"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Freezes what the screen shows, so you can read a graph or a value in"
        " peace, or show it to someone. The measurement itself goes on: the audio interface stays o"
        "pen, the signal generator keeps playing, and the sound level meters keep counting Leq and "
        "writing logs.<br><br><b>What stays still</b><br>• The spectrum and the spectrogram.<br>• T"
        "he transfer graphs (magnitude, phase, coherence, impulse).<br>• The values and the graph o"
        "f the sound level meters (the counting goes on behind).<br>• The web viewer shows the same"
        " frozen picture.<br>The input level bars keep moving, so you still see that sound arrives."
        "<br><br><b>How to use it</b><br>1. Press the <b>pause icon</b> (two bars, left of ▶ Measur"
        "e) while measuring. The icon lights and the message bar says that the display is paused.<b"
        "r>2. Zoom, read the values with the mouse, or capture a trace: they use what is frozen.<br"
        ">3. Press the same icon again (now a triangle ▶) to see the live measurement again. Averag"
        "es continue from where they were.<br><br><b>Good to know</b><br>• <b>■ Stop</b> ends the p"
        "ause too.<br>• A running timer still measures on schedule while the display is paused.")};
    case HelpTopic::TfReadout:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Levels, delays and values"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The band above the transfer graphs. One row for each measurement mic"
        ":<br>• <b>Mic level</b> and <b>Reference level</b>: the RMS level of the two inputs (dBFS)"
        ". Both must move while the signal generator plays. A reference at “—” or very low means th"
        "at the reference input receives no signal: the transfer function then means nothing.<br>• "
        "<b>Delay</b>: the time from the reference to the mic that is compensated.<br>• While the m"
        "ouse is over a graph: the <b>frequency</b> (top, large) and, for each mic, the <b>magnitud"
        "e</b>, the <b>phase</b> and the <b>coherence</b> there. All graphs show the same cursor li"
        "ne.<br><br><b>How to read it</b><br>• Values in grey with the coherence in orange: the coh"
        "erence is below 50 % there, so the value is not reliable.<br>• Aim for mic and reference l"
        "evels between about −40 and −10 dBFS; a bar in yellow or red is close to clipping.<br><br>"
        "<b>Common mistakes</b><br>• Reference level “—”: the loopback cable is missing, or the ref"
        "erence is set to the wrong input in <b>I/O setup</b>.<br>• Mic level much lower than with "
        "the generator off: the mic is on the wrong input, or its gain is down.")};
    case HelpTopic::TfShowOverlay:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Coherence on magnitude"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Draws the coherence also on the magnitude graph, as a dashed line on"
        " a right-hand axis of 0–100 %. You can see at a glance where the magnitude is reliable wit"
        "hout looking at the coherence graph (which you may then hide to give the magnitude more ro"
        "om).")};
    case HelpTopic::TfShowRta:
        return {QCoreApplication::translate("ap::app::HelpTexts", "RTA"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Shows the spectrum (RTA) of the inputs under the transfer graphs, wi"
        "th the settings of the <b>Spectrum</b> screen. You see on one screen the response (transfe"
        "r) and what is actually played and heard (RTA): for example, whether a dip in the response"
        " is also a lack of energy in the room.")};
    case HelpTopic::TfRtaGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Spectrum (RTA)"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The spectrum of the inputs, the same as on the <b>Spectrum</b> scree"
        "n (resolution, averaging and range are set there). Its frequency axis is shared with the t"
        "ransfer graphs: zooming one zooms all.")};
    case HelpTopic::SplTrendGraph:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Long trend"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The level over hours: one point for every 10 s (or every minute for "
        "4 h and more), the <b>Leq</b> of that time, with the weighting chosen above. The times alo"
        "ng the bottom are the time of day, so you can match the graph with what happened (a band s"
        "tarted, the doors opened...).<br><br><b>How to read it</b><br>• The fine graph below shows"
        " the quick changes of the last minutes; the trend shows the whole evening.<br>• A step up "
        "or down in the trend: a lasting change (a louder part of the show, a change of the system "
        "gain).<br><br><b>Good to know</b><br>• The trend keeps the last 24 hours while measuring. "
        "<b>Reset</b> does not clear it (it only starts the meters' Leq and maxima again).<br>• Sto"
        "pping the measurement (■ Stop) clears it.")};
    case HelpTopic::SplTrendSpan:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Long trend: time shown"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>How much time the long trend shows: 1, 4, 12 or 24 hours. The statis"
        "tics under the graphs (Leq, maximum, L10, L50, L90) are for this time too.")};
    case HelpTopic::SplStats:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Statistics"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>For each measurement mic, over the time of the long trend:<br>• <b>L"
        "eq</b>: the equivalent level (the energy average).<br>• <b>Max</b>: the highest Fast level"
        ".<br>• <b>L10</b>: the level exceeded 10 % of the time — the loud parts (the peaks of the "
        "music).<br>• <b>L50</b>: exceeded half of the time — the middle level.<br>• <b>L90</b>: ex"
        "ceeded 90 % of the time — the quiet parts (often the background noise).<br><br><b>Good to "
        "know</b><br>L10, L50 and L90 are counted from the Leq of each second. Sound level rules ar"
        "e often given as Leq over a time (for example 15 minutes or the whole event); check which "
        "time and weighting your rule asks for.")};
    case HelpTopic::RtaCompareRef:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Compare with reference"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Shows the spectrum of the input set to <b>Reference</b> in a graph o"
        "f its own, above the spectrum of the measurement mics. Both graphs use the same frequency "
        "axis: zooming or moving one moves the other.<br><br><b>When it helps</b><br>• To see what "
        "is sent into the system (the reference) next to what arrives at the mic.<br>• To check tha"
        "t the reference carries the whole range (for example pink noise without a cut low or high "
        "end) before you trust the transfer function.<br>• To see whether a peak at the mic is alre"
        "ady in the signal or is made by the loudspeaker and the room.<br><br><b>Good to know</b><b"
        "r>• The reference is always shown in dBFS (it is an electrical signal, not a sound pressur"
        "e).<br>• While this is on, the reference is not drawn in the mics' graph.<br>• For the dif"
        "ference itself (magnitude, phase, coherence), use the <b>Transfer</b> tab.")};
    case HelpTopic::SplFold:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Meters: details"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Folds the sound level meters to one line each, or opens them with al"
        "l their buttons.<br><br><b>Folded (the default)</b><br>Each meter shows only the input, th"
        "e reading (for example LAF), the value and the maximum. The graphs below get the room.<br>"
        "<br><b>Open</b><br>Each meter shows the large value, the level bar, the description, <b>Ed"
        "it</b>, and the buttons to switch A / C / Z and Fast / Slow / Leq.<br><br><b>Good to know<"
        "/b><br>Your choice is remembered. The meters keep measuring either way.")};
    case HelpTopic::WizardNeeds:
        return {QCoreApplication::translate("ap::app::HelpTexts", "What you need"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>The minimum</b><br>An audio interface and a measurement microphone with its cable: enou"
        "gh for the spectrum and the sound level.<br><br><b>For the transfer function and the delay"
        "</b><br>Also a short cable from an output of the interface back to an input (the <b>refere"
        "nce</b>), and a cable from another output to the mixer or the amplifier.<br><br><b>Good to"
        " know</b><br>• A measurement microphone is omnidirectional and has a flat response; a voca"
        "l microphone is not suitable.<br>• Use inputs of <b>one</b> interface for the mic and the "
        "reference, so that both use the same clock.")};
    case HelpTopic::WizardReference:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Reference input"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The input that receives the test signal directly, through a short ca"
        "ble from an output. AudioProbe compares the microphone with it: that comparison is the tra"
        "nsfer function (magnitude, phase, coherence) and the delay.<br><br><b>How to connect</b><b"
        "r>• A short cable from the <b>reference output</b> (next row) to this input.<br>• <b>Do no"
        "t</b> switch on +48V for this input. Set it to <b>line</b> if the interface has the choice"
        ".<br>• Choose <b>None</b> if you only measure the spectrum and the sound level.<br><br><b>"
        "Another way</b><br>To include the mixer in the measurement, take the reference from a spar"
        "e output of the mixer that carries the same signal as the loudspeaker.")};
    case HelpTopic::WizardOutputs:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Outputs"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>• <b>To the mixer or amplifier</b>: the output that sends the test s"
        "ignal to the sound system.<br>• <b>Reference cable leaves from</b>: the output the short c"
        "able goes from, back to the reference input.<br>Both send the same test signal at the same"
        " time.<br><br><b>Safety</b><br>• Before the first test signal, turn the mixer channel or t"
        "he amplifier <b>down</b>.<br>• Use two <b>different</b> outputs: Next is not available whi"
        "le they are the same.")};
    case HelpTopic::WizardCheck:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Check the signals"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Microphone</b><br>Speak or clap near the microphone. Set the input gain so that a norma"
        "l voice reaches the lighter band of the meter (−20 to −6 dBFS, the good range for measurin"
        "g) and never the red end.<br>• <b>Lighter band</b>: the good range. • <b>White line</b>: t"
        "he recent peak (held for a moment). • <b>Dot at the right end</b>: lights red when the inp"
        "ut clips.<br> A good level now saves trouble later; after the sound level calibration the "
        "gain must not change.<br><br><b>Reference</b><br>Press the test button: quiet pink noise g"
        "oes only to the reference cable's output. The reference meter should move; if not, check t"
        "he cable and the input gain of the reference input.<br><br><b>Messages</b><br>• <b>clippin"
        "g</b>: the gain is too high.<br>• <b>No sound from the microphone</b>: the cable, the inpu"
        "t number, the gain, +48V.")};
    case HelpTopic::WizardTestSignal:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Test the reference cable"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Plays quiet pink noise (−30 dBFS) only on the output of the referenc"
        "e cable, never on the output to the sound system, so nothing is heard from the loudspeaker"
        "s if the cables are as shown.<br><br><b>How to use it</b><br>Press it once to start, again"
        " to stop. It also stops when you leave this step.")};
    case HelpTopic::WizardMicProfile:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Microphone profile"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The frequency response of your measurement microphone, from the make"
        "r's calibration file. AudioProbe subtracts it, so that the results show the sound system a"
        "nd not the microphone.<br><br><b>How to use it</b><br>• Choose a microphone you added befo"
        "re, or press <b>Add a microphone…</b> to load its calibration file (from the maker's websi"
        "te, with the serial number).<br>• <b>Not chosen</b>: the measurement works, only less exac"
        "tly at the lowest and highest frequencies.")};
    case HelpTopic::WizardSpl:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Sound level calibration"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Tells AudioProbe how loud 0 dBFS is on the microphone input, so that"
        " the sound level is shown in dB SPL.<br><br><b>How</b><br>With a <b>sound calibrator</b> ("
        "94 dB or 114 dB at 1 kHz) on the microphone: the most exact. Without one: from the microph"
        "one's sensitivity, or by matching a sound level meter.<br><br><b>Good to know</b><br>Tick "
        "the box to open the calibration right after the wizard (the measurement starts first). The"
        " input gain must not change afterwards; if it does, calibrate again.")};
    case HelpTopic::WizardReady:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Next steps"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A summary of the connections and the first steps of a measurement.<b"
        "r><br><b>Raising the level</b><br>Start the generator at a low level, then raise the mixer"
        " or the amplifier slowly until the test signal is clearly louder than the room (about 10 d"
        "B or more above the background noise is good). Never start with the amplifier fully up.")};
    case HelpTopic::WizardApply:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Use these connections"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Chooses whether the connections shown in the wizard are written to t"
        "he I/O setup.<br><br><b>Ticked</b><br>Sets the audio interface, the measurement mic input "
        "and the reference input chosen in the wizard, the generator's outputs (to the system and t"
        "o the reference cable) and the microphone profile, if one was chosen. Inputs the wizard di"
        "d not mention keep their settings, so a second or third measurement mic stays as it is.<br"
        "><br><b>Not ticked</b><br>Nothing is changed. Use this when the wizard was only read as a "
        "guide, or when the inputs and outputs are already set in <b>I/O setup</b>.")};
    case HelpTopic::Snapshot:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Snapshots"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A snapshot keeps one moment: the measurement settings and the result"
        "s on the screen (the spectrum, the transfer function and the sound level meters). Later yo"
        "u compare the live measurement with it, for example before and after changing an EQ, movin"
        "g a loudspeaker, or from one day to the next.<br><br><b>How to use it</b><br>1. Measure un"
        "til the result is steady.<br>2. Press <b>Snapshots</b> → <b>＋ Take a snapshot now</b>. It "
        "is kept on this computer with a number (rename it later).<br>3. Change something in the so"
        "und system.<br>4. Press <b>Snapshots</b> and choose the snapshot under <b>Compare with</b>"
        ". A bar appears above the graphs.<br><br><b>Good to know</b><br>• Snapshots stay when Audi"
        "oProbe closes. They are not part of a session file.<br>• Take the snapshot with the same m"
        "icrophone position and the same averaging as the later measurement, otherwise the comparis"
        "on mixes in other differences.<br>• Stored traces (＋ Capture on the transfer function) are"
        " another way to keep a single curve; a snapshot keeps everything at once.")};
    case HelpTopic::SnapshotMode:
        return {QCoreApplication::translate("ap::app::HelpTexts", "How to compare"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>Overlay</b><br>The snapshot is drawn as thin, faded lines under the live ones. The SPL "
        "meters show the snapshot's value under the live value. Good for seeing the shape of a chan"
        "ge.<br><br><b>Difference</b><br>The graphs show <b>live − snapshot</b> in dB (the phase in"
        " degrees). 0 dB means no change; +3 dB means 3 dB louder than in the snapshot. The SPL met"
        "ers show the difference. Good for small changes that are hard to see in an overlay. The co"
        "herence is not subtracted; it is shown over the snapshot's.<br><br><b>A/B</b><br>Switch be"
        "tween the live measurement (A) and the snapshot (B) with the same graph and scale, like sw"
        "itching between two sounds. Good for showing a change to someone else.")};
    case HelpTopic::SnapshotAB:
        return {QCoreApplication::translate("ap::app::HelpTexts", "A and B"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br><b>A: live</b> shows the measurement as it runs now; <b>B: snapshot<"
        "/b> shows the snapshot instead, on the same graphs and scales. Press them in turn to see w"
        "hat changed.<br><br><b>Good to know</b><br>While B is shown, the measurement goes on in th"
        "e background (Leq keeps counting); press A to see it again.")};
    case HelpTopic::SnapshotRestore:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Restore its settings"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Sets the measurement settings and the screen back to those of the sn"
        "apshot (resolution, averaging, smoothing, the meters on the SPL screen, and so on), so tha"
        "t the live measurement is made the same way as the snapshot.<br><br><b>What stays</b><br>T"
        "he audio interface, the microphones and the calibrations stay as they are. The measurement"
        " starts again and the comparison goes on.<br><br><b>When to use it</b><br>When the setting"
        "s were changed after the snapshot: a comparison is only fair with the same settings.")};
    case HelpTopic::SnapshotStop:
        return {QCoreApplication::translate("ap::app::HelpTexts", "End comparison"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Hides the snapshot and shows only the live measurement again. The sn"
        "apshot stays kept; choose it again under <b>Snapshots</b> to compare later.")};
    case HelpTopic::SnapshotManage:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Manage snapshots"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The list of all snapshots on this computer, the newest first, with w"
        "hat each one holds.<br><br><b>Buttons</b><br>• <b>Compare</b> (or double-click): compare t"
        "he live measurement with it.<br>• <b>Rename…</b>: give it a name that says what it was (fo"
        "r example \"Main L before EQ\").<br>• <b>Delete</b>: removes it for good.<br>• <b>Restore "
        "its settings…</b>: sets the measurement settings back to those of the snapshot.")};
    case HelpTopic::ModeCustom:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Custom screen"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>A screen you arrange yourself: graphs and meters of different measur"
        "ements side by side, for example the spectrum, the transfer function and the SPL meters at"
        " once while tuning a system.<br><br><b>How it works</b><br>Each tile shows the real graph "
        "of its screen, with the same settings, zoom and \"?\" help. While the custom screen is sho"
        "wn the graphs are lent to it; when another screen is chosen they go back. Change a graph's"
        " settings on its own screen.<br><br><b>How to use it</b><br>1. Press <b>＋ Add</b> and choo"
        "se a graph or the SPL meters.<br>2. Drag a tile by its title to move it; drag the ◢ corner"
        " to resize it. Tiles snap to a grid and never overlap.<br>3. × takes a tile off the screen"
        ".<br>4. Keep the arrangement with <b>Save as…</b> to switch between several layouts (for e"
        "xample \"Tuning\" and \"Show\").")};
    case HelpTopic::CustomLayout:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Layout"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The arrangement shown. Several can be kept by name; choose one here "
        "to switch. Changes (moving, resizing, adding, taking off) are kept in the layout shown at "
        "once.<br><br><b>Good to know</b><br>The layouts are part of a session file, so a session b"
        "rings its own arrangement.")};
    case HelpTopic::CustomAdd:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Add a graph or meters"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Puts a graph of another screen on the custom screen: the spectrum, t"
        "he reference, the spectrogram, the transfer function's magnitude, phase, coherence, impuls"
        "e response and spectrum, the SPL meters, or the SPL graphs. Each one can be on the screen "
        "once; those already placed are greyed out.<br><br><b>Good to know</b><br>The new tile goes"
        " to the first free place; move and resize it afterwards. A graph shown in a window of its "
        "own cannot be lent: close that window first.")};
    case HelpTopic::CustomSaveAs:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Save the layout as"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Keeps the arrangement shown under a new name (or replaces a layout o"
        "f that name), so that you can switch between layouts with <b>Layout</b>.")};
    case HelpTopic::CustomDelete:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Delete layout"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>Deletes the layout shown (after asking). The last layout cannot be d"
        "eleted. The graphs themselves are not affected.")};
    case HelpTopic::CustomTile:
        return {QCoreApplication::translate("ap::app::HelpTexts", "A tile"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>How to use it</b><br>• Drag the title to move the tile.<br>• Drag the ◢ corner to resiz"
        "e it.<br>• × takes it off the screen (the graph goes back to its own screen).<br>Tiles sna"
        "p to a grid of 12 columns and never overlap: a place that is taken is skipped.<br><br><b>T"
        "he graph</b><br>It is the same graph as on its own screen; its \"?\" explains how to read "
        "it.")};
    case HelpTopic::ArrangeGraphs:
        return {QCoreApplication::translate("ap::app::HelpTexts", "Order of the graphs"),
                QCoreApplication::translate("ap::app::HelpTexts",
        "<b>What is it?</b><br>The graphs of a screen are one above the other. Here you choose thei"
        "r order, from top to bottom (kept).<br><br><b>The rest of the arrangement</b><br>• <b>Size"
        "</b>: drag the border between two graphs; AudioProbe keeps the sizes.<br>• <b>Shown or not"
        "</b>: the buttons of the screen (for example Spectrogram, Phase, Coherence).<br>• <b>Large"
        " or on another screen</b>: the window button on the graph.<br>• Graphs of different screen"
        "s together: the <b>Custom</b> screen.<br><br><b>Where</b><br>Menu <b>View → Order of the g"
        "raphs on this screen…</b> (spectrum, transfer function and SPL screens).")};
    }
    return {};
}

}  // namespace ap::app
