<?xml version='1.0' encoding='utf-8'?>
<!DOCTYPE TS>
<TS version="2.1" language="ja_JP" sourcelanguage="en">
<context>
    <name>AssessmentText</name>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="27" />
        <source>Assessment from the measured values</source>
        <translation>評価（測定値からの判定）</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="31" />
        <source>Judged by fixed rules from the numbers: a guide, not a verdict. The values hold for this mic position; confirm with the graphs, your ears and measurements at other positions.</source>
        <translation>数値に決まった規則を当てはめた目安で、最終的な判定ではありません。値はこのマイクの位置のものです。グラフ・耳・ほかの位置での測定でも確かめてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="41" />
        <source>Not enough measured data to assess.</source>
        <translation>判定に使える測定データが足りません。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="45" />
        <source>To raise it: make the test signal louder (at least 20 dB above the background noise), choose a longer averaging, or move the mic closer to the loudspeaker.</source>
        <translation>上げるには：テスト信号を大きくする（暗騒音より 20 dB 以上）、アベレージを長くする、またはマイクをスピーカーに近づけます。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="48" />
        <source>Coherence (how much of the measured sound the reference explains): %1 % (median, 100 Hz–10 kHz). Enough: little background noise and few reflections at this position. The result can be trusted.</source>
        <translation>コヒーレンス（届いた音のうちリファレンスで説明できる割合）：%1 %（100 Hz〜10 kHz の中央値）。十分です。この位置は暗騒音も反射の影響も少なく、結果を信頼できます。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="53" />
        <source>Coherence (how much of the measured sound the reference explains): %1 % (median, 100 Hz–10 kHz). Good: the result can be read.</source>
        <translation>コヒーレンス（届いた音のうちリファレンスで説明できる割合）：%1 %（100 Hz〜10 kHz の中央値）。良好です。結果を読めます。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="57" />
        <source>Coherence (how much of the measured sound the reference explains): %1 % (median, 100 Hz–10 kHz). A little low: background noise or reflections reach the mic. The shape of the lines can be read, but do not trust small details. %2</source>
        <translation>コヒーレンス（届いた音のうちリファレンスで説明できる割合）：%1 %（100 Hz〜10 kHz の中央値）。やや低めです。暗騒音か反射がマイクに届いています。線の形は読めますが、細かい値は信用しすぎないでください。%2</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="63" />
        <source>Coherence (how much of the measured sound the reference explains): %1 % (median, 100 Hz–10 kHz). Low: background noise or reflections are strong compared with the test signal. Measure again before reading the result. %2</source>
        <translation>コヒーレンス（届いた音のうちリファレンスで説明できる割合）：%1 %（100 Hz〜10 kHz の中央値）。低いです。テスト信号に比べて暗騒音か反射が強い状態です。結果を読む前に測り直してください。%2</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="70" />
        <source>The coherence falls at high frequencies (100 Hz–1 kHz: %1 %, 2–10 kHz: %2 %). The test signal is weak there compared with the noise, or the mic is far from the loudspeaker (more reflections, and the air absorbs high frequencies over a distance). Raise the signal level, or move the mic closer.</source>
        <translation>コヒーレンスが高域で下がっています（100 Hz〜1 kHz：%1 %、2〜10 kHz：%2 %）。高域ではテスト信号が暗騒音に比べて小さいか、マイクがスピーカーから遠い（反射が多く、距離があると空気が高域を吸収する）と考えられます。信号を大きくするか、マイクを近づけてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="77" />
        <source>The coherence falls at low frequencies (100 Hz–1 kHz: %1 %, 2–10 kHz: %2 %). Background noise (air conditioning, traffic) is mostly low, and the space's resonances are strongest there. A larger FFT size and a longer averaging help.</source>
        <translation>コヒーレンスが低域で下がっています（100 Hz〜1 kHz：%1 %、2〜10 kHz：%2 %）。暗騒音（空調・交通）は低域が多く、空間の共振も低域で強いためです。FFT サイズを大きく、アベレージを長くすると改善します。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="83" />
        <source>Reliable range (coherence 50 % or more): %1 – %2. The values outside it are drawn faint: do not read them.</source>
        <translation>信頼できる範囲（コヒーレンス 50 % 以上）：%1〜%2。この外の値は薄く表示されます。読まないでください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="90" />
        <source>Delay: cannot be judged. It is read from the phase at high frequencies (from 4 kHz), and those are not reliable here. Raise the coherence there first (louder signal, mic closer), then press Find delay again.</source>
        <translation>ディレイ：判定できません。ディレイは高域（4 kHz 以上）の位相から読みますが、その部分が信頼できません。先に高域のコヒーレンスを上げて（信号を大きく、マイクを近く）、もう一度［ディレイ測定］を押してください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="94" />
        <source>Delay: cannot be judged. The phase at high frequencies is irregular (reflections or noise). Move the mic closer to the loudspeaker.</source>
        <translation>ディレイ：判定できません。高域の位相が乱れています（反射か暗騒音）。マイクをスピーカーに近づけてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="97" />
        <source>Delay: matched. The phase at %1 – %2 is nearly flat (it changes %3° over that range).</source>
        <translation>ディレイ：合っています。%1〜%2 の位相はほぼ平らです（この範囲での変化 %3°）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="102" />
        <source>If a crossover of the loudspeaker lies in this range, the phase slopes even with a matched delay.</source>
        <translation>この範囲にスピーカーのクロスオーバーがあると、ディレイが合っていても位相は傾きます。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="106" />
        <source>Delay: the measured sound arrives about %1 ms later than the delay set (the phase falls to the right: %2° over %3 – %4). The delay is set too short. Turn on Auto, or press Find delay. %5</source>
        <translation>ディレイ：届いた音が設定より約 %1 ms 遅れています（%3〜%4 で位相が %2° 右下がり）。ディレイの設定が短すぎます。［自動］をオンにするか、［ディレイ測定］を押してください。%5</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="114" />
        <source>Delay: the measured sound arrives about %1 ms earlier than the delay set (the phase rises to the right: +%2° over %3 – %4). The delay is set too long. Turn on Auto, or press Find delay. %5</source>
        <translation>ディレイ：届いた音が設定より約 %1 ms 早く着いています（%3〜%4 で位相が +%2° 右上がり）。ディレイの設定が長すぎます。［自動］をオンにするか、［ディレイ測定］を押してください。%5</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="122" />
        <source>Polarity: the phase at high frequencies is near ±180° (mean %1°). The polarity may be inverted somewhere in the chain (a cable, a processor setting). Some loudspeakers invert a unit by design: check its data.</source>
        <translation>極性：高域の位相が ±180° 付近です（平均 %1°）。経路のどこか（ケーブル、プロセッサーの設定）で極性が反転している可能性があります。設計上ユニットを逆相にしているスピーカーもあるので、資料も確かめてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="130" />
        <source>Within %1 – %2 it stays within %3 / %4 dB of the middle (median of 500 Hz–4 kHz, 1/3 octave bands).</source>
        <translation>%1〜%2 で、中域（500 Hz〜4 kHz の中央値、1/3 オクターブ）に対して %3 / %4 dB に収まっています。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="135" />
        <source>Magnitude: very even. %1</source>
        <translation>マグニチュード：とても平らです。%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="137" />
        <source>Magnitude: fairly even. %1</source>
        <translation>マグニチュード：おおむね平らです。%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="139" />
        <source>Magnitude: uneven. %1 See the peaks and dips below.</source>
        <translation>マグニチュード：凹凸があります。%1下の山と谷を見てください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="144" />
        <source>Peak at %1: %2 dB (coherence %3 %). The value is reliable, but below 300 Hz peaks often come from the space (its resonances, a near wall or floor): check at other positions before cutting it with an equalizer.</source>
        <translation>山：%1 で %2 dB（コヒーレンス %3 %）。信頼できる値ですが、300 Hz より下の山は空間（共振、近くの壁や床）によることが多いので、イコライザーで下げる前にほかの位置でも確かめてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="149" />
        <source>Peak at %1: %2 dB (coherence %3 %). The value is reliable: a candidate for cutting with an equalizer.</source>
        <translation>山：%1 で %2 dB（コヒーレンス %3 %）。信頼できる値なので、イコライザーで下げる候補です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="156" />
        <source>Dip at %1: %2 dB, and the coherence falls there too (%3 %). Most likely sound cancelled by a reflection (floor, wall) or by another loudspeaker. Boosting it with an equalizer does not fill it and only uses up headroom. Move the mic by 0.5–1 m: if the dip moves or changes, it comes from the position; change the loudspeaker's aim or position instead.</source>
        <translation>谷：%1 で %2 dB、コヒーレンスも下がっています（%3 %）。反射（床・壁）やほかのスピーカーとの打ち消し合いの可能性が高いです。イコライザーで持ち上げても埋まらず、ヘッドルームを減らすだけです。マイクを 0.5〜1 m 動かして、谷が動いたり変わったりするなら位置によるものです。スピーカーの向きや位置で対処してください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="163" />
        <source>Dip at %1: %2 dB (coherence %3 %). It may be the loudspeaker itself or a wide cancellation. Measure at another position before boosting it; boost gently if it stays.</source>
        <translation>谷：%1 で %2 dB（コヒーレンス %3 %）。スピーカー自体の特性か、広い範囲の打ち消し合いです。持ち上げる前にほかの位置でも測り、それでも残るなら控えめに持ち上げてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="179" />
        <source>Measurement: the decay is %1 dB above the background noise: enough for T30 (45 dB needed).</source>
        <translation>測定：暗騒音より上に %1 dB の減衰があります。T30 に十分です（45 dB 必要）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="183" />
        <source>Measurement: the decay is %1 dB above the background noise: enough for T20, not for T30 (45 dB needed). For T30, measure with a louder signal or a longer sweep, or when the space is quieter.</source>
        <translation>測定：暗騒音より上の減衰は %1 dB です。T20 には足りますが、T30 には足りません（45 dB 必要）。T30 を使うには、信号を大きく、スイープを長くするか、静かなときに測ってください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="188" />
        <source>Measurement: the decay is only %1 dB above the background noise: only EDT can be trusted (T20 needs 35 dB). Measure again with a louder signal, a longer sweep, or when the space is quieter.</source>
        <translation>測定：暗騒音より上の減衰が %1 dB しかなく、信頼できるのは EDT だけです（T20 には 35 dB 必要）。信号を大きく、スイープを長くするか、静かなときに測り直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="193" />
        <source>Measurement: the decay is only %1 dB above the background noise: too little for any reverberation time. Measure again with a louder signal, a longer sweep, or when the space is quieter.</source>
        <translation>測定：暗騒音より上の減衰が %1 dB しかなく、残響時間を求めるには足りません。信号を大きく、スイープを長くするか、静かなときに測り直してください。</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/AssessmentText.cpp" line="198" />
        <source>%n value(s) in parentheses in the table are not reliable (too little decay above the noise, or a decay that is not straight): do not use them.</source>
        <translation>
            <numerusform>表のかっこ付きの値（%n 個）は信頼できません（暗騒音より上の減衰が足りないか、減衰がまっすぐでない）。使わないでください。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/AssessmentText.cpp" line="202" />
        <source>In %n low band(s), the reverberation is shorter than twice the band filter's own ringing: the true value is that short or shorter.</source>
        <translation>
            <numerusform>低域の %n 帯域では、残響が帯域フィルター自身の響きの 2 倍より短いため、本当の値は表示の値と同じかそれより短くなります。</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="210" />
        <source>mean of T30 at 500 Hz and 1 kHz</source>
        <translation>500 Hz と 1 kHz の T30 の平均</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="211" />
        <source>mean of T20 at 500 Hz and 1 kHz</source>
        <translation>500 Hz と 1 kHz の T20 の平均</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="212" />
        <source>T30, all frequencies</source>
        <translation>T30、すべての周波数</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="213" />
        <source>T20, all frequencies</source>
        <translation>T20、すべての周波数</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="219" />
        <source>A dry space with little reverberation (like a meeting room, a studio or a room with much absorption). Speech is very clear; music sounds dry. Sound reinforcement is easy: the reverberation hardly blurs the sound.</source>
        <translation>響きの少ない、デッドな空間です（会議室、スタジオ、吸音の多い部屋くらい）。話し声はとても明瞭で、音楽は乾いて聞こえます。響きが音をにごらせないので、PA はしやすい空間です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="224" />
        <source>Somewhat short reverberation (like a classroom, a lecture hall or a small theatre). Good for speech; music sounds rather dry.</source>
        <translation>響きはやや短めです（教室、講義室、小劇場くらい）。話し声に向いていて、音楽はやや乾いて聞こえます。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="228" />
        <source>Medium reverberation (like a multi-purpose hall or a theatre): a balance between speech and music. For speech, aim the loudspeakers at the audience and keep sound off the walls and the ceiling.</source>
        <translation>響きは中くらいです（多目的ホール、劇場くらい）。話し声と音楽の釣り合いがとれた空間です。話し声では、スピーカーを客席に向け、壁や天井に音を当てないようにします。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="233" />
        <source>Long reverberation (like a concert hall). Rich for music; speech becomes less clear. Aim the loudspeakers at the audience, and keep the level no higher than needed.</source>
        <translation>響きは長めです（コンサートホールくらい）。音楽は豊かに聞こえ、話し声は明瞭さが下がります。スピーカーを客席に向け、音量は必要以上に上げないようにします。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="237" />
        <source>Very long reverberation (like a large church or a sports hall). Speech is hard to understand: use directional loudspeakers close to the listeners, aimed away from walls and ceiling. Absorption added to the space helps most.</source>
        <translation>響きがとても長い空間です（大きな教会、体育館くらい）。話し声は聞き取りにくくなります。指向性のあるスピーカーを聞く人の近くに置き、壁や天井に向けないようにします。吸音を足すのがいちばん効果的です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="243" />
        <source>Reverberation time: %1 s (%2). %3 These values are for the space as measured; an audience absorbs sound and shortens it.</source>
        <translation>残響時間：%1 秒（%2）。%3値は測定したときの状態のもので、客席に人が入ると音を吸い、短くなります。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="251" />
        <source>Bass ratio %1: the low frequencies ring much longer than the middle (longest: %2 s at %3). Low sound builds up and can sound boomy: keep the low frequencies of the loudspeakers (and the subwoofer level) modest, and do not boost them with an equalizer. Absorbers for low frequencies help.</source>
        <translation>バスレシオ（低音の響きの比）%1：低域の響きが中域よりかなり長い空間です（最も長いのは %3 の %2 秒）。低音がたまってこもりやすいので、スピーカーの低域（サブウーファーのレベル）は控えめにし、イコライザーで持ち上げないでください。低域用の吸音が効果的です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="257" />
        <source>Bass ratio %1: low and middle frequencies ring about equally (a normal balance).</source>
        <translation>バスレシオ（低音の響きの比）%1：低域と中域の響きはほぼ同じで、普通の釣り合いです。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="261" />
        <source>Bass ratio %1: the low frequencies ring shorter than the middle. Music may sound thin (little warmth); speech is not affected.</source>
        <translation>バスレシオ（低音の響きの比）%1：低域の響きが中域より短い空間です。音楽は薄く（暖かさが少なく）聞こえることがあります。話し声には影響しません。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="266" />
        <source>The decay curve for all frequencies bends (T30 is %1 % longer than T20) because the low frequencies ring longer (%2 s at %3), not because of the shape of the space. Look at the bands one by one.</source>
        <translation>すべての周波数の減衰曲線が曲がっている（T30 が T20 より %1 % 長い）のは、低域の響きが長いため（%3 で %2 秒）で、空間の形のためではありません。帯域ごとに見てください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="272" />
        <source>The decay at %1 is not straight (T30 is %2 % longer than T20). Parts of the space may ring differently (a stage house, a coupled room), or the mic gets strong direct sound. The reverberation time is less certain.</source>
        <translation>%1 の減衰がまっすぐではありません（T30 が T20 より %2 % 長い）。響きの違う部分（舞台の上部空間、つながった別の空間）があるか、マイクに直接音が強く届いています。残響時間の確かさは下がります。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="278" />
        <source>EDT is clearly shorter than T30 (ratio %1): strong direct and early sound at this position, the mic is close to the loudspeaker. Listeners farther away hear more reverberation: measure at audience positions too.</source>
        <translation>EDT が T30 よりはっきり短い（比 %1）：この位置では直接音と初期の反射が強く、マイクがスピーカーに近い状態です。遠くの客席では響きがもっと多く聞こえるので、客席の位置でも測ってください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="284" />
        <source>Direct-to-reverberant ratio %1 dB: the direct sound is louder than the reverberation here (inside the critical distance).</source>
        <translation>直接音と残響音の比（D/R）%1 dB：この位置では直接音のほうが響きより大きい（臨界距離より内側）です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="288" />
        <source>Direct-to-reverberant ratio %1 dB: the reverberation is louder than the direct sound here (outside the critical distance). How clear speech stays depends on how fast the reverberation decays (see STI and D50). If it is not clear enough, bring a loudspeaker closer to this area (for example a delay loudspeaker) or aim one here.</source>
        <translation>直接音と残響音の比（D/R）%1 dB：この位置では響きのほうが直接音より大きい（臨界距離より外側）です。話し声の明瞭さは響きの減り方の速さで決まります（STI と D50 を見てください）。明瞭さが足りなければ、この場所の近くにスピーカーを置く（ディレイスピーカーなど）か、スピーカーをここに向けてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="299" />
        <source>excellent</source>
        <translation>非常に良い</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="300" />
        <source>good</source>
        <translation>良い</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="301" />
        <source>fair</source>
        <translation>まずまず</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="302" />
        <source>poor</source>
        <translation>不十分</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="303" />
        <source>bad</source>
        <translation>悪い</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="306" />
        <source>STI %1: %2 speech intelligibility, from the reverberation alone. Background noise is not included: with noise, the real value is lower.</source>
        <translation>STI %1：話し声の聞き取りやすさは「%2」です（響きだけから求めた値）。暗騒音は含まないので、雑音がある実際の場面ではこれより低くなります。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="312" />
        <source>D50 %1 %: more than half of the sound energy arrives within 50 ms: good for speech.</source>
        <translation>D50 %1 %：音のエネルギーの半分以上が 50 ms 以内に届いています。話し声に向いています。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="316" />
        <source>D50 %1 %: less than half of the sound energy arrives within 50 ms: speech is less clear.</source>
        <translation>D50 %1 %：50 ms 以内に届く音のエネルギーが半分未満です。話し声の明瞭さが下がります。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="330" />
        <source>The input overloaded during the measurement: the readings are not correct. Lower the input gain, calibrate again and measure again.</source>
        <translation>測定中に入力が過大（オーバーロード）になりました。値は正しくありません。入力ゲインを下げ、校正し直してから測り直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="333" />
        <source>Not calibrated: the values are dBFS (level in the computer), not sound pressure. Calibrate with SPL calibration to read dB SPL.</source>
        <translation>校正していません。値は dBFS（コンピューターの中のレベル）で、音圧ではありません。dB SPL で読むには、音圧基準の校正をしてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="340" />
        <source>LCeq − LAeq = %1 dB: much low-frequency sound (over 10 dB, the low frequencies dominate). Look at the band levels; the A-weighted value understates how loud the bass is.</source>
        <translation>LCeq − LAeq = %1 dB：低音が多い状態です（10 dB を超えると低音が主になります）。帯域ごとのレベルを見てください。A 特性の値は、低音の大きさを小さく表します。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="345" />
        <source>LCeq − LAeq = %1 dB: the low frequencies do not dominate.</source>
        <translation>LCeq − LAeq = %1 dB：低音が主ではありません。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="348" />
        <source>LAeq %1 dB: louder than the international guide for safe listening at venues (100 dB LAeq over 15 minutes). Offer hearing protection, or lower the level.</source>
        <translation>LAeq %1 dB：会場で安全に聞くための国際的な目安（15 分間の LAeq 100 dB）を超える大きさです。耳栓を用意するか、レベルを下げてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="352" />
        <source>LCpeak %1 dB: at or over 135 dB(C), where common workplace noise rules require hearing protection for staff (upper value 137 dB, limit 140 dB).</source>
        <translation>LCpeak %1 dB：135 dB(C) 以上です。多くの職場の騒音の規則で、スタッフに聴覚保護具が求められる値です（上の基準 137 dB、限度 140 dB）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="364" />
        <source>The signal generator plays pink noise: the spectrum shows the response of the loudspeaker and the space (pink noise is flat in 1/3 octave bands).</source>
        <translation>シグナルジェネレーターはピンクノイズを出しています。スペクトラムは、スピーカーと空間を通った周波数特性を表します（ピンクノイズは 1/3 オクターブで平らです）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="367" />
        <source>The signal generator plays white noise: it rises 3 dB per octave by itself; this is taken off before judging the response.</source>
        <translation>シグナルジェネレーターはホワイトノイズを出しています。ホワイトノイズはそれ自体が 1 オクターブで 3 dB 上がるので、その分を差し引いて判定します。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="370" />
        <source>The signal generator plays a sine wave: the response is not judged (use pink noise, or the transfer function).</source>
        <translation>シグナルジェネレーターはサイン波を出しています。周波数特性は判定しません（ピンクノイズかトランスファーを使ってください）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="374" />
        <source>The signal generator is stopped: the spectrum shows what sounds in the space now (the background noise, or music and voices). The judgement below is for background noise; for music or voices it only describes that sound.</source>
        <translation>シグナルジェネレーターは止まっています。スペクトラムは、今その空間で鳴っている音（暗騒音、または音楽や声）を表します。下の判定は暗騒音として行ったものです。音楽や声を測っているときは、その音の特徴を表すだけです。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="383" />
        <source>Not enough bands to judge the response.</source>
        <translation>周波数特性を判定するための帯域が足りません。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="387" />
        <source>Within %1 – %2 the 1/3 octave bands stay within %3 / %4 dB of the middle (median of 500 Hz–4 kHz)%5.</source>
        <translation>%1〜%2 で、1/3 オクターブの各帯域は中域（500 Hz〜4 kHz の中央値）に対して %3 / %4 dB に収まっています%5。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="391" />
        <source>, after taking off the white noise's own slope</source>
        <translation>（ホワイトノイズ自体の傾きを差し引いた値）</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="393" />
        <source>Response: very even. %1</source>
        <translation>周波数特性：とても平らです。%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="395" />
        <source>Response: fairly even. %1</source>
        <translation>周波数特性：おおむね平らです。%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="397" />
        <source>Response: uneven. %1</source>
        <translation>周波数特性：凹凸があります。%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="399" />
        <source>down to %1 (the lowest band assessed)</source>
        <translation>下は %1（判定した最も低い帯域）まで</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="400" />
        <source>down to %1</source>
        <translation>下は %1 まで</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="401" />
        <source>up to %1 (the highest band assessed)</source>
        <translation>上は %1（判定した最も高い帯域）まで</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="402" />
        <source>up to %1</source>
        <translation>上は %1 まで</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="404" />
        <source>Range within 6 dB of the middle: the whole range assessed (%1 – %2).</source>
        <translation>中域から 6 dB 以内の範囲：判定した範囲のすべて（%1〜%2）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="407" />
        <source>Range within 6 dB of the middle: %1 and %2. Below and above, the loudspeaker (or the subwoofer) no longer reaches the level of the middle.</source>
        <translation>中域から 6 dB 以内の範囲：%1、%2。これより外では、スピーカー（またはサブウーファー）が中域のレベルに届いていません。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="412" />
        <source>Peak at %1: %2 dB. Without a reference, the spectrum cannot tell whether it comes from the loudspeaker or from the space: check it with the transfer function (and its coherence) before cutting it with an equalizer.</source>
        <translation>山：%1 で %2 dB。リファレンスのないスペクトラムでは、スピーカーによるものか空間によるものかを区別できません。イコライザーで下げる前に、トランスファー（とコヒーレンス）で確かめてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="418" />
        <source>Dip at %1: %2 dB. Often a cancellation by a reflection or by another loudspeaker, which an equalizer cannot fill. Move the mic by 0.5–1 m, and check it with the transfer function (a dip where the coherence falls is a cancellation).</source>
        <translation>谷：%1 で %2 dB。反射やほかのスピーカーとの打ち消し合いであることが多く、イコライザーでは埋まりません。マイクを 0.5〜1 m 動かし、トランスファーでも確かめてください（コヒーレンスも下がる谷は打ち消し合いです）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="430" />
        <source>Not calibrated: the levels are dBFS, so the background noise cannot be rated. Calibrate with SPL calibration to get the noise rating.</source>
        <translation>校正していません。レベルが dBFS なので、暗騒音の等級は求められません。音圧基準の校正をすると、騒音の等級（NR）を出せます。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="436" />
        <source>Quiet enough even for a concert hall or a recording studio (about NR 15–20).</source>
        <translation>コンサートホールや録音スタジオにも十分な静かさです（目安 NR 15〜20）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="438" />
        <source>Quiet enough for a theatre (about NR 20–25); a little noisy for a concert hall or a studio.</source>
        <translation>劇場には十分な静かさです（目安 NR 20〜25）。コンサートホールやスタジオにはやや騒がしい状態です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="440" />
        <source>Quiet enough for a lecture hall or a classroom (about NR 25–30); too noisy for a theatre or a concert hall.</source>
        <translation>講義室や教室には十分な静かさです（目安 NR 25〜30）。劇場やコンサートホールには騒がしすぎます。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="443" />
        <source>About right for a meeting room or an office (about NR 30–35); too noisy for a hall.</source>
        <translation>会議室や事務室くらいの静かさです（目安 NR 30〜35）。ホールには騒がしすぎます。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="445" />
        <source>Noisy for any room for listening or speech. Look for the source (air conditioning, machines, traffic) and quiet it, or plan a higher sound level.</source>
        <translation>聞くことや話すことを目的とする空間としては騒がしい状態です。音源（空調、機械、交通）を探して静かにするか、音量を高めに計画してください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="449" />
        <source>Noise rating NR %1 (if this was the background noise, from the unweighted octave bands 63 Hz–8 kHz). %2</source>
        <translation>騒音の等級 NR %1（今の音が暗騒音の場合。63 Hz〜8 kHz の重み付けなしのオクターブバンドから）。%2</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="456" />
        <source>C-weighted minus A-weighted level: %1 dB. Much low-frequency sound (air conditioning, machines, traffic, or bass in music); the A-weighted value understates it.</source>
        <translation>C 特性と A 特性のレベルの差：%1 dB。低音が多い状態です（空調、機械、交通、または音楽の低音）。A 特性の値は、この低音を小さく表します。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="461" />
        <source>C-weighted minus A-weighted level: %1 dB: the low frequencies do not dominate.</source>
        <translation>C 特性と A 特性のレベルの差：%1 dB。低音が主ではありません。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="466" />
        <source>No tonal components stand out (no 1/3 octave band is clearly above both neighbours).</source>
        <translation>目立つ純音成分はありません（両隣よりはっきり大きい 1/3 オクターブの帯域はありません）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="472" />
        <source>Tone at %1 (%2 dB above the neighbouring bands): a multiple of the mains frequency, most likely hum. Check the grounding and the cables (balanced connections, a ground loop), dimmers and power supplies.</source>
        <translation>純音成分：%1（隣の帯域より %2 dB 大きい）。電源周波数の倍数なので、ハムの可能性が高いです。アース・ケーブル（バランス接続、グラウンドループ）、調光器、電源を確認してください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="478" />
        <source>Tone at %1 (%2 dB above the neighbouring bands). If nothing is playing: a machine, fan or air conditioning. With a microphone open on the system: it may be the start of feedback; lower that frequency or the gain. In music: a held note.</source>
        <translation>純音成分：%1（隣の帯域より %2 dB 大きい）。何も鳴らしていないなら、機械・ファン・空調の音です。マイクを開けているなら、ハウリングの始まりの可能性があります。その周波数かゲインを下げてください。音楽なら、伸ばしている音です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="492" />
        <source>%1 mics (seats): their overall levels differ by %2 dB.</source>
        <translation>マイク（席）%1 本：全体のレベルの差は %2 dB です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="496" />
        <source>With the overall level taken off, the 1/3 octave bands of 125 Hz–8 kHz differ by %1 dB (median); the most at %2 (%3 dB). The tonal balance is much the same at these seats.</source>
        <translation>全体のレベルの差を除くと、125 Hz〜8 kHz の 1/3 オクターブの差は %1 dB（中央値）、最も大きいのは %2 の %3 dB です。これらの席で音のバランスはほぼ同じです。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="501" />
        <source>With the overall level taken off, the 1/3 octave bands of 125 Hz–8 kHz differ by %1 dB (median); the most at %2 (%3 dB). The sound differs between these seats: an equalizer cannot fix it for all of them. Check the aim and coverage of the loudspeakers (or add fill loudspeakers).</source>
        <translation>全体のレベルの差を除くと、125 Hz〜8 kHz の 1/3 オクターブの差は %1 dB（中央値）、最も大きいのは %2 の %3 dB です。席によって音が違い、イコライザーではすべての席を同時には直せません。スピーカーの向きとカバーする範囲を確かめてください（フィルスピーカーを足すことも考えます）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="516" />
        <source>%1: the input level is fine (no clipping, well above the background noise as far as known).</source>
        <translation>%1：入力レベルは適正です（クリップなし、分かる範囲で暗騒音より十分大きい）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="521" />
        <source>%1: the input is close to clipping (peaks above −3 dBFS). Lower the gain of the mic preamp, and calibrate again if it was calibrated.</source>
        <translation>%1：入力がクリップ寸前です（ピークが −3 dBFS 超）。HA のゲインを下げ、校正していた場合は校正し直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="526" />
        <source>%1: the input is low while the generator plays (%2 dBFS). Raise the gain of the mic preamp or the output level.</source>
        <translation>%1：ジェネレーターの出力中の入力が小さすぎます（%2 dBFS）。HA のゲインか出力レベルを上げてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="531" />
        <source>%1: the test signal is only %2 dB above the background noise (20 dB or more is needed). Raise the output level.</source>
        <translation>%1：テスト信号が暗騒音より %2 dB しか大きくありません（20 dB 以上必要）。出力レベルを上げてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="536" />
        <source>%1: the background noise level moved as if the gain had been turned: the SPL calibration may no longer hold. Calibrate again.</source>
        <translation>%1：ゲインを動かしたように暗騒音のレベルが変わりました。音圧基準の校正が合っていない可能性があります。校正し直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="547" />
        <location filename="../src/app/AssessmentText.cpp" line="549" />
        <source>%1 s</source>
        <translation>%1秒</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="551" />
        <source>%1 min</source>
        <translation>%1分</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="552" />
        <source>%1 h %2 min</source>
        <translation>%1時間%2分</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="560" />
        <source>Time of the values: the last single frame (%1) at the moment of the report (no averaging).</source>
        <translation>値の時間：レポートを作った時点の、直前の 1 フレーム（%1）だけの値です（アベレージなし）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="564" />
        <source>Time of the values: the moment of the report, averaged over the time just before it (exponential averaging with a time constant of %1: mostly the last %2; older sound has almost no weight).</source>
        <translation>値の時間：レポートを作った時点の値で、その直前の音を平均したものです（時定数 %1の指数平均。ほぼ直前 %2の音で、それより前の音はほとんど含まれません）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="570" />
        <source>Time of the values: the mean of the last %1 frames before the report (about %2).</source>
        <translation>値の時間：レポートを作る直前の %1 フレーム（約 %2）の平均です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="575" />
        <source>Time of the values: the mean of everything since the measurement started, the average was reset or a setting changed: %1 frames (about %2).</source>
        <translation>値の時間：測定を始めたとき、アベレージをリセットしたとき、または設定を変えたときからの、すべての平均です（%1 フレーム、約 %2）。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="585" />
        <source>Time of the values: Leq, maximum, minimum and peak cover the whole time since ▶ Measure or Reset (%1). Fast, Slow and the band levels are the values at the moment of the report.</source>
        <translation>値の時間：Leq・最大・最小・ピークは、［▶ 測定］または［リセット］からの全時間（%1）の値です。Fast・Slow と帯域ごとのレベルは、レポートを作った時点の値です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="593" />
        <source>Time of the values: the last impulse response measurement (one sweep or noise recording), or the WAV file opened.</source>
        <translation>値の時間：最後に行ったインパルス応答の測定（1 回のスイープまたはノイズの録音）、または開いた WAV ファイルの値です。</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="605" />
        <source>[Good] %1</source>
        <translation>［良い］%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="606" />
        <source>[Check] %1</source>
        <translation>［確認］%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="607" />
        <source>[Problem] %1</source>
        <translation>［問題］%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="608" />
        <source>[Info] %1</source>
        <translation>［参考］%1</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="624" />
        <source>Good</source>
        <translation>良い</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="625" />
        <source>Check</source>
        <translation>確認</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="626" />
        <source>Problem</source>
        <translation>問題</translation>
    </message>
    <message>
        <location filename="../src/app/AssessmentText.cpp" line="627" />
        <source>Info</source>
        <translation>参考</translation>
    </message>
</context>
<context>
    <name>ap::app::AboutDialog</name>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="112" />
        <location filename="../src/app/AboutDialog.cpp" line="152" />
        <source>Could not open: %1</source>
        <translation>開けませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="123" />
        <source>About AudioProbe</source>
        <translation>AudioProbe について</translation>
    </message>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="124" />
        <source>Version %1</source>
        <translation>バージョン %1</translation>
    </message>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="125" />
        <source>Website</source>
        <translation>Web サイト</translation>
    </message>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="128" />
        <source>Contact: %1</source>
        <translation>お問い合わせ：%1</translation>
    </message>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="130" />
        <source>License</source>
        <translation>ライセンス</translation>
    </message>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="131" />
        <source>GNU General Public License version 3</source>
        <translation>GNU 一般公衆利用許諾書 第 3 版</translation>
    </message>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="132" />
        <source>Notices</source>
        <translation>サードパーティー</translation>
    </message>
    <message>
        <location filename="../src/app/AboutDialog.cpp" line="133" />
        <source>The software AudioProbe uses, and its licenses</source>
        <translation>AudioProbe が使用しているソフトウェアとそのライセンス</translation>
    </message>
</context>
<context>
    <name>ap::app::AudioSettings</name>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="25" />
        <source>In %1</source>
        <translation>入力 %1</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="127" />
        <location filename="../src/app/GeneratorPanel.cpp" line="124" />
        <source>Out %1</source>
        <translation>出力 %1</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="168" />
        <source>Sound calibrator</source>
        <translation>音響校正器</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="169" />
        <source>Calculated from the sensitivity (guide)</source>
        <translation>感度から計算（目安）</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="170" />
        <source>Matched to a sound level meter (guide)</source>
        <translation>騒音計に合わせた（目安）</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="172" />
        <source>Not calibrated</source>
        <translation>未校正</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="252" />
        <source>Measurement mic</source>
        <translation>測定マイク</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="253" />
        <source>Reference signal</source>
        <translation>リファレンス</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettings.cpp" line="255" />
        <source>Not used</source>
        <translation>未使用</translation>
    </message>
</context>
<context>
    <name>ap::app::AudioSettingsDialog</name>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="51" />
        <source>Driver settings</source>
        <translation>ドライバーの設定</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="52" />
        <source>The settings window of "%1" could not be opened: %2</source>
        <translation>「%1」の設定画面を開けませんでした：%2</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="122" />
        <source>Leave empty to use "%1".</source>
        <translation>空欄なら「%1」になります。</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="131" />
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="193" />
        <source>I/O setup</source>
        <translation>I/Oセットアップ</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="194" />
        <source>Audio interface</source>
        <translation>オーディオインターフェース</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="195" />
        <source>Inputs: name and use of each input (names may be left empty)</source>
        <translation>入力：各入力の名前と用途（名前は空欄でもかまいません）</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="196" />
        <source>Outputs: name of each output</source>
        <translation>出力：各出力の名前</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="197" />
        <location filename="../src/app/AudioSettingsDialog.cpp" line="198" />
        <location filename="../src/app/AudioSettingsDialog.cpp" line="199" />
        <location filename="../src/app/AudioSettingsDialog.cpp" line="202" />
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="197" />
        <location filename="../src/app/AudioSettingsDialog.cpp" line="200" />
        <source>Use</source>
        <translation>用途</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="197" />
        <location filename="../src/app/AudioSettingsDialog.cpp" line="201" />
        <source>Microphone</source>
        <translation>マイク</translation>
    </message>
    <message>
        <location filename="../src/app/AudioSettingsDialog.cpp" line="203" />
        <source>The measurement is running. To change these settings, stop the measurement (■ Stop) first.</source>
        <translation>測定中です。設定を変えるときは、先に測定を止めてください（■ 停止）。</translation>
    </message>
</context>
<context>
    <name>ap::app::AutoTimer</name>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="24" />
        <source>Spectrum</source>
        <translation>スペクトラム</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="25" />
        <source>Transfer function</source>
        <translation>トランスファー</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="26" />
        <source>Sound level</source>
        <translation>SPL（音圧）</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="27" />
        <source>Impulse response</source>
        <translation>インパルス応答</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="63" />
        <source>The timer is already running.</source>
        <translation>タイマーはすでに動作中です。</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="67" />
        <source>The end must be later than the start.</source>
        <translation>終了は開始より後にしてください。</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="69" />
        <source>The end time has already passed.</source>
        <translation>終了の時刻はもう過ぎています。</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="72" />
        <source>Choose an interval and a number of times.</source>
        <translation>間隔と回数を選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="74" />
        <source>The folder could not be made: %1</source>
        <translation>フォルダーを作れませんでした：%1</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/AutoTimer.cpp" line="107" />
        <source>Stopped after %n time(s).</source>
        <translation>
            <numerusform>%n 回で止めました。</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="109" />
        <source>Stopped.</source>
        <translation>停止しました。</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="123" />
        <source>Finished: the log was recorded until %1. Open it with Logs… on the Sound level tab.</source>
        <translation>終了しました：%1 までログを記録しました。SPL（音圧）タブの［ログ…］で開けます。</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="136" />
        <location filename="../src/app/AutoTimer.cpp" line="154" />
        <location filename="../src/app/AutoTimer.cpp" line="163" />
        <source>Stopped: %1</source>
        <translation>停止しました：%1</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/AutoTimer.cpp" line="143" />
        <source>Finished: %n capture(s).</source>
        <translation>
            <numerusform>終わりました：%n 回取り込みました。</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="177" />
        <source>Stopped: the impulse response measurement was stopped or recorded nothing.</source>
        <translation>停止しました：インパルス応答の測定が中止されたか、何も録音できませんでした。</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="183" />
        <source>Stopped: the results could not be saved: %1</source>
        <translation>停止しました：結果を保存できませんでした：%1</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/AutoTimer.cpp" line="190" />
        <source>Finished: %n measurement(s).</source>
        <translation>
            <numerusform>終わりました：%n 回測定しました。</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="206" />
        <source>%1 / %2 · measuring</source>
        <translation>%1 / %2 · 測定中</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="208" />
        <source>Logging until %1</source>
        <translation>%1 までログを記録中</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="211" />
        <source>Log starts at %1</source>
        <translation>ログの開始 %1</translation>
    </message>
    <message>
        <location filename="../src/app/AutoTimer.cpp" line="212" />
        <source>%1 / %2 · next in %3</source>
        <translation>%1 / %2 · 次まで %3</translation>
    </message>
</context>
<context>
    <name>ap::app::CalibrationPage</name>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="664" />
        <source>Calibrate the microphone</source>
        <translation>マイクの校正</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="665" />
        <source>Calibration</source>
        <translation>校正</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="667" />
        <source>&lt;b&gt;Frequency response:&lt;/b&gt; every measurement microphone hears some frequencies a little louder or softer. Its maker often supplies a &lt;b&gt;calibration file&lt;/b&gt; (download it with the serial number). Choose the microphone here, or press &lt;b&gt;Add a microphone…&lt;/b&gt; to load its file. Without one, the measurements still work, only less exactly at the highest and lowest frequencies.</source>
        <translation>&lt;b&gt;周波数特性：&lt;/b&gt;測定マイクにも、周波数によってわずかに大きく・小さく拾うクセがあります。多くのメーカーは&lt;b&gt;校正ファイル&lt;/b&gt;を用意しています（シリアル番号で入手します）。ここでマイクを選ぶか、&lt;b&gt;マイクを追加…&lt;/b&gt;を押してファイルを読み込みます。なくても測定はできますが、最も低い・高い周波数で正確さが少し下がります。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="671" />
        <source>Microphone:</source>
        <translation>マイク：</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="672" />
        <source>Add a microphone…</source>
        <translation>マイクを追加…</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="675" />
        <source>&lt;b&gt;Sound pressure level (dB SPL):&lt;/b&gt; to read real sound levels (for example 95 dB A), AudioProbe needs to know how loud 0 dBFS is. The usual way is a &lt;b&gt;sound calibrator&lt;/b&gt;: put it on the microphone; it plays a tone of exactly 94 dB (or 114 dB). If you have no calibrator, the microphone's sensitivity or a sound level meter can be used instead.&lt;br&gt;Set the input gain &lt;b&gt;first&lt;/b&gt;: after calibrating, the gain of the microphone input must not change.</source>
        <translation>&lt;b&gt;音圧レベル（dB SPL）：&lt;/b&gt;実際の音圧（例：95 dB A）を読むには、0 dBFS が何 dB SPL にあたるかを AudioProbe に教える必要があります。ふつうは&lt;b&gt;音響校正器&lt;/b&gt;を使います。マイクにかぶせると、正確に 94 dB（または 114 dB）の音が出ます。校正器がないときは、マイクの感度や騒音計を使う方法もあります。&lt;br&gt;入力ゲインは&lt;b&gt;先に&lt;/b&gt;合わせます。校正のあとは、マイク入力のゲインを変えてはいけません。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="680" />
        <source>After the wizard, open the sound level calibration</source>
        <translation>ウィザードのあと、音圧基準の校正を開く</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="682" />
        <location filename="../src/app/FirstRunWizard.cpp" line="689" />
        <source>Not chosen (response not corrected)</source>
        <translation>選ばない（周波数特性を補正しない）</translation>
    </message>
</context>
<context>
    <name>ap::app::ChannelPanel</name>
    <message>
        <location filename="../src/app/ChannelPanel.cpp" line="248" />
        <source>Mic average</source>
        <translation>マイクの平均</translation>
    </message>
    <message>
        <location filename="../src/app/ChannelPanel.cpp" line="248" />
        <source>Average of all measurement mics</source>
        <translation>すべての測定マイクの平均</translation>
    </message>
    <message>
        <location filename="../src/app/ChannelPanel.cpp" line="278" />
        <source>Show</source>
        <translation>表示</translation>
    </message>
    <message>
        <location filename="../src/app/ChannelPanel.cpp" line="279" />
        <source>Show this input in the graphs.</source>
        <translation>この入力をグラフに表示します。</translation>
    </message>
</context>
<context>
    <name>ap::app::CheckPage</name>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="504" />
        <source>The audio interface could not be opened. Go back and choose another one, or check that it is connected.</source>
        <translation>オーディオインターフェースを開けませんでした。戻って別のデバイスを選ぶか、接続を確認してください。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="526" />
        <source>Check the signals</source>
        <translation>信号の確認</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="527" />
        <source>Levels</source>
        <translation>レベル</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="528" />
        <source>&lt;b&gt;Microphone:&lt;/b&gt; speak or clap near the microphone. Its meter should move. Turn the input gain up until a normal voice reaches the &lt;b&gt;lighter band&lt;/b&gt; of the meter (−20 to −6 dBFS, the good range for measuring), and never the red end.&lt;br&gt;The white line is the recent peak, the dot at the right end lights red when the input clips.&lt;br&gt;&lt;br&gt;&lt;b&gt;Reference:&lt;/b&gt; press the button below. A quiet test signal goes &lt;b&gt;only&lt;/b&gt; into the reference cable (not to the sound system), and the reference meter should move.</source>
        <translation>&lt;b&gt;マイク：&lt;/b&gt;マイクの近くで声を出すか、手をたたきます。メーターが動けば OK です。普通の声でメーターの&lt;b&gt;少し明るい帯&lt;/b&gt;（−20〜−6 dBFS、測定に適したレベルの目安）に入るように入力ゲインを上げます。赤い端には届かないようにします。&lt;br&gt;白い線は直前のピーク、右端の点はクリップすると赤く光ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;リファレンス：&lt;/b&gt;下のボタンを押します。小さいテスト信号がリファレンスケーブル&lt;b&gt;だけ&lt;/b&gt;に出て（音響システムには出ません）、リファレンスのメーターが動けば OK です。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="535" />
        <source>■ Stop the test signal</source>
        <translation>■ テスト信号を停止</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="536" />
        <source>▶ Test the reference cable (OUT %1 only, quiet)</source>
        <translation>▶ リファレンスケーブルをテスト（OUT %1 のみ・小音量）</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="582" />
        <source>⚠ The microphone input is clipping (too loud). Turn its input gain down.</source>
        <translation>⚠ マイク入力がクリップしています（大きすぎます）。入力ゲインを下げてください。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="584" />
        <source>✔ Sound arrives from the microphone.</source>
        <translation>✔ マイクから信号が入っています。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="586" />
        <source>No sound from the microphone yet. Check the cable, that it is on IN %1, the input gain, and +48V (phantom power).</source>
        <translation>まだマイクから信号が来ていません。ケーブル、IN %1 に差しているか、入力ゲイン、+48V（ファンタム電源）を確かめてください。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="591" />
        <source>✔ The reference arrives on IN %1. Press the button again to stop the test signal.</source>
        <translation>✔ リファレンスが IN %1 に入っています。もう一度ボタンを押してテスト信号を止めてください。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="595" />
        <source>No signal on IN %1. Check the short cable from OUT %2 to IN %1, and the input gain of IN %1.</source>
        <translation>IN %1 に信号がありません。OUT %2 から IN %1 への短いケーブルと、IN %1 の入力ゲインを確かめてください。</translation>
    </message>
</context>
<context>
    <name>ap::app::ColorButton</name>
    <message>
        <location filename="../src/app/ColorPicker.cpp" line="62" />
        <source>Click to change the colour.</source>
        <translation>クリックで色を変えます。</translation>
    </message>
    <message>
        <location filename="../src/app/ColorPicker.cpp" line="109" />
        <source>Automatic (by input number)</source>
        <translation>自動（入力番号から）</translation>
    </message>
    <message>
        <location filename="../src/app/ColorPicker.cpp" line="113" />
        <source>Other colour…</source>
        <translation>ほかの色…</translation>
    </message>
    <message>
        <location filename="../src/app/ColorPicker.cpp" line="120" />
        <source>Choose a colour</source>
        <translation>色を選ぶ</translation>
    </message>
</context>
<context>
    <name>ap::app::ConnectPage</name>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="345" />
        <source>None (spectrum and sound level only)</source>
        <translation>なし（スペクトラムと SPL のみ）</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="350" />
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="380" />
        <source>Connect the cables</source>
        <translation>ケーブルの接続</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="381" />
        <source>Connections</source>
        <translation>接続</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="382" />
        <source>Measurement mic is on:</source>
        <translation>測定マイクの入力：</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="383" />
        <source>Reference cable arrives on:</source>
        <translation>リファレンスケーブルの入力：</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="384" />
        <source>To the mixer or amplifier from:</source>
        <translation>ミキサー・アンプへの出力：</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="385" />
        <source>Reference cable leaves from:</source>
        <translation>リファレンスケーブルの出力：</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="399" />
        <source>&lt;b&gt;1.&lt;/b&gt; Connect the measurement microphone to &lt;b&gt;IN %1&lt;/b&gt; with the microphone cable. Switch on &lt;b&gt;+48V&lt;/b&gt; (phantom power) for this input, and set the input to &lt;b&gt;mic&lt;/b&gt; (not line or instrument).</source>
        <translation>&lt;b&gt;1.&lt;/b&gt; 測定マイクを、マイクケーブルで &lt;b&gt;IN %1&lt;/b&gt; につなぎます。この入力の &lt;b&gt;+48V&lt;/b&gt;（ファンタム電源）をオンにし、入力の切り替えを&lt;b&gt;マイク&lt;/b&gt;にします（ライン・インストゥルメントではなく）。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="404" />
        <source>&lt;b&gt;2.&lt;/b&gt; Connect &lt;b&gt;OUT %1&lt;/b&gt; to a line input of the mixer (or to the amplifier of the loudspeaker). Keep the mixer channel or the amplifier &lt;b&gt;turned down&lt;/b&gt; for now.</source>
        <translation>&lt;b&gt;2.&lt;/b&gt; &lt;b&gt;OUT %1&lt;/b&gt; を、ミキサーのライン入力（またはスピーカーのアンプ）につなぎます。今はミキサーのチャンネルやアンプを&lt;b&gt;下げた&lt;/b&gt;ままにしておきます。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="408" />
        <source>&lt;b&gt;3.&lt;/b&gt; Connect &lt;b&gt;OUT %1&lt;/b&gt; to &lt;b&gt;IN %2&lt;/b&gt; with the short cable: this is the reference. &lt;b&gt;Do not&lt;/b&gt; switch on +48V for IN %2, and set it to &lt;b&gt;line&lt;/b&gt; if the interface asks.</source>
        <translation>&lt;b&gt;3.&lt;/b&gt; 短いケーブルで &lt;b&gt;OUT %1&lt;/b&gt; を &lt;b&gt;IN %2&lt;/b&gt; につなぎます。これがリファレンスです。IN %2 の +48V は&lt;b&gt;オンにしません&lt;/b&gt;。切り替えがあれば&lt;b&gt;ライン&lt;/b&gt;にします。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="413" />
        <source>&lt;b&gt;3.&lt;/b&gt; Bring the signal that goes to the sound system back into &lt;b&gt;IN %1&lt;/b&gt; (for example from a spare output of the mixer). &lt;b&gt;Do not&lt;/b&gt; switch on +48V for IN %1.</source>
        <translation>&lt;b&gt;3.&lt;/b&gt; 音響システムへ送っている信号を、&lt;b&gt;IN %1&lt;/b&gt; に戻します（例：ミキサーの空き出力から）。IN %1 の +48V は&lt;b&gt;オンにしません&lt;/b&gt;。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="417" />
        <source>&lt;b&gt;3.&lt;/b&gt; No reference: the spectrum and the sound level work; the transfer function and the delay need a reference.</source>
        <translation>&lt;b&gt;3.&lt;/b&gt; リファレンスなし：スペクトラムと SPL は測れます。トランスファーとディレイ測定にはリファレンスが必要です。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="419" />
        <source>The test signal goes out of both outputs together: the same signal reaches the sound system and, through the short cable, the reference input.</source>
        <translation>テスト信号は 2 つの出力から同時に出ます。同じ信号が音響システムと、短いケーブルを通ってリファレンスの入力に届きます。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="423" />
        <source>The microphone and the reference must be on different inputs.</source>
        <translation>測定マイクとリファレンスは、別の入力にしてください。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="426" />
        <source>Use two different outputs: one to the system, one for the reference cable.</source>
        <translation>出力は 2 つ別にしてください。1 つは音響システムへ、1 つはリファレンスケーブルへ。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="428" />
        <source>No output device is chosen: go back to choose one, or measure only the spectrum and the sound level.</source>
        <translation>出力デバイスが選ばれていません。戻って選ぶか、スペクトラムと SPL だけを測ります。</translation>
    </message>
</context>
<context>
    <name>ap::app::CustomPanel</name>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="44" />
        <source>Spectrum: level</source>
        <translation>スペクトラム：レベル</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="46" />
        <source>Spectrum: reference</source>
        <translation>スペクトラム：リファレンス</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="48" />
        <source>Spectrogram</source>
        <translation>スペクトログラム</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="50" />
        <source>Transfer function: magnitude</source>
        <translation>トランスファー：マグニチュード</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="52" />
        <source>Transfer function: phase</source>
        <translation>トランスファー：位相</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="54" />
        <source>Transfer function: coherence</source>
        <translation>トランスファー：コヒーレンス</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="56" />
        <source>Transfer function: impulse response</source>
        <translation>トランスファー：インパルス応答</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="58" />
        <source>Transfer function: spectrum</source>
        <translation>トランスファー：スペクトラム</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="60" />
        <source>SPL: meters</source>
        <translation>SPL：メーター</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="62" />
        <source>SPL: level over time and bands</source>
        <translation>SPL：レベルの変化と帯域</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="117" />
        <source>Layout</source>
        <translation>配置</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="118" />
        <source>＋ Add</source>
        <translation>＋ 追加</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="119" />
        <source>Save as…</source>
        <translation>名前を付けて保存…</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="120" />
        <location filename="../src/app/CustomPanel.cpp" line="266" />
        <source>Delete layout</source>
        <translation>配置の削除</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="123" />
        <source>Put graphs and meters of different measurements side by side: press ＋ Add.
Drag a tile's title to move it, its corner to resize it.</source>
        <translation>種類の違う測定のグラフやメーターを並べて表示します。＋ 追加 を押してください。
タイルの見出しをドラッグすると移動、右下の角をドラッグすると大きさが変わります。</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="182" />
        <source>Standard</source>
        <translation>標準</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="236" />
        <location filename="../src/app/CustomPanel.cpp" line="245" />
        <source>Save the layout as</source>
        <translation>名前を付けて保存</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="236" />
        <source>Name:</source>
        <translation>名前：</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="246" />
        <source>A layout named "%1" exists. Replace it?</source>
        <translation>「%1」という配置があります。置き換えますか？</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="266" />
        <source>Delete the layout "%1"?</source>
        <translation>配置「%1」を削除しますか？</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="317" />
        <source>Take this tile off the layout</source>
        <translation>このタイルを配置から外す</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="331" />
        <source>Drag to resize the tile</source>
        <translation>ドラッグしてタイルの大きさを変える</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="374" />
        <source>This graph is shown in a window of its own. Close that window, then open this screen again.</source>
        <translation>このグラフは別ウィンドウで表示しています。そのウィンドウを閉じてから、この画面を開き直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/CustomPanel.cpp" line="376" />
        <source>Not available.</source>
        <translation>使えません。</translation>
    </message>
</context>
<context>
    <name>ap::app::DevicePage</name>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="177" />
        <source>Choose your audio interface</source>
        <translation>オーディオインターフェースを選ぶ</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="178" />
        <source>Audio interface</source>
        <translation>オーディオインターフェース</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="179" />
        <source>Connect the audio interface to this computer and switch it on, then choose it here, as the &lt;b&gt;input device&lt;/b&gt; and as the &lt;b&gt;output device&lt;/b&gt;.&lt;br&gt;The outputs send the test signal (pink noise or a sweep) to the sound system and to the reference cable.</source>
        <translation>オーディオインターフェースをこのパソコンにつないで電源を入れ、ここで&lt;b&gt;入力デバイス&lt;/b&gt;と&lt;b&gt;出力デバイス&lt;/b&gt;の両方に選びます。&lt;br&gt;出力からは、テスト信号（ピンクノイズやスイープ）を音響システムとリファレンスケーブルへ出します。</translation>
    </message>
</context>
<context>
    <name>ap::app::DevicePicker</name>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="210" />
        <source>The input and the output are different devices. Choose the same device for both: two devices run on different word clocks, and the measurement would drift. To measure without the signal generator, choose "(No output)".</source>
        <translation>入力と出力が別々のデバイスです。同じデバイスを選んでください。別々のデバイスはワードクロックが異なり、測定がずれます。シグナルジェネレーターを使わずに測定するときは、「（出力なし）」を選びます。</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="241" />
        <source>Manufacturer's driver (lowest latency)</source>
        <translation>メーカー製ドライバー（最も低レイテンシー）</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="243" />
        <source>Windows audio, exclusive (device directly)</source>
        <translation>Windows オーディオ（排他モード・デバイスに直接）</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="245" />
        <source>Windows audio, shared (through the Windows mixer)</source>
        <translation>Windows オーディオ（共有モード・Windows のミキサー経由）</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="247" />
        <source>DirectSound (older Windows audio)</source>
        <translation>DirectSound（旧来の Windows オーディオ）</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="271" />
        <source>(No output)</source>
        <translation>（出力なし）</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/DevicePicker.cpp" line="276" />
        <source>%1  (%n input(s))</source>
        <translation>
            <numerusform>%1　（入力 %n）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/DevicePicker.cpp" line="281" />
        <source>%1  (%n output(s))</source>
        <translation>
            <numerusform>%1　（出力 %n）</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="288" />
        <location filename="../src/app/DevicePicker.cpp" line="292" />
        <source>%1  (not found)</source>
        <translation>%1　（見つかりません）</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="313" />
        <source>No audio devices were found. Connect your audio interface and check that its driver is installed.</source>
        <translation>オーディオデバイスが見つかりません。オーディオインターフェースを接続し、ドライバーがインストールされているか確認してください。</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="315" />
        <source>This audio system is not available: %1</source>
        <translation>このオーディオドライバーは使用できません：%1</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="335" />
        <source>%1 kHz</source>
        <translation>%1 kHz</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="349" />
        <source>%1 samples</source>
        <translation>%1 サンプル</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="355" />
        <source>This audio system sets the buffer size itself.</source>
        <translation>このオーディオドライバーでは、バッファーサイズはドライバー側で決まります。</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="362" />
        <source>Audio system:</source>
        <translation>オーディオドライバー：</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="363" />
        <source>Input device:</source>
        <translation>入力デバイス：</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="364" />
        <source>Output device:</source>
        <translation>出力デバイス：</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="365" />
        <source>Sample rate:</source>
        <translation>サンプリング周波数：</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="366" />
        <source>Buffer size:</source>
        <translation>バッファーサイズ：</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="368" />
        <source>Driver settings…</source>
        <translation>ドライバーの設定…</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="369" />
        <source>Opens the settings window of the manufacturer's driver (buffer size, clock, sample rate).</source>
        <translation>メーカー製ドライバーの設定画面を開きます（バッファーサイズ・クロック・サンプリング周波数）。</translation>
    </message>
    <message>
        <location filename="../src/app/DevicePicker.cpp" line="372" />
        <source>Larger buffers are safer against dropouts. Smaller buffers react faster.</source>
        <translation>大きいほど音切れしにくく、小さいほどレイテンシーが短くなります。</translation>
    </message>
</context>
<context>
    <name>ap::app::FirstRunWizard</name>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="43" />
        <source>Step %1 of %2</source>
        <translation>手順 %1 / %2</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="231" />
        <source>Audio interface</source>
        <translation>オーディオインターフェース</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="254" />
        <source>Measurement mic (+48V)</source>
        <translation>測定マイク（+48V）</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="262" />
        <source>Mixer or amplifier → loudspeaker</source>
        <translation>ミキサー・アンプ → スピーカー</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="278" />
        <source>reference cable</source>
        <translation>リファレンスケーブル</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="827" />
        <source>Setup wizard</source>
        <translation>セットアップウィザード</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="829" />
        <source>&lt; &amp;Back</source>
        <translation>&lt; 戻る(&amp;B)</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="830" />
        <source>&amp;Next &gt;</source>
        <translation>次へ(&amp;N) &gt;</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="831" />
        <source>&amp;Finish</source>
        <translation>完了(&amp;F)</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="832" />
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
</context>
<context>
    <name>ap::app::GeneratorPanel</name>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="219" />
        <source>Loud output</source>
        <translation>出力レベルの確認</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="220" />
        <source>You are about to raise the generator above %1 dBFS.

This can be very loud through an amplifier and can damage hearing and loudspeakers. Turn the amplifier down first.

Raise the level?</source>
        <translation>シグナルジェネレーターの出力レベルを %1 dBFS より上げようとしています。

アンプを通すと非常に大きな音になり、耳やスピーカーを傷めることがあります。先にアンプのボリュームを下げてください。

出力レベルを上げますか？</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="240" />
        <source>Signal generator: stopped</source>
        <translation>シグナルジェネレーター：停止</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="248" />
        <source>Signal generator: %1 · %2 dBFS · outputs %3</source>
        <translation>シグナルジェネレーター：%1 · %2 dBFS · 出力先 %3</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="251" />
        <source>none</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="258" />
        <source>No output</source>
        <translation>出力なし</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="270" />
        <location filename="../src/app/GeneratorPanel.cpp" line="272" />
        <source>No output chosen</source>
        <translation>出力が未選択</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="273" />
        <source>Output to: %1</source>
        <translation>出力先：%1</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="278" />
        <source>%1 dBFS</source>
        <translation>%1 dBFS</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="283" />
        <source>■  Stop</source>
        <translation>■  停止</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="283" />
        <source>▶  Generate</source>
        <translation>▶  出力</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="288" />
        <source>Signal</source>
        <translation>信号</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="289" />
        <source>Frequency</source>
        <translation>周波数</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="260" />
        <source>No output is available. Choose an output device in I/O setup.</source>
        <translation>使える出力がありません。I/Oセットアップで出力デバイスを選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="291" />
        <source>Output level. 0 dBFS is the loudest the interface can play.</source>
        <translation>出力レベル。0 dBFS が、オーディオインターフェースが出せる最大のレベルです。</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="296" />
        <source>Pink noise</source>
        <translation>ピンクノイズ</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="297" />
        <source>White noise</source>
        <translation>ホワイトノイズ</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="298" />
        <source>Sine wave</source>
        <translation>サイン波</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="302" />
        <source>Equal energy in every octave. The usual signal for measuring loudspeakers and rooms.</source>
        <translation>各オクターブのエネルギーが等しい信号。スピーカーや空間の測定で一般的に使います。</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="303" />
        <source>Equal energy at every frequency. Sounds brighter than pink noise.</source>
        <translation>全周波数でエネルギーが等しい信号。ピンクノイズより高域が強く聞こえます。</translation>
    </message>
    <message>
        <location filename="../src/app/GeneratorPanel.cpp" line="304" />
        <source>A single tone.</source>
        <translation>単一周波数の正弦波。</translation>
    </message>
</context>
<context>
    <name>ap::app::GraphArranger</name>
    <message>
        <location filename="../src/app/GraphArranger.cpp" line="93" />
        <source>Order of the graphs</source>
        <translation>グラフの並び</translation>
    </message>
    <message>
        <location filename="../src/app/GraphArranger.cpp" line="96" />
        <source>The graphs of this screen from top to bottom. Choose one and move it up or down.&lt;br&gt;Sizes: drag the border between two graphs (AudioProbe keeps them). Shown or not: the buttons above the graphs.</source>
        <translation>この画面のグラフを上から順に並べています。選んで上下に動かします。&lt;br&gt;大きさ：グラフの境目をドラッグします（保存されます）。表示する・しない：グラフの上のボタンで切り替えます。</translation>
    </message>
    <message>
        <location filename="../src/app/GraphArranger.cpp" line="126" />
        <source>▲ Up</source>
        <translation>▲ 上へ</translation>
    </message>
    <message>
        <location filename="../src/app/GraphArranger.cpp" line="127" />
        <source>▼ Down</source>
        <translation>▼ 下へ</translation>
    </message>
    <message>
        <location filename="../src/app/GraphArranger.cpp" line="129" />
        <source>Default order</source>
        <translation>初期の順番</translation>
    </message>
    <message>
        <location filename="../src/app/GraphArranger.cpp" line="152" />
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <location filename="../src/app/GraphArranger.cpp" line="153" />
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
</context>
<context>
    <name>ap::app::GraphWindow</name>
    <message>
        <location filename="../src/app/GraphWindow.cpp" line="73" />
        <source>Shows the graph in a window of its own, to see it large or on another screen. Close that window to put the graph back.</source>
        <translation>グラフを別ウィンドウで表示します。大きく表示したり、別のモニターに出したりできます。そのウィンドウを閉じると元に戻ります。</translation>
    </message>
    <message>
        <location filename="../src/app/GraphWindow.cpp" line="76" />
        <source>Put it back here</source>
        <translation>ここに戻す</translation>
    </message>
    <message>
        <location filename="../src/app/GraphWindow.cpp" line="79" />
        <source>This graph is shown in a window of its own.</source>
        <translation>このグラフは別ウィンドウで表示中です。</translation>
    </message>
</context>
<context>
    <name>ap::app::GraphZoom</name>
    <message>
        <location filename="../src/app/GraphZoom.cpp" line="68" />
        <source>Vertical: fit to the lines shown now</source>
        <translation>縦：表示中の線が収まるように合わせる</translation>
    </message>
    <message>
        <location filename="../src/app/GraphZoom.cpp" line="70" />
        <source>Horizontal: zoom out</source>
        <translation>横：縮小</translation>
    </message>
    <message>
        <location filename="../src/app/GraphZoom.cpp" line="71" />
        <source>Horizontal: zoom in</source>
        <translation>横：拡大</translation>
    </message>
    <message>
        <location filename="../src/app/GraphZoom.cpp" line="72" />
        <source>Vertical: zoom out</source>
        <translation>縦：縮小</translation>
    </message>
    <message>
        <location filename="../src/app/GraphZoom.cpp" line="73" />
        <source>Vertical: zoom in</source>
        <translation>縦：拡大</translation>
    </message>
    <message>
        <location filename="../src/app/GraphZoom.cpp" line="74" />
        <source>Show the whole range again (or double-click the graph)</source>
        <translation>全体の範囲に戻します（グラフをダブルクリックしても戻ります）</translation>
    </message>
</context>
<context>
    <name>ap::app::HelpTexts</name>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="11" />
        <source>Spectrum: what it is</source>
        <translation>スペクトラムとは</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="12" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A spectrum shows which frequencies are in the sound and how loud each one is. Low sounds (bass, the hum of a room) are on the left, high sounds (cymbals, the 's' of a voice) on the right. It looks at one input at a time; it does not compare it with anything.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;• Look at the sound of music, a voice or a noise.&lt;br&gt;• Find feedback (howling) or hum: a single sharp peak that stays.&lt;br&gt;• Check that a loudspeaker plays all frequencies, using pink noise.&lt;br&gt;• Check background noise in a room before an event.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to start&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;▶ Measure&lt;/b&gt; at the top right.&lt;br&gt;2. Speak, play music or press &lt;b&gt;▶ Generate&lt;/b&gt; in the signal generator.&lt;br&gt;3. Read the graph. Point at it with the mouse to read the values.&lt;br&gt;&lt;br&gt;&lt;b&gt;Spectrum or transfer function?&lt;/b&gt;&lt;br&gt;The spectrum shows the sound itself, so it changes with every piece of music. To see what the loudspeaker and the room do to the sound, use the &lt;b&gt;Transfer function&lt;/b&gt;.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;スペクトラムは、音にどの周波数が、どれくらいのレベルで含まれているかを表示します。低域（ベース、会場のハムやうなり）は左、高域（シンバル、声の「s」の音）は右に出ます。入力ごとに音そのものを見るもので、ほかの信号とは比べません。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに使う？&lt;/b&gt;&lt;br&gt;・音楽・声・ノイズの様子を見る。&lt;br&gt;・ハウリングやハム（ブーン音）を探す：細く高い山が出たまま動かないのが目印です。&lt;br&gt;・ピンクノイズを流して、スピーカーがすべての周波数を出しているか確かめる。&lt;br&gt;・本番前に、会場の暗騒音（何も鳴らしていないときの騒音）を確かめる。&lt;br&gt;&lt;br&gt;&lt;b&gt;始め方&lt;/b&gt;&lt;br&gt;1. 右上の&lt;b&gt;▶ 測定&lt;/b&gt;を押します。&lt;br&gt;2. 声を出す、音楽を流す、またはシグナルジェネレーターの&lt;b&gt;▶ 出力&lt;/b&gt;を押します。&lt;br&gt;3. グラフを見ます。マウスを乗せると値を読めます。&lt;br&gt;&lt;br&gt;&lt;b&gt;スペクトラムとトランスファー（周波数特性）の違い&lt;/b&gt;&lt;br&gt;スペクトラムは音そのものを見るので、流す曲によって形が変わります。スピーカーや空間が音をどう変えているかを知りたいときは、&lt;b&gt;トランスファー&lt;/b&gt;を使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="26" />
        <source>Transfer function: what it is</source>
        <translation>トランスファーとは</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="49" />
        <source>Inputs: how to read the cards</source>
        <translation>入力カードの見方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="27" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A transfer function compares two signals: the signal sent into the sound system (the &lt;b&gt;reference signal&lt;/b&gt;) and the sound picked up by the &lt;b&gt;measurement mic&lt;/b&gt;. The difference between them is what the mixer, amplifier, loudspeaker and room do to the sound. Because it is a comparison, the result does not depend on what is played: music works as well as noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;What you get&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Magnitude&lt;/b&gt;: which frequencies come out louder or softer.&lt;br&gt;• &lt;b&gt;Phase&lt;/b&gt;: which frequencies come out earlier or later.&lt;br&gt;• &lt;b&gt;Coherence&lt;/b&gt;: how much you can trust the two above.&lt;br&gt;&lt;br&gt;&lt;b&gt;Connections&lt;/b&gt;&lt;br&gt;• Send the signal (generator output or the mixer output) to the system.&lt;br&gt;• Bring the same signal back into one input: for example a cable from the output of the interface, or from a mixer output, to an input. In &lt;b&gt;I/O setup&lt;/b&gt;, set that input to &lt;b&gt;Reference signal&lt;/b&gt;.&lt;br&gt;• Connect the measurement mic to another input and set it to &lt;b&gt;Measurement mic&lt;/b&gt;.&lt;br&gt;• Use inputs of the same audio interface for both, so their clocks are the same.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to start&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;▶ Measure&lt;/b&gt;.&lt;br&gt;2. Press &lt;b&gt;▶ Generate&lt;/b&gt; (pink noise) and raise the level until the sound is clearly above the room noise.&lt;br&gt;3. The &lt;b&gt;Delay&lt;/b&gt; is found automatically.&lt;br&gt;4. Check that &lt;b&gt;Coherence&lt;/b&gt; is high, then read magnitude and phase.&lt;br&gt;5. Press &lt;b&gt;＋ Capture&lt;/b&gt; to keep the result, change something (EQ, position), and compare.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• The reference input is not connected or set to Not used: nothing is shown.&lt;br&gt;• The mic gain is too low: coherence is low everywhere.&lt;br&gt;• The reference comes from a different device: the curve drifts slowly.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;トランスファー（周波数特性。トランスファー・ファンクションの略）は、2 つの信号を比べます。音響システムに送った信号（&lt;b&gt;リファレンス&lt;/b&gt;＝基準信号）と、&lt;b&gt;測定マイク&lt;/b&gt;で受けた音です。この 2 つの差が、ミキサー・アンプ・スピーカー・空間が音に与えている変化です。比べて求めるので、流す音に左右されません。ピンクノイズでも音楽でも測れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;分かること&lt;/b&gt;&lt;br&gt;・&lt;b&gt;マグニチュード&lt;/b&gt;：どの周波数が大きく（小さく）出ているか。&lt;br&gt;・&lt;b&gt;位相&lt;/b&gt;：どの周波数が早く（遅く）届いているか。&lt;br&gt;・&lt;b&gt;コヒーレンス&lt;/b&gt;：上の 2 つをどこまで信頼できるか。&lt;br&gt;&lt;br&gt;&lt;b&gt;接続&lt;/b&gt;&lt;br&gt;・信号（シグナルジェネレーターの出力、またはミキサーの出力）をシステムに送ります。&lt;br&gt;・同じ信号を入力の 1 つに戻します。たとえば、オーディオインターフェースの出力やミキサーの出力から、入力へケーブルでつなぎます。&lt;b&gt;I/Oセットアップ&lt;/b&gt;で、その入力を&lt;b&gt;リファレンス&lt;/b&gt;にします。&lt;br&gt;・測定マイクを別の入力につなぎ、&lt;b&gt;測定マイク&lt;/b&gt;にします。&lt;br&gt;・2 つは同じオーディオインターフェースの入力を使います（クロックを共通にするため）。&lt;br&gt;&lt;br&gt;&lt;b&gt;始め方&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;▶ 測定&lt;/b&gt;を押します。&lt;br&gt;2. &lt;b&gt;▶ 出力&lt;/b&gt;（ピンクノイズ）を押し、暗騒音よりはっきり大きくなるまで出力レベルを上げます。&lt;br&gt;3. &lt;b&gt;ディレイ&lt;/b&gt;は自動で検出されます。&lt;br&gt;4. &lt;b&gt;コヒーレンス&lt;/b&gt;が高いことを確かめてから、マグニチュードと位相を見ます。&lt;br&gt;5. &lt;b&gt;＋ 取り込み&lt;/b&gt;で結果を残し、何か（EQ・位置）を変えて比べます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・リファレンスの入力がつながっていない、または「未使用」になっている：何も表示されません。&lt;br&gt;・マイクの入力ゲインが低すぎる：コヒーレンスが全体に低くなります。&lt;br&gt;・リファレンスを別のデバイスの入力で受けている：クロックがずれて曲線が流れ、安定しません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="74" />
        <source>Traces: what they are</source>
        <translation>トレースとは</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="75" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A trace is a measurement result that you kept with &lt;b&gt;＋ Capture&lt;/b&gt;. Traces are saved automatically and stay after restarting the application.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use them&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Compare before and after&lt;/b&gt;: capture, change the EQ, and compare the live line with the trace.&lt;br&gt;• &lt;b&gt;Compare places&lt;/b&gt;: capture at several seats, then show them together to see how even the sound is.&lt;br&gt;• &lt;b&gt;Compare loudspeakers&lt;/b&gt;: capture the main and the subwoofer separately to align them.&lt;br&gt;&lt;br&gt;&lt;b&gt;The parts of a row&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Colour dot&lt;/b&gt;: its colour in the graphs. Traces are drawn thinner and lighter than the live measurement.&lt;br&gt;• &lt;b&gt;Name&lt;/b&gt;: click it to rename, e.g. "Seat 12, before EQ". Good names save time later.&lt;br&gt;• &lt;b&gt;Show&lt;/b&gt;: shows or hides it in the graphs.&lt;br&gt;• &lt;b&gt;Delete&lt;/b&gt;: removes it for good.&lt;br&gt;• Point at a row to see when it was measured, with which mic, and its delay.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;トレースは、&lt;b&gt;＋ 取り込み&lt;/b&gt;で残した測定結果です。自動で保存され、アプリを終了しても残ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;調整の前と後を比べる&lt;/b&gt;：取り込んでから EQ を変え、今の測定の線とトレースを比べます。&lt;br&gt;・&lt;b&gt;場所を比べる&lt;/b&gt;：いくつかの座席で取り込み、いっしょに表示して、場所によるばらつきを確かめます。&lt;br&gt;・&lt;b&gt;スピーカーを比べる&lt;/b&gt;：メインとサブウーファーを別々に取り込み、合わせ込みに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;各部分&lt;/b&gt;&lt;br&gt;・&lt;b&gt;色の印&lt;/b&gt;：グラフでの色です。トレースは、今の測定より細く薄く表示されます。&lt;br&gt;・&lt;b&gt;名前&lt;/b&gt;：クリックすると変えられます（例：「12 番席 EQ 前」）。分かりやすい名前にしておくと、あとで迷いません。&lt;br&gt;・&lt;b&gt;表示&lt;/b&gt;：グラフに出す・消すを切り替えます。&lt;br&gt;・&lt;b&gt;削除&lt;/b&gt;：完全に消します。&lt;br&gt;・行にマウスを乗せると、測った日時・マイク・ディレイが出ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="88" />
        <source>How to read the spectrum graph</source>
        <translation>スペクトラムのグラフの見方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="121" />
        <source>Resolution</source>
        <translation>分解能</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="134" />
        <source>Averaging (spectrum)</source>
        <translation>アベレージ（スペクトラム）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="146" />
        <source>Spectrogram</source>
        <translation>スペクトログラム</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="147" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A second graph under the spectrum that shows its history: how the sound changed over the last seconds.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;• Find feedback that appears for a moment, or a noise that comes and goes.&lt;br&gt;• See which frequencies a voice or an instrument uses over time.&lt;br&gt;&lt;br&gt;&lt;b&gt;Settings&lt;/b&gt;&lt;br&gt;It shows one input at a time; choose which one in &lt;b&gt;Details&lt;/b&gt; (Spectrogram input). Turn it off to give the spectrum more room.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;スペクトラムの下に、その時間変化（直前の数秒で音がどう変わったか）を表示するグラフです。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに使う？&lt;/b&gt;&lt;br&gt;・一瞬だけ出るハウリングや、出たり消えたりするノイズを探す。&lt;br&gt;・声や楽器が、時間とともにどの周波数を使っているかを見る。&lt;br&gt;&lt;br&gt;&lt;b&gt;設定&lt;/b&gt;&lt;br&gt;表示するのは 1 つの入力だけです。どの入力かは&lt;b&gt;詳しい設定&lt;/b&gt;の「スペクトログラムの入力」で選びます。消すと、スペクトラムを大きく表示できます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="155" />
        <source>How to read the spectrogram</source>
        <translation>スペクトログラムの見方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="156" />
        <source>&lt;b&gt;Axes&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Horizontal: frequency&lt;/b&gt;, low on the left, high on the right, at the same places as in the spectrum above, so you can read both together. Zooming the frequencies here or in the spectrum moves both.&lt;br&gt;• &lt;b&gt;Vertical: time&lt;/b&gt;. The newest moment is the bottom line (&lt;b&gt;now&lt;/b&gt;); older sound moves up.&lt;br&gt;• &lt;b&gt;Colour: level&lt;/b&gt;. Dark = quiet, then blue, teal, lavender, pink; near white = loudest. The colour scale at the top right gives the level of each colour (dB SPL for a calibrated input, otherwise dBFS); its range is the level range of the spectrum.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical patterns&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Vertical line that stays&lt;/b&gt;: a steady tone, e.g. hum, a fan, or feedback starting.&lt;br&gt;• &lt;b&gt;Horizontal stripe&lt;/b&gt;: a short, broadband sound, e.g. a clap or a drum hit.&lt;br&gt;• &lt;b&gt;Vertical lines side by side at harmonic spacing&lt;/b&gt;: a voice or an instrument (a note and its harmonics).&lt;br&gt;• &lt;b&gt;Bright area across the whole width&lt;/b&gt;: noise (pink noise, air conditioning).&lt;br&gt;&lt;br&gt;&lt;b&gt;Tip&lt;/b&gt;&lt;br&gt;Feedback shows as a vertical line that becomes brighter quickly. Its frequency is the same place in the spectrum right above (point at it to read the value) and cut it with an equaliser.&lt;br&gt;&lt;br&gt;&lt;b&gt;Zooming in&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Wheel&lt;/b&gt; over the graph: the horizontal axis. &lt;b&gt;Shift + wheel&lt;/b&gt;: the vertical axis. Over the numbers of an axis: that axis only.&lt;br&gt;• &lt;b&gt;Drag a rectangle&lt;/b&gt; with the left button: shows just that part.&lt;br&gt;• &lt;b&gt;Drag with the right button&lt;/b&gt;: moves the view.&lt;br&gt;• &lt;b&gt;Double-click&lt;/b&gt;: the whole range again.&lt;br&gt;• The icons next to the graph's title do the same: the magnifiers with &lt;b&gt;− / +&lt;/b&gt; and a &lt;b&gt;horizontal arrow&lt;/b&gt; zoom the horizontal axis, those with a &lt;b&gt;vertical arrow&lt;/b&gt; the vertical axis, and the &lt;b&gt;magnifier in four corners&lt;/b&gt; shows the whole range again. Hold the mouse over an icon to see what it does.&lt;br&gt;Zooming only changes the view; the measurement goes on unchanged.&lt;br&gt;&lt;br&gt;&lt;b&gt;In a window of its own&lt;/b&gt;&lt;br&gt;The &lt;b&gt;window icon&lt;/b&gt; (a window with an arrow out of it, at the end of the title row) moves this graph into a separate window, to see it large or on another screen. It keeps measuring there, also while another measurement is shown in the main window, and &lt;b&gt;❚❚ Pause&lt;/b&gt; freezes it as well. To put it back, close that window (×), or press &lt;b&gt;Put it back here&lt;/b&gt; in its place in the main window.</source>
        <translation>&lt;b&gt;軸と色&lt;/b&gt;&lt;br&gt;・&lt;b&gt;横軸：周波数&lt;/b&gt;。左が低域、右が高域で、上のスペクトラムと同じ位置に並ぶので、両方を合わせて読めます。ここでもスペクトラムでも、周波数を拡大すると両方が動きます。&lt;br&gt;・&lt;b&gt;縦軸：時間&lt;/b&gt;。いちばん下の行が最新（&lt;b&gt;現在&lt;/b&gt;）で、古い音は上へ流れていきます。&lt;br&gt;・&lt;b&gt;色：レベル&lt;/b&gt;。暗い＝低いレベル。青・水色・紫・ピンクの順に高くなり、白に近いほど高いレベルです。右上の色の目盛りで、どの色が何 dB かが分かります（音圧を校正した入力は dB SPL、それ以外は dBFS）。目盛りの範囲は、スペクトラムのレベルの範囲と同じです。&lt;br&gt;&lt;br&gt;&lt;b&gt;よく見る形&lt;/b&gt;&lt;br&gt;・&lt;b&gt;縦に続く線&lt;/b&gt;：一定の音。ハム、ファンの音、ハウリングの始まりなど。&lt;br&gt;・&lt;b&gt;横の帯&lt;/b&gt;：短く、いろいろな周波数を含む音。手拍子、太鼓の一打など。&lt;br&gt;・&lt;b&gt;倍音の間隔で並ぶ縦線&lt;/b&gt;：声や楽器（基音と、その倍音）。&lt;br&gt;・&lt;b&gt;横いっぱいに明るい部分&lt;/b&gt;：ノイズ（ピンクノイズ、空調など）。&lt;br&gt;&lt;br&gt;&lt;b&gt;こつ&lt;/b&gt;&lt;br&gt;ハウリングは、急に明るくなっていく縦線として現れます。その周波数は真上のスペクトラムの同じ位置なので、マウスを乗せて値を読み、イコライザーでその周波数を下げます。&lt;br&gt;&lt;br&gt;&lt;b&gt;拡大・縮小&lt;/b&gt;&lt;br&gt;・グラフの上で&lt;b&gt;ホイール&lt;/b&gt;：横の軸。&lt;b&gt;Shift＋ホイール&lt;/b&gt;：縦の軸。軸の数字の上では、その軸だけ。&lt;br&gt;・左ボタンで&lt;b&gt;四角を囲む&lt;/b&gt;：その部分だけを大きく表示します。&lt;br&gt;・&lt;b&gt;右ボタンでドラッグ&lt;/b&gt;：表示を動かします。&lt;br&gt;・&lt;b&gt;ダブルクリック&lt;/b&gt;：全体の範囲に戻します。&lt;br&gt;・グラフの見出しの横のアイコンでも同じことができます。&lt;b&gt;横向きの矢印&lt;/b&gt;の付いた虫眼鏡（&lt;b&gt;− / +&lt;/b&gt;）が横の軸、&lt;b&gt;縦向きの矢印&lt;/b&gt;の付いたものが縦の軸、&lt;b&gt;四隅の枠の中の虫眼鏡&lt;/b&gt;で全体の範囲に戻ります。アイコンの上にマウスを置くと、何をするかが出ます。&lt;br&gt;拡大・縮小は見え方だけで、測定はそのまま続きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;別ウィンドウで見る&lt;/b&gt;&lt;br&gt;見出しの列の最後にある&lt;b&gt;ウィンドウのアイコン&lt;/b&gt;（枠から矢印が出ている絵）を押すと、このグラフを別ウィンドウに移し、大きく表示したり、別のモニターに出したりできます。メイン画面でほかの測定を見ている間も、そのウィンドウで測定を続けます。&lt;b&gt;❚❚ 一時停止&lt;/b&gt;で、そのウィンドウの表示も止まります。元に戻すには、そのウィンドウを閉じる（×）か、メイン画面の元の場所の&lt;b&gt;ここに戻す&lt;/b&gt;を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="185" />
        <source>Window function</source>
        <translation>窓関数</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="186" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The analysis cuts the sound into short pieces. Cutting abruptly would create false frequencies ("leakage"), so each piece is faded in and out first. The shape of this fade is the window.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Hann&lt;/b&gt;: the standard. Use it unless you have a reason not to.&lt;br&gt;• &lt;b&gt;Blackman-Harris&lt;/b&gt;: shows a quiet tone right next to a loud one.&lt;br&gt;• &lt;b&gt;Flat top&lt;/b&gt;: reads the exact level of a single tone (e.g. a 1 kHz test tone).&lt;br&gt;• &lt;b&gt;Rectangular&lt;/b&gt;: no fade. Only for special signals made to fit the analysis exactly.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;FFT 解析では、信号を短い区間に切り出して計算します。そのまま切り出すと、実際にはない周波数成分が現れる（スペクトル漏れ）ため、切り出した区間の両端をなだらかに減衰させてから計算します。このときにかける重みの形が窓関数です。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;ハニング&lt;/b&gt;：標準です。特に理由がなければこれを使います。&lt;br&gt;・&lt;b&gt;ブラックマン・ハリス&lt;/b&gt;：大きな音のすぐ近くにある小さな音を見分けたいとき。&lt;br&gt;・&lt;b&gt;フラットトップ&lt;/b&gt;：単一周波数の信号（1 kHz のテストトーンなど）のレベルを正確に読みたいとき。&lt;br&gt;・&lt;b&gt;矩形&lt;/b&gt;：窓をかけません。解析長にぴったり合わせて作った特殊な信号のときだけ使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="195" />
        <source>Frequency weighting</source>
        <translation>周波数重み付け</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="196" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The ear does not hear all frequencies equally: at normal levels, low and very high frequencies sound quieter than the middle. Weighting adjusts the levels to match the ear.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Z&lt;/b&gt; (zero): no weighting, the true signal. Use it for adjusting a sound system.&lt;br&gt;• &lt;b&gt;A&lt;/b&gt;: like the ear at moderate levels; low frequencies count much less. Used for noise regulations and "dB(A)" values.&lt;br&gt;• &lt;b&gt;C&lt;/b&gt;: like the ear at loud levels; low frequencies count almost fully. Used for loud concerts and bass.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;Weighting changes the numbers, not the sound. Always state the weighting when you report a level, e.g. "85 dB(A)".</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;耳の感度は周波数によって異なります。通常のレベルでは、低域と超高域は中域より小さく聞こえます。重み付けは、レベルを耳の聞こえ方に合わせて補正します。&lt;br&gt;&lt;br&gt;&lt;b&gt;選択肢&lt;/b&gt;&lt;br&gt;・&lt;b&gt;Z&lt;/b&gt;（ゼロ）：補正なし。信号そのままです。音響システムの調整にはこれを使います。&lt;br&gt;・&lt;b&gt;A&lt;/b&gt;：中程度のレベルでの聴感特性に近い重み付け。低域を大きく減衰させます。騒音の基準や「dB(A)」の値に使います。&lt;br&gt;・&lt;b&gt;C&lt;/b&gt;：大音量での聴感特性に近い重み付け。低域もほぼそのまま含みます。大音量のコンサートや低域の評価に使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;重み付けで変わるのは数値で、音そのものは変わりません。レベルを報告するときは、「85 dB(A)」のように重み付けを必ず書きます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="206" />
        <source>FFT size (spectrum)</source>
        <translation>FFT サイズ（スペクトラム）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="207" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;FFT is the calculation that splits sound into frequencies. The FFT size is how many samples go into one calculation.&lt;br&gt;&lt;br&gt;&lt;b&gt;Effect&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Larger&lt;/b&gt; (e.g. 32768): finer frequency detail, especially in the bass, but slower to react.&lt;br&gt;• &lt;b&gt;Smaller&lt;/b&gt; (e.g. 4096): reacts quickly, but low frequencies are coarse.&lt;br&gt;• At 48 kHz, 16384 samples is about 0.34 s and separates frequencies about 3 Hz apart.&lt;br&gt;&lt;br&gt;&lt;b&gt;Reading levels&lt;/b&gt;&lt;br&gt;• In &lt;b&gt;FFT&lt;/b&gt; resolution each line is scaled so that a &lt;b&gt;tone&lt;/b&gt; shows its true level. &lt;b&gt;Noise&lt;/b&gt; spreads over many lines, so each line shows much less than the total, and that value drops by 3 dB every time the FFT size doubles. To read the level of noise, use the 1/1 or 1/3 octave bands.&lt;br&gt;• Bands narrower than the FFT can resolve (fine resolutions in the bass, or high sample rates) are drawn faint and dashed: there a tone reads too low. In the lowest solid bands (below about 50 Hz at the default size) a single tone can still read up to about 1 dB low; noise reads right. For tones in the bass, use a larger FFT size.&lt;br&gt;&lt;br&gt;&lt;b&gt;Tip&lt;/b&gt;&lt;br&gt;Keep the default (16384) unless you need very fine bass detail or a very fast display. At 96 kHz or 192 kHz, use a 2 or 4 times larger size for the same detail.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;FFT は、信号を周波数成分に分解する計算です。FFT サイズは、1 回の計算に使うサンプル（音のデータ）の数です。&lt;br&gt;&lt;br&gt;&lt;b&gt;変えるとどうなる？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;大きくする&lt;/b&gt;（例：32768）：周波数分解能が上がり、とくに低域が詳しく見えます。そのかわり反応が遅くなります。&lt;br&gt;・&lt;b&gt;小さくする&lt;/b&gt;（例：4096）：すばやく反応しますが、低域は粗くなります。&lt;br&gt;・48 kHz で 16384 は約 0.34 秒分で、約 3 Hz 離れた周波数を見分けられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;レベルの読み方&lt;/b&gt;&lt;br&gt;・分解能が &lt;b&gt;FFT&lt;/b&gt; のとき、1 本 1 本の線は&lt;b&gt;単一の音（サイン波）&lt;/b&gt;が正しいレベルになるように合わせてあります。&lt;b&gt;ノイズ&lt;/b&gt;は多くの線に分かれるので、1 本の線の値は全体よりずっと小さく、FFT サイズを 2 倍にするたびに 3 dB 下がります。ノイズのレベルは 1/1 か 1/3 オクターブの帯域で読みます。&lt;br&gt;・FFT で分けきれない細い帯域（低域の細かい分解能や、高いサンプリング周波数のとき）は、薄い点線で表示します。そこでは単一の音が低く出ます。普通に表示されるいちばん低い帯域（初期値の大きさで約 50 Hz 未満）でも、単一の音は最大で約 1 dB 低く出ることがあります（ノイズは正しく出ます）。低域の単一の音を見るときは FFT サイズを大きくします。&lt;br&gt;&lt;br&gt;&lt;b&gt;こつ&lt;/b&gt;&lt;br&gt;低域をとても細かく見たい、または表示をとても速くしたい、という理由がなければ、初期値（16384）のままにします。96 kHz・192 kHz では、同じ細かさにするには 2 倍・4 倍の大きさにします。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="224" />
        <source>Level range</source>
        <translation>表示範囲</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="225" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The lowest level shown at the bottom of the graph. The top is always 0 dBFS.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;−100 dB&lt;/b&gt;: the usual choice.&lt;br&gt;• &lt;b&gt;−80 / −60 dB&lt;/b&gt;: zooms in on loud signals.&lt;br&gt;• &lt;b&gt;−120 / −140 dB&lt;/b&gt;: shows very quiet sounds, e.g. the noise floor of the equipment.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;グラフのいちばん下に表示するレベルです。いちばん上は常に 0 dBFS です。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;−100 dB&lt;/b&gt;：通常はこれ。&lt;br&gt;・&lt;b&gt;−80／−60 dB&lt;/b&gt;：大きな信号を拡大して見るとき。&lt;br&gt;・&lt;b&gt;−120／−140 dB&lt;/b&gt;：機材自体のノイズ（ノイズフロア）など、ごく低いレベルの信号を見るとき。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="231" />
        <source>Smoothing</source>
        <translation>スムージング</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="246" />
        <source>Averaging (transfer function)</source>
        <translation>アベレージ（トランスファー（周波数特性））</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="259" />
        <source>Delay</source>
        <translation>ディレイ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="260" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The reference signal arrives in the computer at once, but the sound from the loudspeaker needs time to reach the mic: about 2.9 ms per metre (sound travels 343 m per second). To compare the two correctly, the reference is held back by exactly this time. If it is not, phase and coherence are wrong, especially at high frequencies.&lt;br&gt;&lt;br&gt;&lt;b&gt;The buttons&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Value&lt;/b&gt;: the delay in milliseconds. With several mics, one value per mic.&lt;br&gt;• &lt;b&gt;Auto&lt;/b&gt; (on by default): the delay is found by itself and followed when the mic or a loudspeaker is moved.&lt;br&gt;• &lt;b&gt;Find delay&lt;/b&gt;: measures it once, now. Use it when Auto is off.&lt;br&gt;&lt;br&gt;&lt;b&gt;Useful facts&lt;/b&gt;&lt;br&gt;• Distance: delay (ms) × 0.343 = metres. 10 ms ≈ 3.4 m.&lt;br&gt;• The value includes the delay of digital equipment (mixers, processors), often 1–3 ms.&lt;br&gt;• For aligning loudspeakers, the difference in delay between two loudspeakers is the delay to set on the closer one.&lt;br&gt;&lt;br&gt;&lt;b&gt;If it says "not found"&lt;/b&gt;&lt;br&gt;The signal is too quiet, the reference input is not connected, or the room is very reverberant. Raise the generator level and check the connections.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;リファレンスはすぐにパソコンに届きますが、スピーカーの音がマイクに届くには時間がかかります（音は 1 秒に 343 m 進むので、1 m あたり約 2.9 ms）。2 つを正しく比べるため、リファレンスをちょうどその時間だけ遅らせます。合っていないと、位相とコヒーレンスが正しく出ません（とくに高域）。&lt;br&gt;&lt;br&gt;&lt;b&gt;各部分&lt;/b&gt;&lt;br&gt;・&lt;b&gt;数値&lt;/b&gt;：ディレイ（ミリ秒）。マイクが複数あるときは、マイクごとに出ます。&lt;br&gt;・&lt;b&gt;自動&lt;/b&gt;（初期状態でオン）：ディレイを自動で検出し、マイクやスピーカーを動かしたときも追従します。&lt;br&gt;・&lt;b&gt;ディレイ測定&lt;/b&gt;：今すぐ 1 回測ります。自動をオフにしているときに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくと便利&lt;/b&gt;&lt;br&gt;・距離：ディレイ（ms）× 0.343 ＝ 距離（m）。10 ms ならおよそ 3.4 m です。&lt;br&gt;・この値には、デジタル機器（ミキサー・プロセッサー）のディレイも含まれます（よく 1〜3 ms）。&lt;br&gt;・スピーカーの合わせ込みでは、2 台のディレイの差が、近い方のスピーカーに設定するディレイの値になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;「見つかりません」と出たら&lt;/b&gt;&lt;br&gt;信号が小さすぎる、リファレンスの入力がつながっていない、または残響がとても多い状態です。出力レベルを上げ、接続を確認してください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="275" />
        <source>Capture</source>
        <translation>取り込み</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="276" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Keeps the current result (magnitude, phase and coherence, with the conditions it was measured with) as a &lt;b&gt;trace&lt;/b&gt;. It appears in &lt;b&gt;Traces&lt;/b&gt; on the left and is saved automatically.&lt;br&gt;&lt;br&gt;&lt;b&gt;A typical workflow&lt;/b&gt;&lt;br&gt;1. Measure and wait until the curve is steady.&lt;br&gt;2. Press &lt;b&gt;＋ Capture&lt;/b&gt; and give the trace a clear name ("Seat 12, before EQ").&lt;br&gt;3. Make a change (EQ, delay, position).&lt;br&gt;4. Compare the live line with the trace.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;With several mics, one trace is captured for each mic that is shown.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;今の結果（マグニチュード・位相・コヒーレンスと、測ったときの条件）を&lt;b&gt;トレース&lt;/b&gt;として残します。左の&lt;b&gt;トレース&lt;/b&gt;に並び、自動で保存されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある流れ&lt;/b&gt;&lt;br&gt;1. 測定して、曲線が落ち着くまで待ちます。&lt;br&gt;2. &lt;b&gt;＋ 取り込み&lt;/b&gt;を押し、分かりやすい名前を付けます（「12 番席 EQ 前」など）。&lt;br&gt;3. 何かを変えます（EQ・ディレイ・位置）。&lt;br&gt;4. 今の測定の線とトレースを比べます。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;マイクが複数あるときは、表示しているマイクごとに 1 つずつ取り込みます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="285" />
        <source>FFT size (transfer function)</source>
        <translation>FFT サイズ（トランスファー（周波数特性））</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="286" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How many samples go into one calculation. It sets how finely low frequencies can be seen and how quickly the display follows changes.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;16384&lt;/b&gt; (default): good from about 30 Hz up at 44.1/48 kHz.&lt;br&gt;• &lt;b&gt;32768 / 65536&lt;/b&gt;: more detail in the deep bass (subwoofers), slower.&lt;br&gt;• &lt;b&gt;8192&lt;/b&gt;: quicker, for the mid and high range only.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;Changing it restarts the average.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;1 回の計算に使うサンプルの数です。これで低域の周波数分解能と、表示が変化に追従する速さが決まります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;16384&lt;/b&gt;（初期値）：44.1／48 kHz で、およそ 30 Hz より上をよく見られます。&lt;br&gt;・&lt;b&gt;32768／65536&lt;/b&gt;：超低域（サブウーファー）を細かく見るとき。反応は遅くなります。&lt;br&gt;・&lt;b&gt;8192&lt;/b&gt;：反応が速く、中域・高域だけを見るとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;変えるとアベレージはリセットされます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="294" />
        <source>How to read the magnitude graph</source>
        <translation>マグニチュードのグラフの見方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="330" />
        <source>How to read the phase graph</source>
        <translation>位相のグラフの見方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="363" />
        <source>How to read the coherence graph</source>
        <translation>コヒーレンスのグラフの見方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="364" />
        <source>&lt;b&gt;Horizontal axis: frequency&lt;/b&gt;&lt;br&gt;The same as the magnitude graph.&lt;br&gt;&lt;br&gt;&lt;b&gt;Vertical axis: reliability (%)&lt;/b&gt;&lt;br&gt;How much of the sound at the mic really comes from the reference signal at that frequency. 100 % = all of it; 0 % = nothing in common.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to judge&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Above about 80 %&lt;/b&gt;: magnitude and phase can be trusted.&lt;br&gt;• &lt;b&gt;50–80 %&lt;/b&gt;: use with care.&lt;br&gt;• &lt;b&gt;Below about 50 %&lt;/b&gt;: do not make decisions from magnitude and phase there.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why it drops&lt;/b&gt;&lt;br&gt;• Noise in the room: air conditioning, people, traffic.&lt;br&gt;• Strong reverberation: common for high frequencies in large halls and for the bass in small rooms.&lt;br&gt;• A deep dip in the magnitude: little sound arrives, so noise dominates.&lt;br&gt;• No signal at that frequency (e.g. music without deep bass).&lt;br&gt;&lt;br&gt;&lt;b&gt;If it is low everywhere&lt;/b&gt;&lt;br&gt;Raise the generator level, move the mic closer, check the cables and the input settings (reference signal and measurement mic), and use longer averaging.&lt;br&gt;&lt;br&gt;&lt;b&gt;Zooming in&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Wheel&lt;/b&gt; over the graph: the horizontal axis. &lt;b&gt;Shift + wheel&lt;/b&gt;: the vertical axis. Over the numbers of an axis: that axis only.&lt;br&gt;• &lt;b&gt;Drag a rectangle&lt;/b&gt; with the left button: shows just that part.&lt;br&gt;• &lt;b&gt;Drag with the right button&lt;/b&gt;: moves the view.&lt;br&gt;• &lt;b&gt;Double-click&lt;/b&gt;: the whole range again.&lt;br&gt;• The icons next to the graph's title do the same: the magnifiers with &lt;b&gt;− / +&lt;/b&gt; and a &lt;b&gt;horizontal arrow&lt;/b&gt; zoom the horizontal axis, those with a &lt;b&gt;vertical arrow&lt;/b&gt; the vertical axis, and the &lt;b&gt;magnifier in four corners&lt;/b&gt; shows the whole range again. Hold the mouse over an icon to see what it does.&lt;br&gt;Zooming only changes the view; the measurement goes on unchanged.&lt;br&gt;&lt;br&gt;&lt;b&gt;In a window of its own&lt;/b&gt;&lt;br&gt;The &lt;b&gt;window icon&lt;/b&gt; (a window with an arrow out of it, at the end of the title row) moves this graph into a separate window, to see it large or on another screen. It keeps measuring there, also while another measurement is shown in the main window, and &lt;b&gt;❚❚ Pause&lt;/b&gt; freezes it as well. To put it back, close that window (×), or press &lt;b&gt;Put it back here&lt;/b&gt; in its place in the main window.</source>
        <translation>&lt;b&gt;横軸：周波数&lt;/b&gt;&lt;br&gt;マグニチュードのグラフと同じです。&lt;br&gt;&lt;br&gt;&lt;b&gt;縦軸：結果の信頼性（%）&lt;/b&gt;&lt;br&gt;その周波数で、マイクの音のうち、どれだけがリファレンスに由来しているかを表します。100 % はすべて、0 % はまったく関係がない状態です。&lt;br&gt;&lt;br&gt;&lt;b&gt;判断の目安&lt;/b&gt;&lt;br&gt;・&lt;b&gt;およそ 80 % 以上&lt;/b&gt;：マグニチュードと位相を信頼できます。&lt;br&gt;・&lt;b&gt;50〜80 %&lt;/b&gt;：注意して使います。&lt;br&gt;・&lt;b&gt;およそ 50 % 未満&lt;/b&gt;：そこのマグニチュードと位相で判断しないでください。&lt;br&gt;&lt;br&gt;&lt;b&gt;下がる理由&lt;/b&gt;&lt;br&gt;・暗騒音：空調、人の声、外の車の音など。&lt;br&gt;・強い残響：広いホールの高域、小さな部屋の低域でよく起こります。&lt;br&gt;・マグニチュードの深い谷：音がほとんど届いていないので、ノイズのほうが目立ちます。&lt;br&gt;・その周波数の信号が出ていない（超低域のない音楽など）。&lt;br&gt;&lt;br&gt;&lt;b&gt;全体に低いとき&lt;/b&gt;&lt;br&gt;出力レベルを上げる、マイクを近づける、ケーブルと入力の設定（リファレンス・測定マイク）を確かめる、アベレージを長くする、を試してください。&lt;br&gt;&lt;br&gt;&lt;b&gt;拡大・縮小&lt;/b&gt;&lt;br&gt;・グラフの上で&lt;b&gt;ホイール&lt;/b&gt;：横の軸。&lt;b&gt;Shift＋ホイール&lt;/b&gt;：縦の軸。軸の数字の上では、その軸だけ。&lt;br&gt;・左ボタンで&lt;b&gt;四角を囲む&lt;/b&gt;：その部分だけを大きく表示します。&lt;br&gt;・&lt;b&gt;右ボタンでドラッグ&lt;/b&gt;：表示を動かします。&lt;br&gt;・&lt;b&gt;ダブルクリック&lt;/b&gt;：全体の範囲に戻します。&lt;br&gt;・グラフの見出しの横のアイコンでも同じことができます。&lt;b&gt;横向きの矢印&lt;/b&gt;の付いた虫眼鏡（&lt;b&gt;− / +&lt;/b&gt;）が横の軸、&lt;b&gt;縦向きの矢印&lt;/b&gt;の付いたものが縦の軸、&lt;b&gt;四隅の枠の中の虫眼鏡&lt;/b&gt;で全体の範囲に戻ります。アイコンの上にマウスを置くと、何をするかが出ます。&lt;br&gt;拡大・縮小は見え方だけで、測定はそのまま続きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;別ウィンドウで見る&lt;/b&gt;&lt;br&gt;見出しの列の最後にある&lt;b&gt;ウィンドウのアイコン&lt;/b&gt;（枠から矢印が出ている絵）を押すと、このグラフを別ウィンドウに移し、大きく表示したり、別のモニターに出したりできます。メイン画面でほかの測定を見ている間も、そのウィンドウで測定を続けます。&lt;b&gt;❚❚ 一時停止&lt;/b&gt;で、そのウィンドウの表示も止まります。元に戻すには、そのウィンドウを閉じる（×）か、メイン画面の元の場所の&lt;b&gt;ここに戻す&lt;/b&gt;を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="390" />
        <source>Signal generator</source>
        <translation>シグナルジェネレーター</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="391" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Sends a test signal from the outputs of the audio interface, e.g. into a mixer input or directly to an amplifier. Measurements of loudspeakers and rooms need a known signal; this is it.&lt;br&gt;&lt;br&gt;&lt;b&gt;Safe start&lt;/b&gt;&lt;br&gt;1. Turn the amplifier or the mixer channel down first.&lt;br&gt;2. Choose the outputs under &lt;b&gt;Output to&lt;/b&gt;.&lt;br&gt;3. Press &lt;b&gt;▶ Generate&lt;/b&gt;; the sound fades in gently.&lt;br&gt;4. Raise the &lt;b&gt;Output level&lt;/b&gt; and the system slowly to a comfortable measuring level (clearly above the room noise, usually 75–85 dB SPL at the listening position).&lt;br&gt;&lt;br&gt;&lt;b&gt;For a transfer function&lt;/b&gt;&lt;br&gt;The same signal must also reach the input set as &lt;b&gt;Reference signal&lt;/b&gt; (loop a cable from the output, or take a mixer output back).&lt;br&gt;&lt;br&gt;&lt;b&gt;Safety&lt;/b&gt;&lt;br&gt;It always starts stopped and quiet. Very loud noise can damage hearing and tweeters; wear hearing protection near loudspeakers at high levels.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;オーディオインターフェースの出力から、テスト信号を出力します（ミキサーの入力やアンプへ）。スピーカーや空間を測るには、内容の分かっている信号が必要です。それを出すのがシグナルジェネレーターです。&lt;br&gt;&lt;br&gt;&lt;b&gt;安全な始め方&lt;/b&gt;&lt;br&gt;1. 先にアンプのボリュームやミキサーのフェーダーを下げます。&lt;br&gt;2. &lt;b&gt;出力先&lt;/b&gt;で出力を選びます。&lt;br&gt;3. &lt;b&gt;▶ 出力&lt;/b&gt;を押します。フェードインします。&lt;br&gt;4. &lt;b&gt;出力レベル&lt;/b&gt;とシステムのレベルを少しずつ上げ、測定に適したレベルにします（暗騒音よりはっきり大きく、聴く位置でおよそ 75〜85 dB SPL が目安）。&lt;br&gt;&lt;br&gt;&lt;b&gt;トランスファー（周波数特性）を測るとき&lt;/b&gt;&lt;br&gt;同じ信号を、&lt;b&gt;リファレンス&lt;/b&gt;にした入力にも届けます（出力から入力へケーブルを戻す、またはミキサーの出力を戻す）。&lt;br&gt;&lt;br&gt;&lt;b&gt;安全のために&lt;/b&gt;&lt;br&gt;起動時は必ず停止・低いレベルから始まります。とても大きなノイズは、耳やツイーターを傷めます。大音量のスピーカーのそばでは耳栓を使ってください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="404" />
        <location filename="../src/app/HelpTexts.cpp" line="2177" />
        <source>Signal</source>
        <translation>信号</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="791" />
        <source>▶ Measure / ■ Stop</source>
        <translation>▶ 測定／■ 停止</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="792" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The main switch of the application. &lt;b&gt;▶ Measure&lt;/b&gt; opens the audio interface and starts all measurement: the input level bars, the spectrum, the transfer function and the sound level meters all work only while measuring. When it is running, the button shows &lt;b&gt;■ Stop&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Connect the audio interface and the measurement mic.&lt;br&gt;2. Press &lt;b&gt;▶ Measure&lt;/b&gt;. The bar at the top shows the interface, the sample rate and the buffer size in use.&lt;br&gt;3. Check the input cards: the level bars must move when there is sound.&lt;br&gt;4. To finish, press &lt;b&gt;■ Stop&lt;/b&gt;.&lt;br&gt;The measurement also starts by itself when the application starts (after the first setup).&lt;br&gt;&lt;br&gt;&lt;b&gt;What stopping does&lt;/b&gt;&lt;br&gt;• The signal generator stops (it fades out) and the interface is released for other programs.&lt;br&gt;• Averages in the spectrum and the transfer function are cleared, and so is the spectrogram.&lt;br&gt;• The delay of the transfer function is found again at the next start.&lt;br&gt;• Sound level: Leq since the start, maximum, minimum, peak and the level history start again from zero.&lt;br&gt;• What is kept: your settings, the meters you added, and the traces you captured.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Pressing &lt;b&gt;■ Stop&lt;/b&gt; in the middle of a long Leq measurement: the result is lost. Write the value down first.&lt;br&gt;• The generator is always stopped after a new start. Press &lt;b&gt;▶ Generate&lt;/b&gt; again if you need it.&lt;br&gt;• If the interface cannot be opened, a message with an &lt;b&gt;I/O setup…&lt;/b&gt; button appears. Check the cable and that no other program uses the interface.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;アプリ全体のスイッチです。&lt;b&gt;▶ 測定&lt;/b&gt;を押すとオーディオインターフェースを開き、すべての測定を始めます。入力のレベルのバー、スペクトラム、トランスファー（周波数特性）、音圧レベルのメーターは、測定中だけ動きます。測定中は、ボタンが&lt;b&gt;■ 停止&lt;/b&gt;に変わります。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. オーディオインターフェースと測定マイクをつなぎます。&lt;br&gt;2. &lt;b&gt;▶ 測定&lt;/b&gt;を押します。上部のバーに、使用中のデバイス・サンプリング周波数・バッファーサイズが表示されます。&lt;br&gt;3. 入力カードを見ます。音があるとき、レベルのバーが動けば正常です。&lt;br&gt;4. 終わるときは&lt;b&gt;■ 停止&lt;/b&gt;を押します。&lt;br&gt;最初の設定が済んでいれば、アプリを起動したときにも自動で測定が始まります。&lt;br&gt;&lt;br&gt;&lt;b&gt;停止すると&lt;/b&gt;&lt;br&gt;・シグナルジェネレーターが止まり（フェードアウトします）、オーディオインターフェースをほかのソフトで使えるようになります。&lt;br&gt;・スペクトラムとトランスファーのアベレージがクリアされます。スペクトログラムもクリアされます。&lt;br&gt;・トランスファーのディレイは、次の開始時にもう一度測定します。&lt;br&gt;・SPL：測定開始からの Leq、最大、最小、ピーク、レベルの履歴がリセットされます。&lt;br&gt;・残るもの：設定、追加したメーター、取り込んだトレース。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・長い Leq の測定の途中で&lt;b&gt;■ 停止&lt;/b&gt;を押す：結果が消えます。先に値を書き留めてください。&lt;br&gt;・測定を始め直すと、シグナルジェネレーターは必ず止まった状態になります。必要なら、もう一度&lt;b&gt;▶ 出力&lt;/b&gt;を押します。&lt;br&gt;・オーディオインターフェースを開けないときは、&lt;b&gt;I/Oセットアップ…&lt;/b&gt;ボタン付きのメッセージが出ます。ケーブルと、ほかのソフトが使っていないかを確かめます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="812" />
        <source>Full screen</source>
        <translation>全画面</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="824" />
        <source>I/O setup</source>
        <translation>I/Oセットアップ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="825" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Opens the settings of the audio interface: which device is used, and what is connected to each input and output. Most problems with "no sound" are solved here.&lt;br&gt;&lt;br&gt;&lt;b&gt;What is inside&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Audio interface&lt;/b&gt;: the audio system of the computer, the &lt;b&gt;Input device&lt;/b&gt; and the &lt;b&gt;Output device&lt;/b&gt; (or &lt;b&gt;(No output)&lt;/b&gt;), the &lt;b&gt;Sample rate&lt;/b&gt; (48 kHz is the usual choice) and the &lt;b&gt;Buffer size&lt;/b&gt;.&lt;br&gt;• &lt;b&gt;Inputs&lt;/b&gt;: for each input a &lt;b&gt;Name&lt;/b&gt; (e.g. "Mic FOH"), its &lt;b&gt;Use&lt;/b&gt; (&lt;b&gt;Measurement mic&lt;/b&gt;, &lt;b&gt;Reference signal&lt;/b&gt; or &lt;b&gt;Not used&lt;/b&gt;) and the &lt;b&gt;Microphone&lt;/b&gt; connected to it (from the measurement mic settings).&lt;br&gt;• &lt;b&gt;Outputs&lt;/b&gt;: a name for each output (e.g. "To mixer ch 1"). The names appear in &lt;b&gt;Output to&lt;/b&gt; of the signal generator.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to open it&lt;/b&gt;&lt;br&gt;• The first time, or when you connect a different interface.&lt;br&gt;• When you move a cable to another input, or add a second mic.&lt;br&gt;• When a message says the interface was not found, or that dropouts happened (choose a larger buffer, e.g. 1024 samples).&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Pressing &lt;b&gt;OK&lt;/b&gt; saves everything and restarts the measurement, so averages and Leq start again and the generator stops.&lt;br&gt;• Set inputs that are not connected to &lt;b&gt;Not used&lt;/b&gt;: they then do not appear in the graphs.&lt;br&gt;• For a transfer function you need one input set to &lt;b&gt;Reference signal&lt;/b&gt; and at least one to &lt;b&gt;Measurement mic&lt;/b&gt;, on the same interface.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;オーディオインターフェースの設定を開きます。どのデバイスを使うか、各入力・各出力に何がつながっているかを決めます。「音が来ない」という問題の多くは、ここで解決します。&lt;br&gt;&lt;br&gt;&lt;b&gt;中にあるもの&lt;/b&gt;&lt;br&gt;・&lt;b&gt;オーディオインターフェース&lt;/b&gt;：パソコンの&lt;b&gt;オーディオドライバー&lt;/b&gt;、&lt;b&gt;入力デバイス&lt;/b&gt;、&lt;b&gt;出力デバイス&lt;/b&gt;（または&lt;b&gt;（出力なし）&lt;/b&gt;）、&lt;b&gt;サンプリング周波数&lt;/b&gt;（通常は 48 kHz）、&lt;b&gt;バッファーサイズ&lt;/b&gt;。&lt;br&gt;・&lt;b&gt;入力&lt;/b&gt;：入力ごとに&lt;b&gt;名前&lt;/b&gt;（例：「FOH マイク」）、&lt;b&gt;用途&lt;/b&gt;（&lt;b&gt;測定マイク&lt;/b&gt;・&lt;b&gt;リファレンス&lt;/b&gt;（基準信号）・&lt;b&gt;未使用&lt;/b&gt;）、つないでいる&lt;b&gt;マイク&lt;/b&gt;（測定マイク設定で登録したもの）を決めます。&lt;br&gt;・&lt;b&gt;出力&lt;/b&gt;：出力ごとの名前（例：「ミキサー 1ch へ」）。この名前が、シグナルジェネレーターの&lt;b&gt;出力先&lt;/b&gt;に出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;開くとき&lt;/b&gt;&lt;br&gt;・はじめて使うとき、別のオーディオインターフェースをつないだとき。&lt;br&gt;・ケーブルを別の入力に差し替えたとき、2 本目のマイクを足したとき。&lt;br&gt;・「オーディオインターフェースが見つかりません」や「音切れ」のメッセージが出たとき（音切れには、バッファーサイズを大きく、たとえば 1024 サンプルにします）。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・&lt;b&gt;OK&lt;/b&gt;を押すとすべて保存し、測定を始め直します。アベレージや Leq はリセットされ、シグナルジェネレーターは止まります。&lt;br&gt;・つないでいない入力は&lt;b&gt;未使用&lt;/b&gt;にします。グラフに出なくなり、見やすくなります。&lt;br&gt;・トランスファー（周波数特性）には、同じオーディオインターフェースの入力のうち、1 つを&lt;b&gt;リファレンス&lt;/b&gt;、1 つ以上を&lt;b&gt;測定マイク&lt;/b&gt;にする必要があります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="844" />
        <source>Show (input)</source>
        <translation>表示（入力）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="863" />
        <source>▶ Generate / ■ Stop</source>
        <translation>▶ 出力／■ 停止</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="864" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Starts and stops the test signal of the signal generator. The signal goes to the outputs chosen in &lt;b&gt;Output to&lt;/b&gt;, with the chosen &lt;b&gt;Signal&lt;/b&gt; and &lt;b&gt;Output level&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Built-in safety&lt;/b&gt;&lt;br&gt;• The sound never starts suddenly: after &lt;b&gt;▶ Generate&lt;/b&gt; it rises smoothly from silence, about 40 dB per second, so it takes one to two seconds to reach the set level.&lt;br&gt;• &lt;b&gt;■ Stop&lt;/b&gt; fades out quickly (well under a second), without a click.&lt;br&gt;• Changes of the output level are also smoothed.&lt;br&gt;• After starting the application, after &lt;b&gt;■ Stop&lt;/b&gt; of the measurement and after closing &lt;b&gt;I/O setup&lt;/b&gt;, the generator is always stopped.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Turn the amplifier or the mixer channel down.&lt;br&gt;2. Check &lt;b&gt;Output to&lt;/b&gt; and the &lt;b&gt;Output level&lt;/b&gt; (starts at −40 dBFS).&lt;br&gt;3. Press &lt;b&gt;▶ Generate&lt;/b&gt; and listen.&lt;br&gt;4. Raise the system volume slowly until the sound is clearly above the room noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;Cautions&lt;/b&gt;&lt;br&gt;• The button works only while measuring and when an output device is chosen in &lt;b&gt;I/O setup&lt;/b&gt;.&lt;br&gt;• Warn people in the room before you start: noise at high level is unpleasant and can damage hearing.&lt;br&gt;• If something sounds wrong (distortion, crackling), press &lt;b&gt;■ Stop&lt;/b&gt; at once.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;シグナルジェネレーターのテスト信号の出力を開始・停止するボタンです。信号は&lt;b&gt;出力先&lt;/b&gt;で選んだ出力から、選んだ&lt;b&gt;信号&lt;/b&gt;と&lt;b&gt;出力レベル&lt;/b&gt;で出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;安全のしくみ&lt;/b&gt;&lt;br&gt;・音がいきなり出ることはありません。&lt;b&gt;▶ 出力&lt;/b&gt;を押すと、無音から 1 秒に約 40 dB の速さでフェードインし、1〜2 秒で設定したレベルになります。&lt;br&gt;・&lt;b&gt;■ 停止&lt;/b&gt;を押すと、すばやく（1 秒以内に）フェードアウトします。「プツッ」という音は出ません。&lt;br&gt;・出力レベルを動かしたときも、なめらかに変わります。&lt;br&gt;・アプリの起動後、測定の&lt;b&gt;■ 停止&lt;/b&gt;のあと、&lt;b&gt;I/Oセットアップ&lt;/b&gt;を閉じたあとは、必ず止まった状態になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. アンプのボリュームやミキサーのフェーダーを下げておきます。&lt;br&gt;2. &lt;b&gt;出力先&lt;/b&gt;と&lt;b&gt;出力レベル&lt;/b&gt;（−40 dBFS から始まります）を確かめます。&lt;br&gt;3. &lt;b&gt;▶ 出力&lt;/b&gt;を押し、音を聞きます。&lt;br&gt;4. 暗騒音よりはっきり大きくなるまで、システムのレベルを少しずつ上げます。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;・このボタンは、測定中で、&lt;b&gt;I/Oセットアップ&lt;/b&gt;で出力デバイスを選んでいるときだけ使えます。&lt;br&gt;・始める前に、周囲の人に声をかけます。大きなノイズは不快で、耳を傷めることもあります。&lt;br&gt;・ひずみやバリバリという音など、おかしな音がしたら、すぐに&lt;b&gt;■ 停止&lt;/b&gt;を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="881" />
        <source>Frequency (sine wave)</source>
        <translation>周波数（サイン波）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="882" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The pitch of the sine wave, in Hz. It appears only when &lt;b&gt;Sine wave&lt;/b&gt; is chosen. Range: 10 Hz to 20,000 Hz; the start value is 1000 Hz (1 kHz). The tone changes at once when you change the number.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to change it&lt;/b&gt;&lt;br&gt;• Type a number and press Enter.&lt;br&gt;• Use the arrow buttons or the arrow keys; hold them down and the steps get faster.&lt;br&gt;• Turn the mouse wheel over the field for slow, smooth sweeps.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical values&lt;/b&gt;&lt;br&gt;• &lt;b&gt;1 kHz&lt;/b&gt;: the standard reference tone for level and gain checks.&lt;br&gt;• &lt;b&gt;40–100 Hz&lt;/b&gt;: subwoofer and bass checks.&lt;br&gt;• &lt;b&gt;Sweeping by hand&lt;/b&gt; from about 30 Hz up to a few hundred Hz: finds rattling panels, loose screws, buzzing ceiling tiles and doors.&lt;br&gt;• &lt;b&gt;About 100 Hz / 1 kHz / 8 kHz&lt;/b&gt;: one each for the woofer, the midrange and the tweeter, to check that each driver plays.&lt;br&gt;&lt;br&gt;&lt;b&gt;Cautions&lt;/b&gt;&lt;br&gt;• Very low tones (below about 30 Hz) can make large cone movements with little audible sound: keep the level low.&lt;br&gt;• High tones (above 2 kHz) are tiring and can damage tweeters at high level.&lt;br&gt;• A tone is more annoying than noise for people nearby; keep tests short.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;サイン波の周波数です（Hz）。&lt;b&gt;サイン波&lt;/b&gt;を選んだときだけ表示されます。範囲は 10〜20,000 Hz、最初の値は 1000 Hz（1 kHz）です。数字を変えると、音もすぐに変わります。&lt;br&gt;&lt;br&gt;&lt;b&gt;変え方&lt;/b&gt;&lt;br&gt;・数字を入力して Enter キーを押します。&lt;br&gt;・矢印ボタンや矢印キーで上げ下げします。押し続けると、変わる幅が大きくなります。&lt;br&gt;・欄の上でマウスホイールを回すと、ゆっくりなめらかに動かせます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よく使う値&lt;/b&gt;&lt;br&gt;・&lt;b&gt;1 kHz&lt;/b&gt;：レベルやゲインの確認に使う、標準の基準音です。&lt;br&gt;・&lt;b&gt;40〜100 Hz&lt;/b&gt;：サブウーファーや低音の確認。&lt;br&gt;・&lt;b&gt;手でゆっくり動かす&lt;/b&gt;（約 30 Hz から数百 Hz まで）：ビビる板、ゆるんだねじ、天井の板やドアのビビり音を探します。&lt;br&gt;・&lt;b&gt;約 100 Hz／1 kHz／8 kHz&lt;/b&gt;：ウーファー・ミッドレンジ・ツイーターをそれぞれ鳴らして、各ユニットが鳴るか確かめます。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;・とても低い音（約 30 Hz 以下）は、耳にはあまり聞こえなくても、コーンが大きく動きます。レベルは小さめにします。&lt;br&gt;・高い音（2 kHz 以上）は耳が疲れ、大きなレベルではツイーターを傷めることがあります。&lt;br&gt;・純音はノイズより周りの人に不快です。試験は短く済ませます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="897" />
        <source>Output to</source>
        <translation>出力先</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="898" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The outputs the signal goes to. The button shows the outputs chosen now; click it for a list of all outputs of the audio interface and tick the ones to use. The others stay silent. You can choose one, several or all of them.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Click the button and tick or untick an output in the list (OUT1, OUT2…), also while the generator is running. The button shows the numbers of the outputs in use, for example &lt;b&gt;1/2&lt;/b&gt;.&lt;br&gt;• The names come from &lt;b&gt;Outputs&lt;/b&gt; in &lt;b&gt;I/O setup&lt;/b&gt; (e.g. "To mixer ch 1"). Without a name, they are called &lt;b&gt;Out 1&lt;/b&gt;, &lt;b&gt;Out 2&lt;/b&gt; and so on.&lt;br&gt;• The first time, outputs 1 and 2 are on. Your choice is remembered for each interface.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical setups&lt;/b&gt;&lt;br&gt;• One output to the mixer (or the processor) to drive the system, and the same output wired back to the input set to &lt;b&gt;Reference signal&lt;/b&gt;.&lt;br&gt;• To test one loudspeaker at a time, light only the output that feeds it.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• The button shows &lt;b&gt;No output chosen&lt;/b&gt;: nothing comes out, even after &lt;b&gt;▶ Generate&lt;/b&gt;.&lt;br&gt;• If it shows &lt;b&gt;No output&lt;/b&gt;, no output device is chosen in &lt;b&gt;I/O setup&lt;/b&gt;.&lt;br&gt;• An output that goes directly to a power amplifier: start with the amplifier turned down.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;信号を送る出力です。ボタンには今選んでいる出力が表示されます。クリックするとオーディオインターフェースの出力の一覧が出るので、使う出力にチェックを付けます。ほかの出力は無音のままです。1 つでも、いくつでも、全部でも選べます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・ボタンをクリックし、一覧（OUT1、OUT2…）で出力のチェックを付け外しします。信号を出している最中でも変えられます。ボタンには使っている出力の番号が「&lt;b&gt;1/2&lt;/b&gt;」のように出ます。&lt;br&gt;・名前は&lt;b&gt;I/Oセットアップ&lt;/b&gt;の&lt;b&gt;出力&lt;/b&gt;で付けたものです（例：「ミキサー 1ch へ」）。名前がないときは&lt;b&gt;出力 1&lt;/b&gt;、&lt;b&gt;出力 2&lt;/b&gt;…と表示されます。&lt;br&gt;・最初は出力 1 と 2 がオンです。選んだ状態は、オーディオインターフェースごとに覚えています。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある接続&lt;/b&gt;&lt;br&gt;・1 つの出力をミキサー（またはプロセッサー）に送ってシステムを鳴らし、同じ出力をケーブルで&lt;b&gt;リファレンス&lt;/b&gt;の入力にも戻します。&lt;br&gt;・スピーカーを 1 台ずつ試すときは、そのスピーカーにつながる出力だけを点灯させます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・ボタンが「出力が未選択」：&lt;b&gt;▶ 出力&lt;/b&gt;を押しても何も出ません。&lt;br&gt;・ボタンが「出力なし」：&lt;b&gt;I/Oセットアップ&lt;/b&gt;で出力デバイスが選ばれていません。&lt;br&gt;・パワーアンプに直接つながる出力：アンプのボリュームを下げてから始めます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="915" />
        <source>Restart average</source>
        <translation>アベレージをリセット</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="916" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Throws away the averaged results and starts collecting again from now. It acts on all inputs of the spectrum at once.&lt;br&gt;&lt;br&gt;&lt;b&gt;When it appears&lt;/b&gt;&lt;br&gt;Only with the averaging choices that keep collecting: &lt;b&gt;Last 8 frames&lt;/b&gt;, &lt;b&gt;Last 32 frames&lt;/b&gt; and &lt;b&gt;Until reset&lt;/b&gt;. With None, Fast, Normal and Slow, old results fade out by themselves, so the button is hidden.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to press it&lt;/b&gt;&lt;br&gt;• After you move the mic to another place.&lt;br&gt;• After you change the EQ, the level or the loudspeaker.&lt;br&gt;• Before a careful measurement with &lt;b&gt;Until reset&lt;/b&gt;, e.g. background noise: press it, wait quietly 10–30 s, then read.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistake&lt;/b&gt;&lt;br&gt;Forgetting to press it with &lt;b&gt;Until reset&lt;/b&gt;: the result then still contains sound from before the change, and the change seems smaller than it is.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;アベレージをクリアし、今から平均し直します。スペクトラムのすべての入力に、まとめて効きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;表示されるとき&lt;/b&gt;&lt;br&gt;フレーム数で平均する設定のときだけ表示されます：&lt;b&gt;直近 8 回&lt;/b&gt;、&lt;b&gt;直近 32 回&lt;/b&gt;、&lt;b&gt;リセットまで累積&lt;/b&gt;。なし・速い・標準・遅いでは、古い結果の影響は自然に小さくなっていくので、ボタンは出ません。&lt;br&gt;&lt;br&gt;&lt;b&gt;押すとき&lt;/b&gt;&lt;br&gt;・マイクを別の場所に動かしたあと。&lt;br&gt;・EQ、レベル、スピーカーを変えたあと。&lt;br&gt;・&lt;b&gt;リセットまで累積&lt;/b&gt;でじっくり測る前（例：暗騒音）：押してから 10〜30 秒静かに待ち、値を読みます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;&lt;b&gt;リセットまで累積&lt;/b&gt;で押し忘れる：変える前の音が結果に残り、変化が実際より小さく見えます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="928" />
        <source>Details</source>
        <translation>詳しい設定</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="929" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Opens a row of less-used settings under the everyday controls. It is closed at first so the screen stays simple. Whether it is open is remembered separately for each screen, also after restarting.&lt;br&gt;&lt;br&gt;&lt;b&gt;On the Spectrum screen&lt;/b&gt;&lt;br&gt;• &lt;b&gt;FFT size&lt;/b&gt;: fine frequency detail against speed.&lt;br&gt;• &lt;b&gt;Window&lt;/b&gt;: the window function of the analysis.&lt;br&gt;• &lt;b&gt;Weighting&lt;/b&gt;: A, C or none for the display.&lt;br&gt;• &lt;b&gt;Level range&lt;/b&gt;: how much of the vertical scale is shown.&lt;br&gt;• &lt;b&gt;Spectrogram input&lt;/b&gt;: which input the spectrogram shows.&lt;br&gt;&lt;br&gt;&lt;b&gt;On the Transfer function screen&lt;/b&gt;&lt;br&gt;• &lt;b&gt;FFT size&lt;/b&gt;.&lt;br&gt;• &lt;b&gt;Magnitude range&lt;/b&gt;: the height of the magnitude graph.&lt;br&gt;• &lt;b&gt;Graphs&lt;/b&gt;: show or hide &lt;b&gt;Phase&lt;/b&gt; and &lt;b&gt;Coherence&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Tip&lt;/b&gt;&lt;br&gt;The default values suit most work. Open the details when a "?" or a task tells you to change one of them, and close them again afterwards.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ふだんのボタンの下に、あまり使わない設定の列を開きます。画面をすっきりさせるため、最初は閉じています。開いているか閉じているかは画面ごとに覚えていて、アプリを終了しても残ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;スペクトラムの画面&lt;/b&gt;&lt;br&gt;・&lt;b&gt;FFT サイズ&lt;/b&gt;：周波数分解能と反応の速さのバランス。&lt;br&gt;・&lt;b&gt;窓関数&lt;/b&gt;：解析に使う窓関数。&lt;br&gt;・&lt;b&gt;重み付け&lt;/b&gt;：表示に A・C・Z（なし）のどれを使うか。&lt;br&gt;・&lt;b&gt;表示範囲&lt;/b&gt;：縦の目盛りをどこまで見せるか。&lt;br&gt;・&lt;b&gt;スペクトログラムの入力&lt;/b&gt;：スペクトログラムにどの入力を出すか。&lt;br&gt;&lt;br&gt;&lt;b&gt;トランスファー（周波数特性）の画面&lt;/b&gt;&lt;br&gt;・&lt;b&gt;FFT サイズ&lt;/b&gt;。&lt;br&gt;・&lt;b&gt;マグニチュードの表示範囲&lt;/b&gt;：マグニチュードのグラフの高さ。&lt;br&gt;・&lt;b&gt;グラフ&lt;/b&gt;：&lt;b&gt;位相&lt;/b&gt;と&lt;b&gt;コヒーレンス&lt;/b&gt;のグラフを出す・消す。&lt;br&gt;&lt;br&gt;&lt;b&gt;こつ&lt;/b&gt;&lt;br&gt;ふだんは最初の値で十分です。「？」の説明や作業の手順で変える必要があるときに開き、終わったら閉じておきます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="942" />
        <source>Spectrogram input</source>
        <translation>スペクトログラムの入力</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="943" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The spectrogram shows the history of one input only. Here you choose which one. The list contains all inputs in use, with the names from &lt;b&gt;I/O setup&lt;/b&gt;. The graph title shows the input, e.g. "Spectrogram: Mic 1".&lt;br&gt;&lt;br&gt;&lt;b&gt;How to choose&lt;/b&gt;&lt;br&gt;• Usually the measurement mic you are looking at. At first the first measurement mic is chosen.&lt;br&gt;• Choose the reference signal to check what is sent into the system, e.g. to see whether the feedback is already in the mixer signal.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• When you change the input, the spectrogram is cleared and starts again.&lt;br&gt;• The choice is remembered, also after restarting.&lt;br&gt;• The spectrogram itself is switched on and off with the &lt;b&gt;Spectrogram&lt;/b&gt; button.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;スペクトログラムは、1 つの入力の移り変わりだけを表示します。その入力をここで選びます。一覧には、使っているすべての入力が&lt;b&gt;I/Oセットアップ&lt;/b&gt;の名前で出ます。グラフの見出しにも、選んだ入力が出ます（例：「スペクトログラム：マイク 1」）。&lt;br&gt;&lt;br&gt;&lt;b&gt;選び方&lt;/b&gt;&lt;br&gt;・通常は、今見ている測定マイクを選びます。最初は 1 本目の測定マイクになっています。&lt;br&gt;・システムに送っている信号そのものを見たいときは、リファレンスを選びます（例：ハウリングが、すでにミキサーの信号に入っているかを確かめる）。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・入力を変えると、スペクトログラムは消えて、最初から描き直します。&lt;br&gt;・選んだ入力は覚えていて、アプリを終了しても残ります。&lt;br&gt;・スペクトログラムそのものは、&lt;b&gt;スペクトログラム&lt;/b&gt;ボタンで出す・消すを切り替えます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="954" />
        <source>Restart average (transfer function)</source>
        <translation>アベレージをリセット（トランスファー（周波数特性））</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="955" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Throws away the averaged transfer function and starts collecting again from now, for all measurement mics at once. The delay is kept.&lt;br&gt;&lt;br&gt;&lt;b&gt;When it appears&lt;/b&gt;&lt;br&gt;Only with &lt;b&gt;Last 8 frames&lt;/b&gt;, &lt;b&gt;Last 32 frames&lt;/b&gt; and &lt;b&gt;Until reset&lt;/b&gt;. With the other choices, old results fade out by themselves and the button is hidden.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to press it&lt;/b&gt;&lt;br&gt;• After moving the mic, or changing the EQ, a delay or the loudspeaker position.&lt;br&gt;• Before a careful measurement with &lt;b&gt;Until reset&lt;/b&gt;: press it, let the pink noise run 10–20 s, then press &lt;b&gt;＋ Capture&lt;/b&gt;.&lt;br&gt;The average also starts again by itself each time you switch to the transfer function screen.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistake&lt;/b&gt;&lt;br&gt;Capturing without restarting after a change: the trace is a mix of before and after.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;トランスファーのアベレージをクリアし、今から平均し直します。すべての測定マイクにまとめて効きます。ディレイの値はそのまま残ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;表示されるとき&lt;/b&gt;&lt;br&gt;&lt;b&gt;直近 8 回&lt;/b&gt;、&lt;b&gt;直近 32 回&lt;/b&gt;、&lt;b&gt;リセットまで累積&lt;/b&gt;のときだけ表示されます。ほかのアベレージ設定では、古い結果の影響は自然に小さくなっていくので、ボタンは出ません。&lt;br&gt;&lt;br&gt;&lt;b&gt;押すとき&lt;/b&gt;&lt;br&gt;・マイクを動かしたあと、EQ・ディレイ・スピーカーの位置を変えたあと。&lt;br&gt;・&lt;b&gt;リセットまで累積&lt;/b&gt;でじっくり測る前：押してからピンクノイズを 10〜20 秒流し、&lt;b&gt;＋ 取り込み&lt;/b&gt;を押します。&lt;br&gt;トランスファーの画面に切り替えたときも、アベレージは自動でリセットされます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;変えたあとにやり直さずに取り込む：変える前と後が混ざったトレースになります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="966" />
        <source>Auto (delay)</source>
        <translation>自動（ディレイ）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="967" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;When &lt;b&gt;Auto&lt;/b&gt; is lit (the default), the delay between the reference signal and each mic is checked about once a second and followed when it changes, for example when you move the mic or a loudspeaker. A new value is taken only when it is seen twice in a row, so single wrong readings are ignored.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to switch it off&lt;/b&gt;&lt;br&gt;• To keep one fixed delay while you compare several mic positions or loudspeakers, e.g. to see the arrival-time difference in the phase.&lt;br&gt;• In very reverberant rooms or with little signal, when the value jumps.&lt;br&gt;When it is off, the &lt;b&gt;Find delay&lt;/b&gt; button appears. Even then, the delay is found once at the start if it is not known yet.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• After a mic move, the new delay appears after about two seconds.&lt;br&gt;• The choice is remembered.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;&lt;b&gt;自動&lt;/b&gt;が点灯しているとき（最初の状態）は、リファレンスと各マイクの間のディレイを約 1 秒ごとに調べ、マイクやスピーカーを動かして変わったときに追従します。同じ新しい値が 2 回続いたときだけ切り替えるので、1 回だけの読み違いは無視されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;オフにするとき&lt;/b&gt;&lt;br&gt;・いくつかのマイク位置やスピーカーを比べるとき、ディレイを 1 つの値に固定したい場合（例：位相で到達時間の差を見る）。&lt;br&gt;・残響の多い空間や信号が小さいときに、値が飛ぶ場合。&lt;br&gt;オフにすると、&lt;b&gt;ディレイ測定&lt;/b&gt;ボタンが出ます。オフでも、ディレイがまだ分かっていないときは、始めに 1 回だけ自動で見つけます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・マイクを動かすと、約 2 秒で新しいディレイが表示されます。&lt;br&gt;・選んだ状態は覚えています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="979" />
        <source>Find delay</source>
        <translation>ディレイ測定</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="980" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Measures the delay between the reference signal and each measurement mic once, right now, and uses it. The button is shown only when &lt;b&gt;Auto&lt;/b&gt; is off.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Let pink noise play at a clear level for a few seconds.&lt;br&gt;2. Put the mic where you want it.&lt;br&gt;3. Press &lt;b&gt;Find delay&lt;/b&gt;. The value (in ms) appears next to &lt;b&gt;Delay&lt;/b&gt;; with several mics, one value per mic.&lt;br&gt;4. The delay now stays fixed until you press the button again.&lt;br&gt;&lt;br&gt;&lt;b&gt;If it says "not found"&lt;/b&gt;&lt;br&gt;The comparison found no clear arrival: the generator is off or too quiet, the reference input is not connected, or the room is very reverberant. Raise the level, check the cables, and press again. The previous value is kept meanwhile.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;リファレンスと各測定マイクの間のディレイを、今すぐ 1 回測って使います。このボタンは、&lt;b&gt;自動&lt;/b&gt;がオフのときだけ出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. ピンクノイズを、はっきり聞こえるレベルで数秒流します。&lt;br&gt;2. マイクを測りたい場所に置きます。&lt;br&gt;3. &lt;b&gt;ディレイ測定&lt;/b&gt;を押します。&lt;b&gt;ディレイ&lt;/b&gt;の横に値（ms）が出ます。マイクが複数あるときは、マイクごとに出ます。&lt;br&gt;4. もう一度押すまで、このディレイのまま固定されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;「見つかりません」と出たら&lt;/b&gt;&lt;br&gt;はっきりした直接音の到達が見つかりませんでした。シグナルジェネレーターが止まっている・小さすぎる、リファレンスの入力がつながっていない、または空間の残響がとても多い、のどれかです。レベルを上げ、ケーブルを確かめて、もう一度押します。それまでは前の値が使われます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="991" />
        <source>Magnitude range</source>
        <translation>マグニチュードの表示範囲</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="992" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The height of the magnitude graph: how many dB above and below 0 dB are shown. Choices: &lt;b&gt;±15 dB&lt;/b&gt;, &lt;b&gt;±30 dB&lt;/b&gt; (the default) and &lt;b&gt;±60 dB&lt;/b&gt;. Only the view changes; the measurement is the same.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;±15 dB&lt;/b&gt;: for fine EQ work; a 3 dB bump becomes easy to see.&lt;br&gt;• &lt;b&gt;±30 dB&lt;/b&gt;: the usual view for loudspeakers in a room.&lt;br&gt;• &lt;b&gt;±60 dB&lt;/b&gt;: when the curve is far from 0 dB, e.g. with a large gain difference between reference and mic, or to see deep dips and filter slopes.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;If the curve runs off the top or bottom, choose a larger range, or bring the levels closer (mic gain, output level). The choice is remembered.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マグニチュードのグラフの高さです。0 dB の上下に何 dB まで見せるかを選びます：&lt;b&gt;±15 dB&lt;/b&gt;、&lt;b&gt;±30 dB&lt;/b&gt;（最初の値）、&lt;b&gt;±60 dB&lt;/b&gt;。変わるのは見え方だけで、測定は同じです。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;±15 dB&lt;/b&gt;：細かい EQ の作業に。3 dB のふくらみもよく見えます。&lt;br&gt;・&lt;b&gt;±30 dB&lt;/b&gt;：会場でスピーカーを見るときの標準の表示です。&lt;br&gt;・&lt;b&gt;±60 dB&lt;/b&gt;：曲線が 0 dB から大きく離れているとき（リファレンスとマイクのゲインの差が大きいなど）や、深いへこみ・フィルターの傾きを見たいとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;曲線がグラフの上や下にはみ出すときは、範囲を広げるか、レベル（マイクのゲイン・出力レベル）を近づけます。選んだ値は覚えています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1002" />
        <source>Phase graph</source>
        <translation>位相のグラフ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1003" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Shows or hides the phase graph under the magnitude graph. It is shown at first.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to show it&lt;/b&gt;&lt;br&gt;• Aligning a subwoofer with the main loudspeakers: the phase of both should run together around the crossover.&lt;br&gt;• Checking polarity: a sudden 180° difference between two loudspeakers.&lt;br&gt;• Setting a delay: the phase gets flatter when the delay is right.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to hide it&lt;/b&gt;&lt;br&gt;For plain EQ work, magnitude and coherence are often enough. Hiding the phase gives the magnitude graph more room.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The choice is remembered. The frequency scale is always drawn under the lowest graph shown.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マグニチュードのグラフの下に、位相のグラフを出す・消すを切り替えます。最初は表示されています。&lt;br&gt;&lt;br&gt;&lt;b&gt;表示するとき&lt;/b&gt;&lt;br&gt;・サブウーファーとメインのスピーカーを合わせるとき：クロスオーバー付近で、2 つの位相がそろって動くようにします。&lt;br&gt;・極性を確かめるとき：2 台のスピーカーの間で 180° の差が急に出ていないか。&lt;br&gt;・ディレイを合わせるとき：ディレイが合うと、位相がフラットに近づきます。&lt;br&gt;&lt;br&gt;&lt;b&gt;消すとき&lt;/b&gt;&lt;br&gt;EQ だけの作業なら、マグニチュードとコヒーレンスで足りることが多いです。位相を消すと、マグニチュードのグラフを大きく使えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;選んだ状態は覚えています。周波数の目盛りは、いちばん下に表示されているグラフの下に出ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1013" />
        <source>Coherence graph</source>
        <translation>コヒーレンスのグラフ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1014" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Shows or hides the coherence graph at the bottom. It is shown at first. Coherence tells how far you can trust the result at each frequency: 100 % is fully reliable, low values mean noise, reverberation or missing signal.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why keep it on&lt;/b&gt;&lt;br&gt;• Before you change the EQ at a frequency, check that coherence is high there (roughly above 80 %). Do not correct dips where coherence is low: they are often reflections that EQ cannot fix.&lt;br&gt;• Low coherence everywhere: the generator is too quiet, the mic gain is too low, or the delay is wrong.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to hide it&lt;/b&gt;&lt;br&gt;Only when you need more room for the other graphs and you already know the measurement is good. The choice is remembered.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;いちばん下の、コヒーレンスのグラフを出す・消すを切り替えます。最初は表示されています。コヒーレンスは、周波数ごとに結果をどこまで信頼できるかを表します。100 % なら十分に信頼でき、低いときはノイズ・残響・信号不足が原因です。&lt;br&gt;&lt;br&gt;&lt;b&gt;表示しておく理由&lt;/b&gt;&lt;br&gt;・ある周波数の EQ を変える前に、そこでコヒーレンスが高い（目安 80 % 以上）ことを確かめます。コヒーレンスの低いへこみは直そうとしません。多くは反射によるもので、EQ では直りません。&lt;br&gt;・全体に低いとき：シグナルジェネレーターが小さい、マイクのゲインが低い、またはディレイが合っていません。&lt;br&gt;&lt;br&gt;&lt;b&gt;消すとき&lt;/b&gt;&lt;br&gt;ほかのグラフを大きく見たいときで、測定がうまくいっていると分かっている場合だけにします。選んだ状態は覚えています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1025" />
        <source>A stored trace</source>
        <translation>保存したトレース</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1067" />
        <source>Edit (meter)</source>
        <translation>編集（メーター）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1139" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The audio system is the way AudioProbe talks to the audio interface through the computer. The list shows only the systems that work on this computer, best choice first.&lt;br&gt;&lt;br&gt;&lt;b&gt;On Windows&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Manufacturer's driver (lowest latency)&lt;/b&gt;: the driver that came with the interface (install it from the manufacturer's web page). It is the most direct way: all inputs and outputs of the interface appear as one device on one clock, and nothing of Windows is in between. The driver decides the buffer size and often the sample rate; change them with &lt;b&gt;Driver settings…&lt;/b&gt;.&lt;br&gt;• &lt;b&gt;Windows audio, exclusive (device directly)&lt;/b&gt;: Windows' own way, with the device used directly: no Windows volume, sound effects or sample-rate conversion. Other programs cannot play or record on that device while AudioProbe measures.&lt;br&gt;• &lt;b&gt;Windows audio, shared&lt;/b&gt;: through the Windows mixer, as ordinary programs use it. Windows may change the level and the sample rate: use it only when the other two do not work.&lt;br&gt;• &lt;b&gt;DirectSound&lt;/b&gt;: an older Windows way, only for very old devices.&lt;br&gt;&lt;br&gt;&lt;b&gt;On Linux&lt;/b&gt;&lt;br&gt;&lt;b&gt;PipeWire / PulseAudio&lt;/b&gt; (usual), &lt;b&gt;JACK&lt;/b&gt; (the server decides the buffer size) and &lt;b&gt;ALSA&lt;/b&gt; (the device directly).&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to choose&lt;/b&gt;&lt;br&gt;• Usually keep the first one in the list. It is chosen for you at the start.&lt;br&gt;• If the interface has a manufacturer's driver, use it. If not, use the exclusive Windows audio.&lt;br&gt;• Change the audio system only when the interface does not appear in &lt;b&gt;Input device&lt;/b&gt;, or when it cannot be opened.&lt;br&gt;&lt;br&gt;&lt;b&gt;When you change it&lt;/b&gt;&lt;br&gt;The device lists are filled again, and the sample rate goes back to 48 kHz. Check the input and output devices once more.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common problems&lt;/b&gt;&lt;br&gt;• &lt;b&gt;No audio devices were found&lt;/b&gt;: the interface is not connected, or its driver is not installed.&lt;br&gt;• &lt;b&gt;This audio system is not available&lt;/b&gt;: the system is not running on this computer. Choose another one.&lt;br&gt;• With the manufacturer's driver and with JACK, use the same interface for input and output.&lt;br&gt;• Exclusive mode: "used by another program" means another program holds the device exclusively; close it. Exclusive mode can also be turned off for a device in the Windows sound settings (device properties → Advanced).</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;オーディオドライバー（ドライバーの種類）は、AudioProbe がオーディオインターフェースと信号をやり取りする方式です。この一覧には、このパソコンで使えるものだけが推奨順に出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;Windows では&lt;/b&gt;&lt;br&gt;・&lt;b&gt;メーカー製ドライバー（最も低レイテンシー）&lt;/b&gt;：オーディオインターフェースのメーカーが用意したドライバーです（メーカーの Web ページから入れます）。最も直接的な方式で、入力と出力がすべて 1 つのデバイス・1 つのクロックとして見え、Windows の処理は何も入りません。バッファーサイズと、多くの場合サンプリング周波数はドライバーが決めます。&lt;b&gt;ドライバーの設定…&lt;/b&gt;で変えます。&lt;br&gt;・&lt;b&gt;Windows オーディオ（排他モード・デバイスに直接）&lt;/b&gt;：Windows 標準の方式で、デバイスを AudioProbe が占有して直接使います。Windows の音量調整・音質補正・サンプリング周波数の変換は通りません。AudioProbe が測定している間、ほかのプログラムはそのデバイスで再生・録音できません。&lt;br&gt;・&lt;b&gt;Windows オーディオ（共有モード・Windows のミキサー経由）&lt;/b&gt;：一般的なアプリと同じく、Windows のミキサーを通ります。Windows がレベルやサンプリング周波数を変えることがあるので、ほかの 2 つが使えないときだけにします。&lt;br&gt;・&lt;b&gt;DirectSound&lt;/b&gt;：旧来の Windows の方式です。とても古いデバイスのときだけ使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;Linux では&lt;/b&gt;&lt;br&gt;&lt;b&gt;PipeWire / PulseAudio&lt;/b&gt;（通常）、&lt;b&gt;JACK&lt;/b&gt;（バッファーサイズはサーバーが決める）、&lt;b&gt;ALSA&lt;/b&gt;（デバイスに直接）です。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・通常は一覧のいちばん上のままにします。最初からそれが選ばれています。&lt;br&gt;・オーディオインターフェースにメーカーのドライバーがあれば、それを使います。なければ Windows オーディオ（排他モード）にします。&lt;br&gt;・オーディオインターフェースが&lt;b&gt;入力デバイス&lt;/b&gt;に出てこないときや、開けないときだけ、オーディオドライバーを変えてみます。&lt;br&gt;&lt;br&gt;&lt;b&gt;変えたときは&lt;/b&gt;&lt;br&gt;デバイスの一覧が作り直され、サンプリング周波数は 48 kHz に戻ります。入力デバイスと出力デバイスを、もう一度確かめてください。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・「オーディオデバイスが見つかりません」：オーディオインターフェースがつながっていないか、ドライバーが入っていません。&lt;br&gt;・「このオーディオドライバーは使用できません」：そのドライバーがこのパソコンで動作していません。別のオーディオドライバーを選びます。&lt;br&gt;・メーカーのドライバーと JACK では、入力と出力に同じオーディオインターフェースを選びます。&lt;br&gt;・排他モードで「ほかのプログラムが使っています」と出たら、そのデバイスを排他モードで使っているほかのプログラムを閉じます。Windows のサウンドの設定（機器のプロパティ → 詳細）の「アプリケーションによりこのデバイスを排他的に制御できるようにする」がオフになっていると、排他モードは使えません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1167" />
        <source>Driver settings</source>
        <translation>ドライバーの設定</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1184" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The audio interface that the measurement mic (and the reference signal) is connected to. Each entry shows the name and the number of inputs, e.g. "… (8 inputs)". Only devices with inputs are listed.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to choose&lt;/b&gt;&lt;br&gt;• Choose your audio interface, not the built-in microphone of the computer.&lt;br&gt;• If the list has several entries for one interface, choose the one with the number of inputs you expect.&lt;br&gt;• After choosing, the &lt;b&gt;Inputs&lt;/b&gt; table below shows one row per input. Names and uses are remembered separately for each device.&lt;br&gt;&lt;br&gt;&lt;b&gt;Messages&lt;/b&gt;&lt;br&gt;• &lt;b&gt;(not found)&lt;/b&gt; after the name: the saved device is not connected now. Connect it, or choose another one.&lt;br&gt;• If the interface is missing: check the cable and power, then reopen &lt;b&gt;I/O setup&lt;/b&gt;. If it still does not appear, try another &lt;b&gt;Audio system&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Caution&lt;/b&gt;&lt;br&gt;• For the transfer function, the measurement mic and the reference signal must come into the same input device.&lt;br&gt;• The input and the output must be the same device (or choose &lt;b&gt;(No output)&lt;/b&gt;). Two different devices run on different word clocks: the test signal and the recording drift apart, and the results become wrong. AudioProbe does not accept two different devices: a message appears and &lt;b&gt;OK&lt;/b&gt; stays unavailable.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;測定マイク（とリファレンス）を接続しているオーディオインターフェースです。各行に、名前と入力の数が出ます（例：「…（入力 8）」）。入力のあるデバイスだけが並びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;選び方&lt;/b&gt;&lt;br&gt;・パソコン内蔵のマイクではなく、使うオーディオインターフェースを選びます。&lt;br&gt;・1 台のデバイスが複数の行に出るときは、入力の数が思ったとおりの行を選びます。&lt;br&gt;・選ぶと、下の&lt;b&gt;入力&lt;/b&gt;の表に、入力ごとの行が出ます。名前と用途は、デバイスごとに保存されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;表示の意味&lt;/b&gt;&lt;br&gt;・名前の後ろに&lt;b&gt;（見つかりません）&lt;/b&gt;：保存してあるデバイスが、今は接続されていません。接続するか、別のデバイスを選びます。&lt;br&gt;・デバイスが表示されないとき：ケーブルと電源を確かめ、&lt;b&gt;I/Oセットアップ&lt;/b&gt;を開き直します。それでも出ないときは、別の&lt;b&gt;オーディオドライバー&lt;/b&gt;を試します。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;・トランスファー（周波数特性）では、測定マイクとリファレンスを同じ入力デバイスに入れます。&lt;br&gt;・入力と出力は同じデバイスにします（または&lt;b&gt;（出力なし）&lt;/b&gt;を選びます）。別々のデバイスはワードクロックが異なり、テスト信号と録音が少しずつずれて、結果が正しくなくなります。AudioProbe は別々のデバイスを受け付けません。注意が出て、&lt;b&gt;OK&lt;/b&gt; を押せなくなります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1202" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The device that plays the test signals of the &lt;b&gt;signal generator&lt;/b&gt; (pink noise, sine and so on). Each entry shows the name and the number of outputs.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to choose&lt;/b&gt;&lt;br&gt;• Choose the same audio interface as the input device. A different device is not accepted: two devices run on different word clocks, and the measurement would drift. For the transfer function, the reference signal is easiest to take from one of its outputs.&lt;br&gt;• &lt;b&gt;(No output)&lt;/b&gt;: nothing is played. Choose it when you only listen (spectrum of music, sound level) or when another device makes the test signal. The generator cannot be used then.&lt;br&gt;• After choosing, the &lt;b&gt;Outputs&lt;/b&gt; table shows one row per output.&lt;br&gt;&lt;br&gt;&lt;b&gt;Cautions&lt;/b&gt;&lt;br&gt;• &lt;b&gt;(not found)&lt;/b&gt; after the name: the saved device is not connected now.&lt;br&gt;• Before you press &lt;b&gt;▶ Generate&lt;/b&gt;, check where this output goes. Turn the amplifier or mixer down first; a test signal can be very loud.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;&lt;b&gt;シグナルジェネレーター&lt;/b&gt;のテスト信号（ピンクノイズ・サイン波など）を出力するデバイスです。各行に、名前と出力の数が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;選び方&lt;/b&gt;&lt;br&gt;・入力デバイスと同じオーディオインターフェースを選びます。別のデバイスは選べません（ワードクロックが異なり、測定がずれるため）。トランスファー（周波数特性）のリファレンスも、その出力から取るのが簡単です。&lt;br&gt;・&lt;b&gt;（出力なし）&lt;/b&gt;：何も出しません。音楽のスペクトラムや音圧レベルを見るだけのときや、ほかの機材でテスト信号を出すときに選びます。このときシグナルジェネレーターは使えません。&lt;br&gt;・選ぶと、下の&lt;b&gt;出力&lt;/b&gt;の表に、出力ごとの行が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;・名前の後ろに&lt;b&gt;（見つかりません）&lt;/b&gt;：保存してあるデバイスが、今は接続されていません。&lt;br&gt;・&lt;b&gt;▶ 出力&lt;/b&gt;を押す前に、この出力がどこにつながっているか確かめます。先にアンプのボリュームやミキサーのフェーダーを下げておきます。テスト信号はとても大きな音になることがあります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1231" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How many samples are handed over between the interface and AudioProbe at a time. A larger buffer gives the computer more time, so the sound is not interrupted; a smaller one reacts faster. The waiting time is buffer ÷ sample rate: 512 samples at 48 kHz ≈ 10.7 ms.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;512 samples&lt;/b&gt; (the default) suits most computers.&lt;br&gt;• For measuring, a small delay does not matter: the transfer function finds the delay by itself. Safe is better than fast.&lt;br&gt;• Choose 1024 or 2048 on a slow or busy computer.&lt;br&gt;• 64–128 only when the computer is fast and nothing else is running.&lt;br&gt;&lt;br&gt;&lt;b&gt;Dropouts&lt;/b&gt;&lt;br&gt;If the buffer is too small, parts of the sound are lost. A message appears: &lt;b&gt;Audio dropouts happened. If this repeats, choose a larger buffer size in I/O setup.&lt;/b&gt; Lost sound makes spectra and transfer functions wrong, so make the buffer larger, then measure again.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;With the manufacturer's driver and with JACK, the driver or server sets the buffer size, and this list is greyed out. Change it with &lt;b&gt;Driver settings…&lt;/b&gt; (or in the JACK server). The size in use is shown at the top of the main window.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;オーディオインターフェースと AudioProbe の間で、一度に受け渡すサンプル数です。大きいほどパソコンの処理に余裕ができて音切れしにくく、小さいほどレイテンシーが短くなります。レイテンシーは「バッファーサイズ ÷ サンプリング周波数」で、48 kHz で 512 サンプルなら約 10.7 ms です。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;512 サンプル&lt;/b&gt;（初期値）で、たいていのパソコンに合います。&lt;br&gt;・測定では、多少のレイテンシーは問題になりません（トランスファー（周波数特性）はディレイを自動で検出します）。レイテンシーより安定性を優先します。&lt;br&gt;・遅いパソコンや、ほかの作業をしているときは 1024 か 2048 にします。&lt;br&gt;・64〜128 は、速いパソコンでほかに何も動かしていないときだけにします。&lt;br&gt;&lt;br&gt;&lt;b&gt;音切れ&lt;/b&gt;&lt;br&gt;バッファーサイズが小さすぎると、音の一部が欠けます（音切れ）。そのときは「&lt;b&gt;音切れ（ドロップアウト）が発生しました。繰り返す場合は、I/Oセットアップでバッファーサイズを大きくしてください。&lt;/b&gt;」と出ます。音切れがあるとスペクトラムやトランスファーが正しく出ないので、バッファーサイズを大きくしてから測り直します。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;メーカーのドライバーと JACK では、ドライバーやサーバーがバッファーサイズを決めるため、この一覧はグレー表示になり、選べません。&lt;b&gt;ドライバーの設定…&lt;/b&gt;（JACK ではサーバーの設定）で変えます。使っている値は、メイン画面の上に出ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1302" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A guide in seven short steps, from the cables to the first measurement: language, what you need, the audio interface, the connections (with a drawing), checking the signals, the microphone's calibration, and the next steps.&lt;br&gt;&lt;br&gt;&lt;b&gt;Later&lt;/b&gt;&lt;br&gt;• The language can be changed at any time in &lt;b&gt;Settings → Language&lt;/b&gt;.&lt;br&gt;• The wizard can be run again from &lt;b&gt;Settings → Setup wizard…&lt;/b&gt;, for example with another interface.&lt;br&gt;• &lt;b&gt;Cancel&lt;/b&gt; changes nothing.&lt;br&gt;&lt;br&gt;&lt;b&gt;A guide&lt;/b&gt;&lt;br&gt;The wizard shows how to connect and check everything. The same settings can be made directly in &lt;b&gt;I/O setup&lt;/b&gt;; at the end of the wizard you choose whether its connections are used.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ケーブルの接続から最初の測定までを、7 つの短い手順で案内する使い方のガイドです。言語、用意するもの、オーディオインターフェース、接続（図つき）、信号の確認、マイクの校正、このあとの手順です。&lt;br&gt;&lt;br&gt;&lt;b&gt;あとから&lt;/b&gt;&lt;br&gt;・言語は、いつでも&lt;b&gt;設定 → 言語 / Language&lt;/b&gt;で変えられます。&lt;br&gt;・ほかのオーディオインターフェースを使うときなどは、&lt;b&gt;設定 → セットアップウィザード…&lt;/b&gt;からやり直せます。&lt;br&gt;・&lt;b&gt;キャンセル&lt;/b&gt;を押すと何も変わりません。&lt;br&gt;&lt;br&gt;&lt;b&gt;案内として&lt;/b&gt;&lt;br&gt;ウィザードは、つなぎ方と確認のしかたを示します。同じ設定は&lt;b&gt;I/Oセットアップ&lt;/b&gt;で直接行えます。ウィザードの最後に、示した接続を使うかどうかを選びます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1312" />
        <source>Audio interface</source>
        <translation>オーディオインターフェース</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1322" />
        <source>Measurement mic input</source>
        <translation>測定マイクの入力</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1323" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The input of the interface the measurement microphone is plugged into (the number printed next to the socket, for example IN 1).&lt;br&gt;&lt;br&gt;&lt;b&gt;On the interface&lt;/b&gt;&lt;br&gt;• Switch on &lt;b&gt;+48V&lt;/b&gt; (phantom power) for this input: most measurement microphones need it.&lt;br&gt;• Set the input to &lt;b&gt;mic&lt;/b&gt; (not line, not instrument/Hi-Z).&lt;br&gt;• The gain is set in the next step, while you watch the meter.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;測定マイクを差すインターフェースの入力です（端子の横に書かれた番号、例：IN 1）。&lt;br&gt;&lt;br&gt;&lt;b&gt;インターフェースで&lt;/b&gt;&lt;br&gt;・この入力の &lt;b&gt;+48V&lt;/b&gt;（ファンタム電源）をオンにします。測定マイクの多くに必要です。&lt;br&gt;・入力の切り替えは&lt;b&gt;マイク&lt;/b&gt;にします（ライン、インストゥルメント／Hi-Z ではなく）。&lt;br&gt;・ゲインは次の手順で、メーターを見ながら合わせます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1370" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Removes the selected microphone from the list, after asking once. Its file in the application's data folder is deleted. A new microphone that was never saved is simply dropped.&lt;br&gt;&lt;br&gt;&lt;b&gt;Before you delete&lt;/b&gt;&lt;br&gt;• It cannot be undone. If you may need it again, &lt;b&gt;Export…&lt;/b&gt; it first.&lt;br&gt;• Inputs in &lt;b&gt;I/O setup&lt;/b&gt; that used this microphone will have no microphone, and their &lt;b&gt;SPL calibration&lt;/b&gt; made with it is removed too (the question says how many inputs use it). Choose another microphone there, and calibrate again.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to delete&lt;/b&gt;&lt;br&gt;• A microphone you no longer have, or a duplicate made by importing twice.&lt;br&gt;• Do not delete a microphone only to calibrate it again: open it, read the new calibration file, and save. The old values are replaced.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;選んでいるマイクを、1 度確認してから一覧から消します。アプリのデータフォルダーにあるそのマイクのファイルも消えます。まだ保存していない新しいマイクは、そのまま取り消されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;消す前に&lt;/b&gt;&lt;br&gt;・元に戻せません。また使うかもしれないときは、先に&lt;b&gt;書き出し…&lt;/b&gt;でバックアップを残します。&lt;br&gt;・&lt;b&gt;I/Oセットアップ&lt;/b&gt;でこのマイクを選んでいた入力は「マイクなし」になり、そのマイクでした&lt;b&gt;音圧基準の校正&lt;/b&gt;も消えます（確認の画面に、使っている入力の数が出ます）。そこで別のマイクを選び、校正し直します。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに消す？&lt;/b&gt;&lt;br&gt;・もう持っていないマイクや、2 回読み込んでできた重複を消すとき。&lt;br&gt;・校正し直すために消す必要はありません。マイクを選んで新しい校正ファイルを読み込み、保存すれば、古い値は置き換わります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1525" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Reads the maker's calibration file of this microphone: a text file with a frequency and a dB value on each line (sometimes also phase). Accepted: .txt, .cal, .frd, .csv, .mic, or any text file. Header and comment lines are skipped; a sensitivity written in the header (mV/Pa or dBV) is read too.&lt;br&gt;&lt;br&gt;&lt;b&gt;Where to get it&lt;/b&gt;&lt;br&gt;• Many makers publish the file on their website: enter the &lt;b&gt;serial number&lt;/b&gt; of your microphone on the support or download page, and download the file. Some send it with the microphone (paper, USB stick or e-mail).&lt;br&gt;• Several files may be offered: &lt;b&gt;0°&lt;/b&gt; (microphone pointing at the loudspeaker) and &lt;b&gt;90°&lt;/b&gt; (pointing up). Choose the one for the way you will point the microphone.&lt;br&gt;• If the maker offers only one curve for the model (not for your serial number), read it all the same and set &lt;b&gt;How it was made&lt;/b&gt; to "Typical response (guide)".&lt;br&gt;• No file at all: use &lt;b&gt;Trace the data sheet graph / edit&lt;/b&gt;, or &lt;b&gt;Comparison and relative calibration&lt;/b&gt; with a calibrated microphone.&lt;br&gt;&lt;br&gt;&lt;b&gt;The check window&lt;/b&gt;&lt;br&gt;Before the file is used, a window shows what was found:&lt;br&gt;• The file name, the number of points and the frequency range, and the sensitivity if the file has one.&lt;br&gt;• &lt;b&gt;Frequency&lt;/b&gt;, &lt;b&gt;Response (dB)&lt;/b&gt;, &lt;b&gt;Phase&lt;/b&gt;: which column holds what. They are guessed; change them if the curve looks wrong.&lt;br&gt;• &lt;b&gt;Values are corrections to add (reverse the sign)&lt;/b&gt;: tick it when the curve is upside down, i.e. the file lists the correction instead of the response.&lt;br&gt;• The graph: it should be flat in the middle and fall at the ends.&lt;br&gt;Press &lt;b&gt;Use this file&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;What changes&lt;/b&gt;&lt;br&gt;The response is replaced, &lt;b&gt;How it was made&lt;/b&gt; becomes "Maker calibration", &lt;b&gt;Source&lt;/b&gt; becomes the file name, and &lt;b&gt;Date&lt;/b&gt; the date of the file. The sensitivity is filled in only if its field is empty. Press &lt;b&gt;Save&lt;/b&gt; afterwards.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Using the 90° file while pointing the microphone at the loudspeaker (or the other way round): the highs are wrong by several dB.&lt;br&gt;• Using the file of another microphone of the same model: check the serial number.&lt;br&gt;• If the file is a typical response, not one for this microphone, change &lt;b&gt;How it was made&lt;/b&gt; to "Typical response (guide)".</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;このマイクの、メーカーの校正ファイルを読み込みます。1 行に周波数と dB の値（ときには位相も）が並んだテキストファイルです。.txt・.cal・.frd・.csv・.mic、またはテキストのファイルなら読めます。見出しやコメントの行は飛ばします。見出しに感度（mV/Pa や dBV）が書いてあれば、それも読みます。&lt;br&gt;&lt;br&gt;&lt;b&gt;どこで手に入れる？&lt;/b&gt;&lt;br&gt;・多くのメーカーが、Web サイトでファイルを公開しています。サポートやダウンロードのページで、マイクの&lt;b&gt;シリアル番号&lt;/b&gt;を入れてダウンロードします。マイクと一緒に届く場合もあります（紙・USB メモリー・メール）。&lt;br&gt;・ファイルが 2 種類あることがあります。&lt;b&gt;0°&lt;/b&gt;（マイクをスピーカーに向ける）と &lt;b&gt;90°&lt;/b&gt;（マイクを真上に向ける）です。測るときのマイクの向きに合うほうを選びます。&lt;br&gt;・シリアル番号ごとではなく、型番に 1 つの特性しかないときも、そのまま読み込み、&lt;b&gt;作成方法&lt;/b&gt;を「代表的な特性（目安）」にします。&lt;br&gt;・ファイルがないとき：&lt;b&gt;データシートのグラフをなぞる・手動で修正&lt;/b&gt;か、校正済みのマイクと&lt;b&gt;比較校正・相対校正&lt;/b&gt;をします。&lt;br&gt;&lt;br&gt;&lt;b&gt;確認の画面&lt;/b&gt;&lt;br&gt;使う前に、読み取った内容を画面で確かめます：&lt;br&gt;・ファイル名、点の数、周波数の範囲。ファイルに感度があれば、その値。&lt;br&gt;・&lt;b&gt;周波数&lt;/b&gt;・&lt;b&gt;特性（dB）&lt;/b&gt;・&lt;b&gt;位相&lt;/b&gt;：どの列に何があるか。自動で推定しています。曲線がおかしいときは選び直します。&lt;br&gt;・&lt;b&gt;値は足す補正値（符号を反転する）&lt;/b&gt;：曲線が上下逆さまに見えるときにチェックします。ファイルに、特性ではなく補正値が書かれている場合です。&lt;br&gt;・グラフ：中ほどがフラットで、両端が下がる形が一般的です。&lt;br&gt;よければ&lt;b&gt;このファイルを使う&lt;/b&gt;を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;変わるもの&lt;/b&gt;&lt;br&gt;周波数特性が置き換わり、&lt;b&gt;作成方法&lt;/b&gt;は「メーカー校正」、&lt;b&gt;出典&lt;/b&gt;はファイル名、&lt;b&gt;日付&lt;/b&gt;はファイルの日付になります。感度は、欄が空のときだけ入ります。最後に&lt;b&gt;保存&lt;/b&gt;を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・マイクをスピーカーに向けているのに 90° 用のファイルを使う（またはその逆）：高域が数 dB ずれます。&lt;br&gt;・同じ型番の別のマイクのファイルを使う：シリアル番号を確かめます。&lt;br&gt;・そのマイク 1 本のものではなく、型番の代表的な特性のファイルなら、&lt;b&gt;作成方法&lt;/b&gt;を「代表的な特性（目安）」に変えます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1554" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Opens a window where you can trace the response graph from a picture of the data sheet, or draw and correct the response by hand. The present response is loaded into it, so you can also use it only to fix a few points.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;Open a picture of the data sheet…&lt;/b&gt; and choose the picture.&lt;br&gt;2. In &lt;b&gt;1 Line up the graph&lt;/b&gt;, put the markers A and B on two grid corners and enter their values.&lt;br&gt;3. In &lt;b&gt;2 Trace&lt;/b&gt;, press &lt;b&gt;Trace automatically&lt;/b&gt;, then correct by dragging along the curve.&lt;br&gt;4. Press &lt;b&gt;Use this response&lt;/b&gt;, then &lt;b&gt;Save&lt;/b&gt; in this window.&lt;br&gt;&lt;br&gt;&lt;b&gt;What changes&lt;/b&gt;&lt;br&gt;If you traced a picture, &lt;b&gt;How it was made&lt;/b&gt; becomes "Traced from the data sheet (guide)", &lt;b&gt;Source&lt;/b&gt; the picture's file name and &lt;b&gt;Date&lt;/b&gt; today. If you only edited by hand, these stay as they were. &lt;b&gt;Cancel&lt;/b&gt; keeps the old response.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The editor works from 20 Hz to 20 kHz at the chosen number of points, without phase. Changing a response read from a calibration file here makes it coarser and drops the phase; for maker files, it is better not to edit. Only looking, then pressing &lt;b&gt;Use this response&lt;/b&gt; without changes, keeps the file as it was.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;データシートの画像から周波数特性のグラフをなぞったり、手で特性を描いて直したりする画面を開きます。今の特性が読み込まれた状態で開くので、数点だけ直すのにも使えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;データシートの画像を開く…&lt;/b&gt;を押し、画像を選びます。&lt;br&gt;2. &lt;b&gt;1 位置合わせ&lt;/b&gt;で、マーカー A と B を目盛りの 2 つの角に置き、その値を入れます。&lt;br&gt;3. &lt;b&gt;2 なぞる&lt;/b&gt;で&lt;b&gt;自動でなぞる&lt;/b&gt;を押し、曲線に沿ってドラッグして直します。&lt;br&gt;4. &lt;b&gt;この特性を使う&lt;/b&gt;を押し、この画面で&lt;b&gt;保存&lt;/b&gt;を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;変わるもの&lt;/b&gt;&lt;br&gt;画像をなぞったときは、&lt;b&gt;作成方法&lt;/b&gt;が「データシートのグラフから（目安）」、&lt;b&gt;出典&lt;/b&gt;が画像のファイル名、&lt;b&gt;日付&lt;/b&gt;が今日になります。手で直しただけのときは、これらは変わりません。&lt;b&gt;キャンセル&lt;/b&gt;すると、元の特性のままです。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;この画面は 20 Hz～20 kHz を、選んだ点の数で扱い、位相は持ちません。校正ファイルから読み込んだ特性をここで直すと、分解能が下がり、位相もなくなります。メーカーのファイルは、修正せずに使うことをおすすめします。見るだけで何も変えずに&lt;b&gt;この特性を使う&lt;/b&gt;を押したときは、元のまま残ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1714" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Closes the window and puts the curve into the microphone form. The graph there shows it at once.&lt;br&gt;&lt;br&gt;&lt;b&gt;What changes&lt;/b&gt;&lt;br&gt;• If you changed the curve (traced, dragged, &lt;b&gt;Make flat&lt;/b&gt;, &lt;b&gt;Set 1 kHz to 0 dB&lt;/b&gt;), the response becomes the points of this editor (20 Hz – 20 kHz, at the chosen number of points, without phase). Outside that range the end values are used.&lt;br&gt;• If you changed nothing, the response stays exactly as it was, with all its detail and phase.&lt;br&gt;• If a picture was traced: &lt;b&gt;How it was made&lt;/b&gt; becomes "Traced from the data sheet (guide)", &lt;b&gt;Source&lt;/b&gt; the picture's file name, &lt;b&gt;Date&lt;/b&gt; today.&lt;br&gt;&lt;br&gt;&lt;b&gt;Then&lt;/b&gt;&lt;br&gt;Press &lt;b&gt;Save&lt;/b&gt; in the &lt;b&gt;Measurement mic settings&lt;/b&gt; window. Until then the new response is not kept.&lt;br&gt;&lt;br&gt;&lt;b&gt;Check before&lt;/b&gt;&lt;br&gt;Look at the whole curve once more: the ends (below 50 Hz, above 15 kHz) are where automatic tracing most often goes wrong, and where a wrong value changes the measurement most.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;この画面を閉じて、曲線をマイクの入力欄に入れます。そちらのグラフにすぐ表示されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;変わるもの&lt;/b&gt;&lt;br&gt;・曲線を変えたとき（なぞる、ドラッグ、&lt;b&gt;フラットにする&lt;/b&gt;、&lt;b&gt;1 kHz を 0 dB に&lt;/b&gt;）は、周波数特性がこのエディターの点（20 Hz～20 kHz、選んだ点の数、位相なし）になります。その範囲の外は、端の値を使います。&lt;br&gt;・何も変えなかったときは、分解能も位相も元のまま残ります。&lt;br&gt;・画像をなぞったときは、&lt;b&gt;作成方法&lt;/b&gt;が「データシートのグラフから（目安）」、&lt;b&gt;出典&lt;/b&gt;が画像のファイル名、&lt;b&gt;日付&lt;/b&gt;が今日になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;このあと&lt;/b&gt;&lt;br&gt;&lt;b&gt;測定マイク設定&lt;/b&gt;の画面で&lt;b&gt;保存&lt;/b&gt;を押します。押すまで、新しい特性は残りません。&lt;br&gt;&lt;br&gt;&lt;b&gt;押す前に&lt;/b&gt;&lt;br&gt;曲線全体をもう一度見ます。両端（50 Hz より下、15 kHz より上）は、自動でなぞるときに間違いやすく、間違った値が測定に最も大きく影響する所です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1084" />
        <source>Input (meter)</source>
        <translation>入力（メーター）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="50" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;One card for each input in use. The colour of the dot is the colour of its line in the graphs.&lt;br&gt;&lt;br&gt;&lt;b&gt;The parts of a card&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Name&lt;/b&gt; and &lt;b&gt;use&lt;/b&gt; (Measurement mic, Reference signal). Both are set in &lt;b&gt;I/O setup&lt;/b&gt;.&lt;br&gt;• &lt;b&gt;Level bar&lt;/b&gt;: how loud the input is right now. Green is fine, yellow is loud, red is close to the maximum.&lt;br&gt;• &lt;b&gt;White mark&lt;/b&gt;: the highest level of the last moment (peak hold).&lt;br&gt;• &lt;b&gt;Lighter band&lt;/b&gt; (−20 to −6 dBFS): the good range for the peaks while measuring.&lt;br&gt;• &lt;b&gt;Dot on the right&lt;/b&gt;: lights red when the input clips (the signal is too large and is cut off).&lt;br&gt;• &lt;b&gt;Number&lt;/b&gt;: the peak level in dBFS. 0 dBFS is the largest value the interface can record.&lt;br&gt;• &lt;b&gt;Show&lt;/b&gt;: shows or hides this input in the graphs.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good levels&lt;/b&gt;&lt;br&gt;• Aim for peaks in the lighter band (−20 to −6 dBFS) while the signal generator plays.&lt;br&gt;• If the red dot lights: turn the input gain down on the interface.&lt;br&gt;• If the bar hardly moves: check the cable, the input number, the gain, and phantom power (48 V) for condenser mics.&lt;br&gt;&lt;br&gt;&lt;b&gt;Automatic checks (measurement mics)&lt;/b&gt;&lt;br&gt;AudioProbe watches the level of each measurement mic and tells you in the message bar:&lt;br&gt;• &lt;b&gt;Close to clipping&lt;/b&gt;: peaks above −3 dBFS. Turn the gain down a little.&lt;br&gt;• &lt;b&gt;Too low&lt;/b&gt;: while the generator plays, the level stays below −50 dBFS. Turn the gain or the output level up.&lt;br&gt;• &lt;b&gt;Close to the background noise&lt;/b&gt;: the measuring sound is less than 20 dB above the noise heard while the generator was stopped. Results become noisy: raise the output level. (Play the generator once with enough level, and stop it once, so both can be heard.)&lt;br&gt;• &lt;b&gt;Background noise changed suddenly&lt;/b&gt; (only for an SPL-calibrated mic): the noise floor moved by more than 6 dB and stayed there, usually because the gain knob was turned. Calibrate the SPL again.&lt;br&gt;The checks wait 2 seconds after the generator starts or stops.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;使っている入力ごとに 1 枚のカードがあります。丸い印の色が、グラフの線の色です。&lt;br&gt;&lt;br&gt;&lt;b&gt;カードの各部分&lt;/b&gt;&lt;br&gt;・&lt;b&gt;名前&lt;/b&gt;と&lt;b&gt;用途&lt;/b&gt;（測定マイク・リファレンス）。どちらも&lt;b&gt;I/Oセットアップ&lt;/b&gt;で決めます。&lt;br&gt;・&lt;b&gt;レベルのバー&lt;/b&gt;：現在の入力レベルです。緑は適正、黄色は大きめ、赤は上限に近い状態です。&lt;br&gt;・&lt;b&gt;白い印&lt;/b&gt;：直前の最大レベル（ピークホールド）です。&lt;br&gt;・&lt;b&gt;少し明るい帯&lt;/b&gt;（−20〜−6 dBFS）：測定中のピークの目安の範囲です。&lt;br&gt;・&lt;b&gt;右の点&lt;/b&gt;：クリップした（信号が大きすぎて波形の頭が切れた）ときに赤く点灯します。&lt;br&gt;・&lt;b&gt;数字&lt;/b&gt;：ピークのレベル（dBFS）。0 dBFS が、オーディオインターフェースで扱える最大の値です。&lt;br&gt;・&lt;b&gt;表示&lt;/b&gt;：この入力をグラフに出す・消すを切り替えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;適正レベル&lt;/b&gt;&lt;br&gt;・シグナルジェネレーターから出力している間、ピークが明るい帯（−20〜−6 dBFS）に入るようにします。&lt;br&gt;・右の点が赤く光るとき：オーディオインターフェースの入力ゲインを下げます。&lt;br&gt;・バーがほとんど動かないとき：ケーブル、入力の番号、ゲイン、コンデンサーマイクならファンタム電源（48V）を確かめます。&lt;br&gt;&lt;br&gt;&lt;b&gt;自動の確認（測定マイク）&lt;/b&gt;&lt;br&gt;AudioProbe は測定マイクのレベルを見て、メッセージバーで知らせます。&lt;br&gt;・&lt;b&gt;クリップ寸前&lt;/b&gt;：ピークが −3 dBFS を超えています。ゲインを少し下げます。&lt;br&gt;・&lt;b&gt;レベルが低すぎる&lt;/b&gt;：ジェネレーターの出力中に、レベルが −50 dBFS より小さいままです。ゲインか出力レベルを上げます。&lt;br&gt;・&lt;b&gt;暗騒音に近い&lt;/b&gt;：測定信号が、ジェネレーターを止めていたときの暗騒音より 20 dB 以上大きくありません。結果がばらつくので、出力レベルを上げます（暗騒音と比べるため、十分なレベルで 1 回出力し、1 回止めます）。&lt;br&gt;・&lt;b&gt;暗騒音が急に変わった&lt;/b&gt;（音圧を校正したマイクだけ）：暗騒音のレベルが 6 dB 以上変化したままです。たいていはゲインのつまみを回したためです。音圧基準の校正をやり直します。&lt;br&gt;ジェネレーターを始めたり止めたりしてから 2 秒間は、確認を待ちます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="89" />
        <source>&lt;b&gt;Horizontal axis: frequency (Hz)&lt;/b&gt;&lt;br&gt;Low on the left (20 Hz), high on the right (20k = 20,000 Hz). Each labelled step doubles (50 → 100 → 200): equal distances are equal musical intervals (octaves). Rough guide: 20–60 Hz deep bass, 60–250 Hz bass, 250 Hz–2 kHz middle (voice), 2–6 kHz presence, 6–20 kHz brilliance.&lt;br&gt;&lt;br&gt;&lt;b&gt;Vertical axis: level (dBFS)&lt;/b&gt;&lt;br&gt;0 at the top is the largest value the interface can record. Lower numbers are quieter. 6 dB is about twice (or half) the signal; 10 dB sounds about twice as loud.&lt;br&gt;&lt;br&gt;&lt;b&gt;Bars and lines&lt;/b&gt;&lt;br&gt;• With 1/1 or 1/3 octave, each bar is one band (like a graphic equaliser).&lt;br&gt;• With finer resolutions and FFT, a line is drawn.&lt;br&gt;• Each input has its own colour; a thick white line is the average of the measurement mics.&lt;br&gt;&lt;br&gt;&lt;b&gt;What the shape tells you&lt;/b&gt;&lt;br&gt;• Pink noise through a good loudspeaker gives roughly level bars.&lt;br&gt;• A narrow peak that stays: feedback, hum (50/60 Hz and multiples) or a resonance.&lt;br&gt;• Bars that are all low: little signal; check the level on the input card.&lt;br&gt;• Music changes the shape all the time; use averaging to see the trend.&lt;br&gt;&lt;br&gt;&lt;b&gt;Reading values&lt;/b&gt;&lt;br&gt;Point at the graph with the mouse: the frequency and the level of every input are shown.&lt;br&gt;&lt;br&gt;&lt;b&gt;Zooming in&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Wheel&lt;/b&gt; over the graph: the horizontal axis. &lt;b&gt;Shift + wheel&lt;/b&gt;: the vertical axis. Over the numbers of an axis: that axis only.&lt;br&gt;• &lt;b&gt;Drag a rectangle&lt;/b&gt; with the left button: shows just that part.&lt;br&gt;• &lt;b&gt;Drag with the right button&lt;/b&gt;: moves the view.&lt;br&gt;• &lt;b&gt;Double-click&lt;/b&gt;: the whole range again.&lt;br&gt;• The icons next to the graph's title do the same: the magnifiers with &lt;b&gt;− / +&lt;/b&gt; and a &lt;b&gt;horizontal arrow&lt;/b&gt; zoom the horizontal axis, those with a &lt;b&gt;vertical arrow&lt;/b&gt; the vertical axis, and the &lt;b&gt;magnifier in four corners&lt;/b&gt; shows the whole range again. Hold the mouse over an icon to see what it does.&lt;br&gt;Zooming only changes the view; the measurement goes on unchanged.&lt;br&gt;&lt;br&gt;&lt;b&gt;In a window of its own&lt;/b&gt;&lt;br&gt;The &lt;b&gt;window icon&lt;/b&gt; (a window with an arrow out of it, at the end of the title row) moves this graph into a separate window, to see it large or on another screen. It keeps measuring there, also while another measurement is shown in the main window, and &lt;b&gt;❚❚ Pause&lt;/b&gt; freezes it as well. To put it back, close that window (×), or press &lt;b&gt;Put it back here&lt;/b&gt; in its place in the main window.&lt;br&gt;• The icon with a &lt;b&gt;wavy line between two bars&lt;/b&gt; fits the vertical axis to the lines shown now (when they go off the top or the bottom). The magnifier in four corners goes back to the whole range.</source>
        <translation>&lt;b&gt;横軸：周波数（Hz）&lt;/b&gt;&lt;br&gt;左が低域（20 Hz）、右が高域（20k ＝ 20,000 Hz）。目盛りは 1 つ進むごとに倍になります（50 → 100 → 200）。同じ幅は音楽の同じ音程（オクターブ）です。目安：20〜60 Hz 超低域、60〜250 Hz 低域、250 Hz〜2 kHz 中域（声の中心）、2〜6 kHz 中高域（声の明瞭さ）、6〜20 kHz 高域（きらびやかさ）。&lt;br&gt;&lt;br&gt;&lt;b&gt;縦軸：レベル（dBFS）&lt;/b&gt;&lt;br&gt;いちばん上の 0 が、オーディオインターフェースで扱える最大の値です。下ほどレベルが低くなります。6 dB の差は電圧で約 2 倍（半分）、10 dB の差は聴感で約 2 倍の大きさに聞こえます。&lt;br&gt;&lt;br&gt;&lt;b&gt;棒と線&lt;/b&gt;&lt;br&gt;・1/1・1/3 オクターブでは、帯域ごとの棒で表示します（グラフィックイコライザーと同じ考え方）。&lt;br&gt;・それより細かい設定と FFT では、線で表示します。&lt;br&gt;・入力ごとに色が分かれています。太い白い線は、測定マイクの平均です。&lt;br&gt;&lt;br&gt;&lt;b&gt;形から分かること&lt;/b&gt;&lt;br&gt;・よいスピーカーでピンクノイズを流すと、棒はほぼフラットにそろいます。&lt;br&gt;・細い山が出たまま動かない：ハウリング、ハム（50/60 Hz とその倍数）、共振です。&lt;br&gt;・棒が全体に低い：信号が小さすぎます。入力カードのレベルを確かめます。&lt;br&gt;・音楽では形が常に変わります。アベレージを使うと傾向が見えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;値の読み方&lt;/b&gt;&lt;br&gt;グラフにマウスを乗せると、その周波数と、各入力のレベルが表示されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;拡大・縮小&lt;/b&gt;&lt;br&gt;・グラフの上で&lt;b&gt;ホイール&lt;/b&gt;：横の軸。&lt;b&gt;Shift＋ホイール&lt;/b&gt;：縦の軸。軸の数字の上では、その軸だけ。&lt;br&gt;・左ボタンで&lt;b&gt;四角を囲む&lt;/b&gt;：その部分だけを大きく表示します。&lt;br&gt;・&lt;b&gt;右ボタンでドラッグ&lt;/b&gt;：表示を動かします。&lt;br&gt;・&lt;b&gt;ダブルクリック&lt;/b&gt;：全体の範囲に戻します。&lt;br&gt;・グラフの見出しの横のアイコンでも同じことができます。&lt;b&gt;横向きの矢印&lt;/b&gt;の付いた虫眼鏡（&lt;b&gt;− / +&lt;/b&gt;）が横の軸、&lt;b&gt;縦向きの矢印&lt;/b&gt;の付いたものが縦の軸、&lt;b&gt;四隅の枠の中の虫眼鏡&lt;/b&gt;で全体の範囲に戻ります。アイコンの上にマウスを置くと、何をするかが出ます。&lt;br&gt;拡大・縮小は見え方だけで、測定はそのまま続きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;別ウィンドウで見る&lt;/b&gt;&lt;br&gt;見出しの列の最後にある&lt;b&gt;ウィンドウのアイコン&lt;/b&gt;（枠から矢印が出ている絵）を押すと、このグラフを別ウィンドウに移し、大きく表示したり、別のモニターに出したりできます。メイン画面でほかの測定を見ている間も、そのウィンドウで測定を続けます。&lt;b&gt;❚❚ 一時停止&lt;/b&gt;で、そのウィンドウの表示も止まります。元に戻すには、そのウィンドウを閉じる（×）か、メイン画面の元の場所の&lt;b&gt;ここに戻す&lt;/b&gt;を押します。&lt;br&gt;・&lt;b&gt;2 本の線の間に波線&lt;/b&gt;のアイコンは、今の線が収まるように縦の軸を合わせます（線が上や下にはみ出しているとき）。四隅の枠の中の虫眼鏡で、全体の範囲に戻ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="122" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How finely the frequency range is divided. An &lt;b&gt;octave&lt;/b&gt; is a doubling of frequency (e.g. 500 → 1000 Hz). "1/3 octave" divides each octave into three bands.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;1/1 octave&lt;/b&gt;: 11 wide bands (16 Hz to 16 kHz). A quick overview.&lt;br&gt;• &lt;b&gt;1/3 octave&lt;/b&gt;: the standard for sound systems; matches graphic equalisers (31 bands, 20 Hz to 20 kHz). Start here.&lt;br&gt;• &lt;b&gt;1/6–1/48 octave&lt;/b&gt;: finer detail, drawn as a line. Useful for narrow problems such as a single resonance.&lt;br&gt;• &lt;b&gt;FFT&lt;/b&gt;: every frequency the analysis gives, equally spaced. Best for exact frequencies of single tones and hum.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;Finer is not always better: fine resolutions move more and are harder to read. The level of a band is the total of all frequencies inside it, so wide bands read higher than narrow ones for noise.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;周波数をどれくらい細かく分けて見るかです。&lt;b&gt;オクターブ&lt;/b&gt;は周波数が 2 倍になる幅のことです（例：500 → 1000 Hz）。「1/3 オクターブ」は、1 オクターブを 3 つの帯域に分けます。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;1/1 オクターブ&lt;/b&gt;：広い 11 帯域（16 Hz〜16 kHz）。ざっと全体を見るとき。&lt;br&gt;・&lt;b&gt;1/3 オクターブ&lt;/b&gt;：音響の現場の標準です。31 バンドのグラフィックイコライザーと同じ分け方です。まずはこれから。&lt;br&gt;・&lt;b&gt;1/6〜1/48 オクターブ&lt;/b&gt;：より細かく、線で表示します。1 つの共振など、幅の狭い問題を見るとき。&lt;br&gt;・&lt;b&gt;FFT&lt;/b&gt;：解析で得られるすべての周波数を等間隔で表示します。単一の音やハムの正確な周波数を知りたいとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;細かいほどよいわけではありません。細かくすると表示がよく動き、読みにくくなります。また、帯域のレベルはその中の周波数の合計なので、ノイズでは広い帯域ほど値が大きく出ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="135" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Sound, especially music and noise, changes all the time, so the graph jumps. Averaging combines the recent results to show a steady picture.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;None&lt;/b&gt;: each new result as it is. Very lively.&lt;br&gt;• &lt;b&gt;Short (0.25 s) / Medium (1 s) / Long (4 s)&lt;/b&gt;: newer results count more; older ones fade out over about that time. Medium suits most work. (These are not the Fast and Slow of a sound level meter.)&lt;br&gt;• &lt;b&gt;Last 8 / 32 frames&lt;/b&gt;: the plain mean of the last results.&lt;br&gt;• &lt;b&gt;Until reset&lt;/b&gt;: everything since you pressed &lt;b&gt;Restart average&lt;/b&gt;. Use it for a careful, quiet measurement, e.g. background noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;Tip&lt;/b&gt;&lt;br&gt;Use Short to catch short events (a single drum hit, a feedback burst), Long to see the overall tone of a song.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;音（とくに音楽やノイズ）は常に変化するので、グラフが激しく動きます。アベレージ（平均化）は、直前の結果を平均して表示を安定させます。&lt;br&gt;&lt;br&gt;&lt;b&gt;選択肢&lt;/b&gt;&lt;br&gt;・&lt;b&gt;なし&lt;/b&gt;：毎回の結果をそのまま表示。よく動きます。&lt;br&gt;・&lt;b&gt;短い（0.25 秒）／標準（1 秒）／長い（4 秒）&lt;/b&gt;：指数平均です。新しい結果ほど重みが大きく、古い結果の影響はその時間程度で小さくなります。通常は「標準」で十分です（騒音計の Fast・Slow とは別のものです）。&lt;br&gt;・&lt;b&gt;直近 8 回／32 回&lt;/b&gt;：最近の結果の単純な平均です。&lt;br&gt;・&lt;b&gt;リセットまで累積&lt;/b&gt;：&lt;b&gt;アベレージをリセット&lt;/b&gt;を押してからのすべての平均です。暗騒音など、じっくり正確に測るときに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;こつ&lt;/b&gt;&lt;br&gt;太鼓の一打やハウリングの瞬間など短い出来事は「短い」、曲全体の音色は「長い」で見ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="232" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A raw transfer function is full of tiny ripples caused by reflections in the room. Smoothing averages neighbouring frequencies so that the important shape is easier to see. The number says how wide the averaging is: 1/3 octave is wide, 1/48 octave is narrow.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;1/3 octave&lt;/b&gt;: the overall tonal balance, close to what you hear. Good for setting an equaliser broadly.&lt;br&gt;• &lt;b&gt;1/6–1/12 octave&lt;/b&gt;: a good middle; 1/12 is the default.&lt;br&gt;• &lt;b&gt;1/24–1/48 octave&lt;/b&gt;: fine detail such as narrow peaks, dips and comb filtering.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;Smoothing changes only the display, not the measurement. The magnitude is the mean power within the smoothing width (the level you hear); the coherence is the mean of the coherence of each frequency, so smoothing does not make it worse. Stored traces are smoothed in exactly the same way, so comparisons stay fair. Do not use an equaliser to fill narrow dips you only see with fine smoothing.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;そのままのトランスファー（周波数特性）は、空間の反射による細かい凹凸だらけです。スムージングは、隣り合う周波数を平均して、全体の傾向を見やすくします。数字は平均する幅で、1/3 オクターブは広く、1/48 オクターブは狭くなります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;1/3 オクターブ&lt;/b&gt;：全体のトーンバランス。耳の印象に近い表示です。イコライザーで大まかに整えるとき。&lt;br&gt;・&lt;b&gt;1/6〜1/12 オクターブ&lt;/b&gt;：ほどよい細かさ。初期値は 1/12 です。&lt;br&gt;・&lt;b&gt;1/24〜1/48 オクターブ&lt;/b&gt;：細い山・谷、コムフィルターによるディップなど細部を見るとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;変わるのは表示だけで、測定は変わりません。マグニチュードはその幅の中のパワーの平均（耳で聞く大きさ）、コヒーレンスは周波数ごとのコヒーレンスの平均なので、スムージングでコヒーレンスが下がることはありません。トレースもまったく同じ方法でスムージングするので、公平に比べられます。細かいスムージングでしか見えない細い谷を、イコライザーで埋めようとしないでください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="247" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The measurement is repeated many times per second. Averaging combines these results, which removes the influence of noise and gives a steadier, more reliable curve.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;None&lt;/b&gt;: no averaging. Coherence is always 100 % and means nothing; avoid it.&lt;br&gt;• &lt;b&gt;Short / Medium / Long&lt;/b&gt;: older results fade out over 0.25 / 1 / 4 s. Medium (1 s) suits most work. With the largest FFT size (65536) one result alone is 1.4 s long, so Short barely averages; use Medium or Long.&lt;br&gt;• &lt;b&gt;Last 8 / 32 frames&lt;/b&gt;: mean of the last results.&lt;br&gt;• &lt;b&gt;Until reset&lt;/b&gt;: everything since &lt;b&gt;Restart average&lt;/b&gt;. The most accurate; use it in a noisy room or for a final check.&lt;br&gt;&lt;br&gt;&lt;b&gt;Tip&lt;/b&gt;&lt;br&gt;After moving the mic or changing the EQ, press &lt;b&gt;Restart average&lt;/b&gt; so old results do not mix in.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;測定は 1 秒間に何回も繰り返されます。アベレージ（平均化）は、その結果を平均してノイズの影響を減らし、安定して信頼できる曲線にします。&lt;br&gt;&lt;br&gt;&lt;b&gt;選択肢&lt;/b&gt;&lt;br&gt;・&lt;b&gt;なし&lt;/b&gt;：平均しません。コヒーレンスが常に 100 % になり意味を持たないので、使わないでください。&lt;br&gt;・&lt;b&gt;短い／標準／長い&lt;/b&gt;：指数平均です。古い結果の影響が 0.25／1／4 秒程度で小さくなります。通常は「標準（1 秒）」で十分です。FFT サイズがいちばん大きい（65536）と 1 回の結果だけで 1.4 秒分あるので、「短い」ではほとんど平均されません。「標準」か「長い」を使います。&lt;br&gt;・&lt;b&gt;直近 8 回／32 回&lt;/b&gt;：最近の結果の平均です。&lt;br&gt;・&lt;b&gt;リセットまで累積&lt;/b&gt;：&lt;b&gt;アベレージをリセット&lt;/b&gt;を押してからのすべての平均です。いちばん正確です。騒音の多い会場や、最終確認に使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;こつ&lt;/b&gt;&lt;br&gt;マイクを動かしたり EQ を変えたりしたら、&lt;b&gt;アベレージをリセット&lt;/b&gt;を押して、古い結果が混ざらないようにします。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="295" />
        <source>&lt;b&gt;Horizontal axis: frequency (Hz)&lt;/b&gt;&lt;br&gt;Low on the left (20 Hz), high on the right (20k = 20,000 Hz). Each labelled step doubles (50 → 100 → 200).&lt;br&gt;&lt;br&gt;&lt;b&gt;Vertical axis: level compared with the reference (dB)&lt;/b&gt;&lt;br&gt;0 dB means the frequency arrives exactly as strong as it was sent. +6 dB is about twice the signal, −6 dB about half. The height of the whole curve depends on the input gains and the distance, so look at the &lt;b&gt;shape&lt;/b&gt;, not the absolute height.&lt;br&gt;&lt;br&gt;&lt;b&gt;Lines&lt;/b&gt;&lt;br&gt;Thick: the live measurement (same colour as its input card). Thin and light: stored traces. Names at the top right.&lt;br&gt;&lt;br&gt;&lt;b&gt;What the shape tells you&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Flat&lt;/b&gt;: neutral, natural sound.&lt;br&gt;• &lt;b&gt;Broad peak&lt;/b&gt; (a hill over an octave or more): too much of that range, e.g. boomy bass around 100–200 Hz, harshness around 2–4 kHz. An equaliser works well here.&lt;br&gt;• &lt;b&gt;Narrow, deep dip&lt;/b&gt;: usually two sound paths cancelling (a reflection, or two loudspeakers). An equaliser cannot fill it; moving the mic or the loudspeaker changes it.&lt;br&gt;• &lt;b&gt;Falling at the left end&lt;/b&gt;: the lowest notes the loudspeaker can play.&lt;br&gt;• &lt;b&gt;Falling at the right end&lt;/b&gt;: highs lost with distance, angle or air.&lt;br&gt;&lt;br&gt;&lt;b&gt;Before you trust it&lt;/b&gt;&lt;br&gt;Check the coherence graph: where coherence is low, this line is not reliable.&lt;br&gt;&lt;br&gt;&lt;b&gt;Zooming in&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Wheel&lt;/b&gt; over the graph: the horizontal axis. &lt;b&gt;Shift + wheel&lt;/b&gt;: the vertical axis. Over the numbers of an axis: that axis only.&lt;br&gt;• &lt;b&gt;Drag a rectangle&lt;/b&gt; with the left button: shows just that part.&lt;br&gt;• &lt;b&gt;Drag with the right button&lt;/b&gt;: moves the view.&lt;br&gt;• &lt;b&gt;Double-click&lt;/b&gt;: the whole range again.&lt;br&gt;• The icons next to the graph's title do the same: the magnifiers with &lt;b&gt;− / +&lt;/b&gt; and a &lt;b&gt;horizontal arrow&lt;/b&gt; zoom the horizontal axis, those with a &lt;b&gt;vertical arrow&lt;/b&gt; the vertical axis, and the &lt;b&gt;magnifier in four corners&lt;/b&gt; shows the whole range again. Hold the mouse over an icon to see what it does.&lt;br&gt;Zooming only changes the view; the measurement goes on unchanged.&lt;br&gt;&lt;br&gt;&lt;b&gt;In a window of its own&lt;/b&gt;&lt;br&gt;The &lt;b&gt;window icon&lt;/b&gt; (a window with an arrow out of it, at the end of the title row) moves this graph into a separate window, to see it large or on another screen. It keeps measuring there, also while another measurement is shown in the main window, and &lt;b&gt;❚❚ Pause&lt;/b&gt; freezes it as well. To put it back, close that window (×), or press &lt;b&gt;Put it back here&lt;/b&gt; in its place in the main window.&lt;br&gt;• The icon with a &lt;b&gt;wavy line between two bars&lt;/b&gt; fits the vertical axis to the lines shown now (when they go off the top or the bottom). The magnifier in four corners goes back to the whole range.&lt;br&gt;&lt;br&gt;&lt;b&gt;Faint parts of the line&lt;/b&gt;&lt;br&gt;Where the &lt;b&gt;coherence&lt;/b&gt; is below 50 %, the line is drawn thin and faint: there the mic did not hear mainly the reference signal (noise, reverberation, or no signal), so the value is not reliable. Judge the response by the bright parts.</source>
        <translation>&lt;b&gt;横軸：周波数（Hz）&lt;/b&gt;&lt;br&gt;左が低域（20 Hz）、右が高域（20k ＝ 20,000 Hz）。目盛りは 1 つ進むごとに倍になります（50 → 100 → 200）。&lt;br&gt;&lt;br&gt;&lt;b&gt;縦軸：リファレンスに対するレベル差（dB）&lt;/b&gt;&lt;br&gt;0 dB は、その周波数が送ったとおりのレベルで届いていることを表します。＋6 dB は電圧で約 2 倍、−6 dB は約半分です。曲線全体の高さは入力ゲインや距離で変わるので、高さそのものではなく&lt;b&gt;形&lt;/b&gt;を見ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;線&lt;/b&gt;&lt;br&gt;太い線：今の測定（入力カードと同じ色）。細く薄い線：保存したトレース。名前は右上に出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;形から分かること&lt;/b&gt;&lt;br&gt;・&lt;b&gt;フラット&lt;/b&gt;：くせのない自然な音です。&lt;br&gt;・&lt;b&gt;なだらかな山&lt;/b&gt;（1 オクターブ以上にわたる盛り上がり）：その帯域が多すぎます。例：100〜200 Hz でこもる・ボンボン響く、2〜4 kHz で耳に痛い。イコライザーがよく効くところです。&lt;br&gt;・&lt;b&gt;細く深い谷&lt;/b&gt;：たいてい、2 つの経路の音が打ち消し合っています（反射音、または 2 台のスピーカー）。イコライザーでは埋まりません。マイクやスピーカーの位置を変えると変わります。&lt;br&gt;・&lt;b&gt;左端で下がる&lt;/b&gt;：スピーカーの再生帯域の下限です。&lt;br&gt;・&lt;b&gt;右端で下がる&lt;/b&gt;：距離・角度・空気の吸収で高域が減衰しています。&lt;br&gt;&lt;br&gt;&lt;b&gt;判断する前に&lt;/b&gt;&lt;br&gt;コヒーレンスのグラフを見ます。コヒーレンスが低いところでは、この線は信頼できません。&lt;br&gt;&lt;br&gt;&lt;b&gt;拡大・縮小&lt;/b&gt;&lt;br&gt;・グラフの上で&lt;b&gt;ホイール&lt;/b&gt;：横の軸。&lt;b&gt;Shift＋ホイール&lt;/b&gt;：縦の軸。軸の数字の上では、その軸だけ。&lt;br&gt;・左ボタンで&lt;b&gt;四角を囲む&lt;/b&gt;：その部分だけを大きく表示します。&lt;br&gt;・&lt;b&gt;右ボタンでドラッグ&lt;/b&gt;：表示を動かします。&lt;br&gt;・&lt;b&gt;ダブルクリック&lt;/b&gt;：全体の範囲に戻します。&lt;br&gt;・グラフの見出しの横のアイコンでも同じことができます。&lt;b&gt;横向きの矢印&lt;/b&gt;の付いた虫眼鏡（&lt;b&gt;− / +&lt;/b&gt;）が横の軸、&lt;b&gt;縦向きの矢印&lt;/b&gt;の付いたものが縦の軸、&lt;b&gt;四隅の枠の中の虫眼鏡&lt;/b&gt;で全体の範囲に戻ります。アイコンの上にマウスを置くと、何をするかが出ます。&lt;br&gt;拡大・縮小は見え方だけで、測定はそのまま続きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;別ウィンドウで見る&lt;/b&gt;&lt;br&gt;見出しの列の最後にある&lt;b&gt;ウィンドウのアイコン&lt;/b&gt;（枠から矢印が出ている絵）を押すと、このグラフを別ウィンドウに移し、大きく表示したり、別のモニターに出したりできます。メイン画面でほかの測定を見ている間も、そのウィンドウで測定を続けます。&lt;b&gt;❚❚ 一時停止&lt;/b&gt;で、そのウィンドウの表示も止まります。元に戻すには、そのウィンドウを閉じる（×）か、メイン画面の元の場所の&lt;b&gt;ここに戻す&lt;/b&gt;を押します。&lt;br&gt;・&lt;b&gt;2 本の線の間に波線&lt;/b&gt;のアイコンは、今の線が収まるように縦の軸を合わせます（線が上や下にはみ出しているとき）。四隅の枠の中の虫眼鏡で、全体の範囲に戻ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;線の薄い部分&lt;/b&gt;&lt;br&gt;&lt;b&gt;コヒーレンス&lt;/b&gt;が 50 % 未満の周波数では、線を細く薄く描きます。そこでは、マイクが主にリファレンスの信号を聞いていない（ノイズ・残響・信号がない）ので、値が信頼できません。特性は、はっきりした部分で判断します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="331" />
        <source>&lt;b&gt;Horizontal axis: frequency&lt;/b&gt;&lt;br&gt;The same as the magnitude graph.&lt;br&gt;&lt;br&gt;&lt;b&gt;Vertical axis: timing compared with the reference (degrees)&lt;/b&gt;&lt;br&gt;360° is one full cycle of that frequency. 0° = in time with the reference. The top (+180°) and the bottom (−180°) are the same point: a line that leaves at the top comes back at the bottom. This jump is normal, not a fault.&lt;br&gt;&lt;br&gt;&lt;b&gt;What the shape tells you&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Flat around 0°&lt;/b&gt;: all frequencies arrive together. Ideal.&lt;br&gt;• &lt;b&gt;A gentle slope&lt;/b&gt;: the normal behaviour of loudspeakers and crossover filters.&lt;br&gt;• &lt;b&gt;Steep slope with many jumps&lt;/b&gt;, getting worse towards the right: the delay is not set correctly. Press &lt;b&gt;Find delay&lt;/b&gt;.&lt;br&gt;• &lt;b&gt;Ragged, scattered line&lt;/b&gt;: reflections or noise; coherence is low there too.&lt;br&gt;&lt;br&gt;&lt;b&gt;Aligning two loudspeakers&lt;/b&gt;&lt;br&gt;(e.g. subwoofer and main)&lt;br&gt;1. Measure each loudspeaker alone and capture it.&lt;br&gt;2. Look at the range where both play (the crossover, e.g. 80–120 Hz).&lt;br&gt;3. Adjust the delay (and polarity) of one until the two phase lines lie close together there.&lt;br&gt;Close lines add up (louder, cleaner bass); lines 180° apart cancel (a hole in the response).&lt;br&gt;&lt;br&gt;&lt;b&gt;Zooming in&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Wheel&lt;/b&gt; over the graph: the horizontal axis. &lt;b&gt;Shift + wheel&lt;/b&gt;: the vertical axis. Over the numbers of an axis: that axis only.&lt;br&gt;• &lt;b&gt;Drag a rectangle&lt;/b&gt; with the left button: shows just that part.&lt;br&gt;• &lt;b&gt;Drag with the right button&lt;/b&gt;: moves the view.&lt;br&gt;• &lt;b&gt;Double-click&lt;/b&gt;: the whole range again.&lt;br&gt;• The icons next to the graph's title do the same: the magnifiers with &lt;b&gt;− / +&lt;/b&gt; and a &lt;b&gt;horizontal arrow&lt;/b&gt; zoom the horizontal axis, those with a &lt;b&gt;vertical arrow&lt;/b&gt; the vertical axis, and the &lt;b&gt;magnifier in four corners&lt;/b&gt; shows the whole range again. Hold the mouse over an icon to see what it does.&lt;br&gt;Zooming only changes the view; the measurement goes on unchanged.&lt;br&gt;&lt;br&gt;&lt;b&gt;In a window of its own&lt;/b&gt;&lt;br&gt;The &lt;b&gt;window icon&lt;/b&gt; (a window with an arrow out of it, at the end of the title row) moves this graph into a separate window, to see it large or on another screen. It keeps measuring there, also while another measurement is shown in the main window, and &lt;b&gt;❚❚ Pause&lt;/b&gt; freezes it as well. To put it back, close that window (×), or press &lt;b&gt;Put it back here&lt;/b&gt; in its place in the main window.&lt;br&gt;&lt;br&gt;&lt;b&gt;Faint parts of the line&lt;/b&gt;&lt;br&gt;Where the &lt;b&gt;coherence&lt;/b&gt; is below 50 %, the line is drawn thin and faint: there the mic did not hear mainly the reference signal (noise, reverberation, or no signal), so the value is not reliable. Judge the response by the bright parts.</source>
        <translation>&lt;b&gt;横軸：周波数&lt;/b&gt;&lt;br&gt;マグニチュードのグラフと同じです。&lt;br&gt;&lt;br&gt;&lt;b&gt;縦軸：リファレンスに対する位相差（度）&lt;/b&gt;&lt;br&gt;360° がその周波数の 1 周期です。0° はリファレンスとそろっている状態です。上端（＋180°）と下端（−180°）は同じ点で、線が上端から出ると下端から戻ってきます。この飛びは正常で、故障ではありません。&lt;br&gt;&lt;br&gt;&lt;b&gt;形から分かること&lt;/b&gt;&lt;br&gt;・&lt;b&gt;0° 付近でフラット&lt;/b&gt;：すべての周波数が同時に届いています。理想の状態です。&lt;br&gt;・&lt;b&gt;ゆるやかな傾き&lt;/b&gt;：スピーカーやクロスオーバーのフィルターの通常の性質です。&lt;br&gt;・&lt;b&gt;右へ行くほど急になり、何度も飛ぶ&lt;/b&gt;：ディレイが正しく設定されていません。&lt;b&gt;ディレイ測定&lt;/b&gt;を押してください。&lt;br&gt;・&lt;b&gt;ギザギザ・ばらばら&lt;/b&gt;：反射やノイズの影響です。そこはコヒーレンスも低くなっています。&lt;br&gt;&lt;br&gt;&lt;b&gt;2 台のスピーカーを合わせる&lt;/b&gt;&lt;br&gt;（サブウーファーとメインなど）&lt;br&gt;1. 1 台ずつ鳴らして測り、それぞれ取り込みます。&lt;br&gt;2. 両方が鳴る帯域（クロスオーバー付近、例：80〜120 Hz）を見ます。&lt;br&gt;3. 片方のディレイ（と極性）を調整し、そこで 2 本の位相の線が重なるようにします。&lt;br&gt;線が近いほど音が足し合わされ（低域が太く、すっきりする）、180° 離れると打ち消し合います（特性に穴があく）。&lt;br&gt;&lt;br&gt;&lt;b&gt;拡大・縮小&lt;/b&gt;&lt;br&gt;・グラフの上で&lt;b&gt;ホイール&lt;/b&gt;：横の軸。&lt;b&gt;Shift＋ホイール&lt;/b&gt;：縦の軸。軸の数字の上では、その軸だけ。&lt;br&gt;・左ボタンで&lt;b&gt;四角を囲む&lt;/b&gt;：その部分だけを大きく表示します。&lt;br&gt;・&lt;b&gt;右ボタンでドラッグ&lt;/b&gt;：表示を動かします。&lt;br&gt;・&lt;b&gt;ダブルクリック&lt;/b&gt;：全体の範囲に戻します。&lt;br&gt;・グラフの見出しの横のアイコンでも同じことができます。&lt;b&gt;横向きの矢印&lt;/b&gt;の付いた虫眼鏡（&lt;b&gt;− / +&lt;/b&gt;）が横の軸、&lt;b&gt;縦向きの矢印&lt;/b&gt;の付いたものが縦の軸、&lt;b&gt;四隅の枠の中の虫眼鏡&lt;/b&gt;で全体の範囲に戻ります。アイコンの上にマウスを置くと、何をするかが出ます。&lt;br&gt;拡大・縮小は見え方だけで、測定はそのまま続きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;別ウィンドウで見る&lt;/b&gt;&lt;br&gt;見出しの列の最後にある&lt;b&gt;ウィンドウのアイコン&lt;/b&gt;（枠から矢印が出ている絵）を押すと、このグラフを別ウィンドウに移し、大きく表示したり、別のモニターに出したりできます。メイン画面でほかの測定を見ている間も、そのウィンドウで測定を続けます。&lt;b&gt;❚❚ 一時停止&lt;/b&gt;で、そのウィンドウの表示も止まります。元に戻すには、そのウィンドウを閉じる（×）か、メイン画面の元の場所の&lt;b&gt;ここに戻す&lt;/b&gt;を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;線の薄い部分&lt;/b&gt;&lt;br&gt;&lt;b&gt;コヒーレンス&lt;/b&gt;が 50 % 未満の周波数では、線を細く薄く描きます。そこでは、マイクが主にリファレンスの信号を聞いていない（ノイズ・残響・信号がない）ので、値が信頼できません。特性は、はっきりした部分で判断します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="445" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The level of the test signal leaving the interface, in dBFS. 0 dBFS is the largest the interface can send; −6 dBFS is half of that, −20 dBFS a tenth.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to set it&lt;/b&gt;&lt;br&gt;• It starts at −40 dBFS (quiet) for safety.&lt;br&gt;• Usually set the interface output around −20 to −12 dBFS and adjust the loudness on the mixer or amplifier.&lt;br&gt;• Above −12 dBFS you are asked to confirm once, to protect hearing and loudspeakers.&lt;br&gt;• Noise has higher peaks than a sine, so it goes up to −10 dBFS (pink) or −2 dBFS (white) only; above that its peaks would clip and the measurement would be wrong. The level is the RMS, the same as a sine of that level.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;The loudness in the room depends on the whole system; the same value can be quiet or very loud. Always raise it slowly.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;オーディオインターフェースから出るテスト信号のレベルです（dBFS）。0 dBFS が出力できる最大の値で、−6 dBFS はその半分、−20 dBFS は 10 分の 1 です。&lt;br&gt;&lt;br&gt;&lt;b&gt;合わせ方&lt;/b&gt;&lt;br&gt;・安全のため、−40 dBFS（低いレベル）から始まります。&lt;br&gt;・通常はオーディオインターフェースの出力を −20〜−12 dBFS くらいにし、レベルはミキサーやアンプで調整します。&lt;br&gt;・−12 dBFS より上げるときは、耳とスピーカーを守るために 1 度確認が出ます。&lt;br&gt;・ノイズはサイン波よりピークが高いので、上げられるのはピンクノイズで −10 dBFS、ホワイトノイズで −2 dBFS までです。それより上ではピークがクリップし、測定が正しくなくなります。レベルは実効値（RMS）で、同じ値のサイン波と同じ大きさです。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;会場での実際の音圧レベルはシステム全体で決まります。同じ値でも、小さいこともとても大きいこともあります。必ず少しずつ上げてください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="682" />
        <source>&lt;b&gt;What the number means&lt;/b&gt;&lt;br&gt;The equivalent level (energy average) of the &lt;b&gt;last&lt;/b&gt; 1 s … 1 h only, for example the last 15 minutes. The window moves on with time: older sound drops out, so the number follows the recent situation. Shortly after starting, fewer seconds are available and the average covers only those; the tile then says &lt;b&gt;Filling&lt;/b&gt; and how much time it holds so far.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;"How loud was it over the last N minutes?" The time is shown in the symbol (L&lt;sub&gt;Aeq,15 min&lt;/sub&gt;). Short windows (1 s, 10 s) move like a calm level meter; long windows (15 min, 1 h) change slowly.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;Keeping an event within a limit given over a time (for example 15 or 60 minutes), watching whether the recent level is rising or falling.&lt;br&gt;&lt;br&gt;&lt;b&gt;Weighting (the letter after L)&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;: as the ear hears at moderate levels (dB(A)); the usual one. &lt;b&gt;C&lt;/b&gt;: keeps the low frequencies (bass, loud music). &lt;b&gt;Z&lt;/b&gt;: no weighting.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Reset does not change this value; it always covers the last N minutes.</source>
        <translation>&lt;b&gt;数字の意味&lt;/b&gt;&lt;br&gt;&lt;b&gt;直近&lt;/b&gt; 1 秒〜1 時間だけの等価騒音レベル（エネルギーの平均）です。たとえば直近 15 分間です。移動平均なので、時間とともに範囲が進んで古い音は外れていき、最近の状態に追従します。測定を始めてすぐは、測った分の時間だけで平均します。そのあいだは表示に&lt;b&gt;途中&lt;/b&gt;と、ここまでの時間が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;「直近 N 分間は、どのくらいの大きさだったか」を表します。時間は記号に書いてあります（L&lt;sub&gt;Aeq,15 分&lt;/sub&gt;）。短い時間（1 秒・10 秒）は落ち着いたレベルメーターのように動き、長い時間（15 分・1 時間）はゆっくり変わります。&lt;br&gt;&lt;br&gt;&lt;b&gt;使うとき&lt;/b&gt;&lt;br&gt;時間ごとの上限（例：15 分間・60 分間の平均）を守るようにイベントの音量を管理する、最近のレベルが上がっているか下がっているかを見る、などに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;重み付け（L のあとの文字）&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;：通常のレベルでの聴感に近い重み付け（dB(A)）。最もよく使います。&lt;b&gt;C&lt;/b&gt;：低域も残します（低域・大音量の音楽）。&lt;b&gt;Z&lt;/b&gt;：重み付けなし。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;リセットを押してもこの値は変わりません。いつも直近 N 分間の値です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="747" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How finely the sound is divided into frequency bands.&lt;br&gt;• &lt;b&gt;1/1 octave&lt;/b&gt;: 11 wide bands (16 Hz, 31.5 Hz, 63 Hz … 16 kHz). Each band covers one octave (the top frequency is twice the bottom one). Easy to read; the usual one for noise and for room equipment.&lt;br&gt;• &lt;b&gt;1/3 octave&lt;/b&gt;: 31 narrower bands from 20 Hz to 20 kHz (each octave in three). Shows more detail, for example a single strong resonance or a hum.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;A narrower band holds less sound energy, so 1/3-octave bars are lower (about 5 dB) than 1/1-octave bars for the same noise. Compare bands only with bands of the same width.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;音を、どれくらい細かい周波数の帯域に分けるかです。&lt;br&gt;・&lt;b&gt;1/1 オクターブ&lt;/b&gt;：11 個の広い帯域（16 Hz、31.5 Hz、63 Hz … 16 kHz）。1 つの帯域は 1 オクターブ（上の周波数が下の 2 倍）です。読みやすく、騒音や設備の確認で通常使います。&lt;br&gt;・&lt;b&gt;1/3 オクターブ&lt;/b&gt;：20 Hz〜20 kHz の 31 個の細い帯域（1 オクターブを 3 つに分ける）。強い共振やハム（ブーン音）など、細かい所が分かります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;細い帯域ほど入る音のエネルギーが少ないので、同じノイズでも 1/3 オクターブの棒は 1/1 オクターブより低く（約 5 dB）なります。帯域の幅が同じもの同士で比べます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="769" />
        <source>&lt;b&gt;What it shows&lt;/b&gt;&lt;br&gt;One bar per frequency band: how loud the sound is in that band. Left = low frequencies (bass), right = high frequencies. The bars are averaged over about one second, so they move calmly. Each input has its own colour.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• The highest bars are the frequencies that make the level. For example, if the bars at 63–125 Hz stand out, the bass is what makes the level high.&lt;br&gt;• Pink noise from a good loudspeaker gives bars of about the same height in 1/1 or 1/3 octaves (with Z weighting).&lt;br&gt;• A single bar far above its neighbours: a resonance, a hum or a tone.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The microphone's frequency correction is included here (unlike the meters). The total level is not the sum of the bar heights: levels in dB are added as energies.&lt;br&gt;&lt;br&gt;&lt;b&gt;Zooming in&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Wheel&lt;/b&gt; over the graph: the horizontal axis. &lt;b&gt;Shift + wheel&lt;/b&gt;: the vertical axis. Over the numbers of an axis: that axis only.&lt;br&gt;• &lt;b&gt;Drag a rectangle&lt;/b&gt; with the left button: shows just that part.&lt;br&gt;• &lt;b&gt;Drag with the right button&lt;/b&gt;: moves the view.&lt;br&gt;• &lt;b&gt;Double-click&lt;/b&gt;: the whole range again.&lt;br&gt;• The icons next to the graph's title do the same: the magnifiers with &lt;b&gt;− / +&lt;/b&gt; and a &lt;b&gt;horizontal arrow&lt;/b&gt; zoom the horizontal axis, those with a &lt;b&gt;vertical arrow&lt;/b&gt; the vertical axis, and the &lt;b&gt;magnifier in four corners&lt;/b&gt; shows the whole range again. Hold the mouse over an icon to see what it does.&lt;br&gt;Zooming only changes the view; the measurement goes on unchanged.&lt;br&gt;• The icon with a &lt;b&gt;wavy line between two bars&lt;/b&gt; fits the vertical axis to the lines shown now (when they go off the top or the bottom). The magnifier in four corners goes back to the whole range.</source>
        <translation>&lt;b&gt;表しているもの&lt;/b&gt;&lt;br&gt;周波数の帯域ごとに 1 本の棒で、その帯域のレベルを表示します。左が低域、右が高域です。棒は約 1 秒で平均するので、落ち着いて動きます。入力ごとに色が違います。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・いちばん高い棒が、レベルを決めている周波数です。たとえば 63〜125 Hz の棒が目立つときは、低域がレベルを押し上げています。&lt;br&gt;・よいスピーカーからピンクノイズを流すと、1/1・1/3 オクターブの棒はほぼ同じ高さになります（Z 特性のとき）。&lt;br&gt;・1 本だけ周りよりずっと高い棒：共振、ハム、または音程のある音です。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;ここにはマイクの周波数特性の補正が入ります（メーターには入りません）。全体のレベルは棒の高さの合計ではありません。dB の値はエネルギーとして足し合わせます。&lt;br&gt;&lt;br&gt;&lt;b&gt;拡大・縮小&lt;/b&gt;&lt;br&gt;・グラフの上で&lt;b&gt;ホイール&lt;/b&gt;：横の軸。&lt;b&gt;Shift＋ホイール&lt;/b&gt;：縦の軸。軸の数字の上では、その軸だけ。&lt;br&gt;・左ボタンで&lt;b&gt;四角を囲む&lt;/b&gt;：その部分だけを大きく表示します。&lt;br&gt;・&lt;b&gt;右ボタンでドラッグ&lt;/b&gt;：表示を動かします。&lt;br&gt;・&lt;b&gt;ダブルクリック&lt;/b&gt;：全体の範囲に戻します。&lt;br&gt;・グラフの見出しの横のアイコンでも同じことができます。&lt;b&gt;横向きの矢印&lt;/b&gt;の付いた虫眼鏡（&lt;b&gt;− / +&lt;/b&gt;）が横の軸、&lt;b&gt;縦向きの矢印&lt;/b&gt;の付いたものが縦の軸、&lt;b&gt;四隅の枠の中の虫眼鏡&lt;/b&gt;で全体の範囲に戻ります。アイコンの上にマウスを置くと、何をするかが出ます。&lt;br&gt;拡大・縮小は見え方だけで、測定はそのまま続きます。&lt;br&gt;・&lt;b&gt;2 本の線の間に波線&lt;/b&gt;のアイコンは、今の線が収まるように縦の軸を合わせます（線が上や下にはみ出しているとき）。四隅の枠の中の虫眼鏡で、全体の範囲に戻ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="813" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Shows the application on the whole screen, without the window frame and the task bar. The graphs become as large as possible.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Press the full-screen icon (four corners) in the bar at the top, or the F11 key.&lt;br&gt;• To go back: press the same icon, F11 again, or Esc.&lt;br&gt;• The same switch is also in the &lt;b&gt;View&lt;/b&gt; menu.&lt;br&gt;&lt;br&gt;&lt;b&gt;When it helps&lt;/b&gt;&lt;br&gt;• On a small laptop screen, to read fine details of the graphs.&lt;br&gt;• When you show the sound level to others, together with &lt;b&gt;Show large&lt;/b&gt; on a meter.&lt;br&gt;• When you walk around the room and look at the screen from a distance.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;Full screen changes only the view. The measurement and all settings stay as they are.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ウィンドウの枠やタスクバーを消して、画面全体にアプリを表示します。グラフをいちばん大きく見られます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・上のバーの全画面アイコン（四隅の形）、または F11 キーを押します。&lt;br&gt;・元に戻すとき：同じアイコン、もう一度 F11、または Esc キーを押します。&lt;br&gt;・同じ切り替えは、&lt;b&gt;表示&lt;/b&gt;メニューにもあります。&lt;br&gt;&lt;br&gt;&lt;b&gt;役に立つとき&lt;/b&gt;&lt;br&gt;・ノートパソコンの小さい画面で、グラフの細かいところを読みたいとき。&lt;br&gt;・メーターの&lt;b&gt;大きく表示&lt;/b&gt;と組み合わせて、音圧レベルをほかの人に見せるとき。&lt;br&gt;・会場を歩きながら、離れた場所から画面を見るとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;全画面は見え方だけを変えます。測定や設定はそのまま続きます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="845" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Shows or hides the line of this input in the graphs. When the button is lit, the input is drawn; when it is dark, it is hidden. The input is still measured either way.&lt;br&gt;&lt;br&gt;&lt;b&gt;Where it acts&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Spectrum&lt;/b&gt;: the line (or bars) of this input.&lt;br&gt;• &lt;b&gt;Transfer function&lt;/b&gt;: the result of this measurement mic.&lt;br&gt;• The sound level meters are not affected.&lt;br&gt;• With two or more measurement mics, the &lt;b&gt;Mic average&lt;/b&gt; card has its own &lt;b&gt;Show&lt;/b&gt; button for the white average line in the spectrum.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical use&lt;/b&gt;&lt;br&gt;• At first, measurement mics are shown and the reference signal is hidden. Show the reference to check that the generator signal really arrives at the input.&lt;br&gt;• With several mics, hide all but one to look at one place at a time.&lt;br&gt;• Hide the live line while you compare two stored traces.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The choice is remembered for each input, also after restarting. If a graph stays empty although sound arrives, check that &lt;b&gt;Show&lt;/b&gt; is on.&lt;br&gt;&lt;br&gt;&lt;b&gt;Colour&lt;/b&gt;&lt;br&gt;Each input has its own colour, the same on every screen (the graphs, the meters, the sound level and the impulse response). It is chosen automatically from the input number. Click the round colour dot on the left of the card to choose another one; &lt;b&gt;Automatic (by input number)&lt;/b&gt; goes back to the automatic colour. The colour is kept for this audio interface.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;この入力の線を、グラフに出す・消すを切り替えます。ボタンが点灯しているときは表示、暗いときは非表示です。どちらでも、測定自体は続いています。&lt;br&gt;&lt;br&gt;&lt;b&gt;対象&lt;/b&gt;&lt;br&gt;・&lt;b&gt;スペクトラム&lt;/b&gt;：この入力の線（または棒）。&lt;br&gt;・&lt;b&gt;トランスファー（周波数特性）&lt;/b&gt;：この測定マイクの結果。&lt;br&gt;・音圧レベルのメーターには影響しません。&lt;br&gt;・測定マイクが 2 本以上あるときは、&lt;b&gt;マイクの平均&lt;/b&gt;のカードにも&lt;b&gt;表示&lt;/b&gt;ボタンがあり、スペクトラムの白い平均線の表示を切り替えられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある使い方&lt;/b&gt;&lt;br&gt;・最初は、測定マイクは表示、リファレンスは非表示になっています。シグナルジェネレーターの信号が本当に入力に届いているか確かめたいときは、リファレンスを表示にします。&lt;br&gt;・マイクが複数あるとき、1 本だけ残して、場所ごとに見ます。&lt;br&gt;・保存したトレース同士を比べるときは、今の測定の線を消します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;選んだ状態は入力ごとに覚えていて、アプリを終了しても残ります。音が来ているのにグラフに何も出ないときは、&lt;b&gt;表示&lt;/b&gt;がオンか確かめてください。&lt;br&gt;&lt;br&gt;&lt;b&gt;色&lt;/b&gt;&lt;br&gt;入力ごとに色が決まっていて、どの画面でも同じ色です（グラフ、メーター、SPL、インパルス応答）。色は入力の番号から自動で決まります。カードの左の丸い色をクリックすると、別の色を選べます。&lt;b&gt;自動（入力番号から）&lt;/b&gt;を選ぶと自動の色に戻ります。色はこのオーディオインターフェースについて覚えます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1026" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;One row is one result kept with &lt;b&gt;＋ Capture&lt;/b&gt;. The newest is at the top. Traces are saved on the computer as files in the application's data folder, so they stay after restarting. They are drawn thinner and lighter than the live measurement.&lt;br&gt;&lt;br&gt;&lt;b&gt;The parts&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Colour dot&lt;/b&gt;: its colour in the graphs.&lt;br&gt;• &lt;b&gt;Name&lt;/b&gt;: at first the mic name and the time, e.g. "Mic 1 14:32:05". Click it, type a new name, and press Enter or click elsewhere.&lt;br&gt;• &lt;b&gt;Show&lt;/b&gt;: shows or hides it in the graphs. Hidden traces are kept.&lt;br&gt;• &lt;b&gt;Export…&lt;/b&gt;: saves it as a file for another program or a spreadsheet: &lt;b&gt;CSV&lt;/b&gt; (frequency, dB, phase in degrees, coherence, with a header row) or &lt;b&gt;Text&lt;/b&gt; (frequency, dB and phase separated by tabs; lines starting with * are comments).&lt;br&gt;• &lt;b&gt;Delete&lt;/b&gt;: removes it after a question. This cannot be undone.&lt;br&gt;• Point at the row to see the date and time, the mic and the delay.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good habits&lt;/b&gt;&lt;br&gt;• Rename right after capturing: place, mic, what was changed ("Row 10 centre, EQ off").&lt;br&gt;• Show only two or three traces at once; more lines are hard to read.&lt;br&gt;• Delete test captures you do not need, so the list stays short.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;1 行が、&lt;b&gt;＋ 取り込み&lt;/b&gt;で残した 1 つの結果です。新しいものが上に来ます。トレースはパソコンの中（アプリのデータ用フォルダー）にファイルとして保存されるので、アプリを終了しても残ります。グラフでは、今の測定より細く薄く表示されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;各部分&lt;/b&gt;&lt;br&gt;・&lt;b&gt;色の印&lt;/b&gt;：グラフでの色です。&lt;br&gt;・&lt;b&gt;名前&lt;/b&gt;：最初はマイクの名前と時刻です（例：「マイク 1 14:32:05」）。クリックして新しい名前を入力し、Enter キーを押すか、ほかの場所をクリックします。&lt;br&gt;・&lt;b&gt;表示&lt;/b&gt;：グラフに出す・消すを切り替えます。消してもトレースは残ります。&lt;br&gt;・&lt;b&gt;書き出し…&lt;/b&gt;：ほかのソフトや表計算で使うためにファイルに保存します。&lt;b&gt;CSV&lt;/b&gt;（周波数・dB・位相（度）・コヒーレンス。1 行目は見出し）か&lt;b&gt;テキスト&lt;/b&gt;（周波数・dB・位相をタブで区切る。* で始まる行は注釈）です。&lt;br&gt;・&lt;b&gt;削除&lt;/b&gt;：確認のあと消します。元には戻せません。&lt;br&gt;・行にマウスを乗せると、測った日時・マイク・ディレイが出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よい習慣&lt;/b&gt;&lt;br&gt;・取り込んだらすぐに名前を変えます：場所・マイク・何を変えたか（「10 列目中央 EQ なし」）。&lt;br&gt;・一度に表示するのは 2〜3 本までにします。多いと読みにくくなります。&lt;br&gt;・いらない試し取りは削除して、一覧を短く保ちます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1042" />
        <source>Import a trace</source>
        <translation>トレースの読み込み</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1043" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Reads a frequency response saved by another program (or by hand) and adds it to the list as a trace, to compare with your measurements.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which files?&lt;/b&gt;&lt;br&gt;Text or CSV files with one frequency per line: &lt;b&gt;frequency (Hz)&lt;/b&gt;, &lt;b&gt;level (dB)&lt;/b&gt; and, if present, &lt;b&gt;phase (degrees)&lt;/b&gt;. Separators may be spaces, tabs, commas or semicolons. Lines that are not numbers (titles, comments) are skipped. Files exported with &lt;b&gt;Export…&lt;/b&gt; can be read back.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Without a phase column, the phase is shown as 0°.&lt;br&gt;• The level is used as written: a file from a different measurement chain may be offset by a fixed number of dB. Compare the shape, or move it with the difference.&lt;br&gt;• The name is the file name; click it to rename.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ほかのソフトで保存した（または手で作った）周波数特性を読み込み、トレースとして一覧に加えます。自分の測定と比べるのに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;どのファイル？&lt;/b&gt;&lt;br&gt;1 行に 1 つの周波数が並ぶテキストか CSV です：&lt;b&gt;周波数（Hz）&lt;/b&gt;、&lt;b&gt;レベル（dB）&lt;/b&gt;、あれば&lt;b&gt;位相（度）&lt;/b&gt;。区切りはスペース・タブ・カンマ・セミコロンのどれでもかまいません。数字でない行（題名・注釈）は飛ばします。&lt;b&gt;書き出し…&lt;/b&gt;で保存したファイルも読み込めます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・位相の列がないときは、位相は 0° になります。&lt;br&gt;・レベルは書かれたとおりに使います。測り方の違うファイルは、一定の dB だけずれていることがあります。形を比べるか、差を使って比べます。&lt;br&gt;・名前はファイル名です。クリックすると変えられます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1054" />
        <source>Average / difference</source>
        <translation>平均・差分</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1055" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Makes a new trace from stored traces.&lt;br&gt;&lt;br&gt;&lt;b&gt;The two choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Average&lt;/b&gt;: tick two or more traces. The levels (dB) are averaged frequency by frequency. Use it for several mic positions in the audience area: one measurement can show a dip that is only at that seat; the average shows what most listeners hear.&lt;br&gt;• &lt;b&gt;Difference&lt;/b&gt;: choose two traces. The result shows how much the first is above (+) or below (−) the second at each frequency. Use it to see what a change did (EQ before / after), or how two loudspeakers differ. 0 dB = the same.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The result is added to the list like a captured trace; rename it.&lt;br&gt;• The phase of the average is the mean direction; with positions far apart it means little.&lt;br&gt;• The coherence is the mean (average) or the lower one (difference).</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;保存したトレースから、新しいトレースを作ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;2 つの方法&lt;/b&gt;&lt;br&gt;・&lt;b&gt;平均&lt;/b&gt;：2 本以上にチェックを入れます。周波数ごとにレベル（dB）を平均します。客席の何か所かで測ったときに使います。1 か所の測定には、その席だけのへこみが出ることがあります。平均すると、多くの人が聞く音が分かります。&lt;br&gt;・&lt;b&gt;差&lt;/b&gt;：2 本を選びます。周波数ごとに、1 本目が 2 本目より何 dB 大きい（＋）か小さい（−）かを示します。変えたことの効果（EQ の前と後）や、2 つのスピーカーの違いを見るのに使います。0 dB は同じという意味です。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・結果は取り込んだトレースと同じように一覧に加わります。名前を変えておきます。&lt;br&gt;・平均の位相は向きの平均です。離れた位置どうしでは、あまり意味がありません。&lt;br&gt;・コヒーレンスは、平均では平均、差では低いほうです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1068" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Opens a small menu for this meter.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Change…&lt;/b&gt;: opens the meter settings: &lt;b&gt;Input&lt;/b&gt;, &lt;b&gt;Reading&lt;/b&gt;, &lt;b&gt;Weighting&lt;/b&gt;, &lt;b&gt;Leq time&lt;/b&gt;, &lt;b&gt;Show large&lt;/b&gt;.&lt;br&gt;• &lt;b&gt;Move earlier&lt;/b&gt; / &lt;b&gt;Move later&lt;/b&gt;: moves the meter one place forward or back in the order (left to right, then the next line). Not available at the first or last place.&lt;br&gt;• &lt;b&gt;Show large&lt;/b&gt;: makes the number bigger and the meter twice as wide.&lt;br&gt;• &lt;b&gt;Remove&lt;/b&gt;: removes the meter, after asking once. Add it again with &lt;b&gt;＋ Add a meter&lt;/b&gt; if needed.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Changing a meter does not interrupt the measurement. All readings are calculated all the time, so a changed meter shows its value at once (e.g. Leq since the start keeps its time).&lt;br&gt;• The meters and their order are remembered.&lt;br&gt;• Put the most important reading first and show it large.&lt;br&gt;&lt;br&gt;&lt;b&gt;Quick switches&lt;/b&gt;&lt;br&gt;The buttons at the bottom of each meter change it at once: &lt;b&gt;A / C / Z&lt;/b&gt; the frequency weighting, &lt;b&gt;Fast / Slow / Leq&lt;/b&gt; what it shows. The bar shows the level, and &lt;b&gt;Max&lt;/b&gt; the highest Fast level since the last reset (same weighting).</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;このメーター用の小さなメニューを開きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;選べること&lt;/b&gt;&lt;br&gt;・&lt;b&gt;変更…&lt;/b&gt;：メーターの設定を開きます（&lt;b&gt;入力&lt;/b&gt;・&lt;b&gt;値&lt;/b&gt;・&lt;b&gt;重み付け&lt;/b&gt;・&lt;b&gt;Leq の積分時間&lt;/b&gt;・&lt;b&gt;大きく表示&lt;/b&gt;）。&lt;br&gt;・&lt;b&gt;前へ移動&lt;/b&gt;／&lt;b&gt;後ろへ移動&lt;/b&gt;：並び順を 1 つ前・後ろにします（左から右、次の行へと並びます）。先頭・最後では選べません。&lt;br&gt;・&lt;b&gt;大きく表示&lt;/b&gt;：数字を大きくし、メーターの幅を 2 倍にします。&lt;br&gt;・&lt;b&gt;削除&lt;/b&gt;：1 度確認してから、メーターを消します。必要なら&lt;b&gt;＋ メーターを追加&lt;/b&gt;で作り直します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・メーターを変えても、測定は止まりません。すべての値を常に計算しているので、変えたメーターにもすぐ値が出ます（例：測定開始からの Leq は、時間がそのまま続きます）。&lt;br&gt;・メーターと並び順は覚えています。&lt;br&gt;・いちばん大事な値を先頭に置き、大きく表示にすると見やすくなります。&lt;br&gt;&lt;br&gt;&lt;b&gt;すぐに切り替える&lt;/b&gt;&lt;br&gt;各メーターの下のボタンで、その場で切り替えられます。&lt;b&gt;A・C・Z&lt;/b&gt; は周波数の重み付け、&lt;b&gt;Fast・Slow・Leq&lt;/b&gt; は表示する値です。バーはレベル、&lt;b&gt;最大&lt;/b&gt;は最後のリセットからの Fast のいちばん大きい値（同じ重み付け）です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1085" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Which measurement mic this meter shows. The list contains the inputs set to &lt;b&gt;Measurement mic&lt;/b&gt; in &lt;b&gt;I/O setup&lt;/b&gt;, with their names. The meter's dot has the colour of that input.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• With one mic, there is only one choice.&lt;br&gt;• With several mics (e.g. one at the mixing position and one at the stage edge), add a meter for each and choose the input here.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Only calibrated mics show dB SPL; others show dBFS and "SPL not calibrated".&lt;br&gt;• If an input is later set to something else, its meter shows "Not a measurement mic now" until you change the input back or choose another one.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;このメーターが、どの測定マイクの値を表示するかです。一覧には、&lt;b&gt;I/Oセットアップ&lt;/b&gt;で&lt;b&gt;測定マイク&lt;/b&gt;にした入力が、その名前で出ます。メーターの丸い印は、その入力の色になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・マイクが 1 本なら、選べるのは 1 つだけです。&lt;br&gt;・マイクが複数あるとき（例：ミキサーの位置と舞台の前）は、マイクごとにメーターを追加し、ここで入力を選びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・dB SPL で表示されるのは、校正したマイクだけです。校正していないマイクは dBFS で表示され、「音圧基準は未校正」と出ます。&lt;br&gt;・あとでその入力の用途を変えると、メーターに「今は測定マイクではありません」と出ます。入力を元に戻すか、別の入力を選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1095" />
        <source>Weighting (meter)</source>
        <translation>重み付け（メーター）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1096" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How the frequencies are counted in this reading. The ear hears low and very high sounds less well at normal levels; weighting copies this.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;A&lt;/b&gt;: as the ear hears. The usual choice for Fast, Slow and Leq, for noise limits, background noise and audience exposure. Shown as dB(A), e.g. L&lt;sub&gt;Aeq&lt;/sub&gt;.&lt;br&gt;• &lt;b&gt;C&lt;/b&gt;: keeps the low frequencies. Use it for &lt;b&gt;Peak&lt;/b&gt; (L&lt;sub&gt;Cpeak&lt;/sub&gt;) and for watching the bass of loud music (L&lt;sub&gt;Ceq&lt;/sub&gt;).&lt;br&gt;• &lt;b&gt;Z&lt;/b&gt;: no weighting, all frequencies equally. For technical checks, e.g. comparing with an instrument set to Z.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical pairs&lt;/b&gt;&lt;br&gt;• Event level: L&lt;sub&gt;Aeq&lt;/sub&gt; and L&lt;sub&gt;Ceq&lt;/sub&gt; side by side. A large difference (more than about 10 dB) means there is a lot of bass.&lt;br&gt;• Hearing protection: L&lt;sub&gt;Aeq&lt;/sub&gt; over time and L&lt;sub&gt;Cpeak&lt;/sub&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistake&lt;/b&gt;&lt;br&gt;Comparing an A value with a C or Z value. Always compare readings with the same weighting, also with other sound level meters.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;このメーターの周波数重み付けです。通常のレベルの音では、耳は低域と超高域を感じにくくなります。重み付けは、この耳の特性を近似したものです。&lt;br&gt;&lt;br&gt;&lt;b&gt;選択肢&lt;/b&gt;&lt;br&gt;・&lt;b&gt;A&lt;/b&gt;：耳の感じ方に近い重み付けです。Fast・Slow・Leq では通常これを使います（騒音の基準、暗騒音、聴衆の騒音曝露）。dB(A) と書き、例：L&lt;sub&gt;Aeq&lt;/sub&gt;。&lt;br&gt;・&lt;b&gt;C&lt;/b&gt;：低域も残します。&lt;b&gt;ピーク&lt;/b&gt;（L&lt;sub&gt;Cpeak&lt;/sub&gt;）や、大音量の音楽の低域を見るとき（L&lt;sub&gt;Ceq&lt;/sub&gt;）に使います。&lt;br&gt;・&lt;b&gt;Z&lt;/b&gt;：重み付けなしで、すべての周波数を均等に扱います。技術的な確認に使います（例：Z に設定した測定器と比べる）。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある組み合わせ&lt;/b&gt;&lt;br&gt;・イベントのレベル管理：L&lt;sub&gt;Aeq&lt;/sub&gt; と L&lt;sub&gt;Ceq&lt;/sub&gt; を並べます。差が大きい（約 10 dB より大きい）ときは、低域が多い音です。&lt;br&gt;・耳を守るため：時間を決めた L&lt;sub&gt;Aeq&lt;/sub&gt; と L&lt;sub&gt;Cpeak&lt;/sub&gt;。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;A の値と C や Z の値を比べてしまう。ほかの騒音計と比べるときも、必ず同じ重み付けどうしで比べます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1110" />
        <source>Leq time</source>
        <translation>Leq の積分時間</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1111" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Over which time the Leq (equivalent level) of this meter is averaged. It can be chosen only when &lt;b&gt;Reading&lt;/b&gt; is &lt;b&gt;Leq&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Since the start&lt;/b&gt;: from the start of the measurement (or the last &lt;b&gt;Reset&lt;/b&gt;) until now. The time is shown on the screen. Use it for the level of a whole show, a rehearsal or a working day.&lt;br&gt;• &lt;b&gt;Last 1 s&lt;/b&gt; to &lt;b&gt;Last 1 h&lt;/b&gt; (1 s, 10 s, 1 min, 5 min, 10 min, 15 min, 30 min, 1 h): a moving window; it always shows the most recent time span and keeps moving.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Last 15 min&lt;/b&gt;: a common rule at concerts and events; watch it during the show and keep it under the agreed limit.&lt;br&gt;• &lt;b&gt;Last 1 h&lt;/b&gt;: for noise limits given per hour, and for audience exposure.&lt;br&gt;• &lt;b&gt;Last 1 min&lt;/b&gt;: quick feedback for the mixing engineer: "am I getting louder?"&lt;br&gt;• &lt;b&gt;Last 1 s / 10 s&lt;/b&gt;: a calm version of Fast.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Until the window is full (e.g. the first 15 minutes after starting), the value covers only the time measured so far. The &lt;b&gt;Reset&lt;/b&gt; button does not clear the moving windows; &lt;b&gt;■ Stop&lt;/b&gt; does.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;このメーターの Leq（等価騒音レベル）を、どの時間で平均するかです。&lt;b&gt;値&lt;/b&gt;が&lt;b&gt;Leq&lt;/b&gt;のときだけ選べます。&lt;br&gt;&lt;br&gt;&lt;b&gt;選択肢&lt;/b&gt;&lt;br&gt;・&lt;b&gt;測定開始から&lt;/b&gt;：測定を始めたとき（または最後に&lt;b&gt;リセット&lt;/b&gt;したとき）から今までです。経過時間が画面に出ます。公演全体、リハーサル、1 日の作業の騒音曝露の管理に使います。&lt;br&gt;・&lt;b&gt;直近 1 秒&lt;/b&gt;〜&lt;b&gt;直近 1 時間&lt;/b&gt;（1 秒・10 秒・1 分・5 分・10 分・15 分・30 分・1 時間）：移動平均です。常に直近のその時間の平均を表示し、時間とともに更新されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よく使う時間&lt;/b&gt;&lt;br&gt;・&lt;b&gt;直近 15 分&lt;/b&gt;：コンサートやイベントでよく使われる基準です。本番中に見て、決めた上限を超えないようにします。&lt;br&gt;・&lt;b&gt;直近 1 時間&lt;/b&gt;：1 時間ごとに決められた騒音の基準や、聴衆の騒音曝露の管理に。&lt;br&gt;・&lt;b&gt;直近 1 分&lt;/b&gt;：オペレーターが「だんだん大きくなっていないか」をすぐ確認するために。&lt;br&gt;・&lt;b&gt;直近 1 秒／10 秒&lt;/b&gt;：Fast より安定した値として。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;選んだ時間がたつまで（例：始めてから最初の 15 分）は、それまでに測った時間だけの平均になります。&lt;b&gt;リセット&lt;/b&gt;ボタンでは移動平均はクリアされません。&lt;b&gt;■ 停止&lt;/b&gt;ではクリアされます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1126" />
        <source>Show large</source>
        <translation>大きく表示</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1127" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Makes this meter stand out: the number is about one and a half times bigger, and the meter takes two places in the row (when the window is wide enough for two meters side by side).&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• In the meter settings: tick &lt;b&gt;Show large&lt;/b&gt;.&lt;br&gt;• Or quickly from &lt;b&gt;Edit&lt;/b&gt; → &lt;b&gt;Show large&lt;/b&gt; (click again to switch back).&lt;br&gt;&lt;br&gt;&lt;b&gt;When it helps&lt;/b&gt;&lt;br&gt;• The one reading everybody must watch, e.g. L&lt;sub&gt;Aeq&lt;/sub&gt; over the last 15 minutes during a concert.&lt;br&gt;• Reading the screen from a distance; combine it with &lt;b&gt;Full screen&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Tip&lt;/b&gt;&lt;br&gt;Show only one or two meters large; if all are large, none stands out. Move the large one to the first place with &lt;b&gt;Move earlier&lt;/b&gt;.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;このメーターを目立たせます。数字が約 1.5 倍の大きさになり、メーターが横に 2 つ分の場所を使います（ウィンドウが、メーターを 2 つ並べられる幅のとき）。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・メーターの設定で、&lt;b&gt;大きく表示&lt;/b&gt;にチェックを入れます。&lt;br&gt;・または、&lt;b&gt;編集&lt;/b&gt; → &lt;b&gt;大きく表示&lt;/b&gt;ですぐに切り替えます（もう一度選ぶと元に戻ります）。&lt;br&gt;&lt;br&gt;&lt;b&gt;役に立つとき&lt;/b&gt;&lt;br&gt;・全員が見るべき 1 つの値。例：コンサート中の直近 15 分の L&lt;sub&gt;Aeq&lt;/sub&gt;。&lt;br&gt;・離れた場所から画面を読むとき。&lt;b&gt;全画面&lt;/b&gt;と組み合わせます。&lt;br&gt;&lt;br&gt;&lt;b&gt;こつ&lt;/b&gt;&lt;br&gt;大きく表示するのは 1〜2 個にします。全部大きくすると、どれも目立ちません。&lt;b&gt;前へ移動&lt;/b&gt;で、大きいメーターを先頭に置きます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1138" />
        <source>Audio system</source>
        <translation>オーディオドライバー</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1168" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Opens the settings window of the manufacturer's driver. There you set what the driver decides itself: the &lt;b&gt;buffer size&lt;/b&gt;, often the &lt;b&gt;sample rate&lt;/b&gt; and the &lt;b&gt;clock source&lt;/b&gt; (internal, or from another device). The window belongs to the driver, so it looks different for every manufacturer and is not translated by AudioProbe.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use&lt;/b&gt;&lt;br&gt;1. Stop the measurement (&lt;b&gt;■ Stop&lt;/b&gt;): while measuring, I/O setup can only be looked at.&lt;br&gt;2. Choose the manufacturer's driver in &lt;b&gt;Audio system&lt;/b&gt;.&lt;br&gt;3. Press &lt;b&gt;Driver settings…&lt;/b&gt; and change what you need in the driver's window.&lt;br&gt;4. Close it and press &lt;b&gt;OK&lt;/b&gt;, then start the measurement (&lt;b&gt;▶ Measure&lt;/b&gt;) with the new settings.&lt;br&gt;If the driver's settings are changed by another program while measuring, the driver restarts the stream; AudioProbe then starts again automatically.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Some drivers open a separate program (a mixer or control software) instead of a small window.&lt;br&gt;• Only one manufacturer's driver can be used at a time: while its window is open, another program may not be able to use the interface.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;メーカーのドライバーの設定画面を開きます。ドライバーが自分で決めるもの、つまり&lt;b&gt;バッファーサイズ&lt;/b&gt;、多くの場合&lt;b&gt;サンプリング周波数&lt;/b&gt;、&lt;b&gt;クロックソース&lt;/b&gt;（内部か、外部の機器か）をそこで設定します。画面はドライバーのものなので、メーカーごとに見た目が違い、AudioProbe では翻訳されません。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 測定を止めます（&lt;b&gt;■ 停止&lt;/b&gt;）。測定中の I/Oセットアップは表示のみで、変更できません。&lt;br&gt;2. &lt;b&gt;オーディオドライバー&lt;/b&gt;でメーカーのドライバーを選びます。&lt;br&gt;3. &lt;b&gt;ドライバーの設定…&lt;/b&gt;を押し、ドライバーの画面で必要なところを変えます。&lt;br&gt;4. 閉じてから &lt;b&gt;OK&lt;/b&gt; を押し、新しい設定で測定を始めます（&lt;b&gt;▶ 測定&lt;/b&gt;）。&lt;br&gt;測定中にほかのプログラムからドライバーの設定が変えられると、ドライバーがリセットを要求します。そのときは AudioProbe が自動で測定を再開します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・設定ダイアログではなく、別のプログラム（ミキサーや操作用のソフト）が開くドライバーもあります。&lt;br&gt;・メーカーのドライバーは同時に 1 つしか使えません。設定画面を開いている間、ほかのプログラムからそのオーディオインターフェースを使えないことがあります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1183" />
        <source>Input device</source>
        <translation>入力デバイス</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1201" />
        <source>Output device</source>
        <translation>出力デバイス</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1215" />
        <source>Sample rate</source>
        <translation>サンプリング周波数</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1216" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How many times per second the input is measured (sampled). The highest frequency that can be measured is half of it: 48 kHz reaches 24 kHz, 44.1 kHz reaches about 22 kHz. The graphs show up to 20 kHz at most.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;48 kHz&lt;/b&gt; (the default) is right for almost all sound work.&lt;br&gt;• 44.1 kHz is fine too. 88.2 kHz and higher only make the computer work harder; they do not add anything inside the hearing range.&lt;br&gt;• The list shows the rates the input device offers.&lt;br&gt;&lt;br&gt;&lt;b&gt;Match the other settings&lt;/b&gt;&lt;br&gt;• Set the same rate on the interface, in its own settings, and on the mixer or processor connected digitally.&lt;br&gt;• If the device cannot use the chosen rate, it runs at its own rate instead. The rate actually in use is shown at the top of the main window, e.g. "48 kHz · buffer 512".&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;A different rate in the interface or the system settings can cause clicks, dropouts, or no sound at all. When changing it, check the top bar after pressing &lt;b&gt;OK&lt;/b&gt;.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;1 秒あたりに入力を標本化（サンプリング）する回数です。測定できる上限の周波数は、その半分です。48 kHz なら 24 kHz まで、44.1 kHz なら約 22 kHz までです。グラフは最大 20 kHz まで表示します。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;48 kHz&lt;/b&gt;（初期値）で、ほとんどの音響の仕事に足ります。&lt;br&gt;・44.1 kHz でもかまいません。88.2 kHz 以上はパソコンの負担が増えるだけで、可聴帯域では何も変わりません。&lt;br&gt;・一覧には、入力デバイスが使える値が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;ほかの設定と合わせる&lt;/b&gt;&lt;br&gt;・オーディオインターフェース自体の設定や、デジタルでつないだミキサー・プロセッサーも、同じ値にします。&lt;br&gt;・選んだ値をデバイスが使えないときは、デバイス側の値で動作します。実際に使っている値は、メイン画面の上に出ます（例：「48 kHz · バッファー 512」）。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;オーディオインターフェースやパソコンの設定と値がちがうと、プチッという音・音切れ・音が来ないなどが起きます。変えたときは、&lt;b&gt;OK&lt;/b&gt; の後に画面上の表示を確かめます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1230" />
        <source>Buffer size</source>
        <translation>バッファーサイズ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1247" />
        <source>Input name</source>
        <translation>入力の名前</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1248" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A name for this input, shown on its card, in the graphs, in traces and in messages. The row header on the left (In 1, In 2 …) is the input number of the interface.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Click the cell and type. Leave it empty to use the number, e.g. "In 1".&lt;br&gt;• Use names that say what is connected: "Mic FOH", "Mic stage left", "Ref L".&lt;br&gt;• Names are saved for each input device, so they come back when you connect the same interface again.&lt;br&gt;&lt;br&gt;&lt;b&gt;Caution&lt;/b&gt;&lt;br&gt;The name is only a label. The input number is what counts: check that the mic is really plugged into that number on the interface. A wrong number is a very common reason for "no sound".</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;この入力の名前です。入力カード・グラフ・トレース・メッセージに使われます。左の行の見出し（入力 1、入力 2…）が、オーディオインターフェースの入力の番号です。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・欄をクリックして入力します。空欄なら番号（例：「入力 1」）になります。&lt;br&gt;・何がつながっているか分かる名前にします（例：「マイク FOH」「マイク 下手」「基準 L」）。&lt;br&gt;・名前は入力デバイスごとに保存されるので、同じオーディオインターフェースをつなぎ直すと戻ってきます。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;名前はただのラベルです。大事なのは入力の番号です。マイクが本当にオーディオインターフェースのその番号に差さっているか確かめてください。番号の間違いは「音が来ない」のよくある原因です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1258" />
        <source>Use of the input</source>
        <translation>入力の用途</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1259" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;What this input is used for. At the start, In 1 is &lt;b&gt;Measurement mic&lt;/b&gt;, In 2 is &lt;b&gt;Reference signal&lt;/b&gt;, and the others are &lt;b&gt;Not used&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Measurement mic&lt;/b&gt;: a microphone that picks up the sound in the room. Its mic profile and sound level calibration are used.&lt;br&gt;• &lt;b&gt;Reference signal&lt;/b&gt;: the signal sent into the sound system, brought back to this input by cable. It is the "before" in the transfer function.&lt;br&gt;• &lt;b&gt;Not used&lt;/b&gt;: the input is ignored. It gets no card and is not analysed.&lt;br&gt;&lt;br&gt;&lt;b&gt;How the screens use them&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Spectrum&lt;/b&gt;: shows every input in use. Mics are shown at the start and the reference is hidden; the white average line uses the mics only.&lt;br&gt;• &lt;b&gt;Transfer function&lt;/b&gt;: needs one reference and at least one mic. Each mic is compared with the reference and gets its own curve. If several inputs are set to Reference signal, only the first one is used.&lt;br&gt;• &lt;b&gt;Sound level&lt;/b&gt;: uses the measurement mics only.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Leaving unused inputs as Measurement mic: the warning "No sound from …" keeps appearing. Set them to Not used.&lt;br&gt;• Setting the reference to Not used: the transfer function shows nothing.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;この入力を何に使うかを決めます。最初は、入力 1 が&lt;b&gt;測定マイク&lt;/b&gt;、入力 2 が&lt;b&gt;リファレンス&lt;/b&gt;、ほかは&lt;b&gt;未使用&lt;/b&gt;になっています。&lt;br&gt;&lt;br&gt;&lt;b&gt;選択肢&lt;/b&gt;&lt;br&gt;・&lt;b&gt;測定マイク&lt;/b&gt;：測定点の音を拾うマイクです。この入力のマイクの設定と音圧基準の校正が使われます。&lt;br&gt;・&lt;b&gt;リファレンス&lt;/b&gt;（基準信号）：音響システムに送った信号を、ケーブルでこの入力に戻したもの（ループバック）です。トランスファー（周波数特性）の比較の基準になります。&lt;br&gt;・&lt;b&gt;未使用&lt;/b&gt;：この入力は無視されます。カードも出ず、解析もしません。&lt;br&gt;&lt;br&gt;&lt;b&gt;画面ごとの使われ方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;スペクトラム&lt;/b&gt;：使っている入力をすべて表示します。最初は測定マイクを表示し、リファレンスは非表示にしています。白い平均の線は測定マイクだけから求めます。&lt;br&gt;・&lt;b&gt;トランスファー&lt;/b&gt;：リファレンス 1 つと、測定マイク 1 つ以上が必要です。測定マイクごとにリファレンスと比べ、それぞれの線が出ます。リファレンスを複数にしても、使うのは最初の 1 つだけです。&lt;br&gt;・&lt;b&gt;SPL（音圧）&lt;/b&gt;：測定マイクだけを使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・使っていない入力を測定マイクのままにする：「…から音が来ていません」という警告が出続けます。&lt;b&gt;未使用&lt;/b&gt;にします。&lt;br&gt;・リファレンスを&lt;b&gt;未使用&lt;/b&gt;にしてしまう：トランスファーに何も表示されません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1275" />
        <source>Microphone on this input</source>
        <translation>この入力のマイク</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1276" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Which registered measurement mic is plugged into this input. Mics are registered in &lt;b&gt;Measurement mic settings&lt;/b&gt;. It can be chosen only when the use is &lt;b&gt;Measurement mic&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;What it does&lt;/b&gt;&lt;br&gt;• If the mic has a frequency response, the measurements of this input are corrected with it, so the mic's own colour is removed.&lt;br&gt;• The input card shows how exact the measurement is, e.g. "Maker calibration · Sound calibrator" or "Response not corrected · SPL not calibrated".&lt;br&gt;• The mic name is stored with every trace, so you know later which mic was used.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Register the mic first, then choose it here.&lt;br&gt;• &lt;b&gt;None&lt;/b&gt;: no correction. Fine for a quick check, but the high frequencies may be off by several dB.&lt;br&gt;• If you move a mic to another input, change this setting too.&lt;br&gt;&lt;br&gt;&lt;b&gt;Note&lt;/b&gt;&lt;br&gt;The sound level calibration (&lt;b&gt;SPL calibration&lt;/b&gt;) belongs to the input, not to the mic. After changing the mic or the input gain, calibrate again.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;この入力に、登録したどの測定マイクがつながっているかを選びます。マイクは&lt;b&gt;測定マイク設定&lt;/b&gt;で登録します。用途が&lt;b&gt;測定マイク&lt;/b&gt;のときだけ選べます。&lt;br&gt;&lt;br&gt;&lt;b&gt;何が変わる？&lt;/b&gt;&lt;br&gt;・マイクに周波数特性があれば、この入力の測定結果をそれで補正し、マイク固有の特性を取り除きます。&lt;br&gt;・入力カードに、補正と校正の状態が出ます（例：「メーカー校正 · 音響校正器」「特性の補正なし · 音圧基準は未校正」）。&lt;br&gt;・トレースにマイクの名前が残るので、あとでどのマイクで測ったか分かります。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・先にマイクを登録してから、ここで選びます。&lt;br&gt;・&lt;b&gt;なし&lt;/b&gt;：補正しません。手早く確かめるには十分ですが、高い周波数が数 dB ずれることがあります。&lt;br&gt;・マイクを別の入力に差し替えたときは、ここも変えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;注意&lt;/b&gt;&lt;br&gt;&lt;b&gt;音圧基準の校正&lt;/b&gt;は、マイクではなく入力ごとに覚えます。マイクや入力ゲインを変えたら、校正し直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1290" />
        <source>Output name</source>
        <translation>出力の名前</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1291" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A name for this output of the output device. The row header on the left (Out 1, Out 2 …) is the output number of the interface. The name is shown where you choose the outputs of the &lt;b&gt;signal generator&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Click the cell and type. Leave it empty to use the number, e.g. "Out 1".&lt;br&gt;• Name outputs after what they feed: "Main L", "Sub", "Loop to In 2".&lt;br&gt;• Names are saved for each output device.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why it helps&lt;/b&gt;&lt;br&gt;With clear names you do not send pink noise to the wrong loudspeaker by mistake. Still, check the cabling: the name does not change where the signal goes.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;出力デバイスの、この出力の名前です。左の行の見出し（出力 1、出力 2…）が、オーディオインターフェースの出力の番号です。名前は、&lt;b&gt;シグナルジェネレーター&lt;/b&gt;で出力先を選ぶところに出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・欄をクリックして入力します。空欄なら番号（例：「出力 1」）になります。&lt;br&gt;・何につながっているか分かる名前にします（例：「メイン L」「サブ」「入力 2 へ戻し」）。&lt;br&gt;・名前は出力デバイスごとに保存されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;役に立つ理由&lt;/b&gt;&lt;br&gt;分かりやすい名前にしておくと、間違ったスピーカーにピンクノイズを出してしまうことを防げます。ただし、名前を変えても信号の行き先は変わりません。配線も確かめてください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1301" />
        <source>Setup wizard</source>
        <translation>セットアップウィザード</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1313" />
        <source>&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Input device&lt;/b&gt;: the interface with the measurement mic.&lt;br&gt;• &lt;b&gt;Output device&lt;/b&gt;: usually the same interface; it sends the test signal.&lt;br&gt;• &lt;b&gt;Next&lt;/b&gt; becomes available when an input device is chosen.&lt;br&gt;&lt;br&gt;&lt;b&gt;Set for you&lt;/b&gt;&lt;br&gt;The audio driver, the sample rate (48 kHz) and the buffer size are chosen automatically; change them later in &lt;b&gt;I/O setup&lt;/b&gt; if needed.&lt;br&gt;&lt;br&gt;&lt;b&gt;If the interface is not in the list&lt;/b&gt;&lt;br&gt;Connect it and switch it on, install its driver, then run the wizard again from &lt;b&gt;Settings → Setup wizard…&lt;/b&gt;. Do not use the computer's built-in microphone for measuring.</source>
        <translation>&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;入力デバイス&lt;/b&gt;：測定マイクをつなぐインターフェースです。&lt;br&gt;・&lt;b&gt;出力デバイス&lt;/b&gt;：通常は同じインターフェースです。テスト信号を出します。&lt;br&gt;・入力デバイスを選ぶと&lt;b&gt;次へ&lt;/b&gt;を押せます。&lt;br&gt;&lt;br&gt;&lt;b&gt;自動で決まるもの&lt;/b&gt;&lt;br&gt;オーディオドライバー・サンプリング周波数（48 kHz）・バッファーサイズは自動で決まります。必要ならあとで&lt;b&gt;I/Oセットアップ&lt;/b&gt;で変えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;一覧に出てこないとき&lt;/b&gt;&lt;br&gt;機器をつないで電源を入れ、ドライバーをインストールしてから、&lt;b&gt;設定 → セットアップウィザード…&lt;/b&gt;でやり直します。パソコン内蔵のマイクは測定に使わないでください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1330" />
        <source>New microphone</source>
        <translation>新しいマイク</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1331" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Starts an empty form for a new microphone. The list on the left shows it as "(new)" until you save it. Today's date is filled in, and the cursor waits in &lt;b&gt;Maker&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;＋ New microphone&lt;/b&gt;.&lt;br&gt;2. Enter the maker and the model (the name is made from them).&lt;br&gt;3. Add what you know: serial number, specifications, sensitivity, frequency response.&lt;br&gt;4. Press &lt;b&gt;Save&lt;/b&gt;. Only then is the microphone kept and can be chosen in &lt;b&gt;I/O setup&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Register each microphone once, then reuse it in every measurement.&lt;br&gt;• Two microphones of the same model should be two entries, each with its own serial number and calibration.&lt;br&gt;• If the form of another microphone has unsaved changes, you are asked first whether to save them.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;新しいマイクのための、空の入力欄を出します。保存するまで、左の一覧には「（新規）」と表示されます。日付には今日が入り、&lt;b&gt;メーカー&lt;/b&gt;の欄から入力できる状態になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;＋ 新しいマイク&lt;/b&gt;を押します。&lt;br&gt;2. メーカーと型番を入れます（名前はそこから作られます）。&lt;br&gt;3. 分かることを入れます：シリアル番号、仕様、感度、周波数特性。&lt;br&gt;4. &lt;b&gt;保存&lt;/b&gt;を押します。保存して初めてマイクが残り、&lt;b&gt;I/Oセットアップ&lt;/b&gt;で選べるようになります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・マイクは 1 回登録すれば、そのあとの測定で何度でも使えます。&lt;br&gt;・同じ型番のマイクが 2 本あるときは、別々に登録します。シリアル番号と校正は 1 本ずつ違うからです。&lt;br&gt;・ほかのマイクの変更を保存していないときは、先に保存するかどうかを聞かれます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1343" />
        <source>Import a microphone</source>
        <translation>マイクの読み込み</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1344" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Reads a microphone file (&lt;b&gt;.apmic&lt;/b&gt;) and adds it to the list. The file holds everything about one microphone: maker, model, serial number, sensitivity, specifications and frequency response.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;• You registered the microphone on another computer and exported it there.&lt;br&gt;• A colleague gives you the file of a microphone you borrow from them.&lt;br&gt;• You kept a copy as a backup.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;Import…&lt;/b&gt; and choose the .apmic file.&lt;br&gt;2. The microphone is added and saved at once; no need to press Save.&lt;br&gt;3. Choose it in &lt;b&gt;I/O setup&lt;/b&gt; for the input it is plugged into.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Importing the same file twice makes two entries. Delete the one you do not need.&lt;br&gt;• A maker's calibration file (.txt, .cal, .frd …) is not a microphone file. Read it with &lt;b&gt;Read calibration file…&lt;/b&gt; inside a microphone instead.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;マイクのファイル（&lt;b&gt;.apmic&lt;/b&gt;）を読み、一覧に加えます。このファイルには、マイク 1 本の情報がすべて入っています：メーカー、型番、シリアル番号、感度、仕様、周波数特性。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに使う？&lt;/b&gt;&lt;br&gt;・ほかの PC で登録し、そこで書き出したマイクを使うとき。&lt;br&gt;・借りたマイクのファイルを、仲間からもらったとき。&lt;br&gt;・バックアップとして残しておいたファイルを戻すとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;読み込み…&lt;/b&gt;を押し、.apmic のファイルを選びます。&lt;br&gt;2. マイクが一覧に加わり、その場で保存されます。&lt;b&gt;保存&lt;/b&gt;を押す必要はありません。&lt;br&gt;3. &lt;b&gt;I/Oセットアップ&lt;/b&gt;で、マイクを差している入力に選びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・同じファイルを 2 回読み込むと、2 つ登録されます。いらないほうを削除します。&lt;br&gt;・メーカーの校正ファイル（.txt・.cal・.frd など）は、マイクのファイルではありません。マイクを選んでから&lt;b&gt;校正ファイルを読み込む…&lt;/b&gt;で読み込みます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1357" />
        <source>Export a microphone</source>
        <translation>マイクの書き出し</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1358" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Saves the selected microphone as one file (&lt;b&gt;.apmic&lt;/b&gt;), with everything registered for it. The file name is taken from the microphone's name.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;• To use the same microphone on another computer (then &lt;b&gt;Import…&lt;/b&gt; it there).&lt;br&gt;• To give the calibration of a microphone to a colleague who uses it.&lt;br&gt;• To keep a backup, for example on a USB stick or a shared folder.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The button works only for a saved microphone. If there are unsaved changes, you are asked to save them first, so that the file holds the latest state.&lt;br&gt;• The file is plain text (JSON). It can be opened later by newer versions of AudioProbe.&lt;br&gt;• After calibrating a microphone again, export it again so that other computers get the new values.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;選んでいるマイクを、登録した内容ごと 1 つのファイル（&lt;b&gt;.apmic&lt;/b&gt;）に保存します。ファイル名は、マイクの名前から付けられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに使う？&lt;/b&gt;&lt;br&gt;・同じマイクをほかの PC で使うとき（そちらで&lt;b&gt;読み込み…&lt;/b&gt;をします）。&lt;br&gt;・マイクを使う仲間に、そのマイクの校正を渡すとき。&lt;br&gt;・USB メモリーや共有フォルダーにバックアップを残すとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・保存したマイクだけ書き出せます。保存していない変更があるときは、先に保存するかどうかを聞かれます。ファイルが最新の内容になるようにするためです。&lt;br&gt;・ファイルはテキスト（JSON）です。新しい版の AudioProbe でも開けます。&lt;br&gt;・マイクを校正し直したら、もう一度書き出します。ほかの PC にも新しい値を渡すためです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1369" />
        <source>Delete a microphone</source>
        <translation>マイクの削除</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1381" />
        <source>Maker</source>
        <translation>メーカー</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1382" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The company that made the microphone, as printed on its body, box or data sheet.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Type the name as the maker writes it, always the same way, so that the list stays easy to read.&lt;br&gt;• Together with &lt;b&gt;Model&lt;/b&gt;, it fills in the &lt;b&gt;Name&lt;/b&gt; automatically.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Maker and model are kept with the microphone and in exported files. They help you later to find the right data sheet or calibration file.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイクを作った会社の名前です。本体・箱・データシートに書いてあるとおりに入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・メーカーの書き方どおりに、毎回同じ書き方で入れます。一覧が見やすくなります。&lt;br&gt;・&lt;b&gt;型番&lt;/b&gt;と合わせて、&lt;b&gt;名前&lt;/b&gt;が自動で入ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;メーカーと型番はマイクと一緒に保存され、書き出したファイルにも入ります。あとで正しいデータシートや校正ファイルを探すときの手がかりになります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1390" />
        <source>Model</source>
        <translation>型番</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1391" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The model name or number of the microphone, as printed on it or in the data sheet.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Copy it exactly, including letters and hyphens. Models with almost the same name can sound very different.&lt;br&gt;• Together with &lt;b&gt;Maker&lt;/b&gt;, it fills in the &lt;b&gt;Name&lt;/b&gt; automatically.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;Many models exist in versions (for example a newer edition with a letter added). A data sheet of the wrong version gives a wrong response and sensitivity, so check the exact model before using its graph or numbers.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイクの型番（製品の名前や番号）です。本体やデータシートに書いてあるとおりに入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・文字やハイフンも含めて、そのまま写します。名前がよく似た型番でも、音はかなり違うことがあります。&lt;br&gt;・&lt;b&gt;メーカー&lt;/b&gt;と合わせて、&lt;b&gt;名前&lt;/b&gt;が自動で入ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;同じ型番に、いくつかの版（後ろに文字が付いた新しい版など）があることがよくあります。違う版のデータシートを使うと、周波数特性や感度がずれます。グラフや数値を使う前に、型番が正しいか確かめます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1400" />
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1401" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The name shown in the microphone list, in the "Microphone" column of &lt;b&gt;I/O setup&lt;/b&gt;, and on the input card while measuring.&lt;br&gt;&lt;br&gt;&lt;b&gt;How it is filled in&lt;/b&gt;&lt;br&gt;• As you type &lt;b&gt;Maker&lt;/b&gt; and &lt;b&gt;Model&lt;/b&gt;, the name follows them (e.g. maker + model).&lt;br&gt;• When you type your own name, it no longer changes by itself.&lt;br&gt;• If you leave it empty, maker + model are used when saving.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good names&lt;/b&gt;&lt;br&gt;With several microphones of the same model, add something that tells them apart, for example "… #1", "… #2" or the last digits of the serial number. Then you can see at a glance which one is on which input.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイクの一覧、&lt;b&gt;I/Oセットアップ&lt;/b&gt;の「マイク」の欄、測定中の入力カードに表示される名前です。&lt;br&gt;&lt;br&gt;&lt;b&gt;入り方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;メーカー&lt;/b&gt;と&lt;b&gt;型番&lt;/b&gt;を入れると、名前がそれに合わせて入ります（メーカー＋型番）。&lt;br&gt;・自分で名前を入れると、そのあとは自動では変わりません。&lt;br&gt;・空のまま保存すると、メーカー＋型番が使われます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よい名前の付け方&lt;/b&gt;&lt;br&gt;同じ型番のマイクが何本かあるときは、見分けられる言葉を足します。例：「… 1 号」「… 2 号」、シリアル番号の下数桁。どの入力にどのマイクがつながっているか、ひと目で分かります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1411" />
        <source>Serial number</source>
        <translation>シリアル番号</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1412" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The number that identifies this one microphone, printed on its body (often near the connector) and on its calibration sheet.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why it matters&lt;/b&gt;&lt;br&gt;A maker's calibration file belongs to one single microphone, not to the model. Two microphones of the same model differ by a few dB at some frequencies. The serial number tells you which file and which entry belong to which microphone.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Copy it from the microphone and check that it matches the number in the calibration file or sheet.&lt;br&gt;• Label the microphone case with the same name you use here.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;Using the calibration file of another microphone of the same model. The measurement then shows that microphone's small bumps instead of the sound.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイク 1 本ずつに付いている番号です。本体（端子の近くが多い）や校正証明書に書いてあります。&lt;br&gt;&lt;br&gt;&lt;b&gt;なぜ大切？&lt;/b&gt;&lt;br&gt;メーカーの校正ファイルは、型番ではなく、マイク 1 本に対して作られています。同じ型番でも、周波数によっては数 dB 違います。シリアル番号で、どのファイルとどの登録がどのマイクのものかを確かめられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・マイク本体から写し、校正ファイルや校正証明書の番号と同じか確かめます。&lt;br&gt;・マイクのケースにも、ここで使う名前を書いておきます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;同じ型番の、別のマイクの校正ファイルを使ってしまうこと。そうすると、音ではなく別のマイクの小さな山や谷が測定に出てしまいます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1423" />
        <source>Type</source>
        <translation>種類</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1424" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How the microphone works. It is kept for your record; it does not change the calculations.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Measurement microphone&lt;/b&gt;: small omnidirectional condenser made for measuring; flat response, usually with a calibration file. The best choice.&lt;br&gt;• &lt;b&gt;Condenser&lt;/b&gt;: needs phantom power (48 V); used for vocals and instruments.&lt;br&gt;• &lt;b&gt;Electret condenser&lt;/b&gt;: a condenser type with a built-in charge; most small measurement microphones and many lapel microphones.&lt;br&gt;• &lt;b&gt;Dynamic&lt;/b&gt;: no power needed, robust, typical for stage vocals; low sensitivity, not flat.&lt;br&gt;• &lt;b&gt;Not known&lt;/b&gt; / &lt;b&gt;Other&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why record it&lt;/b&gt;&lt;br&gt;It reminds you how far to trust the results. A measurement microphone with a calibration file is exact; a dynamic vocal microphone only gives a rough picture, even with a response entered. Condenser and electret types need phantom power: switch it on before measuring or calibrating.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイクの方式です。記録のためのもので、計算には使いません。&lt;br&gt;&lt;br&gt;&lt;b&gt;選べるもの&lt;/b&gt;&lt;br&gt;・&lt;b&gt;測定用マイク&lt;/b&gt;：測定のために作られた、小さな無指向性のコンデンサーマイクです。特性がフラットで、通常校正ファイルが付いています。いちばんよい選択です。&lt;br&gt;・&lt;b&gt;コンデンサー&lt;/b&gt;：ファンタム電源（48 V）が必要です。ボーカルや楽器に使います。&lt;br&gt;・&lt;b&gt;エレクトレット・コンデンサー&lt;/b&gt;：コンデンサーの一種です。小型の測定用マイクの多くや、ピンマイクの多くがこれです。&lt;br&gt;・&lt;b&gt;ダイナミック&lt;/b&gt;：電源がいらず丈夫で、ステージのボーカル用によく使います。感度が低く、特性はフラットではありません。&lt;br&gt;・&lt;b&gt;不明&lt;/b&gt;・&lt;b&gt;その他&lt;/b&gt;。&lt;br&gt;&lt;br&gt;&lt;b&gt;なぜ記録する？&lt;/b&gt;&lt;br&gt;結果をどこまで信じてよいかの目安になります。校正ファイルのある測定用マイクは正確です。ダイナミックのボーカル用マイクは、特性を入れても大まかな目安にしかなりません。コンデンサーとエレクトレットはファンタム電源が必要です。測定や校正の前に入れておきます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1437" />
        <source>Polar pattern</source>
        <translation>指向性</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1438" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;From which directions the microphone picks up sound. It is kept for your record; it does not change the calculations.&lt;br&gt;&lt;br&gt;&lt;b&gt;The choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Omnidirectional&lt;/b&gt;: from all directions equally. Measurement microphones are omnidirectional.&lt;br&gt;• &lt;b&gt;Cardioid&lt;/b&gt;: mainly from the front, little from behind. Most vocal microphones.&lt;br&gt;• &lt;b&gt;Supercardioid&lt;/b&gt; / &lt;b&gt;Hypercardioid&lt;/b&gt;: narrower at the front, with a small pickup behind.&lt;br&gt;• &lt;b&gt;Figure-8&lt;/b&gt;: front and back, not the sides.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to aim for measuring&lt;/b&gt;&lt;br&gt;• Omnidirectional measurement microphone: point it at the loudspeaker (0°) when its calibration is for 0°; point it up (90°) when you use a 90° calibration file.&lt;br&gt;• Directional microphone: point it straight at the loudspeaker. Its response changes with angle and, close up, the bass rises (proximity effect), so keep at least about 1 m away.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistake&lt;/b&gt;&lt;br&gt;Using a cardioid vocal microphone to measure a room: it hears the reflections from behind much less, so the result looks drier and different from what the audience hears.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイクが、どの方向からの音を拾うかです。記録のためのもので、計算には使いません。&lt;br&gt;&lt;br&gt;&lt;b&gt;選べるもの&lt;/b&gt;&lt;br&gt;・&lt;b&gt;無指向性&lt;/b&gt;：すべての方向から同じように拾います。測定用マイクは無指向性です。&lt;br&gt;・&lt;b&gt;単一指向性（カーディオイド）&lt;/b&gt;：主に前から拾い、後ろからはあまり拾いません。ボーカル用マイクの多くがこれです。&lt;br&gt;・&lt;b&gt;スーパーカーディオイド&lt;/b&gt;・&lt;b&gt;ハイパーカーディオイド&lt;/b&gt;：前の範囲がさらに狭く、後ろからも少し拾います。&lt;br&gt;・&lt;b&gt;双指向性&lt;/b&gt;：前と後ろから拾い、横からは拾いません。&lt;br&gt;&lt;br&gt;&lt;b&gt;測るときの向け方&lt;/b&gt;&lt;br&gt;・無指向性の測定用マイク：校正が 0° 用ならスピーカーに向けます。90° 用の校正ファイルを使うときは、真上に向けます。&lt;br&gt;・指向性のあるマイク：スピーカーにまっすぐ向けます。角度で特性が変わり、近いと低域が持ち上がる（近接効果）ので、1 m くらいは離します。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;単一指向性のボーカル用マイクで空間を測ること。後ろからの反射をあまり拾わないので、客席で聞こえる音とは違う、響きの少ない結果になります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1453" />
        <source>Frequency range</source>
        <translation>周波数特性</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1454" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The lowest and highest frequency the microphone picks up within its tolerance, from the data sheet. Enter the low end in the first field and the high end in the second, in Hz.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to enter it&lt;/b&gt;&lt;br&gt;• "50 Hz – 15 kHz" → 50 and 15000 (write kHz as Hz: 15 kHz = 15000).&lt;br&gt;• "20 – 20,000 Hz ±1 dB" → 20 and 20000, and 1 in &lt;b&gt;Tolerance&lt;/b&gt;.&lt;br&gt;• If only one end is given, enter only that one.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical values&lt;/b&gt;&lt;br&gt;• Measurement microphone: 20 Hz – 20 kHz, often more.&lt;br&gt;• Vocal dynamic microphone: about 50 Hz – 15 kHz.&lt;br&gt;• Vocal condenser: about 40 Hz – 18 kHz.&lt;br&gt;&lt;br&gt;&lt;b&gt;What it is used for&lt;/b&gt;&lt;br&gt;&lt;b&gt;Make the response from these specifications&lt;/b&gt; needs at least one end. Outside the range the made response falls, so measurements there are raised to make up for it. Do not trust results far outside the range: the microphone hears almost nothing there.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;データシートに記載された周波数特性の範囲（許容差の中に収まる下限と上限の周波数）です。左の欄に低いほう、右の欄に高いほうを Hz で入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;入れ方&lt;/b&gt;&lt;br&gt;・「50 Hz～15 kHz」→ 50 と 15000（kHz は Hz に直します。15 kHz ＝ 15000）。&lt;br&gt;・「20～20,000 Hz ±1 dB」→ 20 と 20000。&lt;b&gt;許容差&lt;/b&gt;には 1 を入れます。&lt;br&gt;・片方しか書いていなければ、そちらだけ入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある値&lt;/b&gt;&lt;br&gt;・測定用マイク：20 Hz～20 kHz、またはそれより広い。&lt;br&gt;・ボーカル用ダイナミック：50 Hz～15 kHz くらい。&lt;br&gt;・ボーカル用コンデンサー：40 Hz～18 kHz くらい。&lt;br&gt;&lt;br&gt;&lt;b&gt;何に使う？&lt;/b&gt;&lt;br&gt;&lt;b&gt;この仕様から特性を作る&lt;/b&gt;には、少なくとも片方が必要です。作った特性は範囲の外で下がるので、そこでの測定値はその分持ち上げて補正されます。範囲から大きく外れた所の結果は信頼しないでください。マイクがほとんど音を拾っていないからです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1467" />
        <source>Tolerance</source>
        <translation>許容差</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1468" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How far the real response may differ from flat inside the frequency range, from the data sheet. "±3 dB" means: between the two ends, each frequency is within 3 dB above or below.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to enter it&lt;/b&gt;&lt;br&gt;• "±3 dB" → 3. Enter only the number; the sign does not matter.&lt;br&gt;• Not given → leave it empty ("none"); 3 dB is then assumed.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical values&lt;/b&gt;&lt;br&gt;• Measurement microphone: ±1 to ±2 dB.&lt;br&gt;• Vocal and instrument microphones: often not given, or ±3 dB.&lt;br&gt;&lt;br&gt;&lt;b&gt;What it is used for&lt;/b&gt;&lt;br&gt;When the response is made from the specifications, it is down by this amount at the two ends of the range. A smaller tolerance means a microphone you can trust more, but the made response is still only a rough guide.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;データシートにある、周波数特性の範囲の中で、実際の特性がフラットからどれだけずれてよいかです。「±3 dB」は、範囲の中のどの周波数も、上下 3 dB 以内に入っているという意味です。&lt;br&gt;&lt;br&gt;&lt;b&gt;入れ方&lt;/b&gt;&lt;br&gt;・「±3 dB」→ 3。数字だけ入れます。符号は関係ありません。&lt;br&gt;・書いていない → 空のまま（「なし」）にします。その場合は 3 dB とみなします。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある値&lt;/b&gt;&lt;br&gt;・測定用マイク：±1～±2 dB。&lt;br&gt;・ボーカル用・楽器用マイク：書いていないか、±3 dB のことが多い。&lt;br&gt;&lt;br&gt;&lt;b&gt;何に使う？&lt;/b&gt;&lt;br&gt;仕様から特性を作るとき、範囲の両端でこの値だけ下がる形になります。許容差が小さいほど信頼できるマイクですが、作った特性はあくまで大まかな目安です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1479" />
        <source>Sensitivity</source>
        <translation>感度</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1480" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How much voltage the microphone gives for a sound of 1 pascal (94 dB SPL). A higher number means a stronger signal for the same sound.&lt;br&gt;&lt;br&gt;&lt;b&gt;Units&lt;/b&gt;&lt;br&gt;• &lt;b&gt;mV/Pa&lt;/b&gt;: millivolts per pascal.&lt;br&gt;• &lt;b&gt;dBV/Pa&lt;/b&gt;: the same in decibels re 1 V; always negative. dBV/Pa = 20 × log&lt;sub&gt;10&lt;/sub&gt;(mV/Pa ÷ 1000).&lt;br&gt;• Examples: −56 dBV/Pa = 1.6 mV/Pa, −40 dBV/Pa = 10 mV/Pa, −34 dBV/Pa ≈ 20 mV/Pa, −26 dBV/Pa ≈ 50 mV/Pa.&lt;br&gt;• Changing the unit converts the number. In dBV/Pa you may leave out the minus sign; it is always read as negative.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical values&lt;/b&gt;&lt;br&gt;• Measurement microphone: about 10–50 mV/Pa.&lt;br&gt;• Vocal condenser: about 5–25 mV/Pa.&lt;br&gt;• Dynamic vocal microphone: about 1–3 mV/Pa (about −60 to −50 dBV/Pa).&lt;br&gt;&lt;br&gt;&lt;b&gt;Where it is used&lt;/b&gt;&lt;br&gt;In &lt;b&gt;SPL calibration&lt;/b&gt; → &lt;b&gt;From the sensitivity&lt;/b&gt;, the value is filled in for the input this microphone is on, to calculate dB SPL without a calibrator. When a calibration file contains a sensitivity, it is filled in here if the field is empty. Some data sheets give it in dB re 1 V/µbar: those numbers are 20 dB lower; add 20 to get dBV/Pa.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;1 パスカル（94 dB SPL）の音を受けたときに、マイクが出す電圧です。数値が大きいほど、同じ音でも大きな信号が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;単位&lt;/b&gt;&lt;br&gt;・&lt;b&gt;mV/Pa&lt;/b&gt;：1 パスカルあたりのミリボルト。&lt;br&gt;・&lt;b&gt;dBV/Pa&lt;/b&gt;：同じものを 1 V を基準に dB で表したもので、常にマイナスです。dBV/Pa ＝ 20 × log&lt;sub&gt;10&lt;/sub&gt;（mV/Pa ÷ 1000）。&lt;br&gt;・例：−56 dBV/Pa ＝ 1.6 mV/Pa、−40 dBV/Pa ＝ 10 mV/Pa、−34 dBV/Pa ≒ 20 mV/Pa、−26 dBV/Pa ≒ 50 mV/Pa。&lt;br&gt;・単位を切り替えると、数値も換算されます。dBV/Pa ではマイナスを省いてもかまいません。常にマイナスとして扱います。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある値&lt;/b&gt;&lt;br&gt;・測定用マイク：10～50 mV/Pa くらい。&lt;br&gt;・ボーカル用コンデンサー：5～25 mV/Pa くらい。&lt;br&gt;・ボーカル用ダイナミック：1～3 mV/Pa くらい（−60～−50 dBV/Pa くらい）。&lt;br&gt;&lt;br&gt;&lt;b&gt;どこで使う？&lt;/b&gt;&lt;br&gt;&lt;b&gt;音圧基準の校正&lt;/b&gt;の&lt;b&gt;感度から計算&lt;/b&gt;で、このマイクをつないだ入力の値として自動で入り、音響校正器なしで dB SPL を計算するのに使います。校正ファイルに感度が書いてあれば、この欄が空のときに自動で入ります。データシートによっては dB re 1 V/µbar で書いてあります。その数値は 20 dB 小さいので、20 を足すと dBV/Pa になります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1495" />
        <source>Rise in the highs</source>
        <translation>高域の持ち上がり</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1496" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Many vocal microphones have a broad bump in the upper middle (the "presence peak") to make the voice clearer. Some data sheets give it as a number, e.g. "+4 dB at 5 kHz".&lt;br&gt;&lt;br&gt;&lt;b&gt;How to enter it&lt;/b&gt;&lt;br&gt;• First field: the height in dB (e.g. 4). Second field: the centre frequency in Hz (e.g. 5000).&lt;br&gt;• Both are needed; otherwise it is ignored.&lt;br&gt;• A negative height makes a dip instead.&lt;br&gt;• Leave both empty when the data sheet does not mention it.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical values&lt;/b&gt;&lt;br&gt;Vocal microphones: about +3 to +6 dB, centred between 3 and 8 kHz. Measurement microphones: none.&lt;br&gt;&lt;br&gt;&lt;b&gt;What it is used for&lt;/b&gt;&lt;br&gt;&lt;b&gt;Make the response from these specifications&lt;/b&gt; adds a smooth bell about one and a half octaves wide at that frequency. If the data sheet has a graph, tracing it is better than this number.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ボーカル用マイクの多くは、声をはっきりさせるために、中高域になだらかな山（プレゼンスピーク）を持っています。データシートに「5 kHz で +4 dB」のように数値で書いてあることがあります。&lt;br&gt;&lt;br&gt;&lt;b&gt;入れ方&lt;/b&gt;&lt;br&gt;・左の欄：高さ（dB。例 4）。右の欄：中心の周波数（Hz。例 5000）。&lt;br&gt;・両方そろわないと使われません。&lt;br&gt;・マイナスの値を入れると、山ではなく谷になります。&lt;br&gt;・データシートに書いていなければ、両方とも空のままにします。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある値&lt;/b&gt;&lt;br&gt;ボーカル用マイク：+3～+6 dB くらい、中心は 3～8 kHz。測定用マイク：なし。&lt;br&gt;&lt;br&gt;&lt;b&gt;何に使う？&lt;/b&gt;&lt;br&gt;&lt;b&gt;この仕様から特性を作る&lt;/b&gt;で、その周波数に幅 1.5 オクターブくらいのなだらかな山を足します。データシートにグラフがあるときは、この数値よりグラフをなぞるほうが正確です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1508" />
        <source>Make the response from these specifications</source>
        <translation>この仕様から特性を作る</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1509" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Makes a frequency response from the numbers in the specifications: flat inside the &lt;b&gt;Frequency range&lt;/b&gt;, falling gently outside it (down by the &lt;b&gt;Tolerance&lt;/b&gt; at each end), plus the &lt;b&gt;Rise in the highs&lt;/b&gt; if entered. The curve appears in the graph below.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Enter at least one end of the frequency range.&lt;br&gt;2. Enter the tolerance and the rise in the highs if the data sheet gives them.&lt;br&gt;3. Press the button. If the microphone already has a response, you are asked before it is replaced.&lt;br&gt;4. &lt;b&gt;How it was made&lt;/b&gt; is set to "From the specifications (rough)" and the date to today.&lt;br&gt;5. Press &lt;b&gt;Save&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;Only when there is no calibration file and no response graph. It is the least exact way. The ends of the range are what it corrects most; the bumps in between are not known.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistake&lt;/b&gt;&lt;br&gt;Pressing it for a microphone that has a calibration file: the exact response is replaced by a rough one. If that happens, press &lt;b&gt;Close&lt;/b&gt; and do not save, or read the file again.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;仕様の数値から周波数特性を作ります。&lt;b&gt;周波数特性&lt;/b&gt;の範囲の中はフラット、範囲の外はゆるやかに下がる形です（範囲の両端で&lt;b&gt;許容差&lt;/b&gt;の分だけ下がります）。&lt;b&gt;高域の持ち上がり&lt;/b&gt;を入れていれば、それも足します。曲線は下のグラフに表示されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 周波数特性の範囲を、少なくとも片方入れます。&lt;br&gt;2. データシートにあれば、許容差と高域の持ち上がりも入れます。&lt;br&gt;3. ボタンを押します。すでに特性があるときは、置き換えてよいかを聞かれます。&lt;br&gt;4. &lt;b&gt;作成方法&lt;/b&gt;は「仕様の数値から（大まか）」に、日付は今日になります。&lt;br&gt;5. &lt;b&gt;保存&lt;/b&gt;を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに使う？&lt;/b&gt;&lt;br&gt;校正ファイルも周波数特性のグラフもないときだけ使います。いちばん正確さの低い方法です。主に補正されるのは範囲の両端で、その間の山や谷は分かりません。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;校正ファイルのあるマイクで押してしまうこと。正確な特性が、大まかな特性に置き換わります。そのときは保存せずに閉じるか、もう一度校正ファイルを読み込みます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1524" />
        <source>Read calibration file</source>
        <translation>校正ファイルを読み込む</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1553" />
        <source>Trace the data sheet graph / edit</source>
        <translation>データシートのグラフをなぞる・手動で修正</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1570" />
        <source>Date</source>
        <translation>日付</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1571" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The date the frequency response was made: the calibration date, or the day you traced or made it.&lt;br&gt;&lt;br&gt;&lt;b&gt;How it is filled in&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Read calibration file…&lt;/b&gt;: the date of the file.&lt;br&gt;• Tracing a picture or &lt;b&gt;Make the response from these specifications&lt;/b&gt;: today.&lt;br&gt;• You can change it by hand; press the arrow to pick it from a calendar. Enter the date printed on the calibration sheet if it differs.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why it matters&lt;/b&gt;&lt;br&gt;Microphones change slowly with age, knocks, heat and humidity. A calibration that is several years old may be a little off. Many people calibrate measurement microphones again about once a year.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;周波数特性を作った日です。校正した日、またはなぞった日・作った日です。&lt;br&gt;&lt;br&gt;&lt;b&gt;入り方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;校正ファイルを読み込む…&lt;/b&gt;：ファイルの日付が入ります。&lt;br&gt;・画像をなぞったとき、&lt;b&gt;この仕様から特性を作る&lt;/b&gt;：今日の日付が入ります。&lt;br&gt;・手で変えることもできます。矢印を押すとカレンダーから選べます。校正証明書に書いてある日付と違うときは、そちらを入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;なぜ大切？&lt;/b&gt;&lt;br&gt;マイクは、年月・衝撃・熱・湿気で少しずつ変わります。何年も前の校正は、少しずれているかもしれません。測定用マイクは、年に 1 回くらい校正し直すことが多いです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1581" />
        <source>Source</source>
        <translation>出典</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1582" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Where the frequency response came from, as a note for yourself and others: the calibration file name, the data sheet name, or who calibrated it.&lt;br&gt;&lt;br&gt;&lt;b&gt;How it is filled in&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Read calibration file…&lt;/b&gt;: the file name.&lt;br&gt;• Tracing a picture: the picture's file name.&lt;br&gt;• &lt;b&gt;Make the response from these specifications&lt;/b&gt;: "Specifications", if empty.&lt;br&gt;• You can type anything, e.g. "Calibration sheet 2026-03, serial 1234" or "Data sheet rev. B, page 2".&lt;br&gt;&lt;br&gt;&lt;b&gt;Why it matters&lt;/b&gt;&lt;br&gt;Months later, it tells you which document the correction is based on, and whether it is time to look for a newer one.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;周波数特性が何に基づいているかのメモです。校正ファイル名、データシートの名前、校正した所などを書きます。自分やほかの人のための記録です。&lt;br&gt;&lt;br&gt;&lt;b&gt;入り方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;校正ファイルを読み込む…&lt;/b&gt;：ファイル名が入ります。&lt;br&gt;・画像をなぞったとき：画像のファイル名が入ります。&lt;br&gt;・&lt;b&gt;この仕様から特性を作る&lt;/b&gt;：空なら「仕様」が入ります。&lt;br&gt;・自由に書けます。例：「校正証明書 2026-03 シリアル 1234」「データシート B 版 2 ページ」。&lt;br&gt;&lt;br&gt;&lt;b&gt;なぜ大切？&lt;/b&gt;&lt;br&gt;何か月もたってから、補正が何に基づいているか、新しいデータシートを探す時期かどうかが分かります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1592" />
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1593" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Keeps the microphone as it is in the form: information, specifications, sensitivity, frequency response, how it was made, date and source. The button lights up when there are unsaved changes.&lt;br&gt;&lt;br&gt;&lt;b&gt;Where it is saved&lt;/b&gt;&lt;br&gt;One file (.apmic) per microphone in the application's data folder (folder "mics"). Saved microphones are available in &lt;b&gt;I/O setup&lt;/b&gt; and in &lt;b&gt;SPL calibration&lt;/b&gt;, and stay after restarting.&lt;br&gt;&lt;br&gt;&lt;b&gt;Unsaved changes&lt;/b&gt;&lt;br&gt;When you choose another microphone, press &lt;b&gt;＋ New microphone&lt;/b&gt;, &lt;b&gt;Import…&lt;/b&gt;, &lt;b&gt;Export…&lt;/b&gt; or close the window with unsaved changes, you are asked: &lt;b&gt;Save&lt;/b&gt;, &lt;b&gt;Discard&lt;/b&gt; (go back to the saved state) or &lt;b&gt;Cancel&lt;/b&gt; (stay here).&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Nothing can be saved without a name: enter the maker and model, or a name.&lt;br&gt;• After reading a calibration file or tracing a graph, the new response is not kept until you press Save.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;入力欄のとおりにマイクを保存します。情報、仕様、感度、周波数特性、作り方、日付、出典のすべてです。保存していない変更があるときに、ボタンが押せるようになります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どこに保存される？&lt;/b&gt;&lt;br&gt;アプリのデータフォルダーの「mics」フォルダーに、マイク 1 本につき 1 つのファイル（.apmic）で保存されます。保存したマイクは&lt;b&gt;I/Oセットアップ&lt;/b&gt;と&lt;b&gt;音圧基準の校正&lt;/b&gt;で使え、アプリを終了しても残ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;保存していない変更&lt;/b&gt;&lt;br&gt;変更を保存しないまま、別のマイクを選ぶ、&lt;b&gt;＋ 新しいマイク&lt;/b&gt;・&lt;b&gt;読み込み…&lt;/b&gt;・&lt;b&gt;書き出し…&lt;/b&gt;を押す、画面を閉じる、のどれかをすると、&lt;b&gt;保存&lt;/b&gt;・&lt;b&gt;破棄&lt;/b&gt;（保存した状態に戻す）・&lt;b&gt;キャンセル&lt;/b&gt;（そのまま続ける）を聞かれます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・名前がないと保存できません。メーカーと型番、または名前を入れます。&lt;br&gt;・校正ファイルを読み込んだり、グラフをなぞったりしたあとも、&lt;b&gt;保存&lt;/b&gt;を押すまで新しい特性は残りません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1606" />
        <source>Open a picture of the data sheet</source>
        <translation>データシートの画像を開く</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1607" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Opens a picture of the frequency response graph, to trace it. Pictures only: PNG, JPEG, BMP or WebP. A PDF data sheet cannot be opened directly; take a screenshot of the graph instead. That is enough.&lt;br&gt;&lt;br&gt;&lt;b&gt;A good picture&lt;/b&gt;&lt;br&gt;• As large and sharp as you can: zoom in on the PDF before taking the screenshot.&lt;br&gt;• Straight: a scan or screenshot, not a photo taken at an angle. The picture is only moved and stretched, not turned or straightened.&lt;br&gt;• The whole grid with its frequency and dB numbers must be in the picture. Extra margins do not matter.&lt;br&gt;&lt;br&gt;&lt;b&gt;After opening&lt;/b&gt;&lt;br&gt;The window goes to &lt;b&gt;1 Line up the graph&lt;/b&gt; and places the markers A and B near the corners. Transparent parts of the picture are shown as white paper.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• A graph whose frequency axis is not logarithmic cannot be lined up exactly.&lt;br&gt;• A blurred photo makes automatic tracing pick up noise; correct it by hand.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;なぞるために、周波数特性のグラフの画像を開きます。開けるのは画像だけです（PNG・JPEG・BMP・WebP）。PDF のデータシートは直接開けません。グラフのスクリーンショットで十分です。&lt;br&gt;&lt;br&gt;&lt;b&gt;よい画像&lt;/b&gt;&lt;br&gt;・できるだけ大きく、はっきりと：PDF を拡大してからスクリーンショットを撮ります。&lt;br&gt;・まっすぐに：スキャンかスクリーンショットにします。斜めから撮った写真は使えません。画像は動かして伸び縮みさせるだけで、回したりゆがみを直したりはしません。&lt;br&gt;・周波数と dB の数字を含めて、目盛り全体が入っていること。余白が多いのはかまいません。&lt;br&gt;&lt;br&gt;&lt;b&gt;開いたあと&lt;/b&gt;&lt;br&gt;&lt;b&gt;1 位置合わせ&lt;/b&gt;に切り替わり、マーカー A と B が角の近くに置かれます。画像の透明な部分は、白い紙として表示されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・周波数の目盛りが対数でないグラフは、正確に合わせられません。&lt;br&gt;・ぼやけた写真だと、自動でなぞったときに余計なものを拾います。手で直します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1620" />
        <source>Markers A and B</source>
        <translation>マーカー A と B</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1621" />
        <source>&lt;b&gt;What are they?&lt;/b&gt;&lt;br&gt;Two points on the picture whose frequency and dB you know. &lt;b&gt;A (lower left)&lt;/b&gt; is pink, &lt;b&gt;B (upper right)&lt;/b&gt; is teal. From them, AudioProbe knows the scale of the picture and lays its grid on the editor's grid.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use them&lt;/b&gt;&lt;br&gt;1. Drag A onto a grid crossing near the lower left, B onto one near the upper right. Clicking anywhere moves the nearer marker there. A 4× magnifier appears while you drag.&lt;br&gt;2. Enter the values printed there: Hz in the Hz field (20 kHz = 20000), dB in the dB field. Start values: A = 20 Hz, −20 dB; B = 20000 Hz, +20 dB.&lt;br&gt;3. Go to &lt;b&gt;2 Trace&lt;/b&gt; and check that the lines lie on each other.&lt;br&gt;&lt;br&gt;&lt;b&gt;Rules&lt;/b&gt;&lt;br&gt;• The two points must be clearly apart in both directions. &lt;b&gt;Trace automatically&lt;/b&gt; stays off until the frequencies differ enough (more than about a third of an octave), the dB values differ, and the markers are not on top of each other.&lt;br&gt;• Put the markers on grid crossings with printed values, not on the curve.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Entering 20 for 20 kHz: B must be 20000.&lt;br&gt;• Graphs in absolute dB (e.g. −40 to −60 dBV/Pa): the editor shows only ±30 dB around 0. Enter the values relative to the level at 1 kHz: if the curve is at −50 at 1 kHz, a line printed −40 is entered as +10 and −60 as −10.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;画像の上の、周波数と dB が分かっている 2 つの点です。&lt;b&gt;A（左下）&lt;/b&gt;はピンク、&lt;b&gt;B（右上）&lt;/b&gt;はティールです。この 2 点から画像の目盛りの幅が分かり、データシートの目盛りをエディターの目盛りに重ねます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. A を左下近くの目盛りの交点へ、B を右上近くの交点へドラッグします。どこかをクリックすると、近いほうのマーカーがそこへ動きます。ドラッグ中は 4 倍の拡大鏡が出ます。&lt;br&gt;2. そこに書いてある値を入れます。Hz の欄には Hz で（20 kHz ＝ 20000）、dB の欄には dB で入れます。最初の値：A ＝ 20 Hz・−20 dB、B ＝ 20000 Hz・+20 dB。&lt;br&gt;3. &lt;b&gt;2 なぞる&lt;/b&gt;に進み、線が重なっているか確かめます。&lt;br&gt;&lt;br&gt;&lt;b&gt;決まり&lt;/b&gt;&lt;br&gt;・2 つの点は、縦にも横にもはっきり離します。周波数が十分に違う（1/3 オクターブくらいより大きい）、dB が違う、マーカーが重なっていない、の 3 つがそろうまで、&lt;b&gt;自動でなぞる&lt;/b&gt;は押せません。&lt;br&gt;・マーカーは曲線の上ではなく、値が書いてある目盛りの交点に置きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・20 kHz のつもりで 20 と入れる：B は 20000 です。&lt;br&gt;・目盛りが絶対値（例：−40～−60 dBV/Pa）のグラフ：エディターは 0 を中心に最大 ±30 dB しか表示しません。1 kHz の値を基準にした差で入れます。1 kHz で −50 なら、−40 の線は +10、−60 の線は −10 と入れます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1638" />
        <source>Zoom and move the picture</source>
        <translation>拡大と移動</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1639" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;In &lt;b&gt;1 Line up the graph&lt;/b&gt;, you can enlarge the picture to place the markers exactly on the grid lines.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Mouse wheel&lt;/b&gt;: zoom in or out around the pointer, up to 12×.&lt;br&gt;• &lt;b&gt;Right button&lt;/b&gt; (or middle button) held down: move the picture.&lt;br&gt;• Zoom all the way out to see the whole picture centred again.&lt;br&gt;• While a marker is dragged, a round &lt;b&gt;magnifier&lt;/b&gt; shows the spot 4× larger with a cross, so that you can see the exact crossing.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Zooming changes only the view, not the alignment. In &lt;b&gt;2 Trace&lt;/b&gt; the wheel does nothing; the picture there always follows the editor's grid.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;&lt;b&gt;1 位置合わせ&lt;/b&gt;では、画像を拡大して、マーカーを目盛りの線にぴったり置けます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;マウスホイール&lt;/b&gt;：マウスの位置を中心に拡大・縮小します（最大 12 倍）。&lt;br&gt;・&lt;b&gt;右ボタン&lt;/b&gt;（または中ボタン）を押したまま動かす：画像を動かします。&lt;br&gt;・いちばん小さくすると、画像全体が中央に戻ります。&lt;br&gt;・マーカーをドラッグしている間は、丸い&lt;b&gt;拡大鏡&lt;/b&gt;が出て、その場所を 4 倍の大きさで十字と一緒に見せます。交点の位置を正確に確かめられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;拡大は見え方を変えるだけで、位置合わせは変わりません。&lt;b&gt;2 なぞる&lt;/b&gt;ではホイールは使えません。そこでは画像はいつもエディターの目盛りに合わせて表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1649" />
        <source>Points</source>
        <translation>点の数</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1650" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How many points the response has: one point per 1/3, 1/6, 1/12 or 1/24 octave, from 20 Hz to 20 kHz. 1/6 octave means 6 points for every doubling of frequency, about 60 points in all.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which to choose&lt;/b&gt;&lt;br&gt;• &lt;b&gt;1/6 octave&lt;/b&gt; (default): enough for most data sheet graphs.&lt;br&gt;• &lt;b&gt;1/12 octave&lt;/b&gt;: for curves with narrow peaks or dips, e.g. in the highs.&lt;br&gt;• &lt;b&gt;1/24 octave&lt;/b&gt;: only for very detailed graphs; harder to correct by hand.&lt;br&gt;• &lt;b&gt;1/3 octave&lt;/b&gt;: for very smooth curves, or quick drawing by hand.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Changing it keeps the shape of the present curve: the new points are read from the old curve. Going from fine to coarse loses detail, and going back does not bring it back. Choose it before tracing.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;特性を何個の点で表すかです。20 Hz～20 kHz を、1/3・1/6・1/12・1/24 オクターブごとに 1 点で表します。1/6 オクターブは、周波数が 2 倍になるごとに 6 点で、全部で 60 点くらいです。&lt;br&gt;&lt;br&gt;&lt;b&gt;選び方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;1/6 オクターブ&lt;/b&gt;（最初の値）：たいていのデータシートのグラフは、これで十分です。&lt;br&gt;・&lt;b&gt;1/12 オクターブ&lt;/b&gt;：高域などに細い山や谷がある曲線に。&lt;br&gt;・&lt;b&gt;1/24 オクターブ&lt;/b&gt;：とても細かいグラフだけに。手で直すのは難しくなります。&lt;br&gt;・&lt;b&gt;1/3 オクターブ&lt;/b&gt;：とてもなだらかな曲線や、手で手早く描くときに。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;切り替えても、今の曲線の形は残ります（新しい点は、今の曲線から読み取ります）。細かいほうから粗いほうへ変えると細かい形は消え、戻しても元には戻りません。なぞる前に決めておきます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1661" />
        <source>Range</source>
        <translation>範囲</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1662" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The dB scale of the editor: ±10, ±20 or ±30 dB around 0.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which to choose&lt;/b&gt;&lt;br&gt;• Choose it so that the whole curve fits, with a little room.&lt;br&gt;• &lt;b&gt;±20 dB&lt;/b&gt; (default) suits most microphone graphs.&lt;br&gt;• &lt;b&gt;±10 dB&lt;/b&gt;: for flat curves (measurement microphones), to draw small differences more exactly.&lt;br&gt;• &lt;b&gt;±30 dB&lt;/b&gt;: for curves that fall a lot at the ends.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Points cannot be drawn beyond the range, and &lt;b&gt;Trace automatically&lt;/b&gt; searches only within it: a curve that goes outside is cut at the edge.&lt;br&gt;• The range does not have to match the data sheet: the picture is lined up by the markers, not by the range.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;エディターの dB の目盛りの幅です。0 を中心に ±10・±20・±30 dB から選びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;選び方&lt;/b&gt;&lt;br&gt;・曲線全体が少し余裕をもって入るように選びます。&lt;br&gt;・&lt;b&gt;±20 dB&lt;/b&gt;（最初の値）：たいていのマイクのグラフに合います。&lt;br&gt;・&lt;b&gt;±10 dB&lt;/b&gt;：フラットな曲線（測定用マイク）に。小さな差をより正確に描けます。&lt;br&gt;・&lt;b&gt;±30 dB&lt;/b&gt;：両端で大きく下がる曲線に。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・範囲の外には点を描けません。&lt;b&gt;自動でなぞる&lt;/b&gt;も範囲の中だけを探します。はみ出す曲線は、端で切れてしまいます。&lt;br&gt;・データシートの目盛りと同じにする必要はありません。画像は範囲ではなく、マーカー A・B で合わせています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1672" />
        <source>Picture</source>
        <translation>画像</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1673" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How strongly the data sheet picture shows behind the curve in &lt;b&gt;2 Trace&lt;/b&gt;, from 0 (hidden) to full. It starts at 70%.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Turn it up to see the printed curve clearly while correcting.&lt;br&gt;• Turn it down, or to 0, to check your own curve without the picture.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;It changes only the view: the response and automatic tracing are not affected. In &lt;b&gt;1 Line up the graph&lt;/b&gt; the picture is always shown fully.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;&lt;b&gt;2 なぞる&lt;/b&gt;で、曲線の後ろに見えるデータシートの画像の濃さです。0（見えない）から最大まで変えられます。最初は 70% です。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・直すときにデータシートの曲線をはっきり見たいときは、濃くします。&lt;br&gt;・画像なしで自分の曲線を確かめたいときは、薄くするか 0 にします。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;見え方を変えるだけです。特性や、自動でなぞる結果は変わりません。&lt;b&gt;1 位置合わせ&lt;/b&gt;では、画像はいつも濃さ最大で表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1681" />
        <source>Hide faint marks</source>
        <translation>薄い線を消す</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1682" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The picture is shown on the dark editor with the paper removed: black lines become white, coloured lines keep their colour. This slider hides faint marks (thin grid lines, small text, light grey), so that the thick response line stands out.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Move it right until the grid and text fade but the response line stays clear. It starts at 40.&lt;br&gt;• If the response line itself starts to break up, move it back to the left.&lt;br&gt;• Light-coloured curves (e.g. pale blue) may vanish early: keep the slider low for them.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;It changes only how the picture looks. &lt;b&gt;Trace automatically&lt;/b&gt; always reads the original picture, so this slider does not change its result.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;画像は、紙の白を消して、暗いエディターの上に表示されます。黒い線は白に、色の付いた線はその色のままになります。このスライダーで薄い線（細い目盛りの線、小さな文字、薄い灰色）を消し、太い特性の線を目立たせます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・目盛りや文字が薄くなり、特性の線ははっきり残るところまで右に動かします。最初は 40 です。&lt;br&gt;・特性の線までとぎれ始めたら、左に戻します。&lt;br&gt;・薄い色の曲線（薄い青など）は早く消えてしまうことがあります。そのときは低めにします。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;画像の見え方を変えるだけです。&lt;b&gt;自動でなぞる&lt;/b&gt;はいつも元の画像を読むので、このスライダーで結果は変わりません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1693" />
        <source>Set 1 kHz to 0 dB</source>
        <translation>1 kHz を 0 dB に</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1694" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Moves the whole curve up or down so that it is exactly 0 dB at 1 kHz. The shape does not change.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;• Most microphone graphs are drawn relative to 1 kHz. If your markers were slightly off, the curve may sit a little above or below 0 at 1 kHz; this puts it back.&lt;br&gt;• After drawing by hand, to make sure the curve is relative to 1 kHz.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why it matters&lt;/b&gt;&lt;br&gt;The response should describe only how the microphone hears frequencies relative to each other. Its overall level belongs to the &lt;b&gt;Sensitivity&lt;/b&gt; and the &lt;b&gt;SPL calibration&lt;/b&gt;. An offset left in the curve would shift every measurement by that amount.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;曲線全体を上下に動かして、1 kHz でちょうど 0 dB にします。形は変わりません。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに使う？&lt;/b&gt;&lt;br&gt;・多くのマイクのグラフは、1 kHz を基準に描かれています。マーカーの位置が少しずれていると、1 kHz で 0 から少し上や下にずれます。これで戻せます。&lt;br&gt;・手で描いたあと、曲線を 1 kHz 基準にそろえたいとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;なぜ大切？&lt;/b&gt;&lt;br&gt;周波数特性は、周波数ごとの相対的なレベル差だけを表すものです。絶対的なレベルは&lt;b&gt;感度&lt;/b&gt;と&lt;b&gt;音圧基準の校正&lt;/b&gt;が受け持ちます。曲線に全体のずれが残ると、すべての測定がその分ずれてしまいます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1704" />
        <source>Make flat</source>
        <translation>フラットにする</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1705" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Sets every point to 0 dB: a straight line.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;• To start drawing by hand from zero.&lt;br&gt;• To throw away a bad automatic trace and begin again.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• It cannot be undone in this window. If you pressed it by mistake, press &lt;b&gt;Cancel&lt;/b&gt;: the response you had before opening the window is kept.&lt;br&gt;• A flat response corrects nothing. To use a microphone without correction, it is clearer to set &lt;b&gt;How it was made&lt;/b&gt; to "No correction".</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;すべての点を 0 dB にします。まっすぐな線になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに使う？&lt;/b&gt;&lt;br&gt;・手で描くのを、ゼロからやり直したいとき。&lt;br&gt;・自動でなぞった結果がよくないので、捨ててやり直したいとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・この画面の中では元に戻せません。間違えて押したときは&lt;b&gt;キャンセル&lt;/b&gt;を押します。画面を開く前の特性が残ります。&lt;br&gt;・フラットな特性は、何も補正しません。補正なしで使いたいときは、&lt;b&gt;作成方法&lt;/b&gt;を「補正なし」にするほうが分かりやすいです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1713" />
        <source>Use this response</source>
        <translation>この特性を使う</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1728" />
        <source>Input: which microphone to calibrate</source>
        <translation>入力：校正するマイクを選ぶ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1729" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Chooses the input you calibrate now. Only inputs set to &lt;b&gt;Measurement mic&lt;/b&gt; in &lt;b&gt;I/O setup&lt;/b&gt; are listed. Each input is calibrated on its own, because each one has its own microphone and its own gain. The calibration is kept for this audio interface and this input number: with another interface, calibrate again.&lt;br&gt;&lt;br&gt;&lt;b&gt;The state next to it&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Not calibrated yet&lt;/b&gt;: this input shows dBFS only.&lt;br&gt;• &lt;b&gt;0 dBFS = 112.4 dB SPL · Sound calibrator · date&lt;/b&gt; (example): the result, the method used and the day it was done.&lt;br&gt;The first number means: the loudest sound this input can take before clipping is 112.4 dB SPL. With a measurement mic, values between about 100 and 140 dB SPL are usual. A higher number means less gain (more room for loud sounds, more noise for quiet ones).&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;▶ Measure&lt;/b&gt; first. The window can only be opened while measuring.&lt;br&gt;2. Choose the input here.&lt;br&gt;3. Calibrate it with one of the three methods.&lt;br&gt;4. Choose the next input and repeat.&lt;br&gt;When you change the input, the level reading below starts again from zero.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• The calibrator is on one microphone but another input is chosen here: the reading stays very low.&lt;br&gt;• An input is missing from the list: in &lt;b&gt;I/O setup&lt;/b&gt; it is not set to Measurement mic.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;今から校正する入力を選びます。一覧に出るのは、&lt;b&gt;I/Oセットアップ&lt;/b&gt;で「測定マイク」にした入力だけです。入力ごとにマイクもゲインも違うので、校正は入力ごとに行います。校正の結果は、このオーディオインターフェースのこの入力番号に保存されます。別のインターフェースを使うときは、校正し直します。&lt;br&gt;&lt;br&gt;&lt;b&gt;横の表示&lt;/b&gt;&lt;br&gt;・&lt;b&gt;まだ校正していません&lt;/b&gt;：この入力は dBFS だけで表示されます。&lt;br&gt;・&lt;b&gt;0 dBFS ＝ 112.4 dB SPL · 音響校正器 · 日付&lt;/b&gt;（例）：校正の結果、使った方法、校正した日です。&lt;br&gt;最初の数字は「この入力でクリップせずに受けられる最大の音圧レベルが 112.4 dB SPL」という意味です。測定用マイクでは、おおよそ 100〜140 dB SPL が一般的です。数字が大きいほどゲインが低い状態です（大音量に強く、小さな音ではノイズが目立ちます）。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 先に［▶ 測定］を押します。測定中でないと、この画面は開けません。&lt;br&gt;2. ここで入力を選びます。&lt;br&gt;3. 3 つの方法のどれかで校正します。&lt;br&gt;4. 次の入力を選び、同じように校正します。&lt;br&gt;入力を切り替えると、下のレベル表示はリセットされます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくあるつまずき&lt;/b&gt;&lt;br&gt;・音響校正器を付けたマイクと、ここで選んだ入力が違う：表示がとても小さいままです。&lt;br&gt;・一覧に入力が出てこない：&lt;b&gt;I/Oセットアップ&lt;/b&gt;で「測定マイク」になっていません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1747" />
        <source>Calibrator level</source>
        <translation>校正器の音圧レベル</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1748" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The sound pressure level your sound calibrator produces. It is printed on the calibrator or written in its manual. Choose it from the list or type it (40 to 160 dB SPL).&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical values&lt;/b&gt;&lt;br&gt;• &lt;b&gt;94 dB SPL&lt;/b&gt; = 1 pascal (Pa). The most common level.&lt;br&gt;• &lt;b&gt;114 dB SPL&lt;/b&gt; = 10 Pa, 20 dB higher. Useful in noisy places, because the room noise then hardly changes the reading.&lt;br&gt;• &lt;b&gt;104 / 124 dB SPL&lt;/b&gt;: some calibrators offer these as well.&lt;br&gt;If the calibrator has a switch for the level, the value here must match the switch position. Some calibrators come with a certificate that gives the exact level (for example 93.9 dB): type that value.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Fit the calibrator fully over the microphone and switch it on.&lt;br&gt;2. Set this value to the calibrator's level.&lt;br&gt;3. Wait for &lt;b&gt;Steady&lt;/b&gt;, then press &lt;b&gt;Calibrate to this level&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• The calibrator is set to 114 dB but 94 is chosen here: everything reads 20 dB wrong.&lt;br&gt;• The microphone does not fit the calibrator (wrong diameter): use the adapter for that size.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;音響校正器が出す音圧レベルです。校正器の本体か説明書に書いてあります。一覧から選ぶか、数字を入れます（40〜160 dB SPL）。&lt;br&gt;&lt;br&gt;&lt;b&gt;よく使う値&lt;/b&gt;&lt;br&gt;・&lt;b&gt;94 dB SPL&lt;/b&gt; ＝ 1 パスカル（Pa）。いちばん多い値です。&lt;br&gt;・&lt;b&gt;114 dB SPL&lt;/b&gt; ＝ 10 Pa。94 dB より 20 dB 大きい値です。周りがうるさい場所では、暗騒音の影響が小さくなるので便利です。&lt;br&gt;・&lt;b&gt;104 / 124 dB SPL&lt;/b&gt;：この値も出せる校正器があります。&lt;br&gt;校正器に音圧の切り替えスイッチがあるときは、スイッチの位置とこの値を合わせます。校正器に正確な値の証明書（例：93.9 dB）が付いているときは、その値を入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 音響校正器をマイクに奥までしっかりかぶせ、電源を入れます。&lt;br&gt;2. この値を校正器の音圧レベルに合わせます。&lt;br&gt;3. 「安定しました」と出るのを待ち、［このレベルに校正］を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・校正器は 114 dB なのに、ここは 94 のまま：すべての値が 20 dB ずれます。&lt;br&gt;・マイクの太さが校正器の穴に合わない：そのサイズ用のアダプターを使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1763" />
        <source>Calibrate to this level</source>
        <translation>このレベルに校正</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1764" />
        <source>&lt;b&gt;What it does&lt;/b&gt;&lt;br&gt;Takes the level of the last 2 seconds on this input (in dBFS, without frequency weighting) and compares it with the calibrator level. The difference is saved as this input's calibration.&lt;br&gt;Example: the calibrator gives 94.0 dB SPL and the input reads −30.0 dBFS. Then 0 dBFS = 94.0 + 30.0 = &lt;b&gt;124.0 dB SPL&lt;/b&gt;. From now on, every level on this input is shown 124.0 dB higher, in dB SPL.&lt;br&gt;&lt;br&gt;&lt;b&gt;When it can be pressed&lt;/b&gt;&lt;br&gt;• While sound is coming in, between −80 and −1 dBFS.&lt;br&gt;• It is greyed out when the input is close to clipping (above −1 dBFS) or when there is almost no sound.&lt;br&gt;• It does not wait for &lt;b&gt;Steady&lt;/b&gt;. Press it only after &lt;b&gt;Steady: ready to calibrate&lt;/b&gt; is shown, so that the 2 seconds used are clean.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Calibrator on the microphone and switched on.&lt;br&gt;2. Correct &lt;b&gt;Calibrator level&lt;/b&gt; chosen.&lt;br&gt;3. &lt;b&gt;Steady&lt;/b&gt; shown: press the button.&lt;br&gt;4. Check the state next to &lt;b&gt;Input&lt;/b&gt;: it shows the new value, the method and the date.&lt;br&gt;5. Take the calibrator off carefully. Do not touch the gain.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Pressing while the calibrator is being fitted or removed: the value is wrong.&lt;br&gt;• Talking or handling noise during the 2 seconds.&lt;br&gt;• Changing the gain afterwards: the calibration is no longer right. Calibrate again.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;この入力の直前 2 秒間のレベル（dBFS、周波数の重み付けなし）を測り、校正器の音圧レベルと比べます。その差を、この入力の校正として保存します。&lt;br&gt;例：校正器が 94.0 dB SPL、入力のレベルが −30.0 dBFS のとき、0 dBFS ＝ 94.0 ＋ 30.0 ＝ &lt;b&gt;124.0 dB SPL&lt;/b&gt; になります。これからは、この入力のレベルが 124.0 dB 足されて、dB SPL で表示されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;押せるとき&lt;/b&gt;&lt;br&gt;・音が来ていて、レベルが −80〜−1 dBFS の間のときです。&lt;br&gt;・クリップ寸前（−1 dBFS より大きい）のときや、ほとんど音がないときは押せません。&lt;br&gt;・「安定しました」を待たなくても押せます。使う 2 秒間がきれいになるように、「安定しました：校正できます。」と出てから押してください。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 音響校正器をマイクに付け、電源を入れます。&lt;br&gt;2. 「校正器の音圧レベル」を正しく選びます。&lt;br&gt;3. 「安定しました」と出たら、このボタンを押します。&lt;br&gt;4. 「入力」の横の表示に、新しい値・方法・日付が出たことを確かめます。&lt;br&gt;5. 校正器をそっと外します。ゲインには触りません。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・校正器を付けている途中や外している途中に押す：値がずれます。&lt;br&gt;・2 秒の間に話し声や、マイクに触る音が入る。&lt;br&gt;・校正したあとでゲインを動かす：校正が合わなくなります。校正し直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1781" />
        <source>Level reading and status</source>
        <translation>レベルの表示と状態</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1782" />
        <source>&lt;b&gt;The big number&lt;/b&gt;&lt;br&gt;The level on the chosen input, averaged over the last 2 seconds (equivalent level, without frequency weighting). It is shown in dBFS. If the input is already calibrated, the level in dB SPL follows in brackets, so you can check an old calibration: with the calibrator on, the value in brackets should be the calibrator level.&lt;br&gt;&lt;br&gt;&lt;b&gt;The line below&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Steady: ready to calibrate.&lt;/b&gt; The level of the last 3 seconds (checked in half-second steps) stays within 0.3 dB. Good time to press the button.&lt;br&gt;• &lt;b&gt;Waiting for a steady level…&lt;/b&gt; The level still moves: the calibrator is warming up, being fitted, or there is noise. Wait a few seconds.&lt;br&gt;• &lt;b&gt;Too loud&lt;/b&gt; (above −1 dBFS): the input is close to clipping. Turn the gain down, then calibrate.&lt;br&gt;• &lt;b&gt;Very quiet&lt;/b&gt; (below −70 dBFS): the calibrator is off, on the wrong microphone, or the microphone has no phantom power (48 V).&lt;br&gt;• &lt;b&gt;Press ▶ Measure first&lt;/b&gt;: no sound data is coming in.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical values&lt;/b&gt;&lt;br&gt;With a 94 dB calibrator and normal gain, a reading between about −50 and −15 dBFS is usual. The exact number does not matter; it only has to be steady and not too loud.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• The calibrator is not pushed fully on: the level jumps and never becomes steady.&lt;br&gt;• Wind, air conditioning or footsteps: low noises make the level move. Use 114 dB in noisy places.</source>
        <translation>&lt;b&gt;大きな数字&lt;/b&gt;&lt;br&gt;選んだ入力のレベルを、直前 2 秒間で平均した値です（等価レベル、周波数の重み付けなし）。単位は dBFS です。すでに校正してある入力では、かっこの中に dB SPL の値も出ます。これで前の校正を確かめられます。音響校正器を付けたとき、かっこの値が校正器の音圧レベルになっていれば正しい状態です。&lt;br&gt;&lt;br&gt;&lt;b&gt;下の行&lt;/b&gt;&lt;br&gt;・&lt;b&gt;安定しました：校正できます。&lt;/b&gt; 直前 3 秒間のレベル（0.5 秒ごとに確認）が 0.3 dB 以内に収まっています。ボタンを押してよい状態です。&lt;br&gt;・&lt;b&gt;レベルが落ち着くのを待っています…&lt;/b&gt; レベルがまだ動いています。校正器が立ち上がる途中、取り付けの途中、またはノイズが入っています。数秒待ちます。&lt;br&gt;・&lt;b&gt;大きすぎます&lt;/b&gt;（−1 dBFS より大きい）：クリップ寸前です。ゲインを下げてから校正します。&lt;br&gt;・&lt;b&gt;レベルが低すぎます&lt;/b&gt;（−70 dBFS より小さい）：校正器の電源が切れている、別のマイクに付けている、またはマイクにファンタム電源（48 V）が入っていません。&lt;br&gt;・&lt;b&gt;先に ▶ 測定 を押してください&lt;/b&gt;：オーディオデータが来ていません。&lt;br&gt;&lt;br&gt;&lt;b&gt;目安の値&lt;/b&gt;&lt;br&gt;94 dB の校正器で通常のゲインなら、おおよそ −50〜−15 dBFS になります。数字そのものは気にしなくてかまいません。落ち着いていて、大きすぎなければ大丈夫です。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・校正器が奥まで入っていない：レベルが跳ねて、いつまでも安定しません。&lt;br&gt;・風、空調、足音：低域のノイズでレベルが変動します。うるさい場所では 114 dB を使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1800" />
        <source>Microphone sensitivity</source>
        <translation>マイクの感度</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1801" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How much voltage the microphone gives for a known sound pressure: 1 pascal (= 94 dB SPL). It is in the data sheet of the microphone, or on its test sheet.&lt;br&gt;&lt;br&gt;&lt;b&gt;Units&lt;/b&gt;&lt;br&gt;• &lt;b&gt;mV/Pa&lt;/b&gt;: millivolts per pascal, for example 10 mV/Pa.&lt;br&gt;• &lt;b&gt;dBV/Pa&lt;/b&gt;: the same in decibels, for example −40 dBV/Pa (= 10 mV/Pa). This number is always negative; if you type it without the minus sign, it is taken as negative.&lt;br&gt;Conversion: dBV/Pa = 20 × log&lt;sub&gt;10&lt;/sub&gt;(mV/Pa ÷ 1000). 5 mV/Pa = −46, 10 mV/Pa = −40, 20 mV/Pa = −34 dBV/Pa.&lt;br&gt;&lt;br&gt;&lt;b&gt;Filled in for you&lt;/b&gt;&lt;br&gt;If a microphone is assigned to this input in &lt;b&gt;I/O setup&lt;/b&gt; and its sensitivity is entered in &lt;b&gt;Measurement mic settings&lt;/b&gt;, the value is filled in automatically (in dBV/Pa).&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Choosing the wrong unit: 10 typed as dBV/Pa means −10 dBV/Pa, which is 30 dB away from 10 mV/Pa.&lt;br&gt;• Using the typical value of the model instead of the value measured for your own microphone: a difference of 1–2 dB is common.&lt;br&gt;• Microphones that need phantom power give no signal without it; the sensitivity is only valid with phantom power on.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;決まった音圧 1 パスカル（＝ 94 dB SPL）のときに、マイクがどれだけの電圧を出すかを表す値です。マイクのデータシートや、マイクごとの試験成績表に書いてあります。&lt;br&gt;&lt;br&gt;&lt;b&gt;単位&lt;/b&gt;&lt;br&gt;・&lt;b&gt;mV/Pa&lt;/b&gt;：1 パスカルあたりのミリボルト。例：10 mV/Pa。&lt;br&gt;・&lt;b&gt;dBV/Pa&lt;/b&gt;：同じ値をデシベルで表したもの。例：−40 dBV/Pa（＝ 10 mV/Pa）。この数字は常にマイナスです。マイナスを付けずに入れても、マイナスとして扱います。&lt;br&gt;換算：dBV/Pa ＝ 20 × log&lt;sub&gt;10&lt;/sub&gt;（mV/Pa ÷ 1000）。5 mV/Pa ＝ −46、10 mV/Pa ＝ −40、20 mV/Pa ＝ −34 dBV/Pa です。&lt;br&gt;&lt;br&gt;&lt;b&gt;自動で入る場合&lt;/b&gt;&lt;br&gt;&lt;b&gt;I/Oセットアップ&lt;/b&gt;でこの入力にマイクを割り当て、&lt;b&gt;測定マイク設定&lt;/b&gt;でそのマイクの感度を入れてあれば、ここに自動で入ります（dBV/Pa）。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・単位を間違える：dBV/Pa のまま 10 と入れると −10 dBV/Pa になり、10 mV/Pa とは 30 dB 違います。&lt;br&gt;・自分のマイクの実測値ではなく、型番の代表値を使う：1〜2 dB 違うことはよくあります。&lt;br&gt;・ファンタム電源が必要なマイクは、電源がないと音が出ません。感度の値は、電源を入れた状態の値です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1816" />
        <source>Interface input level at 0 dBFS</source>
        <translation>インターフェースの 0 dBFS の入力レベル</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1817" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The voltage at the input of the audio interface that makes 0 dBFS (the largest value it can record) when the gain is at its lowest setting. In the manual it is usually called &lt;b&gt;maximum input level&lt;/b&gt; or &lt;b&gt;max input&lt;/b&gt;, given in dBu, sometimes in dBV. The last value you used is filled in next time.&lt;br&gt;&lt;br&gt;&lt;b&gt;Where to find it&lt;/b&gt;&lt;br&gt;• Look in the specifications of the interface manual, for the input you use.&lt;br&gt;• &lt;b&gt;Mic input&lt;/b&gt; (XLR): often +4 to +24 dBu, given at the minimum gain.&lt;br&gt;• &lt;b&gt;Line input&lt;/b&gt; (jack): often +10 to +24 dBu. Line inputs often have no gain knob; then enter 0 for the gain.&lt;br&gt;• If there are values for several settings (a pad switch, a −10 dBV / +4 dBu switch), use the one that matches your setting.&lt;br&gt;&lt;br&gt;&lt;b&gt;dBu or dBV?&lt;/b&gt;&lt;br&gt;Both are voltages in decibels, with a different reference: 0 dBu = 0.775 V, 0 dBV = 1 V. So &lt;b&gt;0 dBV = +2.2 dBu&lt;/b&gt;. Choose the unit used in the manual; the conversion is done for you. Example: +4 dBu = +1.8 dBV.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Using the line input value for the mic input (or the other way round): the result can be 10–30 dB wrong.&lt;br&gt;• Using the maximum &lt;b&gt;output&lt;/b&gt; level instead of the input level.&lt;br&gt;• A pad switch (−10 or −20 dB) is on but not taken into account.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ゲインをいちばん低くしたとき、0 dBFS（デジタルの最大値）になる入力の電圧です。説明書では、通常&lt;b&gt;最大入力レベル&lt;/b&gt;（maximum input level）として、dBu や dBV で書いてあります。前に使った値が、次回も入っています。&lt;br&gt;&lt;br&gt;&lt;b&gt;どこで調べる？&lt;/b&gt;&lt;br&gt;・オーディオインターフェースの説明書の仕様の欄で、使っている入力の値を見ます。&lt;br&gt;・&lt;b&gt;マイク入力&lt;/b&gt;（XLR）：多くは +4〜+24 dBu で、ゲイン最小のときの値として書かれています。&lt;br&gt;・&lt;b&gt;ライン入力&lt;/b&gt;（フォーン）：多くは +10〜+24 dBu です。ゲインのつまみがないことが多く、そのときはゲインに 0 を入れます。&lt;br&gt;・設定によって値が変わる場合（パッドのスイッチ、−10 dBV / +4 dBu の切り替え）は、今の設定に合う値を使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;dBu と dBV&lt;/b&gt;&lt;br&gt;どちらも電圧をデシベルで表したもので、基準が違います。0 dBu ＝ 0.775 V、0 dBV ＝ 1 V です。つまり &lt;b&gt;0 dBV ＝ +2.2 dBu&lt;/b&gt; です。説明書と同じ単位を選べば、換算は自動で行います。例：+4 dBu ＝ +1.8 dBV。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・マイク入力にライン入力の値を使う（またはその逆）：結果が 10〜30 dB ずれることがあります。&lt;br&gt;・入力ではなく、最大&lt;b&gt;出力&lt;/b&gt;レベルの値を使う。&lt;br&gt;・パッド（−10 dB や −20 dB）のスイッチを入れているのに、計算に入れていない。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1834" />
        <source>Input gain</source>
        <translation>入力ゲイン</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1835" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How many dB you turned up the input gain of the interface, counted from the setting at which the &lt;b&gt;input level at 0 dBFS&lt;/b&gt; is given (normally the minimum). The last value you used is filled in next time.&lt;br&gt;&lt;br&gt;&lt;b&gt;Where to read it&lt;/b&gt;&lt;br&gt;• Interfaces with a display or control software show the gain in dB: read it there. This is the most exact.&lt;br&gt;• On a knob, read the scale printed around it (for example 0 … 60 dB). If the scale starts at a value other than 0 (for example +10 dB at minimum), subtract that starting value.&lt;br&gt;• Line input without gain knob: enter 0.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why it is rough&lt;/b&gt;&lt;br&gt;Knob scales are printed only every 10 or 20 dB, and the real gain can differ from the marking by a few dB, especially in the middle of the range. A guess between two marks can easily be 3 dB off. The positions at the very end (minimum or a printed mark) are the most reliable.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Turning the knob after entering the value (or after calibrating): the result is no longer right.&lt;br&gt;• Forgetting a pad switch.&lt;br&gt;• Entering the gain of a mixer channel instead of the interface gain.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;オーディオインターフェースの入力ゲインを、何 dB 上げたかを入れます。基準は「インターフェースの 0 dBFS の入力レベル」が書かれている位置（通常はゲイン最小）です。前に使った値が、次回も入っています。&lt;br&gt;&lt;br&gt;&lt;b&gt;どこで読む？&lt;/b&gt;&lt;br&gt;・表示画面や専用の設定ソフトがあるインターフェースは、ゲインを dB で表示します。それを読みます。いちばん正確です。&lt;br&gt;・つまみの場合は、周りに印刷された目盛り（例：0〜60 dB）を読みます。目盛りが 0 以外から始まる（例：最小が +10 dB）ときは、その最初の値を引きます。&lt;br&gt;・ゲインのつまみがないライン入力：0 を入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;大まかになる理由&lt;/b&gt;&lt;br&gt;つまみの目盛りは 10 dB や 20 dB おきにしかなく、実際のゲインも目盛りからずれていることがあります（とくに中ほど）。目盛りと目盛りの間を目で読むと、3 dB くらいはすぐずれます。いちばん端（最小）や、目盛りのちょうどの位置が最も信頼できます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・値を入れたあと（校正したあと）につまみを回す：結果が合わなくなります。&lt;br&gt;・パッドのスイッチを計算に入れ忘れる。&lt;br&gt;・インターフェースではなく、ミキサーのチャンネルのゲインを入れる。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1850" />
        <source>Use this value</source>
        <translation>この値にする</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1851" />
        <source>&lt;b&gt;The value shown&lt;/b&gt;&lt;br&gt;From the three entries the result is calculated and shown as &lt;b&gt;0 dBFS = … dB SPL&lt;/b&gt;. It is updated as you type. The calculation:&lt;br&gt;1. Voltage at 0 dBFS, at the microphone: input level at 0 dBFS (in dBV) − gain.&lt;br&gt;2. 0 dBFS in dB SPL = 94 + (that voltage) − sensitivity (dBV/Pa).&lt;br&gt;&lt;br&gt;&lt;b&gt;Worked example&lt;/b&gt;&lt;br&gt;• Microphone 10 mV/Pa = −40 dBV/Pa.&lt;br&gt;• Interface +4 dBu at 0 dBFS = 4 − 2.2 = +1.8 dBV.&lt;br&gt;• Gain 30 dB → 1.8 − 30 = −28.2 dBV at 0 dBFS.&lt;br&gt;• 1 Pa (94 dB SPL) gives −40 dBV; 0 dBFS is 11.8 dB higher.&lt;br&gt;• Result: 0 dBFS = 94 + (−28.2) − (−40) = &lt;b&gt;105.8 dB SPL&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;What the button does&lt;/b&gt;&lt;br&gt;Saves the shown value as this input's calibration, marked as &lt;b&gt;Calculated from the sensitivity (guide)&lt;/b&gt;. The interface level and the gain are remembered for next time. The button is greyed out until all three entries are numbers.&lt;br&gt;&lt;br&gt;&lt;b&gt;Check the result&lt;/b&gt;&lt;br&gt;• If you can, check the levels with a sound level meter or a calibrator later. Errors of a few dB are normal with this method.&lt;br&gt;• A result far outside about 100–140 dB SPL usually means a wrong unit or the wrong input level (mic or line).</source>
        <translation>&lt;b&gt;表示される値&lt;/b&gt;&lt;br&gt;3 つの入力欄から計算した結果を、&lt;b&gt;0 dBFS ＝ … dB SPL&lt;/b&gt; と表示します。入力するたびに計算し直します。計算のしかたは次のとおりです。&lt;br&gt;1. マイクの位置での 0 dBFS の電圧 ＝ 0 dBFS の入力レベル（dBV）− ゲイン。&lt;br&gt;2. 0 dBFS の dB SPL ＝ 94 ＋（1 の電圧）− 感度（dBV/Pa）。&lt;br&gt;&lt;br&gt;&lt;b&gt;計算の例&lt;/b&gt;&lt;br&gt;・マイクの感度 10 mV/Pa ＝ −40 dBV/Pa。&lt;br&gt;・インターフェースの 0 dBFS が +4 dBu ＝ 4 − 2.2 ＝ +1.8 dBV。&lt;br&gt;・ゲイン 30 dB → 1.8 − 30 ＝ −28.2 dBV で 0 dBFS になります。&lt;br&gt;・1 Pa（94 dB SPL）でマイクは −40 dBV を出すので、0 dBFS はそれより 11.8 dB 上です。&lt;br&gt;・結果：0 dBFS ＝ 94 ＋（−28.2）−（−40）＝ &lt;b&gt;105.8 dB SPL&lt;/b&gt;。&lt;br&gt;&lt;br&gt;&lt;b&gt;ボタンを押すと&lt;/b&gt;&lt;br&gt;表示された値を、この入力の校正として保存します。方法は&lt;b&gt;感度から計算（目安）&lt;/b&gt;と記録されます。インターフェースの入力レベルとゲインは、次回のために覚えておきます。3 つの欄がすべて数字になるまで、ボタンは押せません。&lt;br&gt;&lt;br&gt;&lt;b&gt;結果の確かめ方&lt;/b&gt;&lt;br&gt;・できれば、あとで騒音計や音響校正器でレベルを確かめます。この方法では、数 dB のずれはよくあります。&lt;br&gt;・結果がおおよそ 100〜140 dB SPL から大きく外れるときは、単位の間違いや、入力レベル（マイク入力かライン入力か）の取り違えが多い原因です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1866" />
        <source>Weighting on the meter</source>
        <translation>騒音計の重み付け</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1867" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The frequency weighting your sound level meter is set to: &lt;b&gt;A&lt;/b&gt;, &lt;b&gt;C&lt;/b&gt; or &lt;b&gt;Z&lt;/b&gt;. AudioProbe measures the microphone with the same weighting, so that both values can be compared. The level reading below changes when you change it.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one to use&lt;/b&gt;&lt;br&gt;• &lt;b&gt;A&lt;/b&gt; (dB(A), L&lt;sub&gt;Aeq&lt;/sub&gt;): the usual setting of most meters.&lt;br&gt;• &lt;b&gt;C&lt;/b&gt; (dB(C)): almost flat, keeps the low frequencies.&lt;br&gt;• &lt;b&gt;Z&lt;/b&gt;: no weighting (flat). Some meters call it "flat" or "lin".&lt;br&gt;With pink noise, A and C differ by several dB, so they must match.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Look at the display of the meter: it shows the weighting (A, C or Z).&lt;br&gt;2. Choose the same here.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Meter on C, here on A (or the other way round): the calibration is several dB off, more if there is much bass in the noise.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;騒音計の周波数の重み付け（&lt;b&gt;A&lt;/b&gt;・&lt;b&gt;C&lt;/b&gt;・&lt;b&gt;Z&lt;/b&gt;）です。AudioProbe もマイクの音を同じ重み付けで測り、2 つの値を比べられるようにします。切り替えると、下のレベル表示も変わります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;A&lt;/b&gt;（dB(A)、L&lt;sub&gt;Aeq&lt;/sub&gt;）：多くの騒音計で通常に使う設定です。&lt;br&gt;・&lt;b&gt;C&lt;/b&gt;（dB(C)）：ほぼフラットで、低域も残します。&lt;br&gt;・&lt;b&gt;Z&lt;/b&gt;：重み付けなし（平坦）。騒音計によっては「FLAT」「LIN」と表示されます。&lt;br&gt;ピンクノイズでは、A と C で数 dB 違うので、必ず合わせます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 騒音計の画面で、重み付け（A・C・Z）を確かめます。&lt;br&gt;2. ここで同じものを選びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・騒音計は C、ここは A（またはその逆）：校正が数 dB ずれます。ノイズに低域が多いと、さらにずれます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1879" />
        <source>Value on the meter</source>
        <translation>騒音計の値</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1880" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The level the sound level meter shows, in dB, measured at the same place and the same time as the microphone. Values from 20 to 160 dB can be entered.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read the meter&lt;/b&gt;&lt;br&gt;1. Play steady noise (pink noise) from a loudspeaker, clearly louder than the room noise: 10 dB more at least, 20 dB is better. For example 80 dB(A) in a room with 50 dB(A) background noise.&lt;br&gt;2. Put the meter right next to the microphone, at the same height, pointing the same way.&lt;br&gt;3. On the meter, use the equivalent level &lt;b&gt;Leq&lt;/b&gt; (L&lt;sub&gt;Aeq&lt;/sub&gt; with A weighting) over about 10 seconds or more. A moving Fast or Slow reading is harder to read exactly.&lt;br&gt;4. Enter that value here, while the noise keeps playing at the same level.&lt;br&gt;&lt;br&gt;&lt;b&gt;What AudioProbe compares&lt;/b&gt;&lt;br&gt;AudioProbe uses its own level of the &lt;b&gt;last 3 seconds&lt;/b&gt; (equivalent level, with the weighting chosen above) at the moment you press the button. The big reading below shows that level; wait for &lt;b&gt;Steady: ready to match&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Meter and microphone at different places (a step away, or one behind the other): a few dB difference.&lt;br&gt;• Your body between the loudspeaker and the meter, or the meter held close to your body.&lt;br&gt;• The noise level changed between reading the meter and pressing the button.&lt;br&gt;• Wind or air conditioning on the microphone.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;騒音計に表示された値（dB）を入れます。マイクと同じ場所・同じ時間に測った値です。20〜160 dB の範囲で入れられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;騒音計の読み方&lt;/b&gt;&lt;br&gt;1. スピーカーから定常的なノイズ（ピンクノイズ）を流します。暗騒音より、少なくとも 10 dB、できれば 20 dB 大きくします。例：暗騒音が 50 dB(A) の場所なら 80 dB(A)。&lt;br&gt;2. 騒音計をマイクのすぐ横に、同じ高さ・同じ向きで置きます。&lt;br&gt;3. 騒音計は、約 10 秒以上の等価騒音レベル &lt;b&gt;Leq&lt;/b&gt;（A 特性なら L&lt;sub&gt;Aeq&lt;/sub&gt;）を読みます。動き続ける Fast や Slow の値は、正確に読みにくくなります。&lt;br&gt;4. ノイズを同じレベルで流したまま、その値をここに入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;AudioProbe が比べる値&lt;/b&gt;&lt;br&gt;ボタンを押した瞬間の、AudioProbe 自身の&lt;b&gt;直前 3 秒間&lt;/b&gt;のレベル（等価レベル、上で選んだ重み付け）を使います。下の大きな数字がそのレベルです。「安定しました：合わせられます。」と出るのを待ちます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・騒音計とマイクの場所が違う（一歩離れている、前後にずれている）：数 dB 違います。&lt;br&gt;・スピーカーと騒音計の間に自分の体がある、騒音計を体の近くで持っている。&lt;br&gt;・騒音計を読んでからボタンを押すまでに、ノイズのレベルが変わった。&lt;br&gt;・マイクに風や空調の風が当たっている。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1898" />
        <source>Match the meter</source>
        <translation>騒音計に合わせる</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1899" />
        <source>&lt;b&gt;What it does&lt;/b&gt;&lt;br&gt;Takes AudioProbe's level of the last 3 seconds (with the chosen weighting) and compares it with the value of the meter. The difference is saved as this input's calibration, marked as &lt;b&gt;Matched to a sound level meter (guide)&lt;/b&gt;.&lt;br&gt;Example: the meter shows 85.0 dB(A), the input reads −25.0 dBFS with A weighting. Then 0 dBFS = 85.0 + 25.0 = &lt;b&gt;110.0 dB SPL&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;When it can be pressed&lt;/b&gt;&lt;br&gt;As soon as a level is shown. It does not wait for &lt;b&gt;Steady&lt;/b&gt;, so check that first. If no sound is coming in, or the value on the meter is missing or outside 20–160 dB, a message tells you so.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Same weighting here and on the meter.&lt;br&gt;2. Noise playing, &lt;b&gt;Steady&lt;/b&gt; shown.&lt;br&gt;3. Enter the meter's Leq and press the button while the noise still plays.&lt;br&gt;4. Check: the level in brackets after the dBFS reading should now match the meter.&lt;br&gt;&lt;br&gt;&lt;b&gt;How good is it?&lt;/b&gt;&lt;br&gt;Only as good as the meter and as close as the two are placed: expect about 1 dB with a good meter, more with a simple one. For exact work use a sound calibrator.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;AudioProbe の直前 3 秒間のレベル（選んだ重み付け）を測り、騒音計の値と比べます。その差を、この入力の校正として保存します。方法は&lt;b&gt;騒音計に合わせた（目安）&lt;/b&gt;と記録されます。&lt;br&gt;例：騒音計が 85.0 dB(A)、入力が A 特性で −25.0 dBFS のとき、0 dBFS ＝ 85.0 ＋ 25.0 ＝ &lt;b&gt;110.0 dB SPL&lt;/b&gt; になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;押せるとき&lt;/b&gt;&lt;br&gt;レベルが表示されていれば押せます。「安定しました」を待たずに押せるので、先に確かめてください。音が来ていないとき、騒音計の値が空か 20〜160 dB の範囲外のときは、メッセージが出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. ここと騒音計の重み付けを同じにします。&lt;br&gt;2. ノイズを流し、「安定しました」と出るのを待ちます。&lt;br&gt;3. 騒音計の Leq を入れ、ノイズを流したままボタンを押します。&lt;br&gt;4. 確かめます：dBFS の値の後ろのかっこの中の値が、騒音計と同じになっていれば正しい状態です。&lt;br&gt;&lt;br&gt;&lt;b&gt;どのくらい正確？&lt;/b&gt;&lt;br&gt;騒音計の精度と、2 つをどれだけ近くに置いたかで決まります。よい騒音計で 1 dB くらい、簡易なものではもっとずれます。正確さが必要なときは、音響校正器を使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1914" />
        <source>Remove calibration</source>
        <translation>校正を削除</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1915" />
        <source>&lt;b&gt;What it does&lt;/b&gt;&lt;br&gt;Deletes the SPL calibration of the input chosen above, after asking you to confirm. This input then shows dBFS again. Other inputs, and the microphone assigned in &lt;b&gt;I/O setup&lt;/b&gt; with its frequency correction, are not changed.&lt;br&gt;The button is greyed out when this input is not calibrated.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;• You changed the microphone, the interface setting or the gain, and cannot calibrate again right now: an old calibration would show wrong values without warning.&lt;br&gt;• You calibrated by mistake (wrong input, wrong calibrator level).&lt;br&gt;A new calibration simply replaces the old one, so you do not need to remove it first.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The spectrum shows dB SPL only when every measurement mic is calibrated. After removing one calibration, it goes back to dBFS.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;上で選んだ入力の音圧基準の校正を削除します。押すと、確認のメッセージが出ます。削除したあと、この入力は dBFS で表示されます。ほかの入力や、&lt;b&gt;I/Oセットアップ&lt;/b&gt;で割り当てたマイク（周波数特性の補正）は変わりません。&lt;br&gt;この入力が校正されていないときは、ボタンは押せません。&lt;br&gt;&lt;br&gt;&lt;b&gt;使うとき&lt;/b&gt;&lt;br&gt;・マイク、インターフェースの設定、ゲインを変えたのに、すぐに校正し直せないとき。古い校正のままだと、何も知らせずに間違った値を表示してしまいます。&lt;br&gt;・間違えて校正したとき（入力の選び間違い、校正器の音圧レベルの間違い）。&lt;br&gt;新しく校正すると前の校正は置き換わるので、先に削除する必要はありません。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;スペクトラムが dB SPL で表示されるのは、すべての測定マイクを校正したときだけです。1 つでも校正を削除すると、dBFS の表示に戻ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1927" />
        <source>Suggest calibrating again</source>
        <translation>再校正の通知</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1928" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;After how long the application suggests calibrating again. It applies to every microphone and every input. When the time has passed, the input card shows a note in red, for example "Response calibrated over 12 months ago: calibrate again."&lt;br&gt;&lt;br&gt;&lt;b&gt;What is checked&lt;/b&gt;&lt;br&gt;• &lt;b&gt;The frequency response&lt;/b&gt; of the microphone on the input, when it was measured: from the maker's calibration file, by comparison with a reference microphone, or matched to another microphone. The &lt;b&gt;Date&lt;/b&gt; in the form is used.&lt;br&gt;• &lt;b&gt;The SPL calibration&lt;/b&gt; of the input (&lt;b&gt;SPL calibration&lt;/b&gt;), from the day it was done.&lt;br&gt;• A response traced from a data sheet or made from the specifications is a guide only and does not age, so it is not checked.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which period?&lt;/b&gt;&lt;br&gt;• &lt;b&gt;After 1 year&lt;/b&gt;: the usual choice. Measurement microphones change slowly with age, temperature, humidity and knocks; many makers suggest a yearly check.&lt;br&gt;• &lt;b&gt;After 6 months&lt;/b&gt;: for microphones used outdoors, carried every day, or for work where the level must be exact.&lt;br&gt;• &lt;b&gt;After 2 years&lt;/b&gt;: for microphones kept carefully and used rarely.&lt;br&gt;• &lt;b&gt;Never&lt;/b&gt;: no notes. Use this only if you keep track of calibration yourself.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The SPL calibration is also wrong as soon as the input gain or the interface is changed, whatever the date. Calibrate again then.&lt;br&gt;• A quick check before each job: put the sound calibrator on the microphone and look at the sound level reading. If it is within about 0.5 dB, the calibration is still good.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;再校正を促す時期を決めます。すべてのマイク・すべての入力に使います。期間を過ぎると、入力カードに赤い字で「特性の校正から 12 か月以上。校正し直してください。」のように表示します。&lt;br&gt;&lt;br&gt;&lt;b&gt;何を調べる？&lt;/b&gt;&lt;br&gt;・入力に割り当てたマイクの&lt;b&gt;周波数特性&lt;/b&gt;のうち、測ったもの：メーカーの校正ファイル、基準マイクとの比較校正、ほかのマイクとの相対校正。入力欄の&lt;b&gt;日付&lt;/b&gt;を使います。&lt;br&gt;・入力の&lt;b&gt;音圧基準の校正&lt;/b&gt;：校正した日から数えます。&lt;br&gt;・データシートのグラフをなぞったものや、仕様の数値から作ったものは目安なので、古くなることはなく、調べません。&lt;br&gt;&lt;br&gt;&lt;b&gt;どの期間にする？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;1 年後&lt;/b&gt;：通常はこれです。測定マイクは、年月・温度・湿度・衝撃で少しずつ変わります。多くのメーカーが 1 年ごとの点検をすすめています。&lt;br&gt;・&lt;b&gt;6 か月後&lt;/b&gt;：屋外で使う、毎日持ち運ぶ、レベルを正確に測る必要がある仕事のとき。&lt;br&gt;・&lt;b&gt;2 年後&lt;/b&gt;：ていねいに保管し、たまにしか使わないとき。&lt;br&gt;・&lt;b&gt;しない&lt;/b&gt;：表示を出しません。校正の時期を自分で管理しているときだけ選びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・音圧基準の校正は、日付に関係なく、入力のゲインやインターフェースを変えたときにもずれます。そのときも校正し直します。&lt;br&gt;・仕事の前の簡単な確認：音響校正器をマイクにつけて、音圧レベルの表示を見ます。差がおよそ 0.5 dB 以内なら、校正はまだ使えます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1948" />
        <source>Record (sound level log)</source>
        <translation>記録（音圧レベルのログ）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1949" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Starts a sound level log: the levels of every measurement mic are written down for each interval (see &lt;b&gt;Log every&lt;/b&gt;) until you press &lt;b&gt;■ Stop logging&lt;/b&gt;. The time logged so far is shown next to the button.&lt;br&gt;&lt;br&gt;&lt;b&gt;What is logged&lt;/b&gt;&lt;br&gt;For each interval and each measurement mic: the equivalent level (Leq), the highest and lowest Fast level (LFmax, LFmin) in A, C and Z weighting, the C-weighted peak (LCpeak) and whether the input was overloaded. The A-weighted Fast level every 0.1 s is also kept, for the statistical levels LAF10, LAF50 and LAF90 of the whole log.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Calibrate the inputs first (&lt;b&gt;Settings → SPL calibration&lt;/b&gt;); otherwise the log is in dBFS, not dB SPL.&lt;br&gt;2. Choose &lt;b&gt;Log every&lt;/b&gt;.&lt;br&gt;3. Press &lt;b&gt;● Record&lt;/b&gt;. Logging goes on while other tabs are shown.&lt;br&gt;4. Press &lt;b&gt;■ Stop logging&lt;/b&gt;, then &lt;b&gt;Logs…&lt;/b&gt; to look at the result, export it or make a report.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The log is saved in the application's data folder every minute and when logging stops, so little is lost if the PC stops.&lt;br&gt;• Logging stops (and the log is saved) when the measurement stops or the inputs change (I/O setup, calibration).&lt;br&gt;• &lt;b&gt;Reset&lt;/b&gt; of the meters does not affect the log.&lt;br&gt;• Do not change the input gain while logging: the calibration would no longer be right.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;音圧レベルのログを始めます。&lt;b&gt;■ 記録を止める&lt;/b&gt;を押すまで、すべての測定マイクのレベルを、間隔（&lt;b&gt;記録の間隔&lt;/b&gt;）ごとに書き残します。ボタンの横に、記録した時間を表示します。&lt;br&gt;&lt;br&gt;&lt;b&gt;何を記録する？&lt;/b&gt;&lt;br&gt;間隔ごと・測定マイクごとに：等価騒音レベル（Leq）、Fast の最大と最小（LFmax・LFmin）を A・C・Z の重み付けで、C 特性のピーク（LCpeak）、過大入力（クリップ）の有無。さらに 0.1 秒ごとの A 特性の Fast のレベルを残し、ログ全体の時間率騒音レベル LAF10・LAF50・LAF90 を求めます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 先に入力を校正します（&lt;b&gt;設定 → 音圧基準の校正&lt;/b&gt;）。校正しないと、ログは dB SPL ではなく dBFS になります。&lt;br&gt;2. &lt;b&gt;記録の間隔&lt;/b&gt;を選びます。&lt;br&gt;3. &lt;b&gt;● 記録&lt;/b&gt;を押します。ほかのタブを表示している間も記録を続けます。&lt;br&gt;4. &lt;b&gt;■ 記録を止める&lt;/b&gt;を押し、&lt;b&gt;ログ…&lt;/b&gt;で結果を見たり、書き出したり、レポートを作ったりします。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・ログは 1 分ごとと、記録を止めたときに、アプリのデータフォルダーに保存します。PC が止まっても、失うのはわずかです。&lt;br&gt;・測定を止めたときや、入力が変わったとき（I/Oセットアップ・校正）は、記録を止めて保存します。&lt;br&gt;・メーターの&lt;b&gt;リセット&lt;/b&gt;は、ログに影響しません。&lt;br&gt;・記録中は入力のゲインを変えないでください。校正が合わなくなります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1967" />
        <source>Log every</source>
        <translation>記録の間隔</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1968" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The length of one row of the log. Each row holds the Leq, the Fast maximum and minimum and the peak of that time.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one?&lt;/b&gt;&lt;br&gt;• &lt;b&gt;1 s&lt;/b&gt;: to see every event (a door, a shout, a drum hit). Long logs get large (3600 rows per hour).&lt;br&gt;• &lt;b&gt;10 s&lt;/b&gt; / &lt;b&gt;1 min&lt;/b&gt;: concerts, rehearsals, events; the usual choice.&lt;br&gt;• &lt;b&gt;5 min&lt;/b&gt; / &lt;b&gt;15 min&lt;/b&gt;: environmental noise over a day or a night.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The values of the whole log (Leq, maximum, LAF10/50/90) do not depend on the interval.&lt;br&gt;• Choose the shortest interval you may need: rows can be combined into longer ones later (the report does this), but not split.&lt;br&gt;• It cannot be changed while logging.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ログの 1 行の長さです。1 行には、その時間の Leq、Fast の最大と最小、ピークが入ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを選ぶ？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;1 秒&lt;/b&gt;：個々の音（ドア、叫び声、ドラムの一打）まで見たいとき。長時間記録するとデータが大きくなります（1 時間で 3600 行）。&lt;br&gt;・&lt;b&gt;10 秒&lt;/b&gt;／&lt;b&gt;1 分&lt;/b&gt;：コンサート・リハーサル・イベント。通常はこれです。&lt;br&gt;・&lt;b&gt;5 分&lt;/b&gt;／&lt;b&gt;15 分&lt;/b&gt;：1 日や一晩の環境騒音。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・ログ全体の値（Leq・最大・LAF10/50/90）は、間隔によって変わりません。&lt;br&gt;・必要になりそうな、いちばん短い間隔を選びます。行はあとで長くまとめられますが（レポートはそうします）、細かく分けることはできません。&lt;br&gt;・記録中は変えられません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1978" />
        <location filename="../src/app/HelpTexts.cpp" line="1986" />
        <source>Logs</source>
        <translation>ログ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1979" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Opens the stored sound level logs: a list of all logs, and for the chosen one the values of the whole log, a graph of the level over time and a table with every interval. From there you can export a CSV file or save a report (PDF).&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;While logging, the running log can be opened too; it shows the time up to now.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;保存した音圧レベルのログを開きます。すべてのログの一覧と、選んだログの全体の値、レベルの変化のグラフ、間隔ごとの表を表示します。そこから CSV ファイルの書き出しや、レポート（PDF）の保存ができます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;記録中でも開けます。そのときは、今までの分を表示します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1987" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Every sound level log you recorded, newest first. Each entry shows when the log started and how long it is (hours:minutes:seconds). Click one to show it on the right.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Logs are kept in the application's data folder and stay after restarting.&lt;br&gt;• To keep a log elsewhere or send it to someone, use &lt;b&gt;Export CSV…&lt;/b&gt; or &lt;b&gt;Save report (PDF)…&lt;/b&gt;.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;記録したすべての音圧レベルのログで、新しいものが上です。始めた日時と長さ（時:分:秒）を表示します。クリックすると、右に内容を表示します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・ログはアプリのデータフォルダーに残り、アプリを起動し直しても消えません。&lt;br&gt;・ほかの場所に残したり、人に送ったりするときは、&lt;b&gt;CSV で書き出す…&lt;/b&gt;か&lt;b&gt;レポートを保存（PDF）…&lt;/b&gt;を使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1994" />
        <source>Delete a log</source>
        <translation>ログの削除</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1995" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Deletes the chosen log from the data folder, after asking once. It cannot be undone; export it first if you may need it.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;選んだログを、1 度確認してからデータフォルダーから消します。元に戻せません。あとで必要になりそうなときは、先に書き出します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="1999" />
        <source>Weighting</source>
        <translation>重み付け</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2000" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The frequency weighting of the Leq, maximum and minimum shown in the summary, the graph, the table and the report. The peak is always C-weighted (LCpeak), and LAF10/50/90 are always A-weighted.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one?&lt;/b&gt;&lt;br&gt;• &lt;b&gt;A&lt;/b&gt;: how loud it sounds to people; used for noise limits and for hearing protection (LAeq).&lt;br&gt;• &lt;b&gt;C&lt;/b&gt;: includes the low frequencies; shows how much bass there is (LCeq). Event limits often give LAeq and LCeq together.&lt;br&gt;• &lt;b&gt;Z&lt;/b&gt;: no weighting; the plain level.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;All three are logged; changing this only changes what is shown.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;全体の値・グラフ・表・レポートに出す Leq・最大・最小の周波数の重み付けです。ピークはいつも C 特性（LCpeak）、LAF10/50/90 はいつも A 特性です。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれにする？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;A&lt;/b&gt;：人の聴感に近い値です。騒音の基準や聴覚の保護に使います（LAeq）。&lt;br&gt;・&lt;b&gt;C&lt;/b&gt;：低域も含めた値で、低域の多さが分かります（LCeq）。イベントの基準では、LAeq と LCeq を一緒に決めることがよくあります。&lt;br&gt;・&lt;b&gt;Z&lt;/b&gt;：重み付けなしの、そのままのレベルです。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;3 つともすべて記録しています。ここを変えても、表示が変わるだけです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2009" />
        <source>Whole log</source>
        <translation>全体</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2010" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The values of the whole log, one row per measurement mic.&lt;br&gt;&lt;br&gt;&lt;b&gt;The columns&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Leq&lt;/b&gt;: the equivalent level of the whole time: one steady level with the same energy. The main value for a concert or a day.&lt;br&gt;• &lt;b&gt;LFmax&lt;/b&gt; / &lt;b&gt;LFmin&lt;/b&gt;: the highest and lowest Fast level.&lt;br&gt;• &lt;b&gt;LCpeak&lt;/b&gt;: the highest C-weighted peak; limits for hearing protection use it (often 135–140 dB).&lt;br&gt;• &lt;b&gt;LAF10&lt;/b&gt;: the level exceeded 10 % of the time; the loud moments.&lt;br&gt;• &lt;b&gt;LAF50&lt;/b&gt;: exceeded half the time; the middle.&lt;br&gt;• &lt;b&gt;LAF90&lt;/b&gt;: exceeded 90 % of the time; the background noise.&lt;br&gt;• &lt;b&gt;Overload&lt;/b&gt;: "Yes" if the input reached full scale at least once; the values may then be too low.&lt;br&gt;&lt;br&gt;&lt;b&gt;Units&lt;/b&gt;&lt;br&gt;dB SPL for calibrated inputs; dBFS when the input was not calibrated while logging.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ログ全体の値で、測定マイクごとに 1 行です。&lt;br&gt;&lt;br&gt;&lt;b&gt;各列&lt;/b&gt;&lt;br&gt;・&lt;b&gt;Leq&lt;/b&gt;：全体の時間の等価騒音レベル。同じエネルギーになる、一定のレベルです。コンサートや 1 日の代表の値です。&lt;br&gt;・&lt;b&gt;LFmax&lt;/b&gt;／&lt;b&gt;LFmin&lt;/b&gt;：Fast のレベルの最大と最小。&lt;br&gt;・&lt;b&gt;LCpeak&lt;/b&gt;：C 特性のピークの最大。聴覚の保護の基準に使います（多くは 135〜140 dB）。&lt;br&gt;・&lt;b&gt;LAF10&lt;/b&gt;：時間の 10 % で超えたレベル。大きいときの値です。&lt;br&gt;・&lt;b&gt;LAF50&lt;/b&gt;：半分の時間で超えたレベル。真ん中の値です。&lt;br&gt;・&lt;b&gt;LAF90&lt;/b&gt;：時間の 90 % で超えたレベル。暗騒音の値です。&lt;br&gt;・&lt;b&gt;過大入力&lt;/b&gt;：入力が一度でもフルスケールに達したら「あり」。そのときは値が低めに出ていることがあります。&lt;br&gt;&lt;br&gt;&lt;b&gt;単位&lt;/b&gt;&lt;br&gt;校正した入力は dB SPL、記録したときに校正していなかった入力は dBFS です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2022" />
        <source>Level over time</source>
        <translation>レベルの変化</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2023" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The level of each interval over the time of the log: the bold line is the Leq of each row, the faint line above it the Fast maximum. Each measurement mic has its own colour (the same as its input card). The times along the bottom are the clock times.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• A steady bold line: steady noise. Sharp peaks of the faint line far above it: short loud events.&lt;br&gt;• Compare the bold line with your limit (for example LAeq 100 dB per 15 min at a concert).&lt;br&gt;• For the exact numbers, look at the table below.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ログの時間に沿った、間隔ごとのレベルです。太い線が各行の Leq、その上の薄い線が Fast の最大です。測定マイクごとに色が違います（入力カードと同じ色）。下の目盛りは時刻です。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・太い線がフラットなら、一定の騒音です。薄い線だけが鋭く高いところは、短い大きな音です。&lt;br&gt;・太い線を基準の値と比べます（例：コンサートで 15 分ごとの LAeq 100 dB）。&lt;br&gt;・正確な数字は、下の表で見ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2032" />
        <source>Every interval</source>
        <translation>間隔ごと</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2033" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;One row per interval: the start time, and for each measurement mic the Leq, the Fast maximum and minimum (in the chosen weighting), the C-weighted peak and "Overload" when the input reached full scale.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Drag the line between the graph and the table to give the table more room.&lt;br&gt;• To work with the numbers in a spreadsheet, use &lt;b&gt;Export CSV…&lt;/b&gt;; it has all weightings.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;間隔ごとに 1 行です。始めの時刻と、測定マイクごとの Leq、Fast の最大と最小（選んだ重み付け）、C 特性のピーク、入力がフルスケールに達したときの「過大入力」を表示します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・グラフと表の間の線をドラッグすると、表を広くできます。&lt;br&gt;・表計算ソフトで数字を使うときは、&lt;b&gt;CSV で書き出す…&lt;/b&gt;を使います。すべての重み付けが入ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2040" />
        <source>Export CSV</source>
        <translation>CSV で書き出す</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2041" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Saves the log as a CSV file that spreadsheet programs open: one row per interval with the time, and for each measurement mic the Leq, Fast maximum, Fast minimum and peak in A, C and Z weighting, and 1 when the input was overloaded.&lt;br&gt;&lt;br&gt;&lt;b&gt;Details&lt;/b&gt;&lt;br&gt;• The first lines (starting with #) say when the log started, the interval, and for each input the microphone, the calibration and the unit (dB SPL or dBFS).&lt;br&gt;• Decimal point ".", separator ",", UTF-8 text.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;ログを、表計算ソフトで開ける CSV ファイルに保存します。間隔ごとに 1 行で、時刻と、測定マイクごとの Leq・Fast の最大・Fast の最小・ピークを A・C・Z の重み付けで、過大入力があったときは 1 を入れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;詳しく&lt;/b&gt;&lt;br&gt;・最初の行（# で始まる行）に、始めた日時、間隔、入力ごとのマイク・校正・単位（dB SPL か dBFS）を書きます。&lt;br&gt;・小数点は「.」、区切りは「,」、文字は UTF-8 です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2049" />
        <source>Save report (PDF)</source>
        <translation>レポートを保存（PDF）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2050" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Makes a report of the log as a PDF file, ready to print or send.&lt;br&gt;&lt;br&gt;&lt;b&gt;What is in it&lt;/b&gt;&lt;br&gt;• Page 1: start, end and length, the logging interval, the audio interface, and for each input the microphone, how it is calibrated and the unit; the values of the whole log (Leq, LFmax, LFmin, LCpeak, LAF10/50/90, overload); the graph of the level over time.&lt;br&gt;• Next pages: a table of the levels. To keep the report short, rows are combined into longer ones (for example 1 min or 5 min) when the log is long.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The weighting chosen above is used for the Leq, maximum and minimum.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;ログのレポートを PDF ファイルで作ります。そのまま印刷したり、送ったりできます。&lt;br&gt;&lt;br&gt;&lt;b&gt;中身&lt;/b&gt;&lt;br&gt;・1 ページ目：始め・終わり・長さ、記録の間隔、オーディオインターフェース、入力ごとのマイク・校正方法・単位。ログ全体の値（Leq・LFmax・LFmin・LCpeak・LAF10/50/90・過大入力）。レベルの変化のグラフ。&lt;br&gt;・次のページから：レベルの表。ログが長いときは、レポートが長くなりすぎないよう、行をまとめます（例：1 分や 5 分ごと）。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;Leq・最大・最小には、上で選んだ重み付けを使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2060" />
        <source>Method</source>
        <translation>方法</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2061" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How the response of your microphone is found.&lt;br&gt;&lt;br&gt;&lt;b&gt;The two methods&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Comparison&lt;/b&gt;: with a &lt;b&gt;calibrated reference mic&lt;/b&gt; (one with the maker's calibration file; you can borrow one). Both are measured at the same place; the difference plus the known response of the reference is the response of your microphone. Nearly as exact as the reference itself.&lt;br&gt;• &lt;b&gt;Relative&lt;/b&gt;: with one of &lt;b&gt;your own&lt;/b&gt; microphones as the reference. The others are matched to it, so all of them read the same; whether they are right depends on the reference. Use it when you average several microphones (they then differ less from each other).&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Only the shape of the response is found (0 dB at 1 kHz). The level (sensitivity) is calibrated separately in &lt;b&gt;SPL calibration&lt;/b&gt;.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイクの周波数特性の求め方です。&lt;br&gt;&lt;br&gt;&lt;b&gt;2 つの方法&lt;/b&gt;&lt;br&gt;・&lt;b&gt;比較校正&lt;/b&gt;：&lt;b&gt;校正済みの基準マイク&lt;/b&gt;（メーカーの校正ファイルがあるマイク。借りてもよい）を使います。同じ場所で両方を測り、その差に基準マイクの特性を足したものが、校正するマイクの特性です。基準マイクとほぼ同じ正確さになります。&lt;br&gt;・&lt;b&gt;相対校正&lt;/b&gt;：&lt;b&gt;手持ちのマイク&lt;/b&gt;の 1 本を基準にして、ほかのマイクをそろえます。どのマイクも同じ値を示すようになりますが、正しいかどうかは基準マイクしだいです。複数のマイクを平均するとき（マイクどうしの差が減ります）に使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;求めるのは特性の形だけです（1 kHz で 0 dB）。絶対レベル（感度）は、&lt;b&gt;音圧基準の校正&lt;/b&gt;で別に校正します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2073" />
        <source>Reference mic</source>
        <translation>基準マイク</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2074" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The microphone the other one is compared with. For a &lt;b&gt;comparison&lt;/b&gt; only microphones with a measured response (maker's calibration file, or an earlier comparison) are listed. For a &lt;b&gt;relative&lt;/b&gt; calibration every registered microphone is listed.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Register the reference first in &lt;b&gt;Measurement mic settings&lt;/b&gt; and read its calibration file.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;比べる相手のマイクです。&lt;b&gt;比較校正&lt;/b&gt;では、測った特性があるマイク（メーカーの校正ファイル、または前の比較校正）だけを出します。&lt;b&gt;相対校正&lt;/b&gt;では、登録したすべてのマイクを出します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;基準マイクは、先に&lt;b&gt;測定マイク設定&lt;/b&gt;で登録し、校正ファイルを読み込んでおきます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2081" />
        <source>Mic to calibrate</source>
        <translation>校正するマイク</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2082" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The microphone whose response is measured. The result is stored in this microphone (&lt;b&gt;Save to the mic to calibrate&lt;/b&gt;), with the method, today's date and the name of the reference.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Register it first in &lt;b&gt;Measurement mic settings&lt;/b&gt; (a name and the maker and model are enough).</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;特性を測るマイクです。結果はこのマイクに保存します（&lt;b&gt;校正するマイクに保存&lt;/b&gt;）。方法・今日の日付・基準マイクの名前も一緒に残します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;先に&lt;b&gt;測定マイク設定&lt;/b&gt;で登録しておきます（名前とメーカー・型番だけで足ります）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2088" />
        <source>Arrangement</source>
        <translation>配置</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2089" />
        <source>&lt;b&gt;The two ways&lt;/b&gt;&lt;br&gt;• &lt;b&gt;One after the other, same input&lt;/b&gt;: the most exact. Put the reference in the stand, measure; take it out, put the mic to calibrate in exactly the same place, measure. Repeat. Both use the same input and preamp, so the input does not count.&lt;br&gt;• &lt;b&gt;Side by side, two inputs&lt;/b&gt;: both microphones at the same time, as close together as possible (capsules touching, pointing the same way). Quicker, but the two places differ a little, which shows in the highs (above about 5 kHz), and the two inputs must have the same gain.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;For the side-by-side way, measure a second time with the microphones swapped; the average of both is more exact.</source>
        <translation>&lt;b&gt;2 つの方法&lt;/b&gt;&lt;br&gt;・&lt;b&gt;順番に（同じ入力・同じ位置で差し替える）&lt;/b&gt;：いちばん正確です。基準マイクをスタンドに付けて測り、外して、校正するマイクをまったく同じ位置に付けて測ります。これを繰り返します。同じ入力・同じプリアンプを使うので、入力の違いが入りません。&lt;br&gt;・&lt;b&gt;並べて同時に（2 つの入力）&lt;/b&gt;：2 本を同時に、できるだけ近くに並べて（カプセルを触れ合わせ、同じ向きに）測ります。早くできますが、位置のわずかな違いが高域（約 5 kHz より上）に出ます。2 つの入力のゲインは同じにします。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;並べて測るときは、2 本の位置を入れ替えてもう一度測ります。両方の平均のほうが正確です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2099" />
        <source>Input</source>
        <translation>入力</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2100" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The input the microphone is connected to. Only inputs set to &lt;b&gt;Measurement mic&lt;/b&gt; in I/O setup are listed. The microphone assigned to the input there does not matter here: the measurement is made without any microphone correction.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイクをつないだ入力です。I/Oセットアップで&lt;b&gt;測定マイク&lt;/b&gt;にした入力だけを出します。そこで入力に割り当てたマイクは、ここでは関係ありません。マイクの補正をかけずに測ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2105" />
        <source>Time window</source>
        <translation>時間窓</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2106" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How much of the sound is used: only the direct sound from the loudspeaker, cut off before the first reflection (floor, walls) arrives. Reflections differ between two microphone places and would show as ripples in the result.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one?&lt;/b&gt;&lt;br&gt;• The window must end before the first reflection. With the loudspeaker 1.5 m from the microphone and 1.5 m above the floor, the floor reflection comes about 5 ms after the direct sound: choose &lt;b&gt;5 ms&lt;/b&gt;.&lt;br&gt;• A shorter window removes more of the room but works only at higher frequencies: below about 1.5 ÷ window (300 Hz for 5 ms) the full sound is used. &lt;b&gt;3 ms&lt;/b&gt;: from 500 Hz; &lt;b&gt;10 ms&lt;/b&gt;: from 150 Hz.&lt;br&gt;• &lt;b&gt;None&lt;/b&gt;: in a very damped room or outdoors.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Most measurement microphones are flat in the lows; the important part is the highs, where the window works well.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;インパルス応答のうち、どの時間範囲を使うかです。スピーカーからの直接音だけを使い、最初の反射（床・壁）が届く前で切ります。反射は 2 本のマイクの位置で違うので、使うと結果に細かい凹凸が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれにする？&lt;/b&gt;&lt;br&gt;・時間窓は、最初の反射が届く前に終わる必要があります。スピーカーとマイクが 1.5 m 離れ、床から 1.5 m の高さなら、床の反射は直接音の約 5 ms 後に届きます。&lt;b&gt;5 ms&lt;/b&gt; を選びます。&lt;br&gt;・時間窓を短くすると反射の影響を多く除けますが、効くのは高域だけです。およそ 1.5 ÷ 時間窓の長さ（5 ms なら 300 Hz）より下は、時間窓をかけずに全体を使います。&lt;b&gt;3 ms&lt;/b&gt;：500 Hz から、&lt;b&gt;10 ms&lt;/b&gt;：150 Hz から。&lt;br&gt;・&lt;b&gt;なし&lt;/b&gt;：吸音が非常に多い部屋や屋外のとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;多くの測定マイクは低域ではフラットです。重要なのは高域で、そこでは時間窓がよく効きます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2118" />
        <source>Measure</source>
        <translation>測定</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2119" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Measures the transfer function from the loudspeaker to the microphone for about 5 seconds (the first 1.5 s are skipped while the average fills). Each press adds one measurement.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to do it&lt;/b&gt;&lt;br&gt;1. Connect the reference signal (I/O setup), press &lt;b&gt;▶ Measure&lt;/b&gt;, and play &lt;b&gt;pink noise&lt;/b&gt; from the generator, 10–20 dB above the background noise.&lt;br&gt;2. &lt;b&gt;One after the other&lt;/b&gt;: put the reference in the stand → &lt;b&gt;Measure the reference mic&lt;/b&gt;; put the mic to calibrate in the same place → &lt;b&gt;Measure the mic to calibrate&lt;/b&gt;. Repeat 3 times, taking the microphones out and back in each time.&lt;br&gt;3. &lt;b&gt;Side by side&lt;/b&gt;: &lt;b&gt;Measure both&lt;/b&gt;, 3 times; swap the two places between the measurements.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• The microphones are not at exactly the same place (1 cm already changes the highs).&lt;br&gt;• Different angle: point both the same way at the loudspeaker.&lt;br&gt;• Noise while measuring: talk, steps, air conditioning.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;スピーカーからマイクまでのトランスファー（周波数特性）を、約 5 秒測ります（アベレージが安定するまでの最初の 1.5 秒は使いません）。押すたびに 1 回分が増えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;やり方&lt;/b&gt;&lt;br&gt;1. リファレンスをつなぎ（I/Oセットアップ）、&lt;b&gt;▶ 測定&lt;/b&gt;を押し、シグナルジェネレーターで&lt;b&gt;ピンクノイズ&lt;/b&gt;を、暗騒音より 10〜20 dB 大きく出します。&lt;br&gt;2. &lt;b&gt;順番に&lt;/b&gt;：基準マイクをスタンドに付けて&lt;b&gt;基準マイクを測定&lt;/b&gt;。校正するマイクを同じ位置に付けて&lt;b&gt;校正するマイクを測定&lt;/b&gt;。マイクを付け外ししながら、3 回繰り返します。&lt;br&gt;3. &lt;b&gt;並べて同時に&lt;/b&gt;：&lt;b&gt;両方を測定&lt;/b&gt;を 3 回。測るたびに 2 本の位置を入れ替えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・マイクの位置がまったく同じでない（1 cm でも高域が変わります）。&lt;br&gt;・向きが違う：どちらもスピーカーに同じように向けます。&lt;br&gt;・測っている間の騒音：話し声、足音、空調。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2132" />
        <source>Start again</source>
        <translation>やり直す</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2133" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Forgets all measurements of this window and the result, to start again (for example after moving the loudspeaker). Changing the method, a microphone or an input does this too.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;この画面で測ったものと結果をすべて消して、最初からやり直します（例：スピーカーを動かしたあと）。方法・マイク・入力を変えたときも、同じように消えます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2138" />
        <location filename="../src/app/HelpTexts.cpp" line="2252" />
        <source>Result</source>
        <translation>結果</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2139" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The frequency response of the microphone to calibrate, found from the measurements: 0 dB at 1 kHz. Above 0 dB the microphone hears that frequency louder than at 1 kHz, below 0 dB softer. With several measurements the faint lines show the spread (± one standard deviation).&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• A good measurement microphone stays within about ±1 dB up to 10 kHz and may rise or fall a few dB above.&lt;br&gt;• Faint lines far from the line: the measurements differ (position, angle, noise); measure again.&lt;br&gt;• Sharp narrow dips and peaks are usually not the microphone but reflections; use a shorter time window or move away from walls.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;測った結果から求めた、校正するマイクの周波数特性です。1 kHz で 0 dB です。0 dB より上はその周波数の感度が 1 kHz より高く、下は低いという意味です。何回か測ったときは、薄い線がばらつき（± 標準偏差）を表します。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・よい測定マイクは、10 kHz までおよそ ±1 dB に収まり、その上で数 dB 上がったり下がったりします。&lt;br&gt;・薄い線が線から大きく離れているとき：測るたびに違っています（位置・向き・騒音）。測り直します。&lt;br&gt;・鋭く細い凹凸は、たいていマイクではなく反射です。時間窓を短くするか、壁から離します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2149" />
        <source>Save to the mic to calibrate</source>
        <translation>校正するマイクに保存</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2150" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Stores the result as the frequency response of the microphone to calibrate, with &lt;b&gt;How it was made&lt;/b&gt; = Comparison calibration or Relative calibration, today's date and the reference as the source. It is used at once for every input this microphone is assigned to.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• A response from the maker's calibration file is replaced only after you confirm.&lt;br&gt;• The date starts the reminder to calibrate again.&lt;br&gt;• Export the microphone afterwards (&lt;b&gt;Measurement mic settings → Export…&lt;/b&gt;) to keep a copy.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;結果を、校正するマイクの周波数特性として保存します。&lt;b&gt;作成方法&lt;/b&gt;は「比較校正」か「相対校正」、日付は今日、出典は基準マイクになります。このマイクを割り当てたすべての入力で、すぐに使われます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・メーカーの校正ファイルの特性は、確認してから置き換えます。&lt;br&gt;・この日付から、再校正の通知の時期を数えます。&lt;br&gt;・保存したら、マイクを書き出して（&lt;b&gt;測定マイク設定 → 書き出し…&lt;/b&gt;）バックアップを残しておくと安心です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2159" />
        <source>Impulse response: what it is</source>
        <translation>インパルス応答：これは何？</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2160" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How a space (a room, a hall; or a loudspeaker in it) answers one short click: the direct sound first, then the reflections from floor, walls and ceiling, then the reverberation dying away. From it come the &lt;b&gt;reverberation time&lt;/b&gt;, the &lt;b&gt;clarity&lt;/b&gt; of speech and music, and the &lt;b&gt;speech transmission index (STI)&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;How it is measured&lt;/b&gt;&lt;br&gt;Instead of a click (too weak, and noise spoils it) a &lt;b&gt;sweep&lt;/b&gt; is played: a tone gliding from low to high. The recording is converted back into the answer to a click. This gives a clean result even with some background noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to start&lt;/b&gt;&lt;br&gt;1. Set one input to &lt;b&gt;Measurement mic&lt;/b&gt; (I/O setup) and press &lt;b&gt;▶ Measure&lt;/b&gt;.&lt;br&gt;2. Choose the loudspeaker output in the signal generator and set the &lt;b&gt;Output level&lt;/b&gt; (the sweep uses it). Start at a low level.&lt;br&gt;3. Press &lt;b&gt;● Measure with a sweep&lt;/b&gt; and keep quiet until it ends.&lt;br&gt;4. Read the decay and the table. Measure at 2–3 places in the space and compare.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• An input set to &lt;b&gt;Reference signal&lt;/b&gt; (the generator output connected back to an input) is used automatically: the timing becomes exact.&lt;br&gt;• Nothing needs to be calibrated: the parameters depend only on the shape of the decay.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;空間（または空間の中のスピーカー）の、短いパルス音（「パチン」という音）1 回に対する応答です。まず直接音、次に床・壁・天井からの反射、そして消えていく残響が続きます。ここから、&lt;b&gt;残響時間&lt;/b&gt;、音声や音楽の&lt;b&gt;明瞭度&lt;/b&gt;、&lt;b&gt;音声伝送指標（STI）&lt;/b&gt;が分かります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どうやって測る？&lt;/b&gt;&lt;br&gt;パルス音（エネルギーが小さく、騒音に埋もれます）の代わりに、&lt;b&gt;スイープ&lt;/b&gt;を出します。低域から高域へ連続的に周波数が上がる信号です。録音した信号から、計算でインパルス応答を求めます。少し騒音があっても、きれいな結果になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;始め方&lt;/b&gt;&lt;br&gt;1. I/Oセットアップで入力を 1 つ&lt;b&gt;測定マイク&lt;/b&gt;にし、&lt;b&gt;▶ 測定&lt;/b&gt;を押します。&lt;br&gt;2. シグナルジェネレーターでスピーカーの出力先を選び、&lt;b&gt;出力レベル&lt;/b&gt;を決めます（スイープはこのレベルで出ます）。最初は小さめにします。&lt;br&gt;3. &lt;b&gt;● スイープで測定&lt;/b&gt;を押し、終わるまで静かにします。&lt;br&gt;4. 減衰のグラフと表を読みます。空間の 2〜3 か所で測って比べます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・&lt;b&gt;リファレンス&lt;/b&gt;にした入力（シグナルジェネレーターの出力を入力に戻したもの）があれば、自動で使います。時間軸が正確になります。&lt;br&gt;・校正は要りません。指標は、減衰の形だけで決まります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2178" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The test signal played to measure the impulse response.&lt;br&gt;&lt;br&gt;&lt;b&gt;The two signals&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Sweep&lt;/b&gt; (usual): a tone gliding from 20 Hz to 20 kHz. Gives the most range above the background noise, and distortion of the loudspeaker does not disturb the result.&lt;br&gt;• &lt;b&gt;Pink noise&lt;/b&gt;: a calculated noise in which every frequency is present at a steady level. In a hall with people it is often &lt;b&gt;more acceptable&lt;/b&gt; than a sweep, and it is less sensitive to a short disturbance (a cough spreads over all of it). Needs a longer measurement for the same result: choose 10 s or more.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Both are played once at the &lt;b&gt;Output level&lt;/b&gt; of the signal generator. The result is calculated in the same way.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;インパルス応答の測定に使うテスト信号です。&lt;br&gt;&lt;br&gt;&lt;b&gt;2 つの信号&lt;/b&gt;&lt;br&gt;・&lt;b&gt;スイープ&lt;/b&gt;（通常はこれ）：20 Hz から 20 kHz へ連続的に周波数が上がる信号です。暗騒音に対して最も大きな S/N が取れ、スピーカーのひずみが結果を乱しません。&lt;br&gt;・&lt;b&gt;ピンクノイズ&lt;/b&gt;：すべての周波数が一定のレベルで含まれるように作ったノイズです。人のいるホールなどでは、スイープより&lt;b&gt;受け入れられやすい&lt;/b&gt;ことがあり、短い妨害音（せきなど）にも強くなります（全体に広がるため）。同じ結果を得るには長く測る必要があります。10 秒以上を選びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;どちらもシグナルジェネレーターの&lt;b&gt;出力レベル&lt;/b&gt;で一度だけ出します。結果は同じ方法で計算します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2189" />
        <source>Length</source>
        <translation>長さ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2190" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How long the test signal (sweep or noise) lasts.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one?&lt;/b&gt;&lt;br&gt;• Longer = more energy at each frequency = less influence of background noise: each doubling gains about 3 dB.&lt;br&gt;• &lt;b&gt;5 s&lt;/b&gt;: the usual choice for a sweep.&lt;br&gt;• &lt;b&gt;10–20 s&lt;/b&gt;: noisy places, large halls with long reverberation, or pink noise.&lt;br&gt;• &lt;b&gt;1–2 s&lt;/b&gt;: quick checks in a quiet room.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;Someone talks or a door slams during a sweep: the result shows bumps. Measure again.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;テスト信号（スイープまたはノイズ）の長さです。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれにする？&lt;/b&gt;&lt;br&gt;・長いほど各周波数のエネルギーが増え、騒音の影響が減ります。長さを 2 倍にすると約 3 dB よくなります。&lt;br&gt;・&lt;b&gt;5 秒&lt;/b&gt;：スイープなら通常はこれ。&lt;br&gt;・&lt;b&gt;10〜20 秒&lt;/b&gt;：騒がしい場所、残響の長い大きなホール、またはピンクノイズのとき。&lt;br&gt;・&lt;b&gt;1〜2 秒&lt;/b&gt;：静かな部屋での簡単な確認。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;スイープ中に話し声やドアの音がすると、結果に凸凹が出ます。測り直します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2199" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How long recording continues after the sweep ends, so that the reverberation can die away. It is also the length of the impulse response.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one?&lt;/b&gt;&lt;br&gt;Choose at least the reverberation time of the space, better 1.5 times: &lt;b&gt;1 s&lt;/b&gt; small rooms and offices, &lt;b&gt;2 s&lt;/b&gt; classrooms and meeting rooms, &lt;b&gt;4 s&lt;/b&gt; halls and gyms, &lt;b&gt;8 s&lt;/b&gt; churches and very large spaces.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;Too short: the decay is cut off and the reverberation times come out too short or cannot be measured (shown as —).</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;スイープが終わったあと、残響が消えるまで録音を続ける時間です。インパルス応答の長さにもなります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれにする？&lt;/b&gt;&lt;br&gt;空間の残響時間以上、できれば 1.5 倍にします。&lt;b&gt;1 秒&lt;/b&gt;：小さな部屋・事務室、&lt;b&gt;2 秒&lt;/b&gt;：教室・会議室、&lt;b&gt;4 秒&lt;/b&gt;：ホール・体育館、&lt;b&gt;8 秒&lt;/b&gt;：教会やとても大きな空間。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;短すぎると減衰が途中で切れ、残響時間が短く出るか、測れません（— と表示）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2246" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Saves the impulse response of the selected result as a WAV file (32-bit floating point, mono). It starts 10 ms before the direct sound.&lt;br&gt;&lt;br&gt;&lt;b&gt;What for?&lt;/b&gt;&lt;br&gt;• To keep it with the report of the space.&lt;br&gt;• To open it later here, or in other programs (for example for a convolution reverb or for a simulation).</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;選んだ結果のインパルス応答を WAV ファイル（32 ビット浮動小数点、モノラル）に保存します。直接音の 10 ms 前から始まります。&lt;br&gt;&lt;br&gt;&lt;b&gt;何に使う？&lt;/b&gt;&lt;br&gt;・空間の報告書と一緒に残す。&lt;br&gt;・あとでこのアプリで開いたり、ほかのソフト（畳み込みリバーブやシミュレーションなど）で使ったりする。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2253" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Which result is shown: one per measurement mic of the last measurement, or one per channel of an opened file.&lt;br&gt;&lt;br&gt;&lt;b&gt;Several mics at once&lt;/b&gt;&lt;br&gt;Every input set to &lt;b&gt;Measurement mic&lt;/b&gt; is recorded at the same time, from the same sweep. With two or more mics, choose &lt;b&gt;All mics (overlaid)&lt;/b&gt;: the graph shows the decay curves (or the impulse responses) of all mics in their colors, and the table compares the mics for the band chosen in &lt;b&gt;Band&lt;/b&gt;, with their &lt;b&gt;Average&lt;/b&gt; (of the reliable values only; values in parentheses are left out). Averaging several mic positions is the usual way to describe a room. The waterfall shows one mic at a time.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;表示する結果です。最後の測定の測定マイクごと、または開いたファイルのチャンネルごとに 1 つあります。&lt;br&gt;&lt;br&gt;&lt;b&gt;複数のマイクで同時に&lt;/b&gt;&lt;br&gt;&lt;b&gt;測定マイク&lt;/b&gt;にした入力は、すべて同じスイープで同時に録音します。マイクが 2 本以上のときは&lt;b&gt;すべてのマイク（重ねて表示）&lt;/b&gt;を選びます。グラフには各マイクの減衰曲線（またはインパルス応答）がそれぞれの色で重なり、表では&lt;b&gt;帯域&lt;/b&gt;で選んだ帯域について、マイクごとの値と&lt;b&gt;平均&lt;/b&gt;を比べられます（平均は信頼できる値だけ。かっこ付きの値は入れません）。空間の響きは、いくつかのマイク位置の平均で表すのが一般的です。ウォーターフォールは 1 本ずつ表示します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2285" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The selected result and band, as chosen in &lt;b&gt;Show&lt;/b&gt;. Time 0 is the arrival of the direct sound.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Decay&lt;/b&gt;: the reverberation time is the time the decay curve needs to fall by 60 dB. A curve that falls 30 dB in 0.5 s has a reverberation time of 1 s.&lt;br&gt;• Where the energy meets the dashed line, the space is as quiet as the background noise: the curve after it is not used.&lt;br&gt;• &lt;b&gt;Waveform&lt;/b&gt;: separate spikes after the direct sound are reflections; their delay × 343 m/s is the extra path length.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;&lt;b&gt;表示&lt;/b&gt;で選んだ、選んだ結果と帯域のグラフです。時間 0 は直接音が届いた時です。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;減衰&lt;/b&gt;：残響時間は、減衰曲線が 60 dB 下がるのにかかる時間です。0.5 秒で 30 dB 下がるなら、残響時間は 1 秒です。&lt;br&gt;・エネルギーが点線と交わる所から先は、暗騒音に埋もれています。そこより後の曲線は使いません。&lt;br&gt;・&lt;b&gt;波形&lt;/b&gt;：直接音のあとの離れたピークは反射です。その遅延時間 × 343 m/s が、直接音との経路差です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2295" />
        <source>&lt;b&gt;The values&lt;/b&gt;&lt;br&gt;• &lt;b&gt;EDT&lt;/b&gt; (early decay time): from the first 10 dB of the decay, times 6. Close to what one hears as reverberance.&lt;br&gt;• &lt;b&gt;T20&lt;/b&gt;, &lt;b&gt;T30&lt;/b&gt;: the reverberation time from the decay from −5 to −25 dB (×3) and from −5 to −35 dB (×2). &lt;b&gt;T30&lt;/b&gt; is the usual value to report; T20 when there is less dynamic range.&lt;br&gt;• &lt;b&gt;C50&lt;/b&gt;: clarity for speech: energy of the first 50 ms against the rest, in dB. Above 0 dB is good for speech.&lt;br&gt;• &lt;b&gt;C80&lt;/b&gt;: clarity for music, with 80 ms. About −2 to +4 dB is usual for concert halls.&lt;br&gt;• &lt;b&gt;D50&lt;/b&gt;: definition: share of the energy in the first 50 ms, in %. Above 50 % is good for speech.&lt;br&gt;• &lt;b&gt;Dynamic range&lt;/b&gt;: how far the decay falls before the background noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;Values in brackets&lt;/b&gt;&lt;br&gt;Not dependable: the dynamic range is too small (T20 needs 35 dB, T30 45 dB), or the decay is not straight, or (in low, narrow bands) the reverberation is shorter than twice the band filter's own ringing, so the value would mostly show the filter. — means it could not be measured. Measure with a longer sweep, louder, or more quietly; for short reverberation at low frequencies, use octave bands.&lt;br&gt;&lt;br&gt;&lt;b&gt;Typical reverberation times&lt;/b&gt;&lt;br&gt;Living room 0.4 s · classroom 0.6–0.8 s · meeting room 0.5–0.8 s · concert hall 1.8–2.2 s · church 3–6 s.</source>
        <translation>&lt;b&gt;値の意味&lt;/b&gt;&lt;br&gt;・&lt;b&gt;EDT&lt;/b&gt;（初期減衰時間）：減衰の最初の 10 dB から求め、6 倍したもの。聴感上の残響感に近い値です。&lt;br&gt;・&lt;b&gt;T20&lt;/b&gt;・&lt;b&gt;T30&lt;/b&gt;：残響時間です。−5 から −25 dB の減衰から（×3）、−5 から −35 dB の減衰から（×2）求めます。報告には通常 &lt;b&gt;T30&lt;/b&gt; を使います。ダイナミックレンジが足りないときは T20 を使います。&lt;br&gt;・&lt;b&gt;C50&lt;/b&gt;：音声のクラリティ（明瞭度）。最初の 50 ms のエネルギーとそれ以降の比（dB）です。0 dB より大きければ音声が聞き取りやすい空間です。&lt;br&gt;・&lt;b&gt;C80&lt;/b&gt;：音楽のクラリティ（明瞭度）。80 ms で求めます。コンサートホールでは −2〜+4 dB くらいが一般的です。&lt;br&gt;・&lt;b&gt;D50&lt;/b&gt;：ディフィニション（明瞭度）。最初の 50 ms に入るエネルギーの割合（%）です。50 % を超えると音声が聞き取りやすい空間です。&lt;br&gt;・&lt;b&gt;ダイナミックレンジ&lt;/b&gt;：暗騒音に達するまでの減衰量です。&lt;br&gt;&lt;br&gt;&lt;b&gt;かっこ付きの値&lt;/b&gt;&lt;br&gt;信頼できない値です。ダイナミックレンジが足りない（T20 は 35 dB、T30 は 45 dB 必要）か、減衰が直線的ではないか、低くて幅の狭い帯域で、残響が帯域フィルター自身の響きの 2 倍より短い（値の大部分がフィルターの響きになる）ためです。— は測れなかったことを表します。スイープを長くする、レベルを上げる、または静かな時に測ります。低い周波数の短い残響は、オクターブで見ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;残響時間の目安&lt;/b&gt;&lt;br&gt;住宅の居室 0.4 秒 ・ 教室 0.6〜0.8 秒 ・ 会議室 0.5〜0.8 秒 ・ コンサートホール 1.8〜2.2 秒 ・ 教会 3〜6 秒。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2312" />
        <source>Assessment</source>
        <translation>評価</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2313" />
        <source>&lt;b&gt;What it shows&lt;/b&gt;&lt;br&gt;What the values of this result say about the measurement and the space, and what to do. Each line starts with a mark: &lt;b&gt;Good&lt;/b&gt; (nothing to do), &lt;b&gt;Check&lt;/b&gt; (worth a look or an improvement), &lt;b&gt;Problem&lt;/b&gt; (measure again or fix first), &lt;b&gt;Info&lt;/b&gt; (how to read it). The same text goes into the PDF report.&lt;br&gt;&lt;br&gt;&lt;b&gt;The rules&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Measurement&lt;/b&gt;: the decay above the background noise. T30 needs 45 dB, T20 35 dB.&lt;br&gt;• &lt;b&gt;Reverberation time&lt;/b&gt;: the mean of 500 Hz and 1 kHz (T30, else T20), as is usual for describing a space. Below 0.6 s dry, 0.6–1.0 s somewhat short, 1.0–1.6 s medium, 1.6–2.4 s long, longer: very long.&lt;br&gt;• &lt;b&gt;Bass ratio&lt;/b&gt;: (T125 + T250) / (T500 + T1k). Above 1.3 the low frequencies ring much longer (boomy); below 0.9 they ring shorter (thin).&lt;br&gt;• &lt;b&gt;Straight decay&lt;/b&gt;: T30 more than 10 % longer than T20 in the middle bands means a bent decay. A bent curve for all frequencies often comes only from longer low frequencies: look at the bands.&lt;br&gt;• &lt;b&gt;EDT / T30&lt;/b&gt; below 0.75: strong direct sound, the mic is close to the loudspeaker.&lt;br&gt;• &lt;b&gt;D/R&lt;/b&gt;: above 0 dB the direct sound is louder (inside the critical distance).&lt;br&gt;• &lt;b&gt;STI&lt;/b&gt;: 0.75 and up excellent, 0.60 good, 0.45 fair, 0.30 poor, below bad. &lt;b&gt;D50&lt;/b&gt;: 50 % or more is good for speech.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;These are rules applied to numbers: a guide, not a verdict. The values hold for this mic position and for the space as it is now (an audience absorbs sound and shortens the reverberation). Measure at several audience positions and listen.</source>
        <translation>&lt;b&gt;表すもの&lt;/b&gt;&lt;br&gt;この結果の値から分かる、測定と空間の状態と、どうすればよいかです。各行の始めの印：&lt;b&gt;良い&lt;/b&gt;（このままでよい）、&lt;b&gt;確認&lt;/b&gt;（見直す・改善するとよい）、&lt;b&gt;問題&lt;/b&gt;（先に測り直す・直す）、&lt;b&gt;参考&lt;/b&gt;（読み方）。同じ文章が PDF レポートにも入ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;判定の決まり&lt;/b&gt;&lt;br&gt;・&lt;b&gt;測定&lt;/b&gt;：暗騒音より上の減衰量。T30 には 45 dB、T20 には 35 dB が必要です。&lt;br&gt;・&lt;b&gt;残響時間&lt;/b&gt;：空間を表すときの通例どおり、500 Hz と 1 kHz の平均（T30、なければ T20）。0.6 秒未満は響きが少ない、0.6〜1.0 秒はやや短い、1.0〜1.6 秒は中くらい、1.6〜2.4 秒は長い、それより長ければとても長い。&lt;br&gt;・&lt;b&gt;低音の響きの比（バスレシオ）&lt;/b&gt;：(T125 + T250) ÷ (T500 + T1k)。1.3 を超えると低域の響きがかなり長く（こもりやすい）、0.9 未満なら低域の響きが短い（薄く聞こえる）。&lt;br&gt;・&lt;b&gt;減衰のまっすぐさ&lt;/b&gt;：中域の帯域で T30 が T20 より 10 % 以上長いと、減衰が曲がっています。すべての周波数の曲線が曲がって見えるのは、低域の響きが長いだけのことが多いので、帯域ごとに見ます。&lt;br&gt;・&lt;b&gt;EDT ÷ T30&lt;/b&gt; が 0.75 未満：直接音が強く、マイクがスピーカーに近い位置です。&lt;br&gt;・&lt;b&gt;D/R&lt;/b&gt;：0 dB より大きければ直接音のほうが大きい（臨界距離より内側）。&lt;br&gt;・&lt;b&gt;STI&lt;/b&gt;：0.75 以上は非常に良い、0.60 以上は良い、0.45 以上はまずまず、0.30 以上は不十分、それ未満は悪い。&lt;b&gt;D50&lt;/b&gt;：50 % 以上なら話し声に向いています。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;数値に決まった規則を当てはめた目安で、最終的な判定ではありません。値はこのマイクの位置と、今の空間の状態のものです（客席に人が入ると音を吸い、残響は短くなります）。客席のいくつかの位置で測り、耳でも確かめてください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2347" />
        <source>Waterfall</source>
        <translation>ウォーターフォール</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2363" />
        <source>Impulse response (transfer function)</source>
        <translation>インパルス応答（トランスファー（周波数特性））</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2364" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Shows or hides a fourth graph under the others: the &lt;b&gt;live impulse response&lt;/b&gt;, calculated from the same measurement as the magnitude and phase. The selector next to it sets how much time is shown (20–500 ms).&lt;br&gt;&lt;br&gt;&lt;b&gt;When is it useful?&lt;/b&gt;&lt;br&gt;• To check the delay: the direct sound should be at 0 ms. If it is somewhere else, the delay is not set right.&lt;br&gt;• To see reflections (a desk, the floor, a wall nearby) and how far away they are.&lt;br&gt;• To compare the arrival of two loudspeakers (each mic has its own colour).</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;ほかのグラフの下に、4 つ目のグラフとして&lt;b&gt;ライブのインパルス応答&lt;/b&gt;を出したり消したりします。マグニチュード・位相と同じ測定から計算します。隣の選択欄で、表示する時間（20〜500 ms）を決めます。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに役立つ？&lt;/b&gt;&lt;br&gt;・ディレイの確認：直接音は 0 ms にあるはずです。ほかの所にあれば、ディレイが合っていません。&lt;br&gt;・反射（机・床・近くの壁）と、それがどれだけ離れているかを見る。&lt;br&gt;・2 つのスピーカーの到達時間を比べる（マイクごとに色が違います）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2373" />
        <source>Impulse response (live)</source>
        <translation>インパルス応答（ライブ）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2374" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How the system answers one short click, calculated continuously from the pink noise: time on the horizontal axis, the strongest peak = 1. Time 0 is the direct sound after the delay correction; the few milliseconds before it are shown too.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• One sharp peak at 0 ms: the delay is right.&lt;br&gt;• Smaller peaks later: reflections. Their delay × 343 m/s is the extra path length (1 ms = 34 cm).&lt;br&gt;• Ripples before the peak: often the band limit of the measurement or a filter of the loudspeaker, not a real early sound.&lt;br&gt;• A wide, smeared peak: the delay keeps changing (moving air, a moving microphone) or the coherence is low.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The longest time that can be shown is about half the FFT size (&lt;b&gt;FFT size&lt;/b&gt; in the detailed settings); for a room's reverberation use the &lt;b&gt;Impulse response&lt;/b&gt; tab instead.&lt;br&gt;&lt;br&gt;&lt;b&gt;In a window of its own&lt;/b&gt;&lt;br&gt;The &lt;b&gt;window icon&lt;/b&gt; (a window with an arrow out of it, at the end of the title row) moves this graph into a separate window, to see it large or on another screen. It keeps measuring there, also while another measurement is shown in the main window, and &lt;b&gt;❚❚ Pause&lt;/b&gt; freezes it as well. To put it back, close that window (×), or press &lt;b&gt;Put it back here&lt;/b&gt; in its place in the main window.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;システムのインパルス応答（短いパルス音 1 回に対する応答）を、ピンクノイズから連続して計算したものです。横軸は時間で、最大のピークを 1 とします。時間 0 はディレイを補正した後の直接音で、その少し前も表示します。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・0 ms に鋭いピークが 1 本：ディレイが合っています。&lt;br&gt;・あとに続く小さなピーク：反射です。その遅延時間 × 343 m/s が、直接音との経路差です（1 ms ＝ 34 cm）。&lt;br&gt;・ピークの前の細かい波：多くは測定帯域の制限や、スピーカーのフィルターによるもので、実際に早く届いた音ではありません。&lt;br&gt;・幅の広い、ぼやけたピーク：ディレイが変わり続けている（風、マイクが動く）か、コヒーレンスが低い状態です。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;表示できる時間の長さは、およそ FFT サイズの半分までです（詳しい設定の &lt;b&gt;FFT サイズ&lt;/b&gt;）。空間の残響を見るなら、&lt;b&gt;インパルス応答&lt;/b&gt;のタブを使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;別ウィンドウで見る&lt;/b&gt;&lt;br&gt;見出しの列の最後にある&lt;b&gt;ウィンドウのアイコン&lt;/b&gt;（枠から矢印が出ている絵）を押すと、このグラフを別ウィンドウに移し、大きく表示したり、別のモニターに出したりできます。メイン画面でほかの測定を見ている間も、そのウィンドウで測定を続けます。&lt;b&gt;❚❚ 一時停止&lt;/b&gt;で、そのウィンドウの表示も止まります。元に戻すには、そのウィンドウを閉じる（×）か、メイン画面の元の場所の&lt;b&gt;ここに戻す&lt;/b&gt;を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2391" />
        <source>Choose by purpose</source>
        <translation>目的別選択</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2392" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Opens a short list of common jobs: the frequency response of a loudspeaker, aligning two sounds (delay), the reverberation of a space, and the sound level. Choosing one opens the right measurement and sets its settings to good values. Measuring starts if it was stopped.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The signal generator is never started for you: you start it when the amplifier is ready.&lt;br&gt;• If something is missing (for example the reference signal input), you are told what to do.&lt;br&gt;• You can change any setting afterwards.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;よくある作業の一覧を開きます。スピーカーの周波数特性、ディレイ合わせ、空間の響き、SPL（音圧）です。選ぶと、適した測定を開き、設定を推奨値にそろえます。測定が止まっていれば始めます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・シグナルジェネレーターは自動では出しません。アンプの準備ができてから、手動で出力します。&lt;br&gt;・足りないもの（リファレンスの入力など）があれば、何をすればよいかを知らせます。&lt;br&gt;・あとから、どの設定も変えられます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2401" />
        <source>Frequency response of a loudspeaker</source>
        <translation>スピーカーの周波数特性</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2402" />
        <source>&lt;b&gt;What is prepared&lt;/b&gt;&lt;br&gt;The &lt;b&gt;Transfer function&lt;/b&gt; tab, &lt;b&gt;pink noise&lt;/b&gt; in the signal generator, and the automatic delay.&lt;br&gt;&lt;br&gt;&lt;b&gt;What you need&lt;/b&gt;&lt;br&gt;• A measurement mic in front of the loudspeaker (on its axis, about 1 m for a small one).&lt;br&gt;• An input set to &lt;b&gt;Reference signal&lt;/b&gt;: the signal sent to the loudspeaker, connected back to an input (a cable from a spare output to a spare input, or the loopback of the interface).&lt;br&gt;&lt;br&gt;&lt;b&gt;Then&lt;/b&gt;&lt;br&gt;Start the signal generator at a low level and raise it until the sound is clearly above the background noise. The magnitude graph is the frequency response.</source>
        <translation>&lt;b&gt;整うもの&lt;/b&gt;&lt;br&gt;&lt;b&gt;トランスファー（周波数特性）&lt;/b&gt;のタブ、シグナルジェネレーターの&lt;b&gt;ピンクノイズ&lt;/b&gt;、ディレイの自動検出です。&lt;br&gt;&lt;br&gt;&lt;b&gt;用意するもの&lt;/b&gt;&lt;br&gt;・スピーカーの正面に置いた測定マイク（スピーカーの軸の上、小さなスピーカーなら約 1 m）。&lt;br&gt;・&lt;b&gt;リファレンス&lt;/b&gt;にした入力：スピーカーに送る信号を入力に戻したもの（空いている出力から空いている入力へのケーブル、またはオーディオインターフェースのループバック）。&lt;br&gt;&lt;br&gt;&lt;b&gt;このあと&lt;/b&gt;&lt;br&gt;シグナルジェネレーターを小さな出力レベルで出し、暗騒音よりはっきり大きくなるまで上げます。マグニチュードのグラフが周波数特性です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2411" />
        <source>Align two sounds (delay)</source>
        <translation>ディレイ合わせ（2 つの音の時間差）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2412" />
        <source>&lt;b&gt;What is prepared&lt;/b&gt;&lt;br&gt;The &lt;b&gt;Transfer function&lt;/b&gt; tab with &lt;b&gt;pink noise&lt;/b&gt; and the automatic delay: the delay field shows how late the sound arrives at the microphone.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to align&lt;/b&gt;&lt;br&gt;1. Play only the main loudspeaker: read the delay.&lt;br&gt;2. Play only the second loudspeaker (for example a delay tower or a subwoofer): read its delay.&lt;br&gt;3. Set the difference on the processor of the closer loudspeaker, so both arrive together. Check with the phase graph: where both play, their phase lines should lie on top of each other.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Needs an input set to &lt;b&gt;Reference signal&lt;/b&gt;, as for the frequency response.</source>
        <translation>&lt;b&gt;整うもの&lt;/b&gt;&lt;br&gt;&lt;b&gt;トランスファー（周波数特性）&lt;/b&gt;のタブ、&lt;b&gt;ピンクノイズ&lt;/b&gt;、ディレイの自動検出です。ディレイの欄に、マイクまでの到達時間（ディレイ）が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;合わせ方&lt;/b&gt;&lt;br&gt;1. メインのスピーカーだけを鳴らし、ディレイを読みます。&lt;br&gt;2. もう 1 つのスピーカー（ディレイスピーカーやサブウーファーなど）だけを鳴らし、ディレイを読みます。&lt;br&gt;3. 先に届くスピーカーのプロセッサーに時間差をディレイとして入れ、両方が同時に届くようにします。位相のグラフで確かめます。両方が鳴る周波数で、2 本の位相の線が重なれば合っています。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;周波数特性と同じく、&lt;b&gt;リファレンス&lt;/b&gt;にした入力が必要です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2422" />
        <source>Reverberation of a space</source>
        <translation>空間の響き（残響）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2423" />
        <source>&lt;b&gt;What is prepared&lt;/b&gt;&lt;br&gt;The &lt;b&gt;Impulse response&lt;/b&gt; tab (5 s sweep, octave bands).&lt;br&gt;&lt;br&gt;&lt;b&gt;Then&lt;/b&gt;&lt;br&gt;1. Choose the loudspeaker output in the signal generator and set a low &lt;b&gt;Output level&lt;/b&gt;.&lt;br&gt;2. Put the microphone at a listener's place.&lt;br&gt;3. Press &lt;b&gt;● Measure with a sweep&lt;/b&gt; and keep quiet. Raise the level if the dynamic range in the table is below 45 dB.&lt;br&gt;4. Measure at 2–3 places.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;No reference signal input is needed (it is used if there is one).</source>
        <translation>&lt;b&gt;整うもの&lt;/b&gt;&lt;br&gt;&lt;b&gt;インパルス応答&lt;/b&gt;のタブです（スイープ 5 秒、オクターブ）。&lt;br&gt;&lt;br&gt;&lt;b&gt;このあと&lt;/b&gt;&lt;br&gt;1. シグナルジェネレーターでスピーカーの出力先を選び、&lt;b&gt;出力レベル&lt;/b&gt;を小さめにします。&lt;br&gt;2. マイクを聞く人の位置に置きます。&lt;br&gt;3. &lt;b&gt;● スイープで測定&lt;/b&gt;を押し、静かにします。表のダイナミックレンジが 45 dB より小さければ、出力レベルを上げます。&lt;br&gt;4. 2〜3 か所で測ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;リファレンスの入力は要りません（あれば使います）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2431" />
        <source>Sound level</source>
        <translation>SPL（音圧）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2432" />
        <source>&lt;b&gt;What is prepared&lt;/b&gt;&lt;br&gt;The &lt;b&gt;Sound level&lt;/b&gt; tab: a meter per measurement mic with Fast, Leq and the maximum.&lt;br&gt;&lt;br&gt;&lt;b&gt;Before measuring&lt;/b&gt;&lt;br&gt;Calibrate the microphone (&lt;b&gt;Settings → SPL calibration&lt;/b&gt;), otherwise the values are in dBFS and say nothing about the real loudness.&lt;br&gt;&lt;br&gt;&lt;b&gt;Then&lt;/b&gt;&lt;br&gt;Press &lt;b&gt;Reset&lt;/b&gt; when the part you want to measure starts. Press &lt;b&gt;● Record&lt;/b&gt; to keep a log.</source>
        <translation>&lt;b&gt;整うもの&lt;/b&gt;&lt;br&gt;&lt;b&gt;SPL（音圧）&lt;/b&gt;のタブです。測定マイクごとのメーター（Fast・Leq・最大）が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;測る前に&lt;/b&gt;&lt;br&gt;マイクを校正します（&lt;b&gt;設定 → 音圧基準の校正&lt;/b&gt;）。校正しないと値は dBFS になり、実際の音圧レベルは分かりません。&lt;br&gt;&lt;br&gt;&lt;b&gt;このあと&lt;/b&gt;&lt;br&gt;測りたい部分が始まったら&lt;b&gt;リセット&lt;/b&gt;を押します。記録を残すなら&lt;b&gt;● 記録&lt;/b&gt;を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2439" />
        <source>Which measurement the timer runs</source>
        <translation>タイマーで行う測定</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2440" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The timer repeats a measurement by itself, so you can follow how something changes over time without pressing buttons: a loudspeaker warming up, a space filling with people, the noise of a building through the day.&lt;br&gt;&lt;br&gt;&lt;b&gt;The four choices&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Transfer function: capture traces&lt;/b&gt; — at each interval, the present result of every shown measurement mic is added to the traces (as with &lt;b&gt;＋ Capture&lt;/b&gt;) and saved as a CSV file. The signal generator must be on.&lt;br&gt;• &lt;b&gt;Spectrum: save the band levels&lt;/b&gt; — at each interval, the 1/3 octave and octave band levels of every input are saved in one CSV file.&lt;br&gt;• &lt;b&gt;Impulse response: measure again and again&lt;/b&gt; — the sweep (or noise) is played and the response measured, with the settings of the Impulse response tab. Each response is saved as WAV, and its values (T20, T30, C80, STI…) are added to one table.&lt;br&gt;• &lt;b&gt;Sound level: record a log at set times&lt;/b&gt; — a sound level log is started and stopped at the times you choose, for example during a concert or overnight.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The measurement keeps running while you look at another tab.&lt;br&gt;• The averaging and the other settings of each measurement stay as they are on its tab: set them before starting.&lt;br&gt;• The impulse response plays a loud signal every time: only use it when nobody is near the loudspeakers.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;タイマーは測定を自動で繰り返します。ボタンを押し続けなくても、時間による変化を追えます。たとえば、スピーカーが温まるまでの変化、人が入ったときの空間の変化、建物の 1 日の騒音です。&lt;br&gt;&lt;br&gt;&lt;b&gt;4 つの選択肢&lt;/b&gt;&lt;br&gt;・&lt;b&gt;トランスファー（周波数特性）：トレースを取り込む&lt;/b&gt; — 間隔ごとに、表示している測定マイクの今の結果をトレースに加え（&lt;b&gt;＋ 取り込み&lt;/b&gt;と同じ）、CSV ファイルにも保存します。シグナルジェネレーターを出しておきます。&lt;br&gt;・&lt;b&gt;スペクトラム：帯域レベルを保存する&lt;/b&gt; — 間隔ごとに、すべての入力の 1/3 オクターブとオクターブの帯域レベルを 1 つの CSV ファイルに保存します。&lt;br&gt;・&lt;b&gt;インパルス応答：測定を繰り返す&lt;/b&gt; — インパルス応答のタブの設定で、スイープ（またはノイズ）を出して測ります。応答は 1 回ごとに WAV で保存し、値（T20・T30・C80・STI など）を 1 つの表に足していきます。&lt;br&gt;・&lt;b&gt;音圧レベル：決めた時刻にログを記録する&lt;/b&gt; — 決めた時刻に音圧レベルのログの記録を始め、決めた時刻に止めます。コンサートの間や一晩の騒音などに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・ほかのタブを見ている間も、測定は続きます。&lt;br&gt;・アベレージなどの設定は、それぞれのタブの設定のままです。始める前に整えておきます。&lt;br&gt;・インパルス応答は毎回大きな信号を出します。スピーカーの近くに人がいないときだけ使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2458" />
        <source>Interval</source>
        <translation>間隔</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2459" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How long the timer waits between two captures or measurements (10 seconds to 1 hour).&lt;br&gt;&lt;br&gt;&lt;b&gt;How to choose&lt;/b&gt;&lt;br&gt;• Fast changes (a loudspeaker warming up, the temperature in a hall changing): 30 seconds to 2 minutes.&lt;br&gt;• Slow changes (a space through the day): 10 to 60 minutes.&lt;br&gt;• Transfer function and spectrum: the first capture comes &lt;b&gt;one interval after the start&lt;/b&gt;, so that the average has time to fill. With averaging "Until reset", each capture includes everything since you last reset; an exponential average of a few seconds gives captures that show the moment.&lt;br&gt;• Impulse response: the interval counts from the start of one measurement to the start of the next. If a measurement takes longer, the next one starts as soon as it is finished.</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;1 回の取り込み（または測定）と次の取り込みの間の時間です（10 秒〜1 時間）。&lt;br&gt;&lt;br&gt;&lt;b&gt;選び方&lt;/b&gt;&lt;br&gt;・速い変化（スピーカーが温まる、ホールの温度が変わる）：30 秒〜2 分。&lt;br&gt;・ゆっくりした変化（1 日を通した空間の変化）：10〜60 分。&lt;br&gt;・トランスファー（周波数特性）とスペクトラム：アベレージが安定するように、最初の取り込みは&lt;b&gt;始めてから 1 間隔あと&lt;/b&gt;です。アベレージを「リセットまで累積」にすると、取り込みのたびに最後にリセットしてからのすべてが入ります。その時点の様子を残したいときは、数秒の指数平均にします。&lt;br&gt;・インパルス応答：1 回の測定開始から、次の測定の始めまでの時間です。測定が間隔より長くかかったときは、終わりしだい次を始めます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2470" />
        <source>Number of times</source>
        <translation>回数</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2471" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How many captures or measurements the timer makes before it stops by itself (1 to 9999).&lt;br&gt;&lt;br&gt;&lt;b&gt;Example&lt;/b&gt;&lt;br&gt;Every 5 minutes, 12 times = one hour. The total time is about the interval × the number of times.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;You can stop the timer at any time with &lt;b&gt;■ Stop&lt;/b&gt;: what has been saved so far is kept.</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;タイマーが自分で止まるまでに行う取り込み（または測定）の回数です（1〜9999）。&lt;br&gt;&lt;br&gt;&lt;b&gt;例&lt;/b&gt;&lt;br&gt;5 分ごと 12 回 ＝ 1 時間。全体の時間は、およそ「間隔 × 回数」です。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;&lt;b&gt;■ 停止&lt;/b&gt;でいつでも止められます。それまでに保存したものは残ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2477" />
        <source>Start and end of the log</source>
        <translation>ログの開始と終了</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2478" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The date and time at which the sound level log starts, and when it stops.&lt;br&gt;&lt;br&gt;&lt;b&gt;How it works&lt;/b&gt;&lt;br&gt;• Until the start, the timer waits (the measurement must be running: ▶ Measure).&lt;br&gt;• If the start time has already passed, the log starts at once.&lt;br&gt;• The log uses the interval chosen on the &lt;b&gt;Sound level&lt;/b&gt; tab, and is saved every minute like a log started by hand.&lt;br&gt;• When it ends, open it with &lt;b&gt;Logs…&lt;/b&gt; on the Sound level tab: graph, table, CSV and report.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• The computer goes to sleep during the night: the log stops. Set the power settings so it stays awake.&lt;br&gt;• The microphone is not calibrated: the values are in dBFS, not dB SPL. Calibrate it first (&lt;b&gt;Settings → SPL calibration&lt;/b&gt;).</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;音圧レベルのログの記録を始める日時と、止める日時です。&lt;br&gt;&lt;br&gt;&lt;b&gt;しくみ&lt;/b&gt;&lt;br&gt;・開始の時刻まで、タイマーは待ちます（測定は動かしておきます：▶ 測定）。&lt;br&gt;・開始の時刻をもう過ぎていれば、すぐに記録を始めます。&lt;br&gt;・記録の間隔は、&lt;b&gt;SPL（音圧）&lt;/b&gt;のタブで選んだ間隔です。手動で始めたログと同じく、1 分ごとに保存します。&lt;br&gt;・終わったら、SPL（音圧）のタブの&lt;b&gt;ログ…&lt;/b&gt;で開きます（グラフ・表・CSV・レポート）。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・夜の間にパソコンがスリープして、記録が止まる。電源の設定で、スリープしないようにしておきます。&lt;br&gt;・マイクを校正していない。値は dB SPL ではなく dBFS になります。先に校正します（&lt;b&gt;設定 → 音圧基準の校正&lt;/b&gt;）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2489" />
        <source>Folder</source>
        <translation>保存先</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2490" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Where the timer saves its files. Each time you start the timer, a new folder is made inside it, named with the date, the time and the measurement (for example "2026-12-08 140500 transfer"), so runs never mix.&lt;br&gt;&lt;br&gt;&lt;b&gt;What is saved&lt;/b&gt;&lt;br&gt;• Transfer function: one CSV per mic and capture (frequency, magnitude, phase, coherence). The traces also appear in the Traces list.&lt;br&gt;• Spectrum: one CSV per capture with the band level tables.&lt;br&gt;• Impulse response: one WAV per mic and measurement, and &lt;b&gt;impulse-values.csv&lt;/b&gt; with one row each.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The CSV files open in a spreadsheet. Choose a folder with enough free space for long runs of WAV files.</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;タイマーがファイルを保存する場所です。タイマーを始めるたびに、この中に日付・時刻・測定の名前の付いた新しいフォルダーを作ります（例：「2026-12-08 140500 transfer」）。回ごとのファイルが混ざりません。&lt;br&gt;&lt;br&gt;&lt;b&gt;保存するもの&lt;/b&gt;&lt;br&gt;・トランスファー（周波数特性）：マイクと取り込みごとに 1 つの CSV（周波数・マグニチュード・位相・コヒーレンス）。トレースの一覧にも加わります。&lt;br&gt;・スペクトラム：取り込みごとに 1 つの CSV（帯域レベルの表）。&lt;br&gt;・インパルス応答：マイクと測定ごとに 1 つの WAV と、1 回 1 行の &lt;b&gt;impulse-values.csv&lt;/b&gt;。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;CSV は表計算ソフトで開けます。WAV を長く繰り返すときは、空きの多い場所を選びます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2500" />
        <source>What the timer is doing</source>
        <translation>タイマーの状態</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2501" />
        <source>&lt;b&gt;What it shows&lt;/b&gt;&lt;br&gt;• &lt;b&gt;3 / 10 · next in 0:42&lt;/b&gt;: 3 of 10 captures are done, the next one comes in 42 seconds.&lt;br&gt;• &lt;b&gt;measuring&lt;/b&gt;: an impulse response measurement is running now (keep quiet).&lt;br&gt;• &lt;b&gt;Log starts at …&lt;/b&gt; / &lt;b&gt;Logging until …&lt;/b&gt;: the sound level log is waiting or recording.&lt;br&gt;• Below: where the files are saved, or why the timer stopped.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;While the timer runs, a button with its state stays in the header. Click it to open the timer screen again. Closing the timer screen does not stop the timer.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why it can stop by itself&lt;/b&gt;&lt;br&gt;The measurement was stopped (■ Stop, I/O setup, or the audio interface was disconnected), there was no result to capture (for example the signal generator was off), or a file could not be saved.</source>
        <translation>&lt;b&gt;表しているもの&lt;/b&gt;&lt;br&gt;・&lt;b&gt;3 / 10 · 次まで 0:42&lt;/b&gt;：10 回のうち 3 回が終わり、次は 42 秒後です。&lt;br&gt;・&lt;b&gt;測定中&lt;/b&gt;：いまインパルス応答を測っています（静かにします）。&lt;br&gt;・&lt;b&gt;ログの開始 …&lt;/b&gt;／&lt;b&gt;… までログを記録中&lt;/b&gt;：音圧レベルのログが、開始を待っている、または記録しています。&lt;br&gt;・その下：ファイルの保存先、またはタイマーが止まった理由です。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;タイマーが動いている間は、ヘッダーに状態のボタンが出ます。押すと、タイマーの画面をもう一度開きます。タイマーの画面を閉じても、タイマーは止まりません。&lt;br&gt;&lt;br&gt;&lt;b&gt;自分で止まるとき&lt;/b&gt;&lt;br&gt;測定が止まった（■ 停止、I/Oセットアップ、オーディオインターフェースが外れた）、取り込む結果がなかった（シグナルジェネレーターが止まっていた など）、ファイルを保存できなかった、のどれかです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2512" />
        <source>Start and stop the timer</source>
        <translation>タイマーの開始と停止</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2513" />
        <source>&lt;b&gt;What it does&lt;/b&gt;&lt;br&gt;&lt;b&gt;▶ Start&lt;/b&gt; checks that the measurement can run (▶ Measure is on, the inputs needed are set), switches to the tab of the measurement and starts counting. &lt;b&gt;■ Stop&lt;/b&gt; ends it; files already saved are kept, and a running sound level log is saved.&lt;br&gt;&lt;br&gt;&lt;b&gt;Before starting&lt;/b&gt;&lt;br&gt;• Start the measurement (▶ Measure) and, for the transfer function, the signal generator.&lt;br&gt;• Set the averaging and the other settings on the measurement's tab.&lt;br&gt;• For the impulse response, you are asked to confirm: sound comes out of the loudspeakers every time, at the output level of the signal generator.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;&lt;b&gt;▶ 開始&lt;/b&gt;は、測定ができるか（▶ 測定が動いているか、必要な入力が決まっているか）を確かめ、その測定のタブに切り替えて、数え始めます。&lt;b&gt;■ 停止&lt;/b&gt;で終わります。保存したファイルは残り、記録中の音圧レベルのログは保存します。&lt;br&gt;&lt;br&gt;&lt;b&gt;始める前に&lt;/b&gt;&lt;br&gt;・測定（▶ 測定）を始めます。トランスファー（周波数特性）のときは、シグナルジェネレーターも出します。&lt;br&gt;・アベレージなどの設定は、その測定のタブで整えます。&lt;br&gt;・インパルス応答のときは確認が出ます。毎回、シグナルジェネレーターの出力レベルで、スピーカーから音が出ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2522" />
        <source>Open the folder</source>
        <translation>フォルダーを開く</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2523" />
        <source>&lt;b&gt;What it does&lt;/b&gt;&lt;br&gt;Opens the folder of the present (or last) timer run in the file manager, to look at or copy the saved files.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;いま（または最後に）タイマーが保存しているフォルダーを、ファイルの一覧の画面で開きます。保存したファイルを見たり、コピーしたりするときに使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2527" />
        <source>Web viewer</source>
        <translation>Web ビューア</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2528" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Shows the measurement in the browser of a phone, tablet or computer on the same network (the same Wi-Fi or LAN as this computer). Nothing has to be installed there. Useful to walk around a hall with a phone and read the sound level, or to watch the transfer function at the mixing desk while the computer stands at the stage.&lt;br&gt;&lt;br&gt;&lt;b&gt;What a browser can do&lt;/b&gt;&lt;br&gt;• See the &lt;b&gt;sound level&lt;/b&gt; meters (the same meters as on the Sound level tab), the &lt;b&gt;spectrum&lt;/b&gt; (1/3 octave bands) and the &lt;b&gt;transfer function&lt;/b&gt; (magnitude and coherence).&lt;br&gt;• &lt;b&gt;＋ Capture&lt;/b&gt; traces of the transfer function.&lt;br&gt;• Start and stop the &lt;b&gt;sound level log&lt;/b&gt;.&lt;br&gt;• Start and stop the &lt;b&gt;timer&lt;/b&gt; (transfer function and spectrum, with the settings last used on the timer screen).&lt;br&gt;&lt;br&gt;&lt;b&gt;What only this computer does&lt;/b&gt;&lt;br&gt;Starting the measurement, the signal generator, the impulse response and the timers that play sound or wait for a time. This protects ears and equipment: nobody starts a loud signal from a phone by mistake.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;▶ Start&lt;/b&gt;.&lt;br&gt;2. On the phone, scan the QR code (or type the address in the browser and enter the connection code).&lt;br&gt;3. When you are done, press &lt;b&gt;■ Stop&lt;/b&gt;. The web viewer also stops when AudioProbe closes, and is off when it starts again.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The connection is encrypted (HTTPS) with a certificate this computer made itself. The browser therefore warns the first time ("not private", "not secure"): open the details and continue to the page. This is expected here; see &lt;b&gt;Certificate&lt;/b&gt;.&lt;br&gt;• On Windows, the first start may show a firewall question: allow AudioProbe on &lt;b&gt;private networks&lt;/b&gt; only, or use the &lt;b&gt;Windows firewall&lt;/b&gt; buttons of this screen.&lt;br&gt;• Public Wi-Fi (hotels, venues for guests) often blocks devices from seeing each other: use your own router or the phone's hotspot.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;同じネットワーク（このパソコンと同じ Wi-Fi や LAN）にあるスマートフォン・タブレット・パソコンのブラウザに、測定を表示します。相手の機器には何も入れなくてかまいません。スマートフォンを持ってホールを歩きながら音圧レベルを読む、パソコンをステージに置いたままミキサーの席でトランスファー（周波数特性）を見る、といった使い方ができます。&lt;br&gt;&lt;br&gt;&lt;b&gt;ブラウザからできること&lt;/b&gt;&lt;br&gt;・&lt;b&gt;音圧レベル&lt;/b&gt;のメーター（SPL（音圧）のタブと同じメーター）、&lt;b&gt;スペクトラム&lt;/b&gt;（1/3 オクターブバンド）、&lt;b&gt;トランスファー&lt;/b&gt;（マグニチュードとコヒーレンス）を見る。&lt;br&gt;・トランスファーのトレースを&lt;b&gt;＋ 取り込み&lt;/b&gt;する。&lt;br&gt;・&lt;b&gt;音圧レベルのログ&lt;/b&gt;の記録を始める・止める。&lt;br&gt;・&lt;b&gt;タイマー&lt;/b&gt;を始める・止める（トランスファーとスペクトラム。タイマーの画面で最後に使った設定）。&lt;br&gt;&lt;br&gt;&lt;b&gt;このパソコンでだけできること&lt;/b&gt;&lt;br&gt;測定の開始、シグナルジェネレーター、インパルス応答、音を出すタイマーや時刻を決めるタイマーです。耳と機材を守るためです。スマートフォンから誤って大きな信号を出すことはありません。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;▶ 開始&lt;/b&gt;を押します。&lt;br&gt;2. スマートフォンで QR コードを読み取ります（またはブラウザにアドレスを入れ、接続コードを入力します）。&lt;br&gt;3. 終わったら &lt;b&gt;■ 停止&lt;/b&gt;を押します。AudioProbe を閉じたときも止まり、次に起動したときは止まった状態から始まります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・通信は、このパソコンが自分で作った証明書で暗号化します（HTTPS）。そのため、ブラウザは最初に警告を出します（「この接続ではプライバシーが保護されません」など）。詳細を開いて、ページへ進んでください。ここではこれで正常です。&lt;b&gt;証明書&lt;/b&gt;の説明も見てください。&lt;br&gt;・Windows では、初めて始めるときにファイアウォールの確認が出ることがあります。&lt;b&gt;プライベート ネットワーク&lt;/b&gt;だけを許可するか、この画面の&lt;b&gt;Windows ファイアウォール&lt;/b&gt;のボタンを使います。&lt;br&gt;・公共の Wi-Fi（ホテルや来場者用の Wi-Fi など）は、機器どうしがつながらないことがよくあります。自分のルーターか、スマートフォンのテザリングを使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2553" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The number after the colon in the address (for example &lt;b&gt;8765&lt;/b&gt; in https://192.168.1.20:8765/). Each program that waits for browsers on a computer uses its own port.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to change it&lt;/b&gt;&lt;br&gt;Only when the web viewer cannot start because another program already uses the port. Choose a number between 1024 and 65535, for example 8766. The address and the QR code change with it.</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;アドレスのコロンのあとの番号です（例：https://192.168.1.20:8765/ の &lt;b&gt;8765&lt;/b&gt;）。ブラウザからの接続を待つプログラムは、それぞれ別のポートを使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;変えるとき&lt;/b&gt;&lt;br&gt;ほかのプログラムがそのポートを使っていて、Web ビューアを始められないときだけ変えます。1024〜65535 の番号を選びます（例：8766）。アドレスと QR コードも変わります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2570" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;What to type in the browser of the other device. It contains the network address of this computer and the port.&lt;br&gt;&lt;br&gt;&lt;b&gt;Several addresses?&lt;/b&gt;&lt;br&gt;A computer with Wi-Fi and a cable, or with a virtual network, has one address per network. Choose the one of the network the phone is on (often it starts with 192.168.); the QR code shows the chosen address.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• The phone is on another Wi-Fi (or on mobile data): connect it to the same network.&lt;br&gt;• Typing the address without https:// works too: AudioProbe sends the browser to the https:// address.</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;相手の機器のブラウザに入力するものです。このパソコンのネットワークのアドレスと、ポートが入っています。&lt;br&gt;&lt;br&gt;&lt;b&gt;アドレスがいくつもあるとき&lt;/b&gt;&lt;br&gt;Wi-Fi とケーブルの両方、または仮想のネットワークがあるパソコンでは、ネットワークごとにアドレスがあります。スマートフォンがつながっているネットワークのものを選びます（192.168. で始まることが多い）。QR コードは選んだアドレスになります。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・スマートフォンが別の Wi-Fi（またはモバイル通信）につながっている。同じネットワークにつなぎます。&lt;br&gt;（https:// を付けずに入力しても、AudioProbe が https:// のアドレスへ案内します。）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2587" />
        <source>Certificate</source>
        <translation>証明書</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2588" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The web viewer encrypts the connection (HTTPS), so that nobody else on the network can read the code or the measurement, and because browsers more and more refuse plain http:// pages. HTTPS needs a certificate. AudioProbe makes one on this computer the first time (valid about two years, made again before it expires) and keeps it in its data folder; on Windows only your user account can read it.&lt;br&gt;&lt;br&gt;&lt;b&gt;Why the browser warns&lt;/b&gt;&lt;br&gt;A certificate is normally signed by a company that browsers trust. A certificate made on this computer is not, so the browser cannot tell by itself that it is talking to your AudioProbe and warns: "Your connection is not private", "This connection is not secure" or similar. Open &lt;b&gt;Advanced&lt;/b&gt; or &lt;b&gt;Show details&lt;/b&gt; and choose to continue to the address. The browser usually remembers this for this address.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to be sure&lt;/b&gt;&lt;br&gt;The line shows the &lt;b&gt;SHA-256 fingerprint&lt;/b&gt;. In the browser's warning, the certificate details show the same numbers when the page really comes from this computer. Compare the first and last groups.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Continuing on a network you do not know without checking the fingerprint.&lt;br&gt;• Deleting the data folder: a new certificate is made, and browsers warn again once.</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;Web ビューアは通信を暗号化します（HTTPS）。同じネットワークのほかの人が、コードや測定を読めないようにするためです。また、最近のブラウザは暗号化しない http:// のページを受け付けないことがあります。HTTPS には証明書が必要です。AudioProbe は最初に使うときにこのパソコンで証明書を作り（約 2 年有効、切れる前に作り直す）、データのフォルダーに保存します。Windows では、あなたのユーザーだけが読めるようにしています。&lt;br&gt;&lt;br&gt;&lt;b&gt;ブラウザが警告する理由&lt;/b&gt;&lt;br&gt;通常の証明書は、ブラウザが信頼する会社が署名しています。このパソコンで作った証明書はそうではないので、ブラウザは相手があなたの AudioProbe かどうかを自分では確かめられず、「この接続ではプライバシーが保護されません」「この接続は安全ではありません」などの警告を出します。&lt;b&gt;詳細設定&lt;/b&gt;や&lt;b&gt;詳細を表示&lt;/b&gt;を開き、そのアドレスへ進むことを選びます。ブラウザは通常、このアドレスについてはそれを覚えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;確かめ方&lt;/b&gt;&lt;br&gt;この行には &lt;b&gt;SHA-256 の指紋&lt;/b&gt;を表示しています。本当にこのパソコンからのページなら、ブラウザの警告で証明書の詳細を開くと、同じ数字が出ます。最初と最後のいくつかを見比べてください。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・知らないネットワークで、指紋を確かめずに進んでしまう。&lt;br&gt;・データのフォルダーを消す。新しい証明書が作られ、ブラウザがもう一度警告します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2605" />
        <source>Windows firewall</source>
        <translation>Windows ファイアウォール</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2606" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Windows' firewall stops connections from other devices unless a rule lets them in. Without a rule, browsers cannot reach the web viewer, even with the right address.&lt;br&gt;&lt;br&gt;&lt;b&gt;The buttons&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Allow for now&lt;/b&gt;: lets browsers in on any network until the web viewer stops (or AudioProbe closes). Good for a venue whose network Windows calls "public".&lt;br&gt;• &lt;b&gt;Always allow&lt;/b&gt;: lets browsers in from now on, but only on networks Windows calls "private" (or a company domain). Good for your own studio or office.&lt;br&gt;• &lt;b&gt;Remove permission&lt;/b&gt;: removes the rule of AudioProbe.&lt;br&gt;Every button asks Windows for administrator rights: Windows shows its question, and nothing changes if you say no. A temporary permission asks once more when it is removed.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• If Windows already asked when the web viewer started and you allowed it, you do not need these buttons.&lt;br&gt;• If you once chose to block AudioProbe in Windows' question, that blocking rule wins: remove it in Windows' firewall settings.&lt;br&gt;• Only the web viewer of AudioProbe listens for connections; the rule does not open other programs.</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;Windows のファイアウォールは、許可する決まり（ルール）がなければ、ほかの機器からの接続を止めます。ルールがないと、アドレスが正しくてもブラウザは Web ビューアにつながりません。&lt;br&gt;&lt;br&gt;&lt;b&gt;ボタン&lt;/b&gt;&lt;br&gt;・&lt;b&gt;一時的に許可&lt;/b&gt;：Web ビューアを止めるまで（または AudioProbe を閉じるまで）、どのネットワークでもブラウザを通します。Windows が「パブリック」と見ている会場のネットワークなどに向きます。&lt;br&gt;・&lt;b&gt;常に許可&lt;/b&gt;：これからずっとブラウザを通します。ただし、Windows が「プライベート」（または会社のドメイン）と見ているネットワークだけです。自分のスタジオや事務所に向きます。&lt;br&gt;・&lt;b&gt;許可を取り消す&lt;/b&gt;：AudioProbe のルールを消します。&lt;br&gt;どのボタンも Windows に管理者の権限を求めます。Windows の確認が出て、［いいえ］なら何も変わりません。一時的な許可は、取り消すときにもう一度確認が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・Web ビューアを始めたときに Windows の確認が出て許可した場合は、このボタンは使わなくてかまいません。&lt;br&gt;・Windows の確認で AudioProbe を「ブロック」したことがあると、そのルールが優先されます。Windows のファイアウォールの設定で消してください。&lt;br&gt;・接続を待つのは AudioProbe の Web ビューアだけです。このルールでほかのプログラムが開くことはありません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2621" />
        <source>Pause / resume</source>
        <translation>一時停止 ／ 再開</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2622" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Freezes what the screen shows, so you can read a graph or a value in peace, or show it to someone. The measurement itself goes on: the audio interface stays open, the signal generator keeps playing, and the sound level meters keep counting Leq and writing logs.&lt;br&gt;&lt;br&gt;&lt;b&gt;What stays still&lt;/b&gt;&lt;br&gt;• The spectrum and the spectrogram.&lt;br&gt;• The transfer graphs (magnitude, phase, coherence, impulse).&lt;br&gt;• The values and the graph of the sound level meters (the counting goes on behind).&lt;br&gt;• The web viewer shows the same frozen picture.&lt;br&gt;The input level bars keep moving, so you still see that sound arrives.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Press the &lt;b&gt;pause icon&lt;/b&gt; (two bars, left of ▶ Measure) while measuring. The icon lights and the message bar says that the display is paused.&lt;br&gt;2. Zoom, read the values with the mouse, or capture a trace: they use what is frozen.&lt;br&gt;3. Press the same icon again (now a triangle ▶) to see the live measurement again. Averages continue from where they were.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• &lt;b&gt;■ Stop&lt;/b&gt; ends the pause too.&lt;br&gt;• A running timer still measures on schedule while the display is paused.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;画面の表示を止めて、グラフや値を落ち着いて読んだり、人に見せたりできるようにします。測定そのものは続きます。オーディオインターフェースは開いたまま、シグナルジェネレーターは出力したまま、音圧レベルのメーターは Leq の積算とログの記録を続けます。&lt;br&gt;&lt;br&gt;&lt;b&gt;止まるもの&lt;/b&gt;&lt;br&gt;・スペクトラムとスペクトログラム。&lt;br&gt;・トランスファーのグラフ（マグニチュード・位相・コヒーレンス・インパルス）。&lt;br&gt;・音圧レベルのメーターの値とグラフ（裏では積算を続けます）。&lt;br&gt;・Web ビューアにも、止めた画面が出ます。&lt;br&gt;入力のレベルのバーは動き続けるので、音が来ていることは確かめられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 測定中に&lt;b&gt;一時停止のアイコン&lt;/b&gt;（2 本の縦棒、▶ 測定の左）を押します。アイコンが点灯し、メッセージバーに一時停止中と出ます。&lt;br&gt;2. 拡大・縮小、マウスでの値の読み取り、トレースの取り込みができます。止めている結果が使われます。&lt;br&gt;3. 同じアイコン（再開の ▶ の形に変わります）をもう一度押すと、リアルタイム表示に戻ります。アベレージは止めたところから続きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・&lt;b&gt;■ 停止&lt;/b&gt;を押しても、一時停止は終わります。&lt;br&gt;・タイマーが動いているときは、表示を止めていても予定どおりに測ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2637" />
        <source>Levels, delays and values</source>
        <translation>レベル・ディレイ・値</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2638" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The band above the transfer graphs. One row for each measurement mic:&lt;br&gt;• &lt;b&gt;Mic level&lt;/b&gt; and &lt;b&gt;Reference level&lt;/b&gt;: the RMS level of the two inputs (dBFS). Both must move while the signal generator plays. A reference at “—” or very low means that the reference input receives no signal: the transfer function then means nothing.&lt;br&gt;• &lt;b&gt;Delay&lt;/b&gt;: the time from the reference to the mic that is compensated.&lt;br&gt;• While the mouse is over a graph: the &lt;b&gt;frequency&lt;/b&gt; (top, large) and, for each mic, the &lt;b&gt;magnitude&lt;/b&gt;, the &lt;b&gt;phase&lt;/b&gt; and the &lt;b&gt;coherence&lt;/b&gt; there. All graphs show the same cursor line.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• Values in grey with the coherence in orange: the coherence is below 50 % there, so the value is not reliable.&lt;br&gt;• Aim for mic and reference levels between about −40 and −10 dBFS; a bar in yellow or red is close to clipping.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Reference level “—”: the loopback cable is missing, or the reference is set to the wrong input in &lt;b&gt;I/O setup&lt;/b&gt;.&lt;br&gt;• Mic level much lower than with the generator off: the mic is on the wrong input, or its gain is down.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;トランスファーのグラフの上の表示欄です。測定マイクごとに 1 行あります。&lt;br&gt;・&lt;b&gt;マイクのレベル&lt;/b&gt;と&lt;b&gt;リファレンスのレベル&lt;/b&gt;：2 つの入力の RMS レベル（dBFS）です。シグナルジェネレーターを出している間は、どちらも動くはずです。リファレンスが「—」やとても低いときは、リファレンスの入力に信号が来ていません。そのままではトランスファーに意味がありません。&lt;br&gt;・&lt;b&gt;ディレイ&lt;/b&gt;：リファレンスからマイクまでの時間で、この分を補正して計算しています。&lt;br&gt;・マウスがグラフの上にあるとき：その&lt;b&gt;周波数&lt;/b&gt;（上に大きく）と、マイクごとの&lt;b&gt;マグニチュード&lt;/b&gt;・&lt;b&gt;位相&lt;/b&gt;・&lt;b&gt;コヒーレンス&lt;/b&gt;を表示します。どのグラフにも同じ位置に線が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・値がグレーで、コヒーレンスがオレンジのとき：そこではコヒーレンスが 50 % 未満で、値は信頼できません。&lt;br&gt;・マイクとリファレンスのレベルは、およそ −40〜−10 dBFS を目安にします。バーが黄色や赤のときは、クリップに近づいています。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・リファレンスのレベルが「—」：ループバックのケーブルがない、または &lt;b&gt;I/Oセットアップ&lt;/b&gt;でリファレンスに別の入力を選んでいます。&lt;br&gt;・ジェネレーターを出してもマイクのレベルが上がらない：マイクの入力番号が違う、またはゲインが下がっています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2653" />
        <source>Coherence on magnitude</source>
        <translation>コヒーレンスをマグニチュードに重ねる</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2654" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Draws the coherence also on the magnitude graph, as a dashed line on a right-hand axis of 0–100 %. You can see at a glance where the magnitude is reliable without looking at the coherence graph (which you may then hide to give the magnitude more room).</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;コヒーレンスを、マグニチュードのグラフにも点線で重ねて描きます（右側の軸が 0〜100 %）。コヒーレンスのグラフを見なくても、マグニチュードのどこが信頼できるかがひと目で分かります（コヒーレンスのグラフを隠して、マグニチュードを大きく見ることもできます）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2660" />
        <source>RTA</source>
        <translation>RTA</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2661" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Shows the spectrum (RTA) of the inputs under the transfer graphs, with the settings of the &lt;b&gt;Spectrum&lt;/b&gt; screen. You see on one screen the response (transfer) and what is actually played and heard (RTA): for example, whether a dip in the response is also a lack of energy in the room.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;入力のスペクトラム（RTA）を、トランスファーのグラフの下に表示します。設定は&lt;b&gt;スペクトラム&lt;/b&gt;の画面と同じです。特性（トランスファー）と、実際に出ている・聞こえている音（RTA）を 1 つの画面で見られます。たとえば、特性のディップが、実際の音でもエネルギー不足になっているかを確かめられます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2667" />
        <source>Spectrum (RTA)</source>
        <translation>スペクトラム（RTA）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2668" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The spectrum of the inputs, the same as on the &lt;b&gt;Spectrum&lt;/b&gt; screen (resolution, averaging and range are set there). Its frequency axis is shared with the transfer graphs: zooming one zooms all.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;入力のスペクトラムで、&lt;b&gt;スペクトラム&lt;/b&gt;の画面と同じものです（分解能・アベレージ・範囲はそちらで設定します）。周波数の軸はトランスファーのグラフと共通で、1 つを拡大すると全部が拡大します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2673" />
        <source>Long trend</source>
        <translation>長時間トレンド</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2674" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The level over hours: one point for every 10 s (or every minute for 4 h and more), the &lt;b&gt;Leq&lt;/b&gt; of that time, with the weighting chosen above. The times along the bottom are the time of day, so you can match the graph with what happened (a band started, the doors opened...).&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• The fine graph below shows the quick changes of the last minutes; the trend shows the whole evening.&lt;br&gt;• A step up or down in the trend: a lasting change (a louder part of the show, a change of the system gain).&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The trend keeps the last 24 hours while measuring. &lt;b&gt;Reset&lt;/b&gt; does not clear it (it only starts the meters' Leq and maxima again).&lt;br&gt;• Stopping the measurement (■ Stop) clears it.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;数時間にわたるレベルの推移です。10 秒ごと（4 時間以上では 1 分ごと）に 1 点で、その間の &lt;b&gt;Leq&lt;/b&gt; を、上で選んだ重み付けで描きます。下の目盛りは時刻なので、何があったか（演奏が始まった、扉が開いた…）と照らし合わせられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・下の細かいグラフは直近の速い変化、長時間トレンドは公演全体を表します。&lt;br&gt;・トレンドが階段状に上がる・下がる：長く続く変化です（大きい曲が続いた、システムのゲインを変えた など）。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・測定中は直近の 24 時間を残します。&lt;b&gt;リセット&lt;/b&gt;では消えません（メーターの Leq と最大だけをリセットします）。&lt;br&gt;・測定を止める（■ 停止）と消えます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2685" />
        <source>Long trend: time shown</source>
        <translation>長時間トレンド：表示する時間</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2686" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How much time the long trend shows: 1, 4, 12 or 24 hours. The statistics under the graphs (Leq, maximum, L10, L50, L90) are for this time too.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;長時間トレンドに表示する時間です（1・4・12・24 時間）。グラフの下の統計値（Leq・最大・L10・L50・L90）も、この時間について計算します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2690" />
        <source>Statistics</source>
        <translation>統計値</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2691" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;For each measurement mic, over the time of the long trend:&lt;br&gt;• &lt;b&gt;Leq&lt;/b&gt;: the equivalent level (the energy average).&lt;br&gt;• &lt;b&gt;Max&lt;/b&gt;: the highest Fast level.&lt;br&gt;• &lt;b&gt;L10&lt;/b&gt;: the level exceeded 10 % of the time — the loud parts (the peaks of the music).&lt;br&gt;• &lt;b&gt;L50&lt;/b&gt;: exceeded half of the time — the middle level.&lt;br&gt;• &lt;b&gt;L90&lt;/b&gt;: exceeded 90 % of the time — the quiet parts (often the background noise).&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;L10, L50 and L90 are counted from the Leq of each second. Sound level rules are often given as Leq over a time (for example 15 minutes or the whole event); check which time and weighting your rule asks for.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;測定マイクごとに、長時間トレンドの時間について計算します。&lt;br&gt;・&lt;b&gt;Leq&lt;/b&gt;：等価騒音レベル（エネルギーの平均）。&lt;br&gt;・&lt;b&gt;最大&lt;/b&gt;：Fast のレベルのいちばん大きい値。&lt;br&gt;・&lt;b&gt;L10&lt;/b&gt;：時間の 10 % で超えたレベル。大きい部分（音楽の山）を表します。&lt;br&gt;・&lt;b&gt;L50&lt;/b&gt;：時間の半分で超えたレベル。中央値です。&lt;br&gt;・&lt;b&gt;L90&lt;/b&gt;：時間の 90 % で超えたレベル。静かな部分（多くは暗騒音）を表します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;L10・L50・L90 は、1 秒ごとの Leq から数えます。音量の規制は、ある時間の Leq（例：15 分間、イベント全体）で定められていることが多いので、規制がどの時間・重み付けかを確認します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2701" />
        <source>Compare with reference</source>
        <translation>リファレンスと比較</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2702" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Shows the spectrum of the input set to &lt;b&gt;Reference&lt;/b&gt; in a graph of its own, above the spectrum of the measurement mics. Both graphs use the same frequency axis: zooming or moving one moves the other.&lt;br&gt;&lt;br&gt;&lt;b&gt;When it helps&lt;/b&gt;&lt;br&gt;• To see what is sent into the system (the reference) next to what arrives at the mic.&lt;br&gt;• To check that the reference carries the whole range (for example pink noise without a cut low or high end) before you trust the transfer function.&lt;br&gt;• To see whether a peak at the mic is already in the signal or is made by the loudspeaker and the room.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The reference is always shown in dBFS (it is an electrical signal, not a sound pressure).&lt;br&gt;• While this is on, the reference is not drawn in the mics' graph.&lt;br&gt;• For the difference itself (magnitude, phase, coherence), use the &lt;b&gt;Transfer&lt;/b&gt; tab.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;&lt;b&gt;リファレンス&lt;/b&gt;に設定した入力のスペクトラムを、測定マイクのスペクトラムの上に、別のグラフで表示します。2 つのグラフは周波数軸が共通で、一方を拡大・移動するともう一方も動きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;役に立つとき&lt;/b&gt;&lt;br&gt;・システムに送っている信号（リファレンス）と、マイクに届いた音を並べて見たいとき。&lt;br&gt;・トランスファーを信頼する前に、リファレンスが全帯域を含んでいるか（ピンクノイズの低域・高域が切れていないか）を確かめるとき。&lt;br&gt;・マイクで見えるピークが、もともと信号にあるのか、スピーカーや部屋で生じたのかを見分けるとき。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・リファレンスは電気信号なので、常に dBFS で表示します（音圧ではありません）。&lt;br&gt;・オンの間、リファレンスはマイクのグラフには描きません。&lt;br&gt;・差そのもの（マグニチュード・位相・コヒーレンス）は&lt;b&gt;トランスファー&lt;/b&gt;タブで見ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2714" />
        <source>Meters: details</source>
        <translation>メーター：詳細</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2715" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Folds the sound level meters to one line each, or opens them with all their buttons.&lt;br&gt;&lt;br&gt;&lt;b&gt;Folded (the default)&lt;/b&gt;&lt;br&gt;Each meter shows only the input, the reading (for example LAF), the value and the maximum. The graphs below get the room.&lt;br&gt;&lt;br&gt;&lt;b&gt;Open&lt;/b&gt;&lt;br&gt;Each meter shows the large value, the level bar, the description, &lt;b&gt;Edit&lt;/b&gt;, and the buttons to switch A / C / Z and Fast / Slow / Leq.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Your choice is remembered. The meters keep measuring either way.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;音圧レベルのメーターを 1 行ずつにたたむか、すべてのボタン付きで開くかを切り替えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;たたんだとき（既定）&lt;/b&gt;&lt;br&gt;各メーターは、入力・表示値の種類（例：LAF）・値・最大だけを表示します。下のグラフを広く使えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;開いたとき&lt;/b&gt;&lt;br&gt;各メーターに大きい数字、レベルのバー、説明、&lt;b&gt;編集&lt;/b&gt;、A・C・Z と Fast・Slow・Leq の切り替えボタンが出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;選んだ状態は覚えています。どちらでも測定は続きます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2723" />
        <source>What you need</source>
        <translation>用意するもの</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2724" />
        <source>&lt;b&gt;The minimum&lt;/b&gt;&lt;br&gt;An audio interface and a measurement microphone with its cable: enough for the spectrum and the sound level.&lt;br&gt;&lt;br&gt;&lt;b&gt;For the transfer function and the delay&lt;/b&gt;&lt;br&gt;Also a short cable from an output of the interface back to an input (the &lt;b&gt;reference&lt;/b&gt;), and a cable from another output to the mixer or the amplifier.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• A measurement microphone is omnidirectional and has a flat response; a vocal microphone is not suitable.&lt;br&gt;• Use inputs of &lt;b&gt;one&lt;/b&gt; interface for the mic and the reference, so that both use the same clock.</source>
        <translation>&lt;b&gt;最小限&lt;/b&gt;&lt;br&gt;オーディオインターフェースと、測定マイクとそのケーブルがあれば、スペクトラムと SPL を測れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;トランスファーとディレイ測定には&lt;/b&gt;&lt;br&gt;さらに、インターフェースの出力から入力へ戻す短いケーブル（&lt;b&gt;リファレンス&lt;/b&gt;）と、別の出力からミキサーやアンプへのケーブルが要ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・測定マイクは無指向性で、周波数特性がフラットなマイクです。ボーカル用のマイクは向きません。&lt;br&gt;・マイクとリファレンスは、&lt;b&gt;同じ&lt;/b&gt;インターフェースの入力を使います（同じクロックで動くため）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2733" />
        <source>Reference input</source>
        <translation>リファレンスの入力</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2734" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The input that receives the test signal directly, through a short cable from an output. AudioProbe compares the microphone with it: that comparison is the transfer function (magnitude, phase, coherence) and the delay.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to connect&lt;/b&gt;&lt;br&gt;• A short cable from the &lt;b&gt;reference output&lt;/b&gt; (next row) to this input.&lt;br&gt;• &lt;b&gt;Do not&lt;/b&gt; switch on +48V for this input. Set it to &lt;b&gt;line&lt;/b&gt; if the interface has the choice.&lt;br&gt;• Choose &lt;b&gt;None&lt;/b&gt; if you only measure the spectrum and the sound level.&lt;br&gt;&lt;br&gt;&lt;b&gt;Another way&lt;/b&gt;&lt;br&gt;To include the mixer in the measurement, take the reference from a spare output of the mixer that carries the same signal as the loudspeaker.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;テスト信号を、出力から短いケーブルで直接受ける入力です。AudioProbe はマイクとこの入力を比べます。その比較がトランスファー（マグニチュード・位相・コヒーレンス）とディレイです。&lt;br&gt;&lt;br&gt;&lt;b&gt;つなぎ方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;リファレンス用の出力&lt;/b&gt;（下の行）から、この入力へ短いケーブルでつなぎます。&lt;br&gt;・この入力の +48V は&lt;b&gt;オンにしません&lt;/b&gt;。選べるなら&lt;b&gt;ライン&lt;/b&gt;にします。&lt;br&gt;・スペクトラムと SPL だけを測るなら&lt;b&gt;なし&lt;/b&gt;を選びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;ほかの方法&lt;/b&gt;&lt;br&gt;ミキサーも含めて測るときは、スピーカーと同じ信号が出ているミキサーの空き出力からリファレンスを取ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2744" />
        <source>Outputs</source>
        <translation>出力</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2745" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;• &lt;b&gt;To the mixer or amplifier&lt;/b&gt;: the output that sends the test signal to the sound system.&lt;br&gt;• &lt;b&gt;Reference cable leaves from&lt;/b&gt;: the output the short cable goes from, back to the reference input.&lt;br&gt;Both send the same test signal at the same time.&lt;br&gt;&lt;br&gt;&lt;b&gt;Safety&lt;/b&gt;&lt;br&gt;• Before the first test signal, turn the mixer channel or the amplifier &lt;b&gt;down&lt;/b&gt;.&lt;br&gt;• Use two &lt;b&gt;different&lt;/b&gt; outputs: Next is not available while they are the same.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;ミキサーまたはアンプへ&lt;/b&gt;：テスト信号を音響システムへ送る出力です。&lt;br&gt;・&lt;b&gt;リファレンスケーブルの出力&lt;/b&gt;：短いケーブルを、リファレンスの入力へ戻す出力です。&lt;br&gt;どちらにも同じテスト信号が同時に出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;安全のために&lt;/b&gt;&lt;br&gt;・最初にテスト信号を出す前に、ミキサーのチャンネルやアンプを&lt;b&gt;下げて&lt;/b&gt;おきます。&lt;br&gt;・2 つは&lt;b&gt;別の&lt;/b&gt;出力にします。同じ出力のままでは&lt;b&gt;次へ&lt;/b&gt;を押せません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2753" />
        <source>Check the signals</source>
        <translation>信号の確認</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2754" />
        <source>&lt;b&gt;Microphone&lt;/b&gt;&lt;br&gt;Speak or clap near the microphone. Set the input gain so that a normal voice reaches the lighter band of the meter (−20 to −6 dBFS, the good range for measuring) and never the red end.&lt;br&gt;• &lt;b&gt;Lighter band&lt;/b&gt;: the good range. • &lt;b&gt;White line&lt;/b&gt;: the recent peak (held for a moment). • &lt;b&gt;Dot at the right end&lt;/b&gt;: lights red when the input clips.&lt;br&gt; A good level now saves trouble later; after the sound level calibration the gain must not change.&lt;br&gt;&lt;br&gt;&lt;b&gt;Reference&lt;/b&gt;&lt;br&gt;Press the test button: quiet pink noise goes only to the reference cable's output. The reference meter should move; if not, check the cable and the input gain of the reference input.&lt;br&gt;&lt;br&gt;&lt;b&gt;Messages&lt;/b&gt;&lt;br&gt;• &lt;b&gt;clipping&lt;/b&gt;: the gain is too high.&lt;br&gt;• &lt;b&gt;No sound from the microphone&lt;/b&gt;: the cable, the input number, the gain, +48V.</source>
        <translation>&lt;b&gt;マイク&lt;/b&gt;&lt;br&gt;マイクの近くで声を出すか、手をたたきます。普通の声でメーターの&lt;b&gt;少し明るい帯&lt;/b&gt;（−20〜−6 dBFS、測定に適したレベルの目安）に入り、赤い端には届かないように入力ゲインを合わせます。&lt;br&gt;・&lt;b&gt;少し明るい帯&lt;/b&gt;：適正レベルの目安。・&lt;b&gt;白い線&lt;/b&gt;：直前のピーク（少しの間とどまります）。・&lt;b&gt;右端の点&lt;/b&gt;：クリップすると赤く光ります。&lt;br&gt;ここでレベルを合わせておくと、あとが楽になります。音圧基準の校正のあとはゲインを変えてはいけません。&lt;br&gt;&lt;br&gt;&lt;b&gt;リファレンス&lt;/b&gt;&lt;br&gt;テストのボタンを押すと、小さいピンクノイズがリファレンスケーブルの出力だけから出ます。リファレンスのメーターが動けば OK です。動かないときは、ケーブルとリファレンスの入力ゲインを確かめます。&lt;br&gt;&lt;br&gt;&lt;b&gt;表示の意味&lt;/b&gt;&lt;br&gt;・&lt;b&gt;クリップ&lt;/b&gt;：ゲインが高すぎます。&lt;br&gt;・&lt;b&gt;マイクから音が来ない&lt;/b&gt;：ケーブル、入力の番号、ゲイン、+48V を確かめます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2766" />
        <source>Test the reference cable</source>
        <translation>リファレンスケーブルのテスト</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2767" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Plays quiet pink noise (−30 dBFS) only on the output of the reference cable, never on the output to the sound system, so nothing is heard from the loudspeakers if the cables are as shown.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;Press it once to start, again to stop. It also stops when you leave this step.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;小さいピンクノイズ（−30 dBFS）を、リファレンスケーブルの出力だけから出します。音響システムへの出力からは出さないので、図のとおりにつないでいればスピーカーからは鳴りません。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1 回押すと出し、もう 1 回押すと止めます。この手順を離れても止まります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2773" />
        <source>Microphone profile</source>
        <translation>マイクのプロファイル</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2774" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The frequency response of your measurement microphone, from the maker's calibration file. AudioProbe subtracts it, so that the results show the sound system and not the microphone.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Choose a microphone you added before, or press &lt;b&gt;Add a microphone…&lt;/b&gt; to load its calibration file (from the maker's website, with the serial number).&lt;br&gt;• &lt;b&gt;Not chosen&lt;/b&gt;: the measurement works, only less exactly at the lowest and highest frequencies.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;測定マイクの周波数特性です（メーカーの校正ファイルから）。AudioProbe はこれを差し引くので、結果にはマイクではなく音響システムの特性が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・前に追加したマイクを選ぶか、&lt;b&gt;マイクを追加…&lt;/b&gt;で校正ファイルを読み込みます（メーカーの Web サイトからシリアル番号で入手）。&lt;br&gt;・&lt;b&gt;選ばない&lt;/b&gt;：測定はできます。最も低い・高い周波数で少し正確さが下がります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2782" />
        <source>Sound level calibration</source>
        <translation>音圧基準の校正</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2783" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Tells AudioProbe how loud 0 dBFS is on the microphone input, so that the sound level is shown in dB SPL.&lt;br&gt;&lt;br&gt;&lt;b&gt;How&lt;/b&gt;&lt;br&gt;With a &lt;b&gt;sound calibrator&lt;/b&gt; (94 dB or 114 dB at 1 kHz) on the microphone: the most exact. Without one: from the microphone's sensitivity, or by matching a sound level meter.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Tick the box to open the calibration right after the wizard (the measurement starts first). The input gain must not change afterwards; if it does, calibrate again.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイク入力で 0 dBFS が何 dB SPL にあたるかを AudioProbe に教えます。これで音圧レベルを dB SPL で表示できます。&lt;br&gt;&lt;br&gt;&lt;b&gt;方法&lt;/b&gt;&lt;br&gt;&lt;b&gt;音響校正器&lt;/b&gt;（1 kHz で 94 dB または 114 dB）をマイクにかぶせるのがいちばん正確です。ない場合は、マイクの感度から、または騒音計に合わせて校正します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;チェックを付けると、ウィザードのあとすぐに校正の画面が開きます（先に測定が始まります）。校正のあとは入力ゲインを変えてはいけません。変えたら校正し直します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2791" />
        <source>Next steps</source>
        <translation>このあとの手順</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2792" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A summary of the connections and the first steps of a measurement.&lt;br&gt;&lt;br&gt;&lt;b&gt;Raising the level&lt;/b&gt;&lt;br&gt;Start the generator at a low level, then raise the mixer or the amplifier slowly until the test signal is clearly louder than the room (about 10 dB or more above the background noise is good). Never start with the amplifier fully up.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;接続の内容と、測定の最初の手順のまとめです。&lt;br&gt;&lt;br&gt;&lt;b&gt;レベルの上げ方&lt;/b&gt;&lt;br&gt;シグナルジェネレーターは小さいレベルで出し始め、ミキサーやアンプをゆっくり上げて、テスト信号が部屋の音よりはっきり大きくなるようにします（暗騒音より 10 dB 以上が目安）。アンプを最大にしたまま始めないでください。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2798" />
        <source>Use these connections</source>
        <translation>この接続を使う</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2799" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Chooses whether the connections shown in the wizard are written to the I/O setup.&lt;br&gt;&lt;br&gt;&lt;b&gt;Ticked&lt;/b&gt;&lt;br&gt;Sets the audio interface, the measurement mic input and the reference input chosen in the wizard, the generator's outputs (to the system and to the reference cable) and the microphone profile, if one was chosen. Inputs the wizard did not mention keep their settings, so a second or third measurement mic stays as it is.&lt;br&gt;&lt;br&gt;&lt;b&gt;Not ticked&lt;/b&gt;&lt;br&gt;Nothing is changed. Use this when the wizard was only read as a guide, or when the inputs and outputs are already set in &lt;b&gt;I/O setup&lt;/b&gt;.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ウィザードで示した接続を、I/Oセットアップに反映するかどうかを選びます。&lt;br&gt;&lt;br&gt;&lt;b&gt;チェックあり&lt;/b&gt;&lt;br&gt;ウィザードで選んだオーディオインターフェース、測定マイクとリファレンスの入力、ジェネレーターの出力先（システムへ・リファレンスケーブルへ）、マイクのプロファイル（選んだときだけ）を設定します。ウィザードで触れなかった入力はそのままなので、2 本目・3 本目の測定マイクも変わりません。&lt;br&gt;&lt;br&gt;&lt;b&gt;チェックなし&lt;/b&gt;&lt;br&gt;何も変わりません。ウィザードを使い方の案内として読んだだけのときや、入出力を&lt;b&gt;I/Oセットアップ&lt;/b&gt;で設定済みのときに使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2808" />
        <source>Snapshots</source>
        <translation>スナップショット</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2809" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A snapshot keeps one moment: the measurement settings and the results on the screen (the spectrum, the transfer function and the sound level meters). Later you compare the live measurement with it, for example before and after changing an EQ, moving a loudspeaker, or from one day to the next.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Measure until the result is steady.&lt;br&gt;2. Press &lt;b&gt;Snapshots&lt;/b&gt; → &lt;b&gt;＋ Take a snapshot now&lt;/b&gt;. It is kept on this computer with a number (rename it later).&lt;br&gt;3. Change something in the sound system.&lt;br&gt;4. Press &lt;b&gt;Snapshots&lt;/b&gt; and choose the snapshot under &lt;b&gt;Compare with&lt;/b&gt;. A bar appears above the graphs.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• Snapshots stay when AudioProbe closes. They are not part of a session file.&lt;br&gt;• Take the snapshot with the same microphone position and the same averaging as the later measurement, otherwise the comparison mixes in other differences.&lt;br&gt;• Stored traces (＋ Capture on the transfer function) are another way to keep a single curve; a snapshot keeps everything at once.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ある瞬間をまるごと記憶します。測定の設定と、画面の結果（スペクトラム・トランスファー・SPL のメーター）です。あとで今の測定と比べます。たとえば EQ を変える前と後、スピーカーを動かす前と後、前日と今日の比較などです。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. 結果が落ち着くまで測ります。&lt;br&gt;2. &lt;b&gt;スナップショット&lt;/b&gt; → &lt;b&gt;＋ 今の状態を記憶&lt;/b&gt;を押します。番号付きでこのパソコンに保存されます（名前はあとで変えられます）。&lt;br&gt;3. 音響システムの何かを変えます。&lt;br&gt;4. &lt;b&gt;スナップショット&lt;/b&gt;を押し、&lt;b&gt;比べる&lt;/b&gt;の中から選びます。グラフの上に比較の帯が出ます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・スナップショットは AudioProbe を閉じても残ります。セッションのファイルには入りません。&lt;br&gt;・あとの測定と同じマイク位置・同じアベレージで記憶します。違うと、比べたい変化以外の差が混ざります。&lt;br&gt;・トランスファーの&lt;b&gt;＋ 取り込み&lt;/b&gt;（トレース）は 1 本の線を残す方法です。スナップショットはすべてを一度に残します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2823" />
        <source>How to compare</source>
        <translation>比べ方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2824" />
        <source>&lt;b&gt;Overlay&lt;/b&gt;&lt;br&gt;The snapshot is drawn as thin, faded lines under the live ones. The SPL meters show the snapshot's value under the live value. Good for seeing the shape of a change.&lt;br&gt;&lt;br&gt;&lt;b&gt;Difference&lt;/b&gt;&lt;br&gt;The graphs show &lt;b&gt;live − snapshot&lt;/b&gt; in dB (the phase in degrees). 0 dB means no change; +3 dB means 3 dB louder than in the snapshot. The SPL meters show the difference. Good for small changes that are hard to see in an overlay. The coherence is not subtracted; it is shown over the snapshot's.&lt;br&gt;&lt;br&gt;&lt;b&gt;A/B&lt;/b&gt;&lt;br&gt;Switch between the live measurement (A) and the snapshot (B) with the same graph and scale, like switching between two sounds. Good for showing a change to someone else.</source>
        <translation>&lt;b&gt;重ねる&lt;/b&gt;&lt;br&gt;スナップショットを細く薄い線で、今の線の下に重ねます。SPL のメーターには、今の値の下にスナップショットの値が出ます。変化の形を見るのに向いています。&lt;br&gt;&lt;br&gt;&lt;b&gt;差&lt;/b&gt;&lt;br&gt;グラフに&lt;b&gt;今 − スナップショット&lt;/b&gt;を dB で表示します（位相は度）。0 dB は変化なし、+3 dB はスナップショットより 3 dB 大きいという意味です。SPL のメーターには差が出ます。重ねただけでは見えにくい小さな変化に向いています。コヒーレンスは引き算せず、スナップショットのものと重ねて表示します。&lt;br&gt;&lt;br&gt;&lt;b&gt;A/B&lt;/b&gt;&lt;br&gt;同じグラフ・同じ目盛りのまま、今の測定（A）とスナップショット（B）を切り替えます。2 つの音を聞き比べるのと同じ感覚です。変化をほかの人に見せるときに向いています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2834" />
        <source>A and B</source>
        <translation>A と B</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2835" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;&lt;b&gt;A: live&lt;/b&gt; shows the measurement as it runs now; &lt;b&gt;B: snapshot&lt;/b&gt; shows the snapshot instead, on the same graphs and scales. Press them in turn to see what changed.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;While B is shown, the measurement goes on in the background (Leq keeps counting); press A to see it again.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;&lt;b&gt;A：今&lt;/b&gt;は動いている今の測定、&lt;b&gt;B：スナップショット&lt;/b&gt;は同じグラフ・同じ目盛りでスナップショットを表示します。交互に押すと、何が変わったかが分かります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;B を表示している間も、測定は裏で続いています（Leq も数え続けます）。A を押すと戻ります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2841" />
        <source>Restore its settings</source>
        <translation>設定も戻す</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2842" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Sets the measurement settings and the screen back to those of the snapshot (resolution, averaging, smoothing, the meters on the SPL screen, and so on), so that the live measurement is made the same way as the snapshot.&lt;br&gt;&lt;br&gt;&lt;b&gt;What stays&lt;/b&gt;&lt;br&gt;The audio interface, the microphones and the calibrations stay as they are. The measurement starts again and the comparison goes on.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;When the settings were changed after the snapshot: a comparison is only fair with the same settings.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;測定の設定と画面を、スナップショットのときの状態に戻します（分解能、アベレージ、スムージング、SPL 画面のメーターなど）。今の測定を、スナップショットと同じ条件で行えるようにします。&lt;br&gt;&lt;br&gt;&lt;b&gt;変わらないもの&lt;/b&gt;&lt;br&gt;オーディオインターフェース・マイク・校正はそのままです。測定は始め直し、比較は続きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使う場面&lt;/b&gt;&lt;br&gt;スナップショットのあとで設定を変えたとき。同じ設定でないと、正しい比較になりません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2850" />
        <source>End comparison</source>
        <translation>比較をやめる</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2851" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Hides the snapshot and shows only the live measurement again. The snapshot stays kept; choose it again under &lt;b&gt;Snapshots&lt;/b&gt; to compare later.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;スナップショットを消して、今の測定だけの表示に戻します。スナップショットは残っているので、&lt;b&gt;スナップショット&lt;/b&gt;からいつでも選び直せます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2855" />
        <source>Manage snapshots</source>
        <translation>スナップショットの管理</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2856" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The list of all snapshots on this computer, the newest first, with what each one holds.&lt;br&gt;&lt;br&gt;&lt;b&gt;Buttons&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Compare&lt;/b&gt; (or double-click): compare the live measurement with it.&lt;br&gt;• &lt;b&gt;Rename…&lt;/b&gt;: give it a name that says what it was (for example "Main L before EQ").&lt;br&gt;• &lt;b&gt;Delete&lt;/b&gt;: removes it for good.&lt;br&gt;• &lt;b&gt;Restore its settings…&lt;/b&gt;: sets the measurement settings back to those of the snapshot.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;このパソコンにあるスナップショットの一覧です。新しいものが上で、それぞれ何が入っているかも表示します。&lt;br&gt;&lt;br&gt;&lt;b&gt;ボタン&lt;/b&gt;&lt;br&gt;・&lt;b&gt;比べる&lt;/b&gt;（またはダブルクリック）：今の測定と比べます。&lt;br&gt;・&lt;b&gt;名前の変更…&lt;/b&gt;：何のときのものか分かる名前にします（例：「メイン L EQ 前」）。&lt;br&gt;・&lt;b&gt;削除&lt;/b&gt;：完全に消します。&lt;br&gt;・&lt;b&gt;設定も戻す…&lt;/b&gt;：測定の設定をスナップショットのときに戻します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2863" />
        <source>Custom screen</source>
        <translation>カスタム画面</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2864" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A screen you arrange yourself: graphs and meters of different measurements side by side, for example the spectrum, the transfer function and the SPL meters at once while tuning a system.&lt;br&gt;&lt;br&gt;&lt;b&gt;How it works&lt;/b&gt;&lt;br&gt;Each tile shows the real graph of its screen, with the same settings, zoom and "?" help. While the custom screen is shown the graphs are lent to it; when another screen is chosen they go back. Change a graph's settings on its own screen.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;＋ Add&lt;/b&gt; and choose a graph or the SPL meters.&lt;br&gt;2. Drag a tile by its title to move it; drag the ◢ corner to resize it. Tiles snap to a grid and never overlap.&lt;br&gt;3. × takes a tile off the screen.&lt;br&gt;4. Keep the arrangement with &lt;b&gt;Save as…&lt;/b&gt; to switch between several layouts (for example "Tuning" and "Show").</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;自分で並べる画面です。種類の違う測定のグラフやメーターを並べて表示します。たとえばシステムの調整中に、スペクトラム・トランスファー・SPL のメーターを一度に見られます。&lt;br&gt;&lt;br&gt;&lt;b&gt;しくみ&lt;/b&gt;&lt;br&gt;タイルには、それぞれの画面の本物のグラフが入ります。設定・拡大・「？」の説明も同じです。カスタム画面を表示している間はグラフを借りて表示し、ほかの画面を選ぶと元に戻ります。グラフの設定は元の画面で変えます。&lt;br&gt;&lt;br&gt;&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;＋ 追加&lt;/b&gt;を押し、グラフか SPL のメーターを選びます。&lt;br&gt;2. タイルの見出しをドラッグすると移動、右下の ◢ をドラッグすると大きさが変わります。タイルは格子に吸い付き、重なりません。&lt;br&gt;3. × でタイルを外します。&lt;br&gt;4. &lt;b&gt;名前を付けて保存…&lt;/b&gt;で配置を残すと、いくつかの配置を切り替えられます（例：「調整用」「本番用」）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2876" />
        <source>Layout</source>
        <translation>配置</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2877" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The arrangement shown. Several can be kept by name; choose one here to switch. Changes (moving, resizing, adding, taking off) are kept in the layout shown at once.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The layouts are part of a session file, so a session brings its own arrangement.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;表示している並べ方です。名前を付けていくつも残せ、ここで選ぶと切り替わります。移動・大きさ・追加・外すといった変更は、表示している配置にすぐ保存されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;配置はセッションのファイルにも入るので、セッションを開くとその並べ方になります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2883" />
        <source>Add a graph or meters</source>
        <translation>グラフ・メーターの追加</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2884" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Puts a graph of another screen on the custom screen: the spectrum, the reference, the spectrogram, the transfer function's magnitude, phase, coherence, impulse response and spectrum, the SPL meters, or the SPL graphs. Each one can be on the screen once; those already placed are greyed out.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The new tile goes to the first free place; move and resize it afterwards. A graph shown in a window of its own cannot be lent: close that window first.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;ほかの画面のグラフをカスタム画面に置きます。スペクトラム、リファレンス、スペクトログラム、トランスファーのマグニチュード・位相・コヒーレンス・インパルス応答・スペクトラム、SPL のメーター、SPL のグラフから選べます。同じものは 1 つまでで、置いてあるものは灰色になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;新しいタイルは空いている場所に入ります。あとで移動・大きさを変えます。別ウィンドウで表示しているグラフは借りられません。先にそのウィンドウを閉じます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2892" />
        <source>Save the layout as</source>
        <translation>名前を付けて保存</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2893" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Keeps the arrangement shown under a new name (or replaces a layout of that name), so that you can switch between layouts with &lt;b&gt;Layout&lt;/b&gt;.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;表示している並べ方を新しい名前で残します（同じ名前があれば置き換えます）。&lt;b&gt;配置&lt;/b&gt;で切り替えられるようになります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2897" />
        <source>Delete layout</source>
        <translation>配置の削除</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2898" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Deletes the layout shown (after asking). The last layout cannot be deleted. The graphs themselves are not affected.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;表示している配置を削除します（確認があります）。最後の 1 つは削除できません。グラフそのものには影響しません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2902" />
        <source>A tile</source>
        <translation>タイル</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2903" />
        <source>&lt;b&gt;How to use it&lt;/b&gt;&lt;br&gt;• Drag the title to move the tile.&lt;br&gt;• Drag the ◢ corner to resize it.&lt;br&gt;• × takes it off the screen (the graph goes back to its own screen).&lt;br&gt;Tiles snap to a grid of 12 columns and never overlap: a place that is taken is skipped.&lt;br&gt;&lt;br&gt;&lt;b&gt;The graph&lt;/b&gt;&lt;br&gt;It is the same graph as on its own screen; its "?" explains how to read it.</source>
        <translation>&lt;b&gt;使い方&lt;/b&gt;&lt;br&gt;・見出しをドラッグすると移動します。&lt;br&gt;・右下の ◢ をドラッグすると大きさが変わります。&lt;br&gt;・× で画面から外します（グラフは元の画面に戻ります）。&lt;br&gt;タイルは 12 列の格子に吸い付き、重なりません。ふさがっている場所には入りません。&lt;br&gt;&lt;br&gt;&lt;b&gt;グラフ&lt;/b&gt;&lt;br&gt;元の画面と同じグラフです。見方はグラフの「？」で説明しています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2910" />
        <source>Order of the graphs</source>
        <translation>グラフの並び</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2911" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The graphs of a screen are one above the other. Here you choose their order, from top to bottom (kept).&lt;br&gt;&lt;br&gt;&lt;b&gt;The rest of the arrangement&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Size&lt;/b&gt;: drag the border between two graphs; AudioProbe keeps the sizes.&lt;br&gt;• &lt;b&gt;Shown or not&lt;/b&gt;: the buttons of the screen (for example Spectrogram, Phase, Coherence).&lt;br&gt;• &lt;b&gt;Large or on another screen&lt;/b&gt;: the window button on the graph.&lt;br&gt;• Graphs of different screens together: the &lt;b&gt;Custom&lt;/b&gt; screen.&lt;br&gt;&lt;br&gt;&lt;b&gt;Where&lt;/b&gt;&lt;br&gt;Menu &lt;b&gt;View → Order of the graphs on this screen…&lt;/b&gt; (spectrum, transfer function and SPL screens).</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;画面のグラフは上下に並んでいます。ここでは、その上からの順番を決めます（保存されます）。&lt;br&gt;&lt;br&gt;&lt;b&gt;ほかの並べ方&lt;/b&gt;&lt;br&gt;・&lt;b&gt;大きさ&lt;/b&gt;：グラフとグラフの境目をドラッグします。大きさは保存されます。&lt;br&gt;・&lt;b&gt;表示する・しない&lt;/b&gt;：画面のボタン（スペクトログラム・位相・コヒーレンスなど）で切り替えます。&lt;br&gt;・&lt;b&gt;大きく、またはほかのモニターに&lt;/b&gt;：グラフの別ウィンドウのボタンを使います。&lt;br&gt;・&lt;b&gt;違う画面のグラフをまとめて&lt;/b&gt;：&lt;b&gt;カスタム&lt;/b&gt;画面を使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;場所&lt;/b&gt;&lt;br&gt;メニューの&lt;b&gt;表示 → この画面のグラフの並び…&lt;/b&gt;（スペクトラム・トランスファー・SPL の画面）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2552" />
        <source>Port</source>
        <translation>ポート</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2348" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The spectrum of the response at successive moments after the direct sound, all drawn on the same axes. The bright, thick line is the start; each later moment is darker. The colour scale at the top right gives the time of each colour (ms after the start). Every line is read on the same scales: frequency at the bottom, level on the left. 0 dB is the loudest point of the first line.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• Every frequency should die away at about the same speed: the darker lines sink evenly below the bright one.&lt;br&gt;• A place where the dark lines stay close under the bright one is a frequency that rings on: often a &lt;b&gt;room mode&lt;/b&gt; in the lows (a standing wave between two walls), heard as boom on certain bass notes.&lt;br&gt;• In the highs, a ridge can be a flutter echo or a resonance of a panel.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The time covered is about half the reverberation time, in 12 slices; the length of one slice is in the title. A slice cannot separate frequencies closer than about 1 ÷ its length (50 ms: 20 Hz), so the lowest octave is coarse.&lt;br&gt;• The lines are smoothed in 1/6 octaves.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;直接音のあと、時間ごとの応答のスペクトルを、同じ目盛りに重ねたものです。明るく太い線が始まりで、後の時間ほど暗い色になります。右上の色の目盛りで、色ごとの時間（始まりからの ms）が分かります。どの線も、下の周波数と左のレベルの目盛りで読めます。0 dB は最初の線のいちばん大きい所です。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・どの周波数もだいたい同じ速さで消えるのが一般的です。暗い線ほど、明るい線の下へそろって下がります。&lt;br&gt;・暗い線が明るい線のすぐ下に残っている所は、長く響く周波数です。低域では、多くは&lt;b&gt;ルームモード&lt;/b&gt;（2 枚の壁の間の定在波）です。特定の低音が「ボーン」と響いて聞こえます。&lt;br&gt;・高域の尾根は、フラッターエコーや板の共振のことがあります。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・見る時間は残響時間のおよそ半分で、12 本に分けます。1 本の長さは見出しに出ます。1 本の周波数分解能は、およそ 1 ÷ その長さ（50 ms なら 20 Hz）なので、いちばん低いオクターブは粗くなります。&lt;br&gt;・線は 1/6 オクターブでスムージングしています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2560" />
        <source>Connection code</source>
        <translation>接続コード</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2561" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Six digits that a browser has to enter once before it can see anything. Only people who can see this screen know it, so others on the same network cannot look or capture.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• A new code is made every time the web viewer starts. Browsers that were connected before have to enter the new one.&lt;br&gt;• The QR code already contains the code: scanning it connects without typing.&lt;br&gt;• After 5 wrong codes, that device has to wait 5 minutes.</source>
        <translation>&lt;b&gt;何のこと？&lt;/b&gt;&lt;br&gt;ブラウザが最初に 1 回入力する 6 桁の数字です。入力するまで何も見られません。この画面を見られる人だけが知っているので、同じネットワークのほかの人は、見ることも取り込むこともできません。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・Web ビューアを始めるたびに、新しいコードになります。前につながっていたブラウザも、新しいコードを入力し直します。&lt;br&gt;・QR コードにはコードも入っています。読み取れば、入力しなくてもつながります。&lt;br&gt;・5 回間違えると、その機器は 5 分間待つことになります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2569" />
        <source>Address</source>
        <translation>アドレス</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2579" />
        <source>Browsers looking now</source>
        <translation>接続中の機器</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2580" />
        <source>&lt;b&gt;What it shows&lt;/b&gt;&lt;br&gt;How many browsers asked for the measurement in the last few seconds. While the web viewer is on, a button with this number stays in the header: click it to see the code or to turn the web viewer off.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;While a browser is looking, every measurement keeps being calculated (also the tabs you do not show), so that the browser can switch between them.</source>
        <translation>&lt;b&gt;表しているもの&lt;/b&gt;&lt;br&gt;ここ数秒の間に測定を読みに来たブラウザの数です。Web ビューアが動いている間は、この数のボタンがヘッダーに出ます。押すと、コードを見たり Web ビューアを止めたりできます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;ブラウザが見ている間は、表示していないタブも含めて、すべての測定を計算し続けます。ブラウザ側でタブを切り替えられるようにするためです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2198" />
        <source>Decay time</source>
        <translation>減衰待ち時間</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2209" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How the frequencies are divided for the table: &lt;b&gt;Octave&lt;/b&gt; (63 Hz to 8 kHz, 8 bands), &lt;b&gt;1/3 octave&lt;/b&gt; (50 Hz to 10 kHz, 24 bands), or &lt;b&gt;Your own&lt;/b&gt; bands.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one?&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Octave&lt;/b&gt;: the usual way to report reverberation times; easy to read.&lt;br&gt;• &lt;b&gt;1/3 octave&lt;/b&gt;: more detail, for example to find one frequency that rings too long. The narrow low bands need more decay to be reliable, and they cannot show reverberation shorter than about 0.3–0.8 s (the band filter itself rings that long).&lt;br&gt;• &lt;b&gt;Your own…&lt;/b&gt;: write the bands as lowest–highest frequency, separated by commas, for example &lt;b&gt;100-400, 400-1.6k, 1.6k-6.4k&lt;/b&gt; (low, mid and high). Useful for a specification that asks for certain bands. Choosing the item again lets you change them.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Changing it calculates the current results again; no new measurement is needed.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;表の周波数の分け方です。&lt;b&gt;オクターブ&lt;/b&gt;（63 Hz〜8 kHz、8 帯域）、&lt;b&gt;1/3 オクターブ&lt;/b&gt;（50 Hz〜10 kHz、24 帯域）、または&lt;b&gt;任意の帯域&lt;/b&gt;です。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれにする？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;オクターブ&lt;/b&gt;：残響時間の報告で一般的な分け方です。読みやすくなります。&lt;br&gt;・&lt;b&gt;1/3 オクターブ&lt;/b&gt;：細かく見たいとき。例えば、1 つの周波数だけ長く響くのを探すとき。低い帯域は幅が狭いので、信頼できる値にはより大きな減衰量が必要です。また、帯域フィルター自身が響くため、およそ 0.3〜0.8 秒より短い残響は測れません。&lt;br&gt;・&lt;b&gt;任意の帯域…&lt;/b&gt;：帯域を「下限周波数-上限周波数」で書き、カンマで区切ります。例：&lt;b&gt;100-400, 400-1.6k, 1.6k-6.4k&lt;/b&gt;（低域・中域・高域）。決まった帯域を求める仕様書のときに使います。もう一度この項目を選ぶと変えられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;変えると、今の結果をその場で計算し直します。測り直す必要はありません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2222" />
        <source>Measure with a sweep</source>
        <translation>スイープで測定</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2223" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Plays the sweep through the outputs of the signal generator at its &lt;b&gt;Output level&lt;/b&gt;, records every measurement mic at the same time, and calculates the impulse response and its values. A running noise of the generator is stopped first. Press again to stop.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to do it&lt;/b&gt;&lt;br&gt;1. Loudspeaker: a small one pointing into the space (for reverberation a loudspeaker that radiates in all directions is best).&lt;br&gt;2. Microphone: at a listener's place, at ear height, at least 1 m from walls.&lt;br&gt;3. Level: the sweep should be clearly louder than the background noise, without the input meter turning red. Try a short sweep first.&lt;br&gt;4. Keep quiet until the end.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Input overloaded (red meter): the result is wrong; turn the level or the input gain down.&lt;br&gt;• Too soft: &lt;b&gt;Dynamic range&lt;/b&gt; in the table below 45 dB: T30 cannot be measured (below 35 dB, T20 neither).&lt;br&gt;• The wrong output: check &lt;b&gt;Output to&lt;/b&gt; in the signal generator.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;シグナルジェネレーターの出力先から、&lt;b&gt;出力レベル&lt;/b&gt;でスイープを出し、すべての測定マイクを同時に録音して、インパルス応答とその値を計算します。シグナルジェネレーターのノイズが出ていれば、先に止めます。もう一度押すと止まります。&lt;br&gt;&lt;br&gt;&lt;b&gt;やり方&lt;/b&gt;&lt;br&gt;1. スピーカー：空間に向けます（残響を測るなら、無指向性スピーカーが最適です）。&lt;br&gt;2. マイク：聞く人の位置、耳の高さに置きます。壁から 1 m 以上離します。&lt;br&gt;3. レベル：スイープが暗騒音よりはっきり大きく、入力のメーターが赤くならないようにします。最初に短いスイープで試します。&lt;br&gt;4. 終わるまで静かにします。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・入力のクリップ（メーターが赤）：結果が正しくありません。出力レベルか入力のゲインを下げます。&lt;br&gt;・小さすぎる：表の&lt;b&gt;ダイナミックレンジ&lt;/b&gt;が 45 dB より小さいと T30 が、35 dB より小さいと T20 も測れません。&lt;br&gt;・出力先の間違い：シグナルジェネレーターの&lt;b&gt;出力先&lt;/b&gt;を確かめます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2237" />
        <source>Open WAV</source>
        <translation>WAV を開く</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2238" />
        <source>&lt;b&gt;What does it do?&lt;/b&gt;&lt;br&gt;Reads an impulse response saved as a WAV file (by this program or another one) and calculates its values. A file with several channels gives one result per channel.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The file must be an impulse response, not a recording of a sweep or of music.&lt;br&gt;• 16, 24 and 32-bit and floating point files can be read.</source>
        <translation>&lt;b&gt;何をする？&lt;/b&gt;&lt;br&gt;WAV ファイルに保存したインパルス応答（このアプリでも、ほかのソフトで作ったものでも）を読み込み、値を計算します。チャンネルが複数あるファイルは、チャンネルごとに結果を出します。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・インパルス応答のファイルでなければなりません。スイープや音楽を録音したものではありません。&lt;br&gt;・16・24・32 ビットと浮動小数点のファイルを読めます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2245" />
        <source>Save as WAV</source>
        <translation>WAV で保存</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2263" />
        <source>Show</source>
        <translation>表示</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2264" />
        <source>&lt;b&gt;The two views&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Decay&lt;/b&gt;: the energy over time in dB (thin line) and the &lt;b&gt;decay curve&lt;/b&gt; (thick white line), which is the smoothed decay used for the reverberation times. The dashed line is the background noise.&lt;br&gt;• &lt;b&gt;Waveform&lt;/b&gt;: the impulse response itself: the direct sound, then the single reflections, then the dense reverberation.&lt;br&gt;• &lt;b&gt;Waterfall&lt;/b&gt;: the spectrum at successive moments, one line per moment, later ones further back. Shows which frequencies ring on.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read the decay&lt;/b&gt;&lt;br&gt;• A straight decay curve: an even, diffuse reverberation; the reverberation times are dependable.&lt;br&gt;• Bent (fast first, then slow): two parts of the space decay differently (for example a stage house and the audience), or the early part is dominated by strong reflections.&lt;br&gt;• Steps or ripples in the energy: strong single reflections or a flutter echo between two parallel walls.</source>
        <translation>&lt;b&gt;2 つの表示&lt;/b&gt;&lt;br&gt;・&lt;b&gt;減衰&lt;/b&gt;：時間ごとのエネルギー（dB、細い線）と、&lt;b&gt;減衰曲線&lt;/b&gt;（太い白い線）です。減衰曲線は減衰を滑らかにしたもので、残響時間はこれから求めます。点線は暗騒音です。&lt;br&gt;・&lt;b&gt;波形&lt;/b&gt;：インパルス応答そのものです。直接音、次に 1 つずつの反射、そして密な残響が続きます。&lt;br&gt;・&lt;b&gt;ウォーターフォール&lt;/b&gt;：時間ごとのスペクトルを、1 本ずつ奥へずらして並べたものです。どの周波数が長く響くかが分かります。&lt;br&gt;&lt;br&gt;&lt;b&gt;減衰の見方&lt;/b&gt;&lt;br&gt;・減衰曲線が直線的：一様で拡散した残響です。残響時間を信頼できます。&lt;br&gt;・折れ曲がる（最初は速く、あとは遅い）：空間の 2 つの部分の減衰が違う（舞台と客席など）か、最初に強い反射が多い状態です。&lt;br&gt;・エネルギーに段や細かい波：強い反射 1 つ、または平行な 2 枚の壁の間で起きるフラッターエコーです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2277" />
        <source>Band</source>
        <translation>帯域</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2278" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Which frequency band the graph shows, or &lt;b&gt;All frequencies&lt;/b&gt;. Clicking a column of the table chooses its band too.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Low bands usually decay more slowly than high ones (air and soft materials absorb the highs). Look at the 500 Hz and 1 kHz bands for speech.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;グラフに出す周波数の帯域、または&lt;b&gt;すべての周波数&lt;/b&gt;です。表の列を押しても、その帯域を選べます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;通常、低い帯域は高い帯域よりゆっくり減衰します（空気や柔らかい材料が高域を吸収するため）。音声の明瞭度には、500 Hz と 1 kHz を見ます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2284" />
        <source>Graph</source>
        <translation>グラフ</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2294" />
        <source>Values per band</source>
        <translation>帯域ごとの値</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2333" />
        <source>Values of the whole response</source>
        <translation>応答全体の値</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="2334" />
        <source>&lt;b&gt;The values&lt;/b&gt;&lt;br&gt;• &lt;b&gt;STI&lt;/b&gt; (speech transmission index): how well speech is understood, from 0 (not at all) to 1 (perfectly), calculated from the reverberation in the octave bands 125 Hz–8 kHz. Rough guide: below 0.45 poor, 0.45–0.60 fair, 0.60–0.75 good, above 0.75 excellent. Public address systems often need at least 0.50.&lt;br&gt;• &lt;b&gt;STIPA&lt;/b&gt;: the simplified STI (two modulation frequencies per band). Close to the STI.&lt;br&gt;• &lt;b&gt;D/R&lt;/b&gt;: direct-to-reverberant ratio: the energy of the direct sound (2.5 ms around it) against everything after it, in dB. Above 0 dB the direct sound dominates (close to the loudspeaker).&lt;br&gt;• &lt;b&gt;T30&lt;/b&gt;: the reverberation time over all frequencies.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The STI here includes the reverberation only: not the background noise, and not the effect of the speech level on hearing (the absolute levels are not known). With background noise during use (audience, air conditioning), the real STI is lower.</source>
        <translation>&lt;b&gt;値の意味&lt;/b&gt;&lt;br&gt;・&lt;b&gt;STI&lt;/b&gt;（音声伝送指標）：音声がどれだけ明瞭に聞き取れるかを、0（まったく聞き取れない）から 1（完全に聞き取れる）で表します。125 Hz〜8 kHz のオクターブバンドの残響から計算します。目安：0.45 未満は悪い、0.45〜0.60 は普通、0.60〜0.75 は良い、0.75 以上は非常に良い。拡声設備では 0.50 以上が求められることが多いです。&lt;br&gt;・&lt;b&gt;STIPA&lt;/b&gt;：STI の簡易版です（帯域ごとに 2 つの変調周波数）。STI に近い値になります。&lt;br&gt;・&lt;b&gt;D/R&lt;/b&gt;（直接音と残響音の比）：直接音（その前後 2.5 ms）のエネルギーと、それ以降すべての比（dB）です。0 dB より大きければ直接音が強い（スピーカーに近い）状態です。&lt;br&gt;・&lt;b&gt;T30&lt;/b&gt;：すべての周波数での残響時間です。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;ここでの STI に含まれるのは残響だけです。暗騒音と話声のレベルが聞き取りに与える影響は含みません（音圧レベルの絶対値が分からないため）。使うときに騒音（客席の音・空調など）があると、実際の STI はもっと低くなります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="444" />
        <source>Output level</source>
        <translation>出力レベル</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="457" />
        <source>Microphones: why register them?</source>
        <translation>マイクを登録する理由</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="458" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Every microphone hears some frequencies a little louder or quieter than others, and gives a different voltage for the same sound. Registering a microphone tells AudioProbe how it hears, so that measurements show the sound itself, not the microphone.&lt;br&gt;&lt;br&gt;&lt;b&gt;What to register&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Maker and model&lt;/b&gt; (the name is filled in from them).&lt;br&gt;• &lt;b&gt;Frequency response&lt;/b&gt;: from the maker's calibration file, traced from the data sheet graph, or made from the specifications.&lt;br&gt;• &lt;b&gt;Sensitivity&lt;/b&gt; (from the data sheet): used to calculate the sound pressure when there is no calibrator.&lt;br&gt;&lt;br&gt;&lt;b&gt;Then&lt;/b&gt;&lt;br&gt;1. In &lt;b&gt;I/O setup&lt;/b&gt;, choose the microphone for the input it is plugged into (column "Microphone").&lt;br&gt;2. In &lt;b&gt;SPL calibration&lt;/b&gt;, calibrate that input to read dB SPL.&lt;br&gt;The input card shows how exact the measurement is, e.g. "Maker calibration · Sound calibrator".&lt;br&gt;&lt;br&gt;&lt;b&gt;Sharing&lt;/b&gt;&lt;br&gt;&lt;b&gt;Export&lt;/b&gt; saves a microphone as a file (.apmic) to use on another computer or give to a colleague; &lt;b&gt;Import&lt;/b&gt; reads it.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;マイクの感度は、周波数によって少しずつ異なります。また、同じ音でもマイクごとに出る電圧が違います。マイクを登録すると、AudioProbe はそのマイクの特性を使い、マイク固有の特性を除いた「音そのもの」を測れるようになります。&lt;br&gt;&lt;br&gt;&lt;b&gt;登録するもの&lt;/b&gt;&lt;br&gt;・&lt;b&gt;メーカーと型番&lt;/b&gt;（名前は自動で入ります）。&lt;br&gt;・&lt;b&gt;周波数特性&lt;/b&gt;：メーカーの校正ファイル、データシートのグラフをなぞったもの、または仕様の数値から作ったもの。&lt;br&gt;・&lt;b&gt;感度&lt;/b&gt;（データシートに書いてある値）：音響校正器がないときに、音圧レベルを計算するのに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;登録したあと&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;I/Oセットアップ&lt;/b&gt;で、マイクを差している入力の「マイク」の欄から選びます。&lt;br&gt;2. &lt;b&gt;音圧基準の校正&lt;/b&gt;で、その入力を dB SPL で読めるようにします。&lt;br&gt;入力カードには、測定の正確さ（例：「メーカー校正 · 音響校正器」）が表示されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;共有&lt;/b&gt;&lt;br&gt;&lt;b&gt;書き出し&lt;/b&gt;でマイクをファイル（.apmic）に保存すると、ほかの PC で使ったり、仲間に渡したりできます。&lt;b&gt;読み込み&lt;/b&gt;で取り込みます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="553" />
        <source>SPL calibration</source>
        <translation>音圧基準の校正</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="572" />
        <source>Sound level: what it is</source>
        <translation>音圧レベルとは</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="573" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;A sound level meter on the screen. It shows how loud the sound is at each measurement mic, as one number, in &lt;b&gt;dB SPL&lt;/b&gt; (when the input is calibrated) or dBFS. Every measurement mic is measured at the same time.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;• Check the level of a concert or a speech (for example the 15-minute average for the audience).&lt;br&gt;• Check the background noise of a room.&lt;br&gt;• Set the level of a loudspeaker system with pink noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to start&lt;/b&gt;&lt;br&gt;1. Calibrate the microphone: &lt;b&gt;Settings → SPL calibration&lt;/b&gt;. Without it the numbers are in dBFS and say nothing about the real loudness.&lt;br&gt;2. Press &lt;b&gt;▶ Measure&lt;/b&gt;.&lt;br&gt;3. Press &lt;b&gt;Reset&lt;/b&gt; when the part you want to measure starts: the equivalent level (Leq), the maximum and the peak start again.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;• The levels keep being measured while the spectrum or the transfer function is shown.&lt;br&gt;• The meters do not include the frequency correction of the microphone (the spectrum does). With a measurement microphone this makes little difference.&lt;br&gt;• For measurements required by law or rules, use a certified sound level meter. AudioProbe gives values for checking and setting up.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;画面の上の騒音計です。測定マイクごとに、音圧レベルを 1 つの数字で表示します。単位は &lt;b&gt;dB SPL&lt;/b&gt;（入力を校正したとき）または dBFS です。すべての測定マイクを同時に測ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;どんなときに使う？&lt;/b&gt;&lt;br&gt;・コンサートや講演の音量を確かめる（例：客席の 15 分間の平均）。&lt;br&gt;・会場の暗騒音を確かめる。&lt;br&gt;・ピンクノイズで、スピーカーシステムのレベルを合わせる。&lt;br&gt;&lt;br&gt;&lt;b&gt;始め方&lt;/b&gt;&lt;br&gt;1. マイクを校正します：&lt;b&gt;設定 → 音圧基準の校正&lt;/b&gt;。校正しないと数字は dBFS のままで、実際の音圧レベルは分かりません。&lt;br&gt;2. &lt;b&gt;▶ 測定&lt;/b&gt;を押します。&lt;br&gt;3. 測りたい部分が始まったら&lt;b&gt;リセット&lt;/b&gt;を押します。等価騒音レベル（Leq）・最大・ピークが、そこからリセットされます。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;・スペクトラムやトランスファー（周波数特性）を表示している間も、音圧レベルは測り続けています。&lt;br&gt;・メーターの値には、マイクの周波数特性の補正は入りません（スペクトラムには入ります）。測定用マイクなら、ほとんど差はありません。&lt;br&gt;・法律や決まりで求められる測定には、検定を受けた騒音計を使います。AudioProbe の値は、確認や調整のための目安です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="589" />
        <source>Meters: which reading to show</source>
        <translation>メーター：表示する値の選び方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="590" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Each card shows one reading of one input. Choose which readings you need, their order and their size. &lt;b&gt;＋ Add a meter&lt;/b&gt; adds a card; &lt;b&gt;Edit&lt;/b&gt; on a card changes, moves, enlarges or removes it.&lt;br&gt;&lt;br&gt;&lt;b&gt;The readings&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Fast&lt;/b&gt; (L&lt;sub&gt;AF&lt;/sub&gt;): the level now, following quick changes (time constant 0.125 s). The usual reading.&lt;br&gt;• &lt;b&gt;Slow&lt;/b&gt; (L&lt;sub&gt;AS&lt;/sub&gt;): the same, calmer (1 s). Easier to read with music.&lt;br&gt;• &lt;b&gt;Leq&lt;/b&gt; (L&lt;sub&gt;Aeq&lt;/sub&gt;): the equivalent level, the average energy over a time: &lt;b&gt;since the start&lt;/b&gt; (since Reset) or over the &lt;b&gt;last&lt;/b&gt; 1 s … 1 h (moving). Used to judge loudness over a concert or a working day.&lt;br&gt;• &lt;b&gt;Maximum / Minimum (Fast)&lt;/b&gt; (L&lt;sub&gt;AFmax&lt;/sub&gt;, L&lt;sub&gt;AFmin&lt;/sub&gt;): the highest and lowest Fast level since Reset.&lt;br&gt;• &lt;b&gt;Peak&lt;/b&gt; (L&lt;sub&gt;Cpeak&lt;/sub&gt;): the highest instantaneous value since Reset, without time weighting. Used to check sudden loud sounds (hearing protection); usually with C weighting.&lt;br&gt;&lt;br&gt;&lt;b&gt;Weighting&lt;/b&gt;&lt;br&gt;• &lt;b&gt;A&lt;/b&gt;: as the ear hears at moderate levels; low and very high sounds count less. The usual choice (dB(A)).&lt;br&gt;• &lt;b&gt;C&lt;/b&gt;: almost flat; keeps the low frequencies. For loud music, bass and peaks.&lt;br&gt;• &lt;b&gt;Z&lt;/b&gt;: no weighting.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;• Comparing an A-weighted value with a C-weighted one: they differ a lot when there is much bass.&lt;br&gt;• Forgetting to press Reset before the part to be measured: Leq, maximum and peak then include what happened before.&lt;br&gt;• &lt;b&gt;Overload&lt;/b&gt; shown: the input is at its limit and the values are too low. Lower the input gain and calibrate again.&lt;br&gt;&lt;br&gt;&lt;b&gt;In a window of its own&lt;/b&gt;&lt;br&gt;The &lt;b&gt;window icon&lt;/b&gt; (a window with an arrow out of it, at the end of the title row) moves this graph into a separate window, to see it large or on another screen. It keeps measuring there, also while another measurement is shown in the main window, and &lt;b&gt;❚❚ Pause&lt;/b&gt; freezes it as well. To put it back, close that window (×), or press &lt;b&gt;Put it back here&lt;/b&gt; in its place in the main window.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;カード 1 枚に、1 つの入力の値を 1 つ表示します。必要な値、並び順、大きさを自分で決めます。&lt;b&gt;＋ メーターを追加&lt;/b&gt;でカードを足し、カードの&lt;b&gt;編集&lt;/b&gt;で変更・移動・大きく表示・削除をします。&lt;br&gt;&lt;br&gt;&lt;b&gt;値の種類&lt;/b&gt;&lt;br&gt;・&lt;b&gt;Fast&lt;/b&gt;（L&lt;sub&gt;AF&lt;/sub&gt;）：現在のレベル。速い変化に追従します（時定数 0.125 秒）。通常はこれを見ます。&lt;br&gt;・&lt;b&gt;Slow&lt;/b&gt;（L&lt;sub&gt;AS&lt;/sub&gt;）：同じく現在のレベルですが、ゆっくり動きます（時定数 1 秒）。音楽のときに読みやすくなります。&lt;br&gt;・&lt;b&gt;Leq&lt;/b&gt;（L&lt;sub&gt;Aeq&lt;/sub&gt;）：等価騒音レベル。ある時間のエネルギーの平均です。&lt;b&gt;測定開始から&lt;/b&gt;（リセットしてから）か、&lt;b&gt;直近&lt;/b&gt; 1 秒〜1 時間（移動平均）を選びます。コンサート全体のレベルや 1 日の作業の騒音曝露を判断するのに使います。&lt;br&gt;・&lt;b&gt;最大・最小（Fast）&lt;/b&gt;（L&lt;sub&gt;AFmax&lt;/sub&gt;・L&lt;sub&gt;AFmin&lt;/sub&gt;）：リセットしてからの Fast の最大値・最小値です。&lt;br&gt;・&lt;b&gt;ピーク&lt;/b&gt;（L&lt;sub&gt;Cpeak&lt;/sub&gt;）：リセットしてからの瞬時の最大値です。時間の重み付けはありません。突然の大きな音（耳の保護）を確かめるのに使い、通常は C 特性にします。&lt;br&gt;&lt;br&gt;&lt;b&gt;重み付け&lt;/b&gt;&lt;br&gt;・&lt;b&gt;A&lt;/b&gt;：通常のレベルでの聴感に合わせて、低域と超高域を小さく評価します。いちばんよく使います（dB(A)）。&lt;br&gt;・&lt;b&gt;C&lt;/b&gt;：ほぼフラットで、低域も残します。大音量の音楽・低域・ピークに使います。&lt;br&gt;・&lt;b&gt;Z&lt;/b&gt;：重み付けなし。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;・A 特性の値と C 特性の値を比べてしまう：低域が多いと大きく違います。&lt;br&gt;・測りたい部分の前にリセットを押し忘れる：Leq・最大・ピークに、それより前の音が入ります。&lt;br&gt;・&lt;b&gt;過大入力&lt;/b&gt;と出る：入力が上限に達していて、値は実際より小さくなっています。入力ゲインを下げて、校正し直します。&lt;br&gt;&lt;br&gt;&lt;b&gt;別ウィンドウで見る&lt;/b&gt;&lt;br&gt;見出しの列の最後にある&lt;b&gt;ウィンドウのアイコン&lt;/b&gt;（枠から矢印が出ている絵）を押すと、このグラフを別ウィンドウに移し、大きく表示したり、別のモニターに出したりできます。メイン画面でほかの測定を見ている間も、そのウィンドウで測定を続けます。&lt;b&gt;❚❚ 一時停止&lt;/b&gt;で、そのウィンドウの表示も止まります。元に戻すには、そのウィンドウを閉じる（×）か、メイン画面の元の場所の&lt;b&gt;ここに戻す&lt;/b&gt;を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="615" />
        <source>Reset</source>
        <translation>リセット</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="616" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;Starts a new measurement: &lt;b&gt;Leq since the start&lt;/b&gt;, the &lt;b&gt;maximum&lt;/b&gt;, the &lt;b&gt;minimum&lt;/b&gt;, the &lt;b&gt;peak&lt;/b&gt;, the overload warning and the measuring time start again from zero. Fast, Slow and the Leq over the last minutes are not affected (they always follow the sound).&lt;br&gt;&lt;br&gt;&lt;b&gt;When to press it&lt;/b&gt;&lt;br&gt;Just before the part you want to measure: when the concert starts, when the noise source is switched on, and so on.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;新しい測定を始めます。&lt;b&gt;測定開始からの Leq&lt;/b&gt;、&lt;b&gt;最大&lt;/b&gt;、&lt;b&gt;最小&lt;/b&gt;、&lt;b&gt;ピーク&lt;/b&gt;、過大入力の表示、測定時間がリセットされます。Fast・Slow・直近の Leq は変わりません（常に現在の音に追従します）。&lt;br&gt;&lt;br&gt;&lt;b&gt;押すとき&lt;/b&gt;&lt;br&gt;測りたい部分の直前に押します。コンサートが始まるとき、騒音源のスイッチを入れたとき、などです。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="623" />
        <source>Level over time and octave bands</source>
        <translation>レベルの変化とオクターブバンド</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="624" />
        <source>&lt;b&gt;Level over time&lt;/b&gt;&lt;br&gt;The Fast level of each measurement mic over the last minutes (choose 1 min … 1 h), with the chosen weighting. Shows when it was loud and for how long. The colours are those of the input cards.&lt;br&gt;&lt;br&gt;&lt;b&gt;Octave bands&lt;/b&gt;&lt;br&gt;The level in each octave (1/1) or third octave (1/3) band, averaged over about one second (similar to Slow). Shows which frequency range makes the level: for example whether a high C-weighted level comes from the bass. The microphone's frequency correction is included.&lt;br&gt;&lt;br&gt;&lt;b&gt;Units&lt;/b&gt;&lt;br&gt;dB SPL when every measurement mic is calibrated, otherwise dBFS.&lt;br&gt;&lt;br&gt;&lt;b&gt;In a window of its own&lt;/b&gt;&lt;br&gt;The &lt;b&gt;window icon&lt;/b&gt; (a window with an arrow out of it, at the end of the title row) moves this graph into a separate window, to see it large or on another screen. It keeps measuring there, also while another measurement is shown in the main window, and &lt;b&gt;❚❚ Pause&lt;/b&gt; freezes it as well. To put it back, close that window (×), or press &lt;b&gt;Put it back here&lt;/b&gt; in its place in the main window.</source>
        <translation>&lt;b&gt;レベルの変化&lt;/b&gt;&lt;br&gt;測定マイクごとの Fast のレベルを、直近の時間（1 分〜1 時間から選ぶ）について、選んだ重み付けで表示します。いつ、どのくらいの時間大きかったかが分かります。色は入力カードの色です。&lt;br&gt;&lt;br&gt;&lt;b&gt;オクターブバンド&lt;/b&gt;&lt;br&gt;オクターブ（1/1）または 1/3 オクターブの帯域ごとのレベルです。約 1 秒で平均します（Slow に近い動き）。どの周波数の範囲がレベルを決めているかが分かります。たとえば C 特性の値が高いのが低域によるものか、が分かります。マイクの周波数特性の補正が入ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;単位&lt;/b&gt;&lt;br&gt;すべての測定マイクを校正したときは dB SPL、そうでないときは dBFS です。&lt;br&gt;&lt;br&gt;&lt;b&gt;別ウィンドウで見る&lt;/b&gt;&lt;br&gt;見出しの列の最後にある&lt;b&gt;ウィンドウのアイコン&lt;/b&gt;（枠から矢印が出ている絵）を押すと、このグラフを別ウィンドウに移し、大きく表示したり、別のモニターに出したりできます。メイン画面でほかの測定を見ている間も、そのウィンドウで測定を続けます。&lt;b&gt;❚❚ 一時停止&lt;/b&gt;で、そのウィンドウの表示も止まります。元に戻すには、そのウィンドウを閉じる（×）か、メイン画面の元の場所の&lt;b&gt;ここに戻す&lt;/b&gt;を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="638" />
        <source>Fast (LAF): the level now</source>
        <translation>Fast（LAF）：現在のレベル</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="639" />
        <source>&lt;b&gt;What the number means&lt;/b&gt;&lt;br&gt;How loud the sound is &lt;b&gt;right now&lt;/b&gt;. The meter follows changes quickly: its time constant is 0.125 s, so a short sound (a clap, a word) shows almost at its full level. This is the reading most sound level meters show first.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;The number moves all the time with the sound. Read the typical value, not single jumps. Rough examples (A-weighted): quiet room 30–40 dB, normal conversation about 60 dB, busy street about 70–80 dB, loud concert 95–105 dB.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;Watching the level live: setting the volume, finding which sound is loudest, following the level during a show.&lt;br&gt;&lt;br&gt;&lt;b&gt;Weighting (the letter after L)&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;: as the ear hears at moderate levels (dB(A)); the usual one. &lt;b&gt;C&lt;/b&gt;: keeps the low frequencies (bass, loud music). &lt;b&gt;Z&lt;/b&gt;: no weighting.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;If the number jumps too much to read, use &lt;b&gt;Slow&lt;/b&gt;. For the level over a whole piece or a whole day, use &lt;b&gt;Leq&lt;/b&gt;.</source>
        <translation>&lt;b&gt;数字の意味&lt;/b&gt;&lt;br&gt;&lt;b&gt;今この瞬間&lt;/b&gt;のレベルです。速い変化に追従します。時定数は 0.125 秒で、手をたたく音や話し声のような短い音も、ほぼ本来のレベルで表示されます。多くの騒音計が最初に表示する値です。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;数字は音に合わせて常に動きます。1 回の跳ね上がりではなく、よく出ている値を読みます。目安（A 特性）：静かな部屋 30〜40 dB、通常の会話 約 60 dB、交通量の多い道 約 70〜80 dB、大きなコンサート 95〜105 dB。&lt;br&gt;&lt;br&gt;&lt;b&gt;使うとき&lt;/b&gt;&lt;br&gt;レベルを合わせる、どの音がいちばん大きいかを探す、本番中のレベルを監視する、など、現在のレベルを見るときに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;重み付け（L のあとの文字）&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;：通常のレベルでの聴感に近い重み付け（dB(A)）。最もよく使います。&lt;b&gt;C&lt;/b&gt;：低域も残します（低域・大音量の音楽）。&lt;b&gt;Z&lt;/b&gt;：重み付けなし。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;数字が動きすぎて読みにくいときは &lt;b&gt;Slow&lt;/b&gt; を使います。曲全体や 1 日全体のレベルを知りたいときは &lt;b&gt;Leq&lt;/b&gt; を使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="653" />
        <source>Slow (LAS): the level now, calmer</source>
        <translation>Slow（LAS）：現在のレベル（遅い応答）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="654" />
        <source>&lt;b&gt;What the number means&lt;/b&gt;&lt;br&gt;How loud the sound is now, like Fast, but the meter moves &lt;b&gt;slowly&lt;/b&gt; (time constant 1 s). Short sounds are smoothed out, so the number is calmer and easier to read with music or changing noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;Read it as the level of the last second or two. A short loud sound shows lower on Slow than on Fast; that is normal.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;Setting the level of music or pink noise, reading the level of a steady noise (air conditioning, a machine), or when Fast is too nervous to read.&lt;br&gt;&lt;br&gt;&lt;b&gt;Weighting (the letter after L)&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;: as the ear hears at moderate levels (dB(A)); the usual one. &lt;b&gt;C&lt;/b&gt;: keeps the low frequencies (bass, loud music). &lt;b&gt;Z&lt;/b&gt;: no weighting.</source>
        <translation>&lt;b&gt;数字の意味&lt;/b&gt;&lt;br&gt;Fast と同じく現在のレベルですが、&lt;b&gt;ゆっくり&lt;/b&gt;動きます（時定数 1 秒）。短い音は平滑化されるので、音楽や変動する騒音でも数字が落ち着いて読みやすくなります。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;直近 1〜2 秒くらいのレベルとして読みます。短い大きな音は、Fast より Slow のほうが小さく表示されます。これは正常です。&lt;br&gt;&lt;br&gt;&lt;b&gt;使うとき&lt;/b&gt;&lt;br&gt;音楽やピンクノイズでレベルを合わせるとき、空調や機械などの定常的な騒音を読むとき、Fast が動きすぎて読めないときに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;重み付け（L のあとの文字）&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;：通常のレベルでの聴感に近い重み付け（dB(A)）。最もよく使います。&lt;b&gt;C&lt;/b&gt;：低域も残します（低域・大音量の音楽）。&lt;b&gt;Z&lt;/b&gt;：重み付けなし。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="665" />
        <source>Leq since the start (LAeq): the average level</source>
        <translation>Leq・測定開始から（LAeq）：平均レベル</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="666" />
        <source>&lt;b&gt;What the number means&lt;/b&gt;&lt;br&gt;The &lt;b&gt;equivalent continuous level&lt;/b&gt;: the steady level that would carry the same sound energy as everything measured &lt;b&gt;since Reset&lt;/b&gt;. It is an energy average, so loud moments count much more than quiet ones: one minute at 100 dB weighs as much as ten minutes at 90 dB.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;The number settles more and more as time goes on. It answers "how loud was it on the whole?" for the time shown in &lt;b&gt;Measuring for&lt;/b&gt;. Press &lt;b&gt;Reset&lt;/b&gt; at the start of the part you want (a concert, a working shift); everything before is then left out.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;Judging the loudness of a whole concert or event, noise over a working day, comparing two situations of different length fairly.&lt;br&gt;&lt;br&gt;&lt;b&gt;Weighting (the letter after L)&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;: as the ear hears at moderate levels (dB(A)); the usual one. &lt;b&gt;C&lt;/b&gt;: keeps the low frequencies (bass, loud music). &lt;b&gt;Z&lt;/b&gt;: no weighting.&lt;br&gt;&lt;br&gt;&lt;b&gt;Common mistakes&lt;/b&gt;&lt;br&gt;Forgetting to press Reset (the setup and sound check are counted too); stopping the measurement (▶ Measure / ■ Stop) also starts it again.</source>
        <translation>&lt;b&gt;数字の意味&lt;/b&gt;&lt;br&gt;&lt;b&gt;等価騒音レベル&lt;/b&gt;です。&lt;b&gt;リセットしてから&lt;/b&gt;測ったすべての音と同じエネルギーを持つ、定常音のレベルです。エネルギーの平均なので、大きな音ほど強く効きます。100 dB の 1 分間は、90 dB の 10 分間と同じ重みです。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;時間がたつほど数字が落ち着いていきます。&lt;b&gt;測定時間&lt;/b&gt;に出ている時間の「全体として、どのくらいの大きさだったか」を表します。測りたい部分（コンサート、作業の時間など）の始めに&lt;b&gt;リセット&lt;/b&gt;を押すと、それより前の音は入りません。&lt;br&gt;&lt;br&gt;&lt;b&gt;使うとき&lt;/b&gt;&lt;br&gt;コンサートやイベント全体のレベルを判断する、1 日の作業の騒音を調べる、長さの違う 2 つの場面を公平に比べる、などに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;重み付け（L のあとの文字）&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;：通常のレベルでの聴感に近い重み付け（dB(A)）。最もよく使います。&lt;b&gt;C&lt;/b&gt;：低域も残します（低域・大音量の音楽）。&lt;b&gt;Z&lt;/b&gt;：重み付けなし。&lt;br&gt;&lt;br&gt;&lt;b&gt;よくある失敗&lt;/b&gt;&lt;br&gt;リセットを押し忘れる（準備やサウンドチェックの音も入ります）。測定を止める（■ 停止）と、ここも最初からになります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="681" />
        <source>Leq over the last minutes (LAeq,T)</source>
        <translation>Leq・直近（LAeq,T）：直近の平均レベル（移動平均）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="697" />
        <source>Maximum / minimum (LAFmax, LAFmin)</source>
        <translation>最大・最小（LAFmax・LAFmin）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="698" />
        <source>&lt;b&gt;What the number means&lt;/b&gt;&lt;br&gt;&lt;b&gt;Maximum&lt;/b&gt;: the highest Fast level since Reset. &lt;b&gt;Minimum&lt;/b&gt;: the lowest Fast level since Reset. They stay until Reset is pressed, so you can see them after the event.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;The maximum tells how loud the loudest moment was (for example the loudest song or a shout). The minimum tells how quiet it became; in a room without people it is close to the background noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;Checking that the loudest moment stayed below a limit; finding the background noise of a room (minimum over some minutes).&lt;br&gt;&lt;br&gt;&lt;b&gt;Weighting (the letter after L)&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;: as the ear hears at moderate levels (dB(A)); the usual one. &lt;b&gt;C&lt;/b&gt;: keeps the low frequencies (bass, loud music). &lt;b&gt;Z&lt;/b&gt;: no weighting.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The maximum is not the peak: it is time-weighted (Fast), so it is lower than the &lt;b&gt;Peak&lt;/b&gt; of the same sound.</source>
        <translation>&lt;b&gt;数字の意味&lt;/b&gt;&lt;br&gt;&lt;b&gt;最大&lt;/b&gt;：リセットしてからの Fast の最大値です。&lt;b&gt;最小&lt;/b&gt;：リセットしてからの Fast の最小値です。リセットを押すまで残るので、イベントのあとでも確かめられます。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;最大は、いちばん大きかった瞬間（いちばん大きな曲、叫び声など）のレベルです。最小は、最も静かになったときのレベルで、無人の会場なら暗騒音に近い値になります。&lt;br&gt;&lt;br&gt;&lt;b&gt;使うとき&lt;/b&gt;&lt;br&gt;いちばん大きな瞬間が上限を超えなかったか確かめる、会場の暗騒音を調べる（数分間の最小）、などに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;重み付け（L のあとの文字）&lt;/b&gt;&lt;br&gt;&lt;b&gt;A&lt;/b&gt;：通常のレベルでの聴感に近い重み付け（dB(A)）。最もよく使います。&lt;b&gt;C&lt;/b&gt;：低域も残します（低域・大音量の音楽）。&lt;b&gt;Z&lt;/b&gt;：重み付けなし。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;最大はピークとは違います。時間の重み付け（Fast）があるので、同じ音でも&lt;b&gt;ピーク&lt;/b&gt;より小さくなります。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="711" />
        <source>Peak (LCpeak): the highest instantaneous value</source>
        <translation>ピーク（LCpeak）：瞬時の最大値</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="712" />
        <source>&lt;b&gt;What the number means&lt;/b&gt;&lt;br&gt;The highest &lt;b&gt;instantaneous&lt;/b&gt; sound pressure since Reset, without time weighting: the very top of the sound wave. Very short sounds (a gunshot, a dropped microphone, a kick drum) give peaks far above their Fast level.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;The value stays until Reset. On the scale used here a steady sine reads 3 dB above its level. Peaks of 135–140 dB (C-weighted) are levels at which hearing can be harmed even by a single sound.&lt;br&gt;&lt;br&gt;&lt;b&gt;When to use it&lt;/b&gt;&lt;br&gt;Hearing protection (short, very loud sounds), checking that a system is not driven into distortion.&lt;br&gt;&lt;br&gt;&lt;b&gt;Weighting&lt;/b&gt;&lt;br&gt;Usually &lt;b&gt;C&lt;/b&gt; (L&lt;sub&gt;Cpeak&lt;/sub&gt;), or &lt;b&gt;Z&lt;/b&gt; (no weighting). A is not usual for peaks.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;If &lt;b&gt;Overload&lt;/b&gt; was shown, the real peak was higher than the value: the interface reached its limit.</source>
        <translation>&lt;b&gt;数字の意味&lt;/b&gt;&lt;br&gt;リセットしてからの、&lt;b&gt;瞬時&lt;/b&gt;の最大音圧です。時間重み付けはなく、波形の最大値を表します。とても短い音（破裂音、マイクを落とした音、キックドラム）では、Fast の値よりずっと大きくなります。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;リセットを押すまで残ります。ここの目盛りでは、一定のサイン波はレベルより 3 dB 大きく表示されます。ピークが 135〜140 dB（C 特性）になると、1 回の音でも耳を傷めるおそれがあるレベルです。&lt;br&gt;&lt;br&gt;&lt;b&gt;使うとき&lt;/b&gt;&lt;br&gt;耳の保護（短くてとても大きな音）を確かめる、システムがひずむほど大きく鳴らしていないか確かめる、などに使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;重み付け&lt;/b&gt;&lt;br&gt;通常は &lt;b&gt;C&lt;/b&gt;（L&lt;sub&gt;Cpeak&lt;/sub&gt;）か &lt;b&gt;Z&lt;/b&gt;（重み付けなし）です。ピークに A は使いません。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;&lt;b&gt;過大入力&lt;/b&gt;と表示されたときは、本当のピークは表示より大きかったことになります。インターフェースが上限に達しています。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="724" />
        <source>Weighting (graph)</source>
        <translation>重み付け（グラフ）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="725" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The frequency weighting of the graph below (level over time or octave bands). It does not change the meters; each meter has its own weighting.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one?&lt;/b&gt;&lt;br&gt;• &lt;b&gt;A&lt;/b&gt;: as the ear hears at moderate levels. Low sounds (below about 200 Hz) and very high sounds count less. The usual choice for noise and for judging loudness.&lt;br&gt;• &lt;b&gt;C&lt;/b&gt;: almost flat, only the lowest and highest ends are reduced. Shows the bass of loud music.&lt;br&gt;• &lt;b&gt;Z&lt;/b&gt;: no weighting; the sound as the microphone picks it up.&lt;br&gt;&lt;br&gt;&lt;b&gt;Tip&lt;/b&gt;&lt;br&gt;In the octave bands, switch between A and Z: the difference shows how much of the sound is bass. If the C-weighted level is much higher than the A-weighted one, the low frequencies dominate.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;下のグラフ（レベルの変化・オクターブバンド）の周波数の重み付けです。メーターは変わりません。メーターはそれぞれ自分の重み付けを持っています。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを使う？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;A&lt;/b&gt;：通常のレベルでの聴感に近い重み付けです。低域（約 200 Hz より下）と超高域を小さく評価します。騒音やラウドネスの判断には、通常これを使います。&lt;br&gt;・&lt;b&gt;C&lt;/b&gt;：ほぼフラットで、両端だけを小さくします。大音量の音楽の低域が分かります。&lt;br&gt;・&lt;b&gt;Z&lt;/b&gt;：重み付けなし。マイクが拾ったままの音です。&lt;br&gt;&lt;br&gt;&lt;b&gt;ヒント&lt;/b&gt;&lt;br&gt;オクターブバンドで A と Z を切り替えると、その差から低域がどれくらい含まれているかが分かります。C 特性の値が A 特性よりずっと大きいときは、低域が多い状態です。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="736" />
        <source>Time shown</source>
        <translation>表示する時間</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="737" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;How far back the &lt;b&gt;level over time&lt;/b&gt; graph reaches: the last 1, 5 or 15 minutes, or the last hour. The right edge is now; the graph moves to the left as time passes.&lt;br&gt;&lt;br&gt;&lt;b&gt;Which one?&lt;/b&gt;&lt;br&gt;• &lt;b&gt;1 min&lt;/b&gt;: to see single events (a song's loud part, a door, a shout).&lt;br&gt;• &lt;b&gt;5 min / 15 min&lt;/b&gt;: to follow a speech or a set of songs.&lt;br&gt;• &lt;b&gt;1 h&lt;/b&gt;: to see the course of a whole event or of background noise.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;The levels of the last hour are always kept; changing the time does not lose anything. One point is drawn every 0.1 s.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;&lt;b&gt;レベルの変化&lt;/b&gt;のグラフが、どこまでさかのぼって表示するかです。直近 1 分・5 分・15 分・1 時間から選びます。右の端が今で、時間がたつとグラフは左へ流れます。&lt;br&gt;&lt;br&gt;&lt;b&gt;どれを使う？&lt;/b&gt;&lt;br&gt;・&lt;b&gt;1 分&lt;/b&gt;：一つひとつの出来事（曲の大きな部分、ドア、叫び声）を見る。&lt;br&gt;・&lt;b&gt;5 分・15 分&lt;/b&gt;：講演や何曲かの流れを追う。&lt;br&gt;・&lt;b&gt;1 時間&lt;/b&gt;：イベント全体や暗騒音の推移を見る。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;直近 1 時間のレベルはいつも残しているので、時間を切り替えても消えません。0.1 秒ごとに 1 点を描きます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="746" />
        <location filename="../src/app/HelpTexts.cpp" line="2208" />
        <source>Bands</source>
        <translation>帯域</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="757" />
        <source>How to read the level over time</source>
        <translation>レベルの変化の見方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="758" />
        <source>&lt;b&gt;What it shows&lt;/b&gt;&lt;br&gt;The Fast level of each measurement mic (one line per input, in the colour of its card) over the chosen time. Left = earlier, right edge = now. Up = louder.&lt;br&gt;&lt;br&gt;&lt;b&gt;How to read it&lt;/b&gt;&lt;br&gt;• A steady line: steady sound (air conditioning, pink noise).&lt;br&gt;• Short spikes: single loud sounds (a clap, a door, a drum hit).&lt;br&gt;• Steps: something was switched on or off, or the level was changed.&lt;br&gt;• Two lines far apart: the places of the microphones are louder or quieter than each other.&lt;br&gt;&lt;br&gt;&lt;b&gt;Units&lt;/b&gt;&lt;br&gt;dB SPL when every measurement mic is calibrated, otherwise dBFS. The weighting is shown in the title (L&lt;sub&gt;AF&lt;/sub&gt; = A-weighted, Fast).</source>
        <translation>&lt;b&gt;表しているもの&lt;/b&gt;&lt;br&gt;測定マイクごとの Fast のレベルを、選んだ時間について表示します（入力ごとに 1 本の線、色は入力カードの色）。左が前、右の端が今、上ほど高いレベルです。&lt;br&gt;&lt;br&gt;&lt;b&gt;見方&lt;/b&gt;&lt;br&gt;・フラットな線：一定の音（空調、ピンクノイズ）。&lt;br&gt;・短いピーク：1 回の大きな音（拍手、ドア、ドラム）。&lt;br&gt;・段差：何かのスイッチを入れた・切った、またはレベルを変えた。&lt;br&gt;・2 本の線が離れている：マイクを置いた場所によってレベルが違う。&lt;br&gt;&lt;br&gt;&lt;b&gt;単位&lt;/b&gt;&lt;br&gt;すべての測定マイクを校正したときは dB SPL、そうでないときは dBFS です。重み付けは見出しに書いてあります（L&lt;sub&gt;AF&lt;/sub&gt; ＝ A 特性・Fast）。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="768" />
        <source>How to read the octave bands</source>
        <translation>オクターブバンドの見方</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="472" />
        <source>Specifications: when there is no graph</source>
        <translation>仕様：グラフがないとき</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="405" />
        <source>&lt;b&gt;Pink noise: the everyday signal&lt;/b&gt;&lt;br&gt;Sounds like a soft, even "shhh" (like a waterfall). It has the same energy in every octave, so in a 1/3-octave spectrum through a flat system it shows as bars of equal height. Its spread of energy is close to music, so it is the standard signal for loudspeakers and rooms.&lt;br&gt;• &lt;b&gt;Spectrum check of a system and a room&lt;/b&gt;: 1. Choose pink noise and the output to the mixer. 2. Press &lt;b&gt;▶ Generate&lt;/b&gt; and raise the level to about 75–85 dB SPL at the listening place. 3. In &lt;b&gt;Spectrum&lt;/b&gt;, use 1/3 octave and Normal or Slow averaging. 4. Bars that stand out are frequencies the system or room makes too loud; dips are missing frequencies. Move the mic to a few seats to see what is the room and what is the loudspeaker.&lt;br&gt;• &lt;b&gt;Transfer function&lt;/b&gt;: send pink noise to the system and wire the same output back to the &lt;b&gt;Reference signal&lt;/b&gt; input. The result does not depend on the shape of the noise, but pink noise gives good coherence at all frequencies.&lt;br&gt;• &lt;b&gt;Setting levels&lt;/b&gt;: play pink noise through each loudspeaker in turn and set the amplifier or processor so that each gives the same level at the listening place.&lt;br&gt;• &lt;b&gt;SPL calibration with a sound level meter&lt;/b&gt;: 1. Put the sound level meter and the measurement mic side by side, as close as possible. 2. Play pink noise at a steady, moderate level (e.g. 80–90 dB). 3. Open &lt;b&gt;Settings → SPL calibration&lt;/b&gt;, choose the &lt;b&gt;Sound level meter&lt;/b&gt; way, enter the value the meter shows with the same weighting, and press &lt;b&gt;Match the meter&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;White noise: for equipment&lt;/b&gt;&lt;br&gt;Sounds like a bright, sharp "ssss" (like radio static). It has the same energy at every frequency, so each octave upward contains twice as much energy as the one below. That is why it sounds bright and why its bars in a 1/3-octave spectrum rise by 3 dB per octave towards the treble. This is normal, not a fault.&lt;br&gt;• Use it to test electronic equipment (mixers, processors, cables) on its own, without loudspeakers, e.g. with the transfer function or an FFT view.&lt;br&gt;• Avoid it through loudspeakers at high level: much of its energy goes to the tweeters.&lt;br&gt;&lt;br&gt;&lt;b&gt;Sine wave: one frequency&lt;/b&gt;&lt;br&gt;A single pure tone, like a tuning fork. In the spectrum it is one sharp peak. Set its pitch in &lt;b&gt;Frequency&lt;/b&gt;.&lt;br&gt;• &lt;b&gt;Checking one frequency&lt;/b&gt;: e.g. what level arrives at 63 Hz in the back row.&lt;br&gt;• &lt;b&gt;Finding rattles and buzzes&lt;/b&gt;: 1. Start at about 30 Hz at a low level. 2. Raise the frequency slowly with the mouse wheel. 3. When something buzzes, stop there and walk around to find it: panels, lights, ceiling tiles, loose screws.&lt;br&gt;• &lt;b&gt;Checking each driver or band&lt;/b&gt;: play a low, a middle and a high tone (e.g. 100 Hz, 1 kHz, 8 kHz) and listen to each loudspeaker: woofer, midrange and tweeter must each sound clean.&lt;br&gt;• &lt;b&gt;Level and gain checks with 1 kHz&lt;/b&gt;: play 1 kHz and follow it through the chain; at each stage the meters should show the expected level, e.g. to set equal gain on all channels.&lt;br&gt;&lt;br&gt;&lt;b&gt;Safety&lt;/b&gt;&lt;br&gt;• Always start with the system turned down and raise slowly.&lt;br&gt;• Keep sine waves low above 2 kHz and very low below 40 Hz; a continuous loud tone can destroy a tweeter.&lt;br&gt;• Use hearing protection near loud loudspeakers.</source>
        <translation>&lt;b&gt;ピンクノイズ：いつも使う信号&lt;/b&gt;&lt;br&gt;「シャー」というやわらかく均一な音です（滝の音に近い）。どのオクターブにも同じエネルギーがあるので、特性がフラットなシステムなら、1/3 オクターブのスペクトラムで同じ高さの棒になります。エネルギーの分布が音楽に近く、スピーカーと空間の測定の標準です。&lt;br&gt;・&lt;b&gt;システムと空間のスペクトラムを見る&lt;/b&gt;：1. ピンクノイズとミキサーへの出力を選びます。2. &lt;b&gt;▶ 出力&lt;/b&gt;を押し、聴く位置で約 75〜85 dB SPL になるまで上げます。3. &lt;b&gt;スペクトラム&lt;/b&gt;で 1/3 オクターブ、アベレージは「標準」か「遅い」にします。4. 飛び出した棒はシステムや空間で持ち上がっている周波数、へこみは不足している周波数です。いくつかの座席にマイクを動かすと、空間の影響とスピーカーの影響を見分けられます。&lt;br&gt;・&lt;b&gt;トランスファー（周波数特性）&lt;/b&gt;：ピンクノイズをシステムに送り、同じ出力を&lt;b&gt;リファレンス&lt;/b&gt;の入力に戻します。結果はノイズの形に左右されませんが、ピンクノイズはすべての周波数でよいコヒーレンスが得られます。&lt;br&gt;・&lt;b&gt;レベル合わせ&lt;/b&gt;：スピーカーを 1 台ずつピンクノイズで鳴らし、聴く位置で同じレベルになるよう、アンプやプロセッサーを合わせます。&lt;br&gt;・&lt;b&gt;騒音計を使った音圧基準の校正&lt;/b&gt;：1. 騒音計と測定マイクを、できるだけ近くに並べます。2. ピンクノイズを一定の中程度のレベル（例：80〜90 dB）で流します。3. &lt;b&gt;設定 → 音圧基準の校正&lt;/b&gt;を開いて&lt;b&gt;騒音計&lt;/b&gt;の方法を選び、騒音計の値を同じ重み付けで入れて、&lt;b&gt;騒音計に合わせる&lt;/b&gt;を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;ホワイトノイズ：機器の試験用&lt;/b&gt;&lt;br&gt;「シャー」より明るく鋭い「サー」という音です（ラジオの雑音に近い）。どの周波数にも同じエネルギーがあるので、1 オクターブ上がるごとにエネルギーが 2 倍になります。そのため明るく聞こえ、1/3 オクターブのスペクトラムでは、高い方へ 1 オクターブにつき 3 dB ずつ上がって見えます。故障ではなく、これが正しい形です。&lt;br&gt;・スピーカーを通さずに、電子機器（ミキサー、プロセッサー、ケーブル）だけを試すときに使います（トランスファーや FFT 表示など）。&lt;br&gt;・スピーカーで大きな音にするのは避けます。エネルギーの多くがツイーターに行きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;サイン波：1 つの周波数&lt;/b&gt;&lt;br&gt;音叉のような、1 つだけの純音です。スペクトラムでは細い 1 本の山になります。高さは&lt;b&gt;周波数&lt;/b&gt;で決めます。&lt;br&gt;・&lt;b&gt;1 つの周波数を確かめる&lt;/b&gt;：例：後ろの席に 63 Hz がどれくらい届いているか。&lt;br&gt;・&lt;b&gt;ビビり音を探す&lt;/b&gt;：1. 約 30 Hz・小さなレベルから始めます。2. マウスホイールで周波数をゆっくり上げます。3. 何かがビビったらそこで止め、歩いて探します（板、照明、天井の板、ゆるんだねじ）。&lt;br&gt;・&lt;b&gt;ユニット・帯域ごとの確認&lt;/b&gt;：低域・中域・高域（例：100 Hz・1 kHz・8 kHz）を出し、スピーカーごとに聞きます。ウーファー・ミッドレンジ・ツイーターが、それぞれきれいに鳴ればよいです。&lt;br&gt;・&lt;b&gt;1 kHz でのレベル・ゲインの確認&lt;/b&gt;：1 kHz を流して経路を順にたどり、各段のメーターが予定どおりのレベルか確かめます（例：全チャンネルのゲインをそろえる）。&lt;br&gt;&lt;br&gt;&lt;b&gt;安全のために&lt;/b&gt;&lt;br&gt;・必ずシステムのレベルを下げた状態から始め、少しずつ上げます。&lt;br&gt;・サイン波は 2 kHz より上では小さめに、40 Hz より下ではさらに小さくします。大きな純音を出し続けると、ツイーターが壊れることがあります。&lt;br&gt;・大音量のスピーカーのそばでは耳栓を使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="473" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;If the maker gives no calibration file and no response graph, the data sheet still has a few numbers. From them AudioProbe makes a rough response, good enough to use the microphone for measurements (as a guide).&lt;br&gt;&lt;br&gt;&lt;b&gt;What to enter (from the data sheet)&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Type&lt;/b&gt; and &lt;b&gt;polar pattern&lt;/b&gt;: for your record; they also remind you how exact the result can be.&lt;br&gt;• &lt;b&gt;Frequency range&lt;/b&gt;: e.g. "50 – 15,000 Hz" → 50 and 15000.&lt;br&gt;• &lt;b&gt;Tolerance&lt;/b&gt;: e.g. "±3 dB" → 3. Leave empty if not given (3 dB is assumed).&lt;br&gt;• &lt;b&gt;Sensitivity&lt;/b&gt;: e.g. "-56.0 dBV/Pa (1.6 mV)" → -56.0 dBV/Pa, or 1.6 mV/Pa.&lt;br&gt;• &lt;b&gt;Rise in the highs&lt;/b&gt;: only if the data sheet mentions one (e.g. "+4 dB at 5 kHz").&lt;br&gt;&lt;br&gt;&lt;b&gt;What is made&lt;/b&gt;&lt;br&gt;Flat inside the range, falling off outside it like a gentle filter (the response is down by the tolerance at the ends of the range). Press &lt;b&gt;Make the response from these specifications&lt;/b&gt;, then check and adjust it with &lt;b&gt;Trace the data sheet graph / edit&lt;/b&gt; if you like.&lt;br&gt;&lt;br&gt;&lt;b&gt;Limits&lt;/b&gt;&lt;br&gt;This is only a rough guide: the real response has bumps the numbers do not show. Microphones for voice (dynamic, cardioid) also change with distance and angle. For exact work use a calibration file or a comparison with a calibrated microphone.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;メーカーの校正ファイルも周波数特性のグラフもないときでも、データシート（仕様書）にはいくつかの数値が書いてあります。その数値から大まかな周波数特性を作り、マイクを測定に（目安として）使えるようにします。&lt;br&gt;&lt;br&gt;&lt;b&gt;入れるもの（データシートから）&lt;/b&gt;&lt;br&gt;・&lt;b&gt;種類&lt;/b&gt;と&lt;b&gt;指向性&lt;/b&gt;：記録用です。結果がどのくらい正確かの目安にもなります。&lt;br&gt;・&lt;b&gt;周波数特性&lt;/b&gt;：例「50～15,000 Hz」→ 50 と 15000。&lt;br&gt;・&lt;b&gt;許容差&lt;/b&gt;：例「±3 dB」→ 3。書いていなければ空のままにします（3 dB とみなします）。&lt;br&gt;・&lt;b&gt;感度&lt;/b&gt;：例「-56.0 dBV/Pa（1.6 mV）」→ -56.0 dBV/Pa、または 1.6 mV/Pa。&lt;br&gt;・&lt;b&gt;高域の持ち上がり&lt;/b&gt;：データシートに書いてあるときだけ入れます（例「5 kHz で +4 dB」）。&lt;br&gt;&lt;br&gt;&lt;b&gt;作られる特性&lt;/b&gt;&lt;br&gt;範囲の中はフラット、範囲の外はゆるやかに下がる形です（範囲の端で、許容差の分だけ下がります）。&lt;b&gt;この仕様から特性を作る&lt;/b&gt;を押し、必要なら&lt;b&gt;データシートのグラフをなぞる・手動で修正&lt;/b&gt;で確かめて直します。&lt;br&gt;&lt;br&gt;&lt;b&gt;限界&lt;/b&gt;&lt;br&gt;あくまで大まかな目安です。実際の特性には、数値に表れない山や谷があります。ボーカル用（ダイナミック・単一指向）のマイクは、距離や角度でも特性が変わります。正確に測りたいときは、校正ファイルか、校正済みのマイクとの比較校正を使います。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="490" />
        <source>Frequency response of the microphone</source>
        <translation>マイクの周波数特性</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="491" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The graph shows how the microphone hears each frequency, compared with a perfect microphone (0 dB). +2 dB at 8 kHz means it hears 8 kHz 2 dB too loud. AudioProbe subtracts this from every measurement with this microphone, in the spectrum and in the transfer function.&lt;br&gt;&lt;br&gt;&lt;b&gt;Three ways to get it&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;Read calibration file&lt;/b&gt;: the file from the maker (text with frequency and dB on each line; .txt, .cal, .frd, .csv). The most exact. Some makers give two files: &lt;b&gt;0°&lt;/b&gt; (microphone pointing at the loudspeaker) and &lt;b&gt;90°&lt;/b&gt; (pointing up, for diffuse sound); use the one that matches how you point the microphone.&lt;br&gt;2. &lt;b&gt;Trace the data sheet graph&lt;/b&gt;: open a picture of the response graph (a screenshot of the data sheet is enough), line it up, and trace it (automatically, then by hand). A guide.&lt;br&gt;3. &lt;b&gt;From the specifications&lt;/b&gt;: when there is no graph. Rough.&lt;br&gt;&lt;br&gt;&lt;b&gt;Check it&lt;/b&gt;&lt;br&gt;• The curve should be flat in the middle and fall at the ends. A curve that is upside down means the file holds corrections instead of the response: tick "reverse the sign" when reading it.&lt;br&gt;• To see the correction at work: connect an output to the input directly (loopback), choose this microphone for the input, and measure a transfer function with pink noise: the curve appears, upside down.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;グラフは、理想のマイク（0 dB）と比べて、このマイクの周波数ごとの感度の差を表します。8 kHz で +2 dB なら、8 kHz の感度が 2 dB 高いという意味です。AudioProbe は、このマイクでの測定すべて（スペクトラム・トランスファー（周波数特性））から、この値を差し引きます。&lt;br&gt;&lt;br&gt;&lt;b&gt;作り方は 3 つ&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;校正ファイルを読み込む&lt;/b&gt;：メーカーのファイル（1 行に周波数と dB が並んだテキスト。.txt・.cal・.frd・.csv）。いちばん正確です。メーカーによっては &lt;b&gt;0°&lt;/b&gt;（マイクをスピーカーに向ける）と &lt;b&gt;90°&lt;/b&gt;（上に向ける。響きの多い場所用）の 2 つがあります。マイクの向け方に合うほうを使います。&lt;br&gt;2. &lt;b&gt;データシートのグラフをなぞる&lt;/b&gt;：周波数特性のグラフの画像（データシートのスクリーンショットで十分です）を開き、位置を合わせてなぞります（自動のあと、手で直す）。目安です。&lt;br&gt;3. &lt;b&gt;仕様から作る&lt;/b&gt;：グラフがないとき。大まかです。&lt;br&gt;&lt;br&gt;&lt;b&gt;確かめ方&lt;/b&gt;&lt;br&gt;・曲線は、中ほどがフラットで両端が下がる形が一般的です。上下が逆に見えるときは、ファイルに特性ではなく補正値が書かれています。読み込むときに「符号を反転」にチェックします。&lt;br&gt;・補正が効いているかを見るには：出力を入力に直接つなぎ（ループバック）、その入力にこのマイクを選んで、ピンクノイズでトランスファーを測ります。補正の曲線が上下逆さまに表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="508" />
        <source>How the response was made</source>
        <translation>特性の作り方（校正のしかた）</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="509" />
        <source>&lt;b&gt;Why it matters&lt;/b&gt;&lt;br&gt;It tells how far you can trust measurements with this microphone. It is shown on the input card and saved with every result.&lt;br&gt;&lt;br&gt;&lt;b&gt;From most to least exact&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Maker calibration&lt;/b&gt;: measured by the maker for this very microphone.&lt;br&gt;• &lt;b&gt;Comparison calibration&lt;/b&gt;: measured against a calibrated microphone at the same place.&lt;br&gt;• &lt;b&gt;Relative calibration&lt;/b&gt;: matched to another of your microphones (they agree with each other, not necessarily with the truth).&lt;br&gt;• &lt;b&gt;Traced from the data sheet&lt;/b&gt;: the typical response of the model; each microphone differs a little. A guide.&lt;br&gt;• &lt;b&gt;Typical response&lt;/b&gt;: a typical curve for the model. A guide.&lt;br&gt;• &lt;b&gt;From the specifications&lt;/b&gt;: only the range is known. Rough.&lt;br&gt;• &lt;b&gt;No correction&lt;/b&gt;: the microphone's own colour stays in the measurement.&lt;br&gt;&lt;br&gt;&lt;b&gt;Date&lt;/b&gt;&lt;br&gt;Microphones change slowly with age, knocks and humidity. Calibrate again from time to time (often once a year).</source>
        <translation>&lt;b&gt;なぜ大切？&lt;/b&gt;&lt;br&gt;このマイクで測った結果を、どこまで信頼できるかが分かります。入力カードに表示され、測定結果と一緒に保存されます。&lt;br&gt;&lt;br&gt;&lt;b&gt;正確な順に&lt;/b&gt;&lt;br&gt;・&lt;b&gt;メーカー校正&lt;/b&gt;：メーカーが、このマイク 1 本を測ったもの。&lt;br&gt;・&lt;b&gt;比較校正&lt;/b&gt;：校正済みのマイクと同じ場所で測って比べたもの。&lt;br&gt;・&lt;b&gt;相対校正&lt;/b&gt;：手持ちのほかのマイクにそろえたもの（マイクどうしはそろいますが、正しい値とは限りません）。&lt;br&gt;・&lt;b&gt;データシートのグラフから&lt;/b&gt;：型番の代表的な特性です。1 本ずつ少しずつ違います。目安です。&lt;br&gt;・&lt;b&gt;代表的な特性&lt;/b&gt;：型番ごとの代表的な曲線。目安です。&lt;br&gt;・&lt;b&gt;仕様の数値から&lt;/b&gt;：分かっているのは範囲だけです。大まかです。&lt;br&gt;・&lt;b&gt;補正なし&lt;/b&gt;：マイク固有の特性がそのまま測定に入ります。&lt;br&gt;&lt;br&gt;&lt;b&gt;日付&lt;/b&gt;&lt;br&gt;マイクは、年月・衝撃・湿気で少しずつ変わります。ときどき（目安は年に 1 回）校正し直します。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="522" />
        <source>Lining up the graph</source>
        <translation>グラフの位置を合わせる</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="523" />
        <source>&lt;b&gt;Why?&lt;/b&gt;&lt;br&gt;A data sheet graph has its own size, margins and scale. To read it, AudioProbe needs to know where two known points of its grid are. Then it moves and stretches the picture so that its grid lies exactly on the editor's grid.&lt;br&gt;&lt;br&gt;&lt;b&gt;How&lt;/b&gt;&lt;br&gt;1. Find the lowest-left and the highest-right corners of the graph's grid (where frequency and dB lines cross and the values are printed).&lt;br&gt;2. Drag the pink marker &lt;b&gt;A&lt;/b&gt; onto the lower left corner and the teal marker &lt;b&gt;B&lt;/b&gt; onto the upper right corner. A magnifier appears while you drag.&lt;br&gt;3. Enter the values printed there, e.g. A = 20 Hz, -20 dB and B = 20 kHz, +20 dB.&lt;br&gt;4. Go to step 2 and check that the picture's lines lie on the editor's lines.&lt;br&gt;&lt;br&gt;&lt;b&gt;Tips&lt;/b&gt;&lt;br&gt;• Turn the wheel to zoom in on a corner, hold the right button to move the picture.&lt;br&gt;• Any two crossing points work, as long as they are far apart (e.g. 50 Hz, -10 dB and 10 kHz, +10 dB).&lt;br&gt;• If the frequency axis is not logarithmic (equal steps for 20, 200, 2000), the picture cannot be lined up exactly.</source>
        <translation>&lt;b&gt;なぜ？&lt;/b&gt;&lt;br&gt;データシートのグラフは、大きさ・余白・目盛りの幅がそれぞれ違います。AudioProbe が読み取るには、グラフの目盛りのうち分かっている点を 2 つ教える必要があります。そうすると、画像を動かして伸び縮みさせ、データシートの目盛りをエディターの目盛りにぴったり重ねます。&lt;br&gt;&lt;br&gt;&lt;b&gt;やり方&lt;/b&gt;&lt;br&gt;1. グラフの目盛りの左下の角と右上の角（周波数と dB の線が交わり、値が書いてある所）を見つけます。&lt;br&gt;2. ピンクのマーカー &lt;b&gt;A&lt;/b&gt; を左下の角へ、ティールのマーカー &lt;b&gt;B&lt;/b&gt; を右上の角へドラッグします。ドラッグ中は拡大鏡が出ます。&lt;br&gt;3. そこに書いてある値を入れます。例：A ＝ 20 Hz・-20 dB、B ＝ 20 kHz・+20 dB。&lt;br&gt;4. 「2 なぞる」に進み、データシートの線とエディターの線が重なっているか確かめます。&lt;br&gt;&lt;br&gt;&lt;b&gt;コツ&lt;/b&gt;&lt;br&gt;・マウスホイールで角を拡大し、右ボタンを押したまま動かすと画像を移動できます。&lt;br&gt;・離れた 2 点なら、どの交点でもかまいません（例：50 Hz・-10 dB と 10 kHz・+10 dB）。&lt;br&gt;・周波数の目盛りが対数でない（20・200・2000 が同じ間隔でない）グラフは、正確に合わせられません。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="537" />
        <source>Tracing the response</source>
        <translation>特性をなぞる</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="538" />
        <source>&lt;b&gt;How&lt;/b&gt;&lt;br&gt;1. Press &lt;b&gt;Trace automatically&lt;/b&gt;: AudioProbe looks for the response line in the picture and sets every point to it.&lt;br&gt;2. Correct by hand: press the mouse button and drag along the curve. Every point you pass over follows the pointer, so a whole stretch can be drawn in one stroke.&lt;br&gt;3. Points outside the printed curve (e.g. below 50 Hz when the graph starts there) keep the nearest value; correct them if you know better.&lt;br&gt;4. Press &lt;b&gt;Use this response&lt;/b&gt;.&lt;br&gt;&lt;br&gt;&lt;b&gt;Settings&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Points&lt;/b&gt;: 1/6 octave is enough for most data sheets; 1/12 for curves with narrow dips.&lt;br&gt;• &lt;b&gt;Range&lt;/b&gt;: the dB scale of the editor; ±20 dB suits most graphs.&lt;br&gt;• &lt;b&gt;Picture&lt;/b&gt;: how strongly the picture shows.&lt;br&gt;• &lt;b&gt;Hide faint marks&lt;/b&gt;: hides grid lines and text so that the thick response line stands out.&lt;br&gt;• &lt;b&gt;Set 1 kHz to 0 dB&lt;/b&gt;: many graphs are drawn relative to 1 kHz; this moves the curve so.&lt;br&gt;&lt;br&gt;&lt;b&gt;Good to know&lt;/b&gt;&lt;br&gt;Automatic tracing follows the thickest dark (or coloured) line. When the graph has several curves (e.g. near and far), check that it took the right one.</source>
        <translation>&lt;b&gt;やり方&lt;/b&gt;&lt;br&gt;1. &lt;b&gt;自動でなぞる&lt;/b&gt;を押します。画像の中から特性の線を探し、すべての点をその線に合わせます。&lt;br&gt;2. 手で直します。マウスのボタンを押したまま、曲線に沿って動かします。なぞった所の点がすべてマウスの位置に移動するので、一度のドラッグで広い範囲を描けます。&lt;br&gt;3. データシートの曲線がない所（例：グラフが 50 Hz から始まるときの 50 Hz より下）は、いちばん近い値のままです。分かる場合は直します。&lt;br&gt;4. &lt;b&gt;この特性を使う&lt;/b&gt;を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;設定&lt;/b&gt;&lt;br&gt;・&lt;b&gt;点の数&lt;/b&gt;：たいていのデータシートは 1/6 オクターブで十分です。細い谷がある曲線は 1/12 にします。&lt;br&gt;・&lt;b&gt;範囲&lt;/b&gt;：エディターの dB の目盛りです。多くのグラフは ±20 dB で合います。&lt;br&gt;・&lt;b&gt;画像&lt;/b&gt;：画像の濃さです。&lt;br&gt;・&lt;b&gt;薄い線を消す&lt;/b&gt;：目盛りの線や文字を消し、太い特性の線を目立たせます。&lt;br&gt;・&lt;b&gt;1 kHz を 0 dB に&lt;/b&gt;：多くのグラフは 1 kHz を基準に描かれています。曲線をそのように動かします。&lt;br&gt;&lt;br&gt;&lt;b&gt;知っておくこと&lt;/b&gt;&lt;br&gt;自動でなぞる機能は、いちばん太い黒（または色の付いた）線を追います。グラフに曲線が何本かある（近距離・遠距離など）ときは、正しい線を取ったか確かめます。</translation>
    </message>
    <message>
        <location filename="../src/app/HelpTexts.cpp" line="554" />
        <source>&lt;b&gt;What is it?&lt;/b&gt;&lt;br&gt;The interface measures voltage, in dBFS (0 dBFS = the loudest it can take). To show sound pressure in &lt;b&gt;dB SPL&lt;/b&gt;, AudioProbe must know which SPL 0 dBFS stands for on this input. That number depends on the microphone's sensitivity &lt;i&gt;and&lt;/i&gt; the input gain, so it is found for each input.&lt;br&gt;&lt;br&gt;&lt;b&gt;Three ways&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Sound calibrator&lt;/b&gt; (most exact): a small device that fits over the microphone and makes a known sound (94 dB or 114 dB at 1 kHz). Put it on, wait until the level is steady, choose its level, press Calibrate.&lt;br&gt;• &lt;b&gt;From the sensitivity&lt;/b&gt; (guide): enter the microphone's sensitivity (data sheet), the interface's input level at 0 dBFS (its manual, e.g. "max input +4 dBu") and the gain set on the knob. Knob scales are rough, so the result may be a few dB off.&lt;br&gt;• &lt;b&gt;Sound level meter&lt;/b&gt; (guide): play steady pink noise, hold the meter next to the microphone, enter what the meter shows with the same weighting, press Match.&lt;br&gt;&lt;br&gt;&lt;b&gt;Important&lt;/b&gt;&lt;br&gt;• &lt;b&gt;Do not touch the input gain&lt;/b&gt; after calibrating; if you do, calibrate again.&lt;br&gt;• Microphones that need &lt;b&gt;phantom power (48 V)&lt;/b&gt; must have it on before calibrating.&lt;br&gt;• The spectrum shows dB SPL only when every measurement mic is calibrated; otherwise it stays in dBFS.&lt;br&gt;• For legal or standard measurements (noise limits), use a calibrator.</source>
        <translation>&lt;b&gt;これは何？&lt;/b&gt;&lt;br&gt;オーディオインターフェースが測るのは電圧で、単位は dBFS（0 dBFS ＝ 扱える最大の値）です。音圧を &lt;b&gt;dB SPL&lt;/b&gt; で表示するには、この入力の 0 dBFS が何 dB SPL にあたるかを AudioProbe が知る必要があります。この値はマイクの感度と入力ゲインの両方で決まるので、入力ごとに求めます。&lt;br&gt;&lt;br&gt;&lt;b&gt;方法は 3 つ&lt;/b&gt;&lt;br&gt;・&lt;b&gt;音響校正器&lt;/b&gt;（いちばん正確）：マイクにかぶせて、決まった音圧レベルの音（1 kHz で 94 dB や 114 dB）を出す小さな機器です。取り付けてレベルが落ち着くのを待ち、校正器の音圧レベルを選んで［このレベルに校正］を押します。&lt;br&gt;・&lt;b&gt;感度から計算&lt;/b&gt;（目安）：マイクの感度（データシート）、インターフェースの 0 dBFS の入力レベル（説明書。例「最大入力 +4 dBu」）、つまみで決めたゲインを入れます。つまみの目盛りは大まかなので、数 dB ずれることがあります。&lt;br&gt;・&lt;b&gt;騒音計&lt;/b&gt;（目安）：ピンクノイズなど一定の音を流し、騒音計をマイクのすぐ横に置きます。騒音計の値を同じ重み付けで入れ、［騒音計に合わせる］を押します。&lt;br&gt;&lt;br&gt;&lt;b&gt;大切なこと&lt;/b&gt;&lt;br&gt;・校正したあとは&lt;b&gt;入力ゲインを変えない&lt;/b&gt;でください。変えたら校正し直します。&lt;br&gt;・&lt;b&gt;ファンタム電源（48 V）&lt;/b&gt;が必要なマイクは、電源を入れてから校正します。&lt;br&gt;・スペクトラムが dB SPL で表示されるのは、すべての測定マイクを校正したときだけです。そうでないときは dBFS のままです。&lt;br&gt;・法律や規格に関わる測定（騒音の基準など）では、音響校正器を使います。</translation>
    </message>
</context>
<context>
    <name>ap::app::ImpulsePanel</name>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="543" />
        <source>The measurement was stopped.</source>
        <translation>測定を止めました。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="645" />
        <source>The output is busy. Try again in a moment.</source>
        <translation>出力が使用中です。少し待ってから、もう一度押してください。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="691" />
        <source>Sweep %1 s</source>
        <translation>スイープ %1 秒</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="710" />
        <source>The input was overloaded during the sweep: turn the generator or the input gain down and measure again.</source>
        <translation>スイープ中に入力がクリップしました。出力レベルか入力ゲインを下げて、測定し直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="712" />
        <source>No signal on the reference input: check its connection. The result may be wrong.</source>
        <translation>リファレンスの入力に信号がありません。接続を確認してください。結果が正しくない可能性があります。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="730" />
        <location filename="../src/app/ImpulsePanel.cpp" line="748" />
        <source>Calculating…</source>
        <translation>計算しています…</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="839" />
        <location filename="../src/app/ImpulsePanel.cpp" line="853" />
        <location filename="../src/app/ImpulsePanel.cpp" line="898" />
        <source>All frequencies</source>
        <translation>すべての周波数</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="850" />
        <location filename="../src/app/ImpulsePanel.cpp" line="853" />
        <source>All</source>
        <translation>全体</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="857" />
        <location filename="../src/app/ImpulsePanel.cpp" line="913" />
        <source>EDT (s)</source>
        <translation>EDT（秒）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="857" />
        <location filename="../src/app/ImpulsePanel.cpp" line="913" />
        <source>T20 (s)</source>
        <translation>T20（秒）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="857" />
        <location filename="../src/app/ImpulsePanel.cpp" line="913" />
        <source>T30 (s)</source>
        <translation>T30（秒）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="857" />
        <location filename="../src/app/ImpulsePanel.cpp" line="913" />
        <source>C50 (dB)</source>
        <translation>C50（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="857" />
        <location filename="../src/app/ImpulsePanel.cpp" line="913" />
        <source>C80 (dB)</source>
        <translation>C80（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="858" />
        <location filename="../src/app/ImpulsePanel.cpp" line="914" />
        <source>D50 (%)</source>
        <translation>D50（%）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="858" />
        <location filename="../src/app/ImpulsePanel.cpp" line="914" />
        <source>Dynamic range (dB)</source>
        <translation>ダイナミックレンジ（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1042" />
        <source>Waterfall (dB)</source>
        <translation>ウォーターフォール（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1055" />
        <source>Waterfall (dB, slices of %1 ms)</source>
        <translation>ウォーターフォール（dB、スライス幅 %1 ms）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="361" />
        <location filename="../src/app/ImpulsePanel.cpp" line="1061" />
        <source>Impulse response</source>
        <translation>インパルス応答</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1061" />
        <source>Decay (dB)</source>
        <translation>減衰（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="974" />
        <location filename="../src/app/ImpulsePanel.cpp" line="1074" />
        <source>all frequencies</source>
        <translation>すべての周波数</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1091" />
        <source>Impulse response (%1)</source>
        <translation>インパルス応答（%1）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1104" />
        <source>Energy</source>
        <translation>エネルギー</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1109" />
        <source>Decay curve</source>
        <translation>減衰曲線</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1110" />
        <source>Decay (dB, %1)</source>
        <translation>減衰（dB、%1）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1116" />
        <source>Background noise</source>
        <translation>暗騒音</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="479" />
        <location filename="../src/app/ImpulsePanel.cpp" line="493" />
        <source>Your own bands</source>
        <translation>任意の帯域</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="480" />
        <source>Bands as lowest–highest frequency in Hz, separated by commas.
Example: 100-400, 400-1.6k, 1.6k-6.4k</source>
        <translation>帯域を「下限周波数-上限周波数」（Hz）で書き、カンマで区切ります。
例：100-400, 400-1.6k, 1.6k-6.4k</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="494" />
        <source>Write each band as two frequencies with a hyphen (for example 100-400), the higher one at least 10 % above the lower one, between 10 Hz and 24 kHz.</source>
        <translation>各帯域は、2 つの周波数をハイフンでつないで入力してください（例：100-400）。上限は下限より 10 % 以上高くし、10 Hz〜24 kHz の範囲にします。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="691" />
        <source>Noise %1 s</source>
        <translation>ノイズ %1 秒</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1125" />
        <source>■  Stop the measurement</source>
        <translation>■  測定を中止</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1126" />
        <source>●  Measure with noise</source>
        <translation>●  ノイズで測定</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1127" />
        <source>●  Measure with a sweep</source>
        <translation>●  スイープで測定</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1129" />
        <source>Press ● Measure with noise, or open a WAV file of an impulse response.</source>
        <translation>● ノイズで測定を押すか、インパルス応答の WAV ファイルを開いてください。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1141" />
        <source>Measuring… keep quiet: %1 s</source>
        <translation>測定中… 静かにしてください：あと %1 秒</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1144" />
        <location filename="../src/app/ImpulsePanel.cpp" line="1150" />
        <source>Press ▶ Measure to start.</source>
        <translation>▶ 測定を押すと始められます。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1146" />
        <source>Set an input to "Measurement mic" (I/O setup).</source>
        <translation>I/Oセットアップで、入力を「測定マイク」にしてください。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1148" />
        <source>No output: choose an output device in I/O setup.</source>
        <translation>出力がありません。I/Oセットアップで出力デバイスを選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1171" />
        <source>&lt;b&gt;STI&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;STI&lt;/b&gt; %1</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1171" />
        <source>&lt;b&gt;STIPA&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;STIPA&lt;/b&gt; %1</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1172" />
        <source>&lt;b&gt;D/R&lt;/b&gt; %1 dB</source>
        <translation>&lt;b&gt;D/R&lt;/b&gt; %1 dB</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1174" />
        <source>&lt;b&gt;T30&lt;/b&gt; %1 s</source>
        <translation>&lt;b&gt;T30&lt;/b&gt; %1 秒</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1177" />
        <source>No result yet</source>
        <translation>まだ結果がありません</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1130" />
        <source>Press ● Measure with a sweep, or open a WAV file of an impulse response.</source>
        <translation>● スイープで測定を押すか、インパルス応答の WAV ファイルを開いてください。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="362" />
        <source>Signal: %1 · Length: %2 · Decay time: %3</source>
        <translation>信号：%1 · 長さ：%2 · 減衰待ち時間：%3</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="364" />
        <source>Bands: %1</source>
        <translation>帯域：%1</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="380" />
        <source>%1: overall values</source>
        <translation>%1：全体の値</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="381" />
        <source>Value</source>
        <translation>値</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="382" />
        <source>Source</source>
        <translation>出典</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="383" />
        <source>Sample rate (Hz)</source>
        <translation>サンプリング周波数（Hz）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="384" />
        <source>Length (s)</source>
        <translation>長さ（秒）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="385" />
        <source>STI (reverberation only)</source>
        <translation>STI（残響のみ）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="386" />
        <source>STIPA (reverberation only)</source>
        <translation>STIPA（残響のみ）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="387" />
        <source>Direct-to-reverberant ratio (dB)</source>
        <translation>直接音と残響音の比 D/R（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="398" />
        <source>%1: %2</source>
        <translation>%1：%2</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="404" />
        <source>%1: values per band</source>
        <translation>%1：帯域ごとの値</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="419" />
        <source>%1: modulation transfer index per octave band (STI)</source>
        <translation>%1：オクターブバンドごとの変調伝達指数（STI）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="420" />
        <source>MTI</source>
        <translation>MTI</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="442" />
        <source>All mics: decay curves</source>
        <translation>すべてのマイク：減衰曲線</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="444" />
        <source>All mics compared (all frequencies)</source>
        <translation>すべてのマイクの比較（全周波数）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="465" />
        <source>Values in parentheses: not reliable (too little decay above the background noise, or a decay that is not straight). Dynamic range: decay above the background noise. STI and STIPA from the impulse response: reverberation only, without background noise and level.</source>
        <translation>かっこ内の値は信頼性が低い値です（暗騒音に対する減衰量が足りない、または減衰が直線的でない）。ダイナミックレンジ：暗騒音より上にある減衰の幅。インパルス応答から求めた STI・STIPA は残響の影響だけを含み、暗騒音と音圧レベルの影響は含みません。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="552" />
        <source>A measurement is still running.</source>
        <translation>まだ測定中です。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="560" />
        <source>The measurement could not start.</source>
        <translation>測定を始められませんでした。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="568" />
        <source>There is no result.</source>
        <translation>結果がありません。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="771" />
        <source>All mics (overlaid)</source>
        <translation>すべてのマイク（重ねて表示）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="814" />
        <source>After a measurement, what its values say about the measurement and the space appears here.</source>
        <translation>測定すると、その値から分かる測定と空間の状態が、ここに表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="889" />
        <location filename="../src/app/ImpulsePanel.cpp" line="1251" />
        <source>Values per mic</source>
        <translation>マイクごとの値</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="912" />
        <source>Average</source>
        <translation>平均</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1011" />
        <source>Impulse response, all mics (%1)</source>
        <translation>インパルス応答・すべてのマイク（%1）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1012" />
        <location filename="../src/app/ImpulsePanel.cpp" line="1092" />
        <source>Vertical: amplitude (peak = 1) · Horizontal: time from the arrival of the direct sound</source>
        <translation>縦：振幅（最大 = 1） ・ 横：直接音が届いてからの時間</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1016" />
        <source>Decay curves, all mics (dB, %1)</source>
        <translation>減衰曲線・すべてのマイク（dB、%1）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1017" />
        <source>Vertical: decay curve in dB (0 dB = all the sound energy still to come) · Horizontal: time from the arrival of the direct sound</source>
        <translation>縦：減衰曲線（dB、0 dB = これから届く音のエネルギーの合計） ・ 横：直接音が届いてからの時間</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1054" />
        <source>Waterfall (dB, slices of %1 ms): %2</source>
        <translation>ウォーターフォール（dB、スライス幅 %1 ms）：%2</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1111" />
        <source>Vertical: level in dB · Horizontal: time from the arrival of the direct sound · White: decay curve (0 dB = all the sound energy still to come) · Green: energy at each moment (0 dB = its peak) · Dashed: background noise</source>
        <translation>縦：レベル（dB） ・ 横：直接音が届いてからの時間 ・ 白：減衰曲線（0 dB = これから届く音のエネルギーの合計） ・ 緑：その時刻のエネルギー（0 dB = 最大） ・ 点線：暗騒音</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1161" />
        <source> T30 %1 s</source>
        <translation> T30 %1 秒</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1163" />
        <source> STI %1</source>
        <translation> STI %1</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1189" />
        <source>Open an impulse response</source>
        <translation>インパルス応答を開く</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1189" />
        <location filename="../src/app/ImpulsePanel.cpp" line="1226" />
        <source>WAV files (*.wav)</source>
        <translation>WAV ファイル (*.wav)</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1197" />
        <source>The file could not be read: %1</source>
        <translation>ファイルを読めませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1205" />
        <source>%1 (channel %2)</source>
        <translation>%1（チャンネル %2）</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1226" />
        <source>Save the impulse response</source>
        <translation>インパルス応答を保存</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1232" />
        <source>The file could not be saved: %1</source>
        <translation>ファイルを保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1234" />
        <source>Saved: %1</source>
        <translation>保存しました：%1</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1239" />
        <source>Signal</source>
        <translation>信号</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1240" />
        <source>Length</source>
        <translation>長さ</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1241" />
        <source>Sweep</source>
        <translation>スイープ</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1242" />
        <source>Pink noise</source>
        <translation>ピンクノイズ</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1243" />
        <source>Decay time</source>
        <translation>減衰待ち時間</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1244" />
        <source>Bands</source>
        <translation>帯域</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1245" />
        <source>Open WAV…</source>
        <translation>WAV を開く…</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1246" />
        <source>Save as WAV…</source>
        <translation>WAV で保存…</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1247" />
        <source>Result</source>
        <translation>結果</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1248" />
        <source>Show</source>
        <translation>表示</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1249" />
        <source>Band</source>
        <translation>帯域</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="830" />
        <location filename="../src/app/ImpulsePanel.cpp" line="1251" />
        <source>Values per band</source>
        <translation>帯域ごとの値</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1253" />
        <location filename="../src/app/ImpulsePanel.cpp" line="1255" />
        <source>%1 s</source>
        <translation>%1秒</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1256" />
        <source>Octave</source>
        <translation>オクターブ</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1257" />
        <source>1/3 octave</source>
        <translation>1/3 オクターブ</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1258" />
        <source>Your own…</source>
        <translation>任意の帯域…</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1259" />
        <source>Decay</source>
        <translation>減衰</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1260" />
        <source>Waveform</source>
        <translation>波形</translation>
    </message>
    <message>
        <location filename="../src/app/ImpulsePanel.cpp" line="1261" />
        <source>Waterfall</source>
        <translation>ウォーターフォール</translation>
    </message>
</context>
<context>
    <name>ap::app::LanguagePage</name>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="107" />
        <source>Welcome to AudioProbe</source>
        <translation>AudioProbe へようこそ</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="108" />
        <source>Language</source>
        <translation>言語</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="109" />
        <source>This wizard shows, step by step, how to get ready for a measurement: which cable goes where, how to check that the signals arrive, and how to calibrate the microphone.&lt;br&gt;&lt;br&gt;It is a guide: everything can also be set directly in &lt;b&gt;I/O setup&lt;/b&gt;, and changed there at any time. At the end you choose whether the connections shown here are used.&lt;br&gt;&lt;br&gt;First, choose the language. You can change it later in Settings.</source>
        <translation>このウィザードでは、測定の準備を順に案内します。どのケーブルをどこにつなぐか、信号が届いているかの確かめ方、マイクの校正のしかたです。&lt;br&gt;&lt;br&gt;これは使い方のガイドです。同じ設定は&lt;b&gt;I/Oセットアップ&lt;/b&gt;で直接行え、いつでも変えられます。最後に、ここで示した接続を使うかどうかを選びます。&lt;br&gt;&lt;br&gt;まず言語を選んでください。あとから設定で変えられます。</translation>
    </message>
</context>
<context>
    <name>ap::app::MainWindow</name>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1495" />
        <source>Input: %1</source>
        <translation>入力：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="726" />
        <location filename="../src/app/MainWindow.cpp" line="727" />
        <location filename="../src/app/MainWindow.cpp" line="1495" />
        <location filename="../src/app/MainWindow.cpp" line="1496" />
        <source>none</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1496" />
        <source>Output: %1</source>
        <translation>出力：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1497" />
        <source>%1 kHz</source>
        <translation>%1 kHz</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1498" />
        <source>buffer %1</source>
        <translation>バッファー %1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1519" />
        <source>The audio interface could not be opened. Check that it is connected and not used by another program, or choose another one.</source>
        <translation>オーディオインターフェースを開けませんでした。つながっているか、ほかのソフトが使っていないかを確かめるか、別の機器を選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1527" />
        <source>The audio interface "%1" was not found. Connect it, or choose another one.</source>
        <translation>オーディオインターフェース「%1」が見つかりません。つなぐか、別の機器を選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1529" />
        <source>No audio interface was found. Connect one and check that its driver is installed.</source>
        <translation>オーディオインターフェースが見つかりません。つないで、ドライバーが入っているか確かめてください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1533" />
        <source>The audio interface stopped working. It may have been disconnected.</source>
        <translation>オーディオインターフェースが停止しました。接続が外れた可能性があります。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1559" />
        <source>%1 is clipping (too loud). Turn the input gain down on your audio interface.</source>
        <translation>%1 がクリップしています（入力が大きすぎます）。オーディオインターフェースの入力ゲインを下げてください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1579" />
        <source>No sound from %1 (measurement mic). Check the cable, the input number, the input gain and phantom power (48V) if your microphone needs it.</source>
        <translation>%1（測定マイク）に信号が来ていません。ケーブル、入力番号、入力ゲインと、マイクに必要ならファンタム電源（48V）を確認してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1691" />
        <source>&amp;File</source>
        <translation>ファイル(&amp;F)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1692" />
        <source>&amp;Quit</source>
        <translation>終了(&amp;Q)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1701" />
        <source>Saves a PDF with everything measured: the date, the audio interface, the microphones and their calibration, and for each measurement its settings, graphs and all values.</source>
        <translation>測定した内容をすべて PDF に保存します：日時、オーディオインターフェース、マイクとその校正、測定ごとの設定・グラフ・すべての値。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1704" />
        <source>&amp;Settings</source>
        <translation>設定(&amp;S)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1709" />
        <source>&amp;Language</source>
        <translation>言語 / Language(&amp;L)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1710" />
        <source>Set&amp;up wizard…</source>
        <translation>セットアップウィザード(&amp;U)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1711" />
        <source>&amp;Help</source>
        <translation>ヘルプ(&amp;H)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1713" />
        <source>&amp;About AudioProbe</source>
        <translation>AudioProbe について(&amp;A)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="592" />
        <location filename="../src/app/MainWindow.cpp" line="1725" />
        <source>Spectrum</source>
        <translation>スペクトラム</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1724" />
        <source>Inputs</source>
        <translation>入力</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1501" />
        <source>■  Stop</source>
        <translation>■  停止</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="599" />
        <location filename="../src/app/MainWindow.cpp" line="607" />
        <source>Save session</source>
        <translation>セッションの保存</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="600" />
        <source>AudioProbe sessions (*.apsession)</source>
        <translation>AudioProbe のセッション (*.apsession)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="607" />
        <location filename="../src/app/MainWindow.cpp" line="717" />
        <location filename="../src/app/MainWindow.cpp" line="997" />
        <source>The file could not be saved: %1</source>
        <translation>ファイルを保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="612" />
        <location filename="../src/app/MainWindow.cpp" line="620" />
        <location filename="../src/app/MainWindow.cpp" line="623" />
        <source>Open session</source>
        <translation>セッションを開く</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="613" />
        <source>AudioProbe sessions (*.apsession);;All files (*)</source>
        <translation>AudioProbe のセッション (*.apsession);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="620" />
        <source>The file could not be read: %1</source>
        <translation>ファイルを読めませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="624" />
        <source>The measurement settings and the screen are replaced by those of the session, and its traces are added. The audio interface, the microphones and the calibrations stay as they are. The measurement starts again.

Open the session?</source>
        <translation>測定の設定と画面レイアウトをセッションのものに置き換え、セッションのトレースを追加します。オーディオインターフェース・マイク・校正はそのままです。測定は再開されます。

セッションを開きますか？</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="710" />
        <location filename="../src/app/MainWindow.cpp" line="717" />
        <source>Save the graphs as PNG</source>
        <translation>グラフを PNG で保存</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="711" />
        <source>PNG images (*.png)</source>
        <translation>PNG 画像 (*.png)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="843" />
        <location filename="../src/app/MainWindow.cpp" line="943" />
        <location filename="../src/app/MainWindow.cpp" line="948" />
        <location filename="../src/app/MainWindow.cpp" line="966" />
        <location filename="../src/app/MainWindow.cpp" line="997" />
        <source>Save a report as PDF</source>
        <translation>レポートを PDF で保存</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="949" />
        <source>PDF files (*.pdf)</source>
        <translation>PDF ファイル (*.pdf)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="957" />
        <source>Date: %1</source>
        <translation>日時：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="731" />
        <source>%1: reference signal</source>
        <translation>%1：リファレンス</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="756" />
        <source>no microphone registered</source>
        <translation>マイクの登録なし</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1133" />
        <source>Response not corrected</source>
        <translation>特性の補正なし</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="762" />
        <location filename="../src/app/MainWindow.cpp" line="1135" />
        <source>SPL not calibrated</source>
        <translation>音圧基準は未校正</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="543" />
        <location filename="../src/app/MainWindow.cpp" line="1812" />
        <location filename="../src/app/MainWindow.cpp" line="1816" />
        <location filename="../src/app/MainWindow.cpp" line="1987" />
        <source>No input is set to "Measurement mic".</source>
        <translation>「測定マイク」にした入力がありません。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="591" />
        <location filename="../src/app/MainWindow.cpp" line="1729" />
        <source>Custom</source>
        <translation>カスタム</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="674" />
        <location filename="../src/app/MainWindow.cpp" line="681" />
        <location filename="../src/app/MainWindow.cpp" line="685" />
        <source>Take a snapshot</source>
        <translation>スナップショットの記憶</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="675" />
        <source>There is no result to keep yet (press ▶ Measure first). Keep only the settings?</source>
        <translation>記憶する測定結果がまだありません（先に ▶ 測定 を押してください）。設定だけを記憶しますか？</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="681" />
        <source>The snapshot could not be saved: %1</source>
        <translation>スナップショットを保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="687" />
        <source>Snapshot kept: %1. Choose it under Snapshots to compare.</source>
        <translation>スナップショットを記憶しました：%1。比べるときは［スナップショット］から選びます。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="695" />
        <source>Restore the settings of a snapshot</source>
        <translation>スナップショットの設定に戻す</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="696" />
        <source>The measurement settings and the screen are set back to those of "%1". The audio interface, the microphones and the calibrations stay as they are. The measurement starts again; the comparison goes on.

Restore the settings?</source>
        <translation>測定の設定と画面を「%1」のときに戻します。オーディオインターフェース・マイク・校正はそのままです。測定は始め直し、比較は続きます。

設定を戻しますか？</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="892" />
        <source>Measurements in the report (all results, settings and graphs of each):</source>
        <translation>レポートに入れる測定（それぞれの結果・設定・グラフをすべて入れます）：</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="912" />
        <source>%1 (no result)</source>
        <translation>%1（結果なし）</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="923" />
        <source>Save…</source>
        <translation>保存…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="943" />
        <source>There is no result to report yet.</source>
        <translation>レポートにする結果がまだありません。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="956" />
        <source>Measurement report</source>
        <translation>測定レポート</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="664" />
        <location filename="../src/app/MainWindow.cpp" line="958" />
        <source>Software: AudioProbe %1</source>
        <translation>ソフトウェア：AudioProbe %1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="663" />
        <source>Measured: %1</source>
        <translation>測定日時：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="686" />
        <source>The snapshot was kept, but not its report: %1</source>
        <translation>スナップショットは保存しましたが、レポート用の内容を保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="725" />
        <source>Audio interface: %1 (input) · %2 (output) · %3</source>
        <translation>オーディオインターフェース：%1（入力）· %2（出力）· %3</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="728" />
        <source>Sample rate: %1 Hz · Buffer: %2 samples</source>
        <translation>サンプリング周波数：%1 Hz · バッファ：%2 サンプル</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="745" />
        <source>serial %1</source>
        <translation>シリアル番号 %1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="748" />
        <source>sensitivity %1 mV/Pa</source>
        <translation>感度 %1 mV/Pa</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="750" />
        <source>response: %1</source>
        <translation>周波数特性：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="751" />
        <source>response not corrected</source>
        <translation>周波数特性の補正なし</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="758" />
        <source>SPL: %1, %2 dB SPL at 0 dBFS (%3)</source>
        <translation>SPL：%1、0 dBFS = %2 dB SPL（%3）</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="763" />
        <source>%1: %2</source>
        <translation>%1：%2</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="770" />
        <source>The measurement was stopped when the report was made; the results are the last ones.</source>
        <translation>レポート作成時、測定は停止していました。結果は最後の測定のものです。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="914" />
        <source>%1 (the current result)</source>
        <translation>%1（今の結果）</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="967" />
        <source>The report of the snapshot "%1" could not be read: %2</source>
        <translation>スナップショット「%1」のレポート用の内容を読み込めませんでした：%2</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="971" />
        <source>Snapshot: %1</source>
        <translation>スナップショット：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="989" />
        <source>Impulse response (current results)</source>
        <translation>インパルス応答（今の結果）</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="979" />
        <source>Comparison of the places</source>
        <translation>場所どうしの比較</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="980" />
        <source>The parts above side by side. The levels are unweighted (spectrum) or relative to the reference (transfer function).</source>
        <translation>ここまでの結果を並べて比べます。レベルは重み付けなし（スペクトラム）、またはリファレンスに対する値（トランスファー）です。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1091" />
        <source>Stopped: the measurement was stopped.</source>
        <translation>停止しました：測定が停止されました。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1171" />
        <source>SPL calibration</source>
        <translation>音圧基準の校正</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1172" />
        <source>Start the measurement (▶ Measure) with at least one input set to "Measurement mic" first.</source>
        <translation>先に、少なくとも 1 つの入力を「測定マイク」にして、測定（▶ 測定）を始めてください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1218" />
        <source>No input is set to "Measurement mic". Set the input of your microphone in I/O setup.</source>
        <translation>「測定マイク」にした入力がありません。I/Oセットアップで、マイクをつないだ入力を設定してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1220" />
        <source>This measurement compares the microphone with the signal sent to the loudspeaker: connect an output of the interface back to an input (or use the loopback of the interface) and set that input to "Reference signal" in I/O setup.</source>
        <translation>この測定は、マイクの信号とスピーカーに送った信号を比較します。オーディオインターフェースの出力を入力に戻し（またはループバックを使い）、I/Oセットアップでその入力を「リファレンス」にしてください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1225" />
        <source>One more step</source>
        <translation>あと 1 つ準備があります</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1226" />
        <source>Open I/O setup…</source>
        <translation>I/Oセットアップを開く…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1227" />
        <source>Later</source>
        <translation>あとで</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/MainWindow.cpp" line="1364" />
        <source>Response and SPL calibrated over %n month(s) ago: calibrate again.</source>
        <translation>
            <numerusform>特性と音圧基準の校正から %n か月以上。校正し直してください。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/MainWindow.cpp" line="1366" />
        <source>Response calibrated over %n month(s) ago: calibrate again.</source>
        <translation>
            <numerusform>特性の校正から %n か月以上。校正し直してください。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/MainWindow.cpp" line="1368" />
        <source>SPL calibrated over %n month(s) ago: calibrate again.</source>
        <translation>
            <numerusform>音圧基準の校正から %n か月以上。校正し直してください。</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1411" />
        <source>All inputs are set to "Not used". Choose a use for an input in I/O setup.</source>
        <translation>すべての入力が「未使用」になっています。I/Oセットアップで入力の用途を選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1427" />
        <source>The display is paused. Press to show the live measurement again.</source>
        <translation>表示を一時停止中です。押すとリアルタイム表示に戻ります。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1428" />
        <source>Freezes the graphs and values on the screen; the measurement goes on.</source>
        <translation>画面のグラフと値を止めます。測定は続きます。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1453" />
        <source>Back to a normal window (F11 or Esc).</source>
        <translation>通常のウィンドウ表示に戻します（F11 または Esc）。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1453" />
        <source>Use the whole screen (F11).</source>
        <translation>全画面で表示します（F11）。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1507" />
        <source>Measurement is stopped.</source>
        <translation>測定は停止しています。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1509" />
        <source>▶  Measure</source>
        <translation>▶  測定</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1522" />
        <location filename="../src/app/MainWindow.cpp" line="1530" />
        <location filename="../src/app/MainWindow.cpp" line="1541" />
        <location filename="../src/app/MainWindow.cpp" line="1582" />
        <location filename="../src/app/MainWindow.cpp" line="1624" />
        <location filename="../src/app/MainWindow.cpp" line="1631" />
        <location filename="../src/app/MainWindow.cpp" line="1723" />
        <source>I/O setup…</source>
        <translation>I/Oセットアップ…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1534" />
        <source>Measure again</source>
        <translation>もう一度測定</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1568" />
        <source>%1 is close to clipping (peaks above −3 dBFS). Turn the input gain down a little to keep some headroom.</source>
        <translation>%1 はクリップ寸前です（ピークが −3 dBFS 超）。ヘッドルームを確保するため、入力ゲインを少し下げてください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1594" />
        <source>%1 is too low while the generator plays (%2 dBFS). Turn the input gain up, or raise the output level. Aim for peaks between −20 and −6 dBFS.</source>
        <translation>%1 は、シグナルジェネレーター出力中のレベルが低すぎます（%2 dBFS）。入力ゲインか出力レベルを上げてください。ピークは −20〜−6 dBFS が目安です。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1602" />
        <source>%1: the measuring sound is only %2 dB above the background noise. Transfer functions and impulse responses will be inaccurate: raise the output level (20 dB or more above the noise is good).</source>
        <translation>%1：測定信号が暗騒音より %2 dB しか大きくありません。トランスファーやインパルス応答が不正確になるので、出力レベルを上げてください（暗騒音より 20 dB 以上が目安）。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1611" />
        <source>The background noise of %1 changed suddenly. If you turned the input gain, the SPL calibration no longer holds: calibrate again.</source>
        <translation>%1 の暗騒音が急に変わりました。入力ゲインを変えた場合は、音圧基準の校正が合わなくなっています。校正し直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1630" />
        <source>Audio dropouts happened. If this repeats, choose a larger buffer size in I/O setup.</source>
        <translation>音切れ（ドロップアウト）が発生しました。繰り返す場合は、I/Oセットアップでバッファーサイズを大きくしてください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1636" />
        <source>Display paused: the graphs and values stay as they are. The measurement goes on (Leq and sound level logs keep counting). Press ▶ Resume to see it live again.</source>
        <translation>表示を一時停止中です。グラフと値は止まっていますが、測定は続いています（Leq と音圧レベルのログの記録も続きます）。リアルタイム表示に戻すには ▶ 再開 を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1693" />
        <source>&amp;Open session…</source>
        <translation>セッションを開く(&amp;O)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1694" />
        <source>&amp;Save session…</source>
        <translation>セッションの保存(&amp;S)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1695" />
        <source>Save the graphs as &amp;PNG…</source>
        <translation>グラフを PNG で保存(&amp;P)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1696" />
        <source>Save a &amp;report as PDF…</source>
        <translation>レポートを PDF で保存(&amp;R)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1697" />
        <source>Opens saved measurement settings, screen arrangement and traces.</source>
        <translation>保存した測定の設定・画面レイアウト・トレースを開きます。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1698" />
        <source>Saves the measurement settings, the screen arrangement and the traces in one file, to continue later or on another computer.</source>
        <translation>測定の設定・画面レイアウト・トレースを 1 つのファイルに保存します。あとで、またはほかのパソコンで続きを行うときに使います。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1700" />
        <source>Saves the measurement area (tabs, settings and graphs) as a picture.</source>
        <translation>測定エリア（タブ・設定・グラフ）を画像として保存します。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1705" />
        <source>&amp;I/O setup…</source>
        <translation>I/Oセットアップ(&amp;I)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1706" />
        <source>&amp;Measurement mic settings…</source>
        <translation>測定マイク設定(&amp;M)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1707" />
        <source>&amp;SPL calibration…</source>
        <translation>音圧基準の校正(&amp;S)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1708" />
        <source>&amp;Comparison and relative calibration…</source>
        <translation>比較校正・相対校正(&amp;C)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="588" />
        <location filename="../src/app/MainWindow.cpp" line="1726" />
        <source>Transfer function</source>
        <translation>トランスファー</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="589" />
        <location filename="../src/app/MainWindow.cpp" line="1727" />
        <source>Sound level</source>
        <translation>SPL（音圧）</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="590" />
        <location filename="../src/app/MainWindow.cpp" line="1728" />
        <source>Impulse response</source>
        <translation>インパルス応答</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="847" />
        <source>Snapshots in the report: the spectrum, transfer function and sound level of each (choose several to report several places, for example one snapshot per seat). Take a snapshot first to report the results of now.</source>
        <translation>レポートに入れるスナップショット：それぞれのスペクトラム・トランスファー・SPL を入れます（複数選ぶと、複数の場所をまとめたレポートになります。例：席ごとのスナップショット）。今の結果を入れるときは、先にスナップショットを取ってください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="869" />
        <source>Snapshot: %1 (%2)</source>
        <translation>スナップショット：%1（%2）</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="870" />
        <source>No report kept (taken by an earlier version)</source>
        <translation>レポート用の内容がありません（以前の版で取ったもの）</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="879" />
        <source>No snapshots yet.</source>
        <translation>スナップショットはまだありません。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1538" />
        <source>The input "%1" and the output "%2" are different devices. Choose the same device for both in I/O setup: two devices run on different word clocks, and the measurement would drift.</source>
        <translation>入力「%1」と出力「%2」が別々のデバイスです。I/Oセットアップで同じデバイスを選んでください。別々のデバイスはワードクロックが異なり、測定がずれます。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1712" />
        <source>&amp;User manual</source>
        <translation>ユーザーマニュアル(&amp;U)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1714" />
        <source>&amp;Tools</source>
        <translation>ツール(&amp;T)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1715" />
        <source>&amp;Timer…</source>
        <translation>タイマー(&amp;T)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1716" />
        <source>Captures a measurement at a set interval, or records a sound level log at set times.</source>
        <translation>設定した間隔で測定を取り込みます。または、設定した時刻に音圧レベルのログを記録します。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1717" />
        <source>&amp;Web viewer…</source>
        <translation>Web ビューア(&amp;W)…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1718" />
        <source>Shows the measurement in a browser on a phone, tablet or computer on the same network.</source>
        <translation>同じネットワークのスマートフォン・タブレット・パソコンのブラウザに、測定を表示します。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1730" />
        <source>Choose by purpose…</source>
        <translation>目的別選択</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1732" />
        <source>Traces</source>
        <translation>トレース</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1733" />
        <source>＋  Capture</source>
        <translation>＋  取り込み</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1734" />
        <source>Keep the current result as a trace, to compare with later measurements.</source>
        <translation>現在の結果をトレースとして保持し、あとの測定と比較できるようにします。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1735" />
        <source>&amp;View</source>
        <translation>表示(&amp;V)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1736" />
        <source>SPL meters in a separate window</source>
        <translation>SPL メーターを別ウィンドウで表示</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1737" />
        <source>Order of the graphs on this screen…</source>
        <translation>この画面のグラフの並び…</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1738" />
        <source>&amp;Full screen</source>
        <translation>全画面(&amp;F)</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1765" />
        <source>User manual</source>
        <translation>ユーザーマニュアル</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1766" />
        <source>The user manual was not found. Install AudioProbe again to restore it.</source>
        <translation>ユーザーマニュアルが見つかりません。AudioProbe をもう一度インストールすると元に戻ります。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1796" />
        <source>Start the measurement (▶ Measure) first.</source>
        <translation>先に測定を始めてください（▶ 測定）。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1803" />
        <source>No input is in use. Choose a use for an input in I/O setup.</source>
        <translation>使用中の入力がありません。I/Oセットアップで入力の用途を選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1807" />
        <source>The transfer function needs an input set to "Reference signal" and one set to "Measurement mic" (I/O setup).</source>
        <translation>トランスファーには、「リファレンス」にした入力と「測定マイク」にした入力が必要です（I/Oセットアップ）。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1818" />
        <source>No output: choose an output device in I/O setup.</source>
        <translation>出力がありません。I/Oセットアップで出力デバイスを選んでください。</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/MainWindow.cpp" line="1821" />
        <source>The impulse response will be measured %n time(s). Each time, the sweep (or noise) is played at the output level of the signal generator, on its outputs:

%1

Check the level and that nobody is near the loudspeakers with ear protection off. Start?</source>
        <translation>
            <numerusform>インパルス応答を %n 回測定します。毎回、シグナルジェネレーターの出力レベルで、その出力先からスイープ（またはノイズ）を出します：

%1

出力レベルと、耳を保護していない人がスピーカーの近くにいないことを確かめてください。始めますか？</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1826" />
        <source>Timer</source>
        <translation>タイマー</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1847" />
        <source>Timer %1</source>
        <translation>タイマー %1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1850" />
        <source>There was no result to capture: is the signal generator on?</source>
        <translation>取り込む結果がありませんでした。シグナルジェネレーターは出力中ですか？</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1866" />
        <source>There was no spectrum to save yet.</source>
        <translation>保存するスペクトラムがまだありませんでした。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1877" />
        <source>Spectrum, timer capture %1</source>
        <translation>スペクトラム、タイマーの取り込み %1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1905" />
        <source>Timer: %1</source>
        <translation>タイマー：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1906" />
        <source>The timer is running. Click to see or stop it.</source>
        <translation>タイマーが動作中です。クリックすると、状態の確認や停止ができます。</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/MainWindow.cpp" line="1930" />
        <source>Web viewer: %n browser(s)</source>
        <translation>
            <numerusform>Web ビューア：%n 台</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1931" />
        <source>The web viewer is on. Click to see the code or turn it off.</source>
        <translation>Web ビューアが動作中です。クリックすると、コードの確認や停止ができます。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1981" />
        <source>There is no result to capture yet. Start the measurement and the signal generator first.</source>
        <translation>取り込める結果がまだありません。先に測定を始め、シグナルジェネレーターを出力してください。</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/MainWindow.cpp" line="1983" />
        <source>%n trace(s) captured.</source>
        <translation>
            <numerusform>トレースを %n 本取り込みました。</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1988" />
        <source>The sound level log is recording.</source>
        <translation>音圧レベルのログを記録しています。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="1992" />
        <source>The sound level log was stopped and saved.</source>
        <translation>音圧レベルのログを停止し、保存しました。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="2002" />
        <source>This timer (%1) can only be started in AudioProbe.</source>
        <translation>このタイマー（%1）は、AudioProbe 本体でのみ開始できます。</translation>
    </message>
    <message>
        <location filename="../src/app/MainWindow.cpp" line="2009" />
        <source>Unknown request.</source>
        <translation>不明な要求です。</translation>
    </message>
</context>
<context>
    <name>ap::app::MicCompareDialog</name>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="212" />
        <source>Comparison and relative calibration</source>
        <translation>比較校正・相対校正</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="213" />
        <source>Put the loudspeaker about 1–2 m from the microphones, away from walls, and play pink noise (signal generator) with the reference signal connected (transfer function). Point both microphones the same way at the same place. Measure each several times, moving the microphones out and back in between; the result is their average.</source>
        <translation>スピーカーをマイクから 1〜2 m 離し、壁からも離して置きます。リファレンスを接続した状態で（トランスファー）、シグナルジェネレーターでピンクノイズを出します。2 本のマイクは同じ位置・同じ向きにします。それぞれ数回ずつ、そのたびにマイクを外して付け直しながら測定します。結果はその平均です。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="217" />
        <source>Method</source>
        <translation>方法</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="218" />
        <source>Reference mic</source>
        <translation>基準マイク</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="219" />
        <source>Mic to calibrate</source>
        <translation>校正するマイク</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="220" />
        <source>Arrangement</source>
        <translation>配置</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="221" />
        <source>Time window</source>
        <translation>時間窓</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="223" />
        <source>Comparison (calibrated reference mic)</source>
        <translation>比較校正（校正済みの基準マイクと比較）</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="224" />
        <source>Relative (match to one of my mics)</source>
        <translation>相対校正（手持ちのマイクに合わせる）</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="225" />
        <source>One after the other, same input</source>
        <translation>順番に（同じ入力で差し替える）</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="226" />
        <source>Side by side, two inputs</source>
        <translation>並べて同時に（2 つの入力）</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="227" />
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="229" />
        <source>%1 ms</source>
        <translation>%1 ms</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="230" />
        <source>Measure the reference mic</source>
        <translation>基準マイクを測定</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="231" />
        <source>Measure the mic to calibrate</source>
        <translation>校正するマイクを測定</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="232" />
        <source>Measure both</source>
        <translation>両方を測定</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="233" />
        <source>Start again</source>
        <translation>やり直す</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="234" />
        <source>Save to the mic to calibrate</source>
        <translation>校正するマイクに保存</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="235" />
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="236" />
        <source>Response of the mic to calibrate (dB, 0 dB at 1 kHz)</source>
        <translation>校正するマイクの特性（dB、1 kHz で 0 dB）</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="261" />
        <source>Input of the reference</source>
        <translation>基準マイクの入力</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="261" />
        <source>Input</source>
        <translation>入力</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="262" />
        <source>Input of the mic to calibrate</source>
        <translation>校正するマイクの入力</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="288" />
        <source>Set at least one input to "Measurement mic" and one to "Reference signal" (I/O setup), and press ▶ Measure.</source>
        <translation>I/Oセットアップで、少なくとも 1 つの入力を「測定マイク」、1 つを「リファレンス」にして、▶ 測定を押してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="291" />
        <source>No reference mic: a comparison needs a microphone with a maker's calibration file (Measurement mic settings). For two of your own microphones, choose "Relative".</source>
        <translation>基準マイクがありません。比較校正には、メーカーの校正ファイルがあるマイクが必要です（測定マイク設定）。手持ちのマイクどうしなら「相対校正」を選びます。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="294" />
        <source>Choose two different microphones.</source>
        <translation>違う 2 本のマイクを選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="296" />
        <source>Choose two different inputs.</source>
        <translation>違う 2 つの入力を選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="298" />
        <source>Measured: reference %1 time(s), mic to calibrate %2 time(s).</source>
        <translation>測定回数：基準マイク %1 回、校正するマイク %2 回</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="308" />
        <source>The transfer function is not running. Set one input to "Reference signal" (I/O setup), press ▶ Measure and play pink noise.</source>
        <translation>トランスファーが動作していません。I/Oセットアップで 1 つの入力を「リファレンス」にし、▶ 測定を押して、ピンクノイズを出してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="319" />
        <source>Measuring… keep quiet and do not move the microphones.</source>
        <translation>測定中… 静かにして、マイクを動かさないでください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="344" />
        <source>No signal from the input. Check that the generator plays pink noise and the input is set to "Measurement mic".</source>
        <translation>入力に信号が来ていません。ピンクノイズを出しているか、入力が「測定マイク」になっているかを確認してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="353" />
        <source>Measuring… %1 s</source>
        <translation>測定中… あと %1 秒</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="425" />
        <source>The measurements differ by up to %1 dB (faint lines). Put the microphones at exactly the same place and angle, and measure again.</source>
        <translation>測定ごとに最大 %1 dB の差があります（薄い線）。マイクをまったく同じ位置・角度にして、測定し直してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="433" />
        <source>The coherence was low at some frequencies: play the pink noise louder or make the room quieter.</source>
        <translation>コヒーレンスが低い周波数があります。ピンクノイズのレベルを上げるか、周囲を静かにしてください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="435" />
        <source>Measure each microphone at least 3 times for a dependable result.</source>
        <translation>信頼できる結果を得るには、各マイクを 3 回以上測定してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="437" />
        <source>Below about %1 Hz the time window cannot separate the room: the result there includes the room and is less exact.</source>
        <translation>約 %1 Hz より下は、時間窓で反射音を分離できません。その帯域は空間の影響を含み、精度が下がります。</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="453" />
        <source>"%1" has a response from the maker's calibration file. Replace it with this result?</source>
        <translation>「%1」には、メーカーの校正ファイルの特性があります。この結果で置き換えますか？</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="464" />
        <source>Compared with %1</source>
        <translation>%1 と比較校正</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="464" />
        <source>Matched to %1</source>
        <translation>%1 に相対校正</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="467" />
        <source>The microphone could not be saved: %1</source>
        <translation>マイクを保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MicCompareDialog.cpp" line="471" />
        <source>The response of "%1" was saved. It is used for every input this microphone is assigned to.</source>
        <translation>「%1」の特性を保存しました。このマイクを割り当てたすべての入力で使われます。</translation>
    </message>
</context>
<context>
    <name>ap::app::MicDialog</name>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="92" />
        <source>Calibration file</source>
        <translation>校正ファイル</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="104" />
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="106" />
        <source>Column %1</source>
        <translation>%1 列目</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="114" />
        <source>Frequency</source>
        <translation>周波数</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="115" />
        <source>Response (dB)</source>
        <translation>特性（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="116" />
        <source>Phase</source>
        <translation>位相</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="121" />
        <source>Values are corrections to add (reverse the sign)</source>
        <translation>値は足す補正値（符号を反転する）</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="136" />
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="137" />
        <source>Use this file</source>
        <translation>このファイルを使う</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="157" />
        <source>%1: %2 points from %3 Hz to %4 Hz.</source>
        <translation>%1：%3 Hz～%4 Hz の %2 点。</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="163" />
        <source>Sensitivity in the file: %1 mV/Pa.</source>
        <translation>ファイルにある感度：%1 mV/Pa。</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="165" />
        <source>Check that the curve looks like the microphone's response (usually flat in the middle, falling at the ends).</source>
        <translation>曲線がマイクの特性らしい形（通常は中域がフラットで、両端が下がる）か確認してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="498" />
        <source>Measurement mic settings</source>
        <translation>測定マイク設定</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="499" />
        <source>Microphones</source>
        <translation>マイク</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="500" />
        <source>＋  New microphone</source>
        <translation>＋  新しいマイク</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="501" />
        <source>Import…</source>
        <translation>読み込み…</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="502" />
        <source>Export…</source>
        <translation>書き出し…</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="503" />
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="504" />
        <source>Microphone</source>
        <translation>マイク</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="505" />
        <source>Maker</source>
        <translation>メーカー</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="506" />
        <source>Model</source>
        <translation>型番</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="507" />
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="508" />
        <source>Serial number</source>
        <translation>シリアル番号</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="509" />
        <source>Specifications (from the data sheet)</source>
        <translation>仕様（データシートの値）</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="510" />
        <source>Type</source>
        <translation>種類</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="511" />
        <source>Polar pattern</source>
        <translation>指向性</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="512" />
        <source>Frequency range</source>
        <translation>周波数特性</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="513" />
        <source>Tolerance</source>
        <translation>許容差</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="514" />
        <source>Sensitivity</source>
        <translation>感度</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="515" />
        <source>Rise in the highs</source>
        <translation>高域の持ち上がり</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="516" />
        <source>Make the response from these specifications</source>
        <translation>この仕様から特性を作る</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="517" />
        <source>Frequency response</source>
        <translation>周波数特性</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="518" />
        <source>Read calibration file…</source>
        <translation>校正ファイルを読み込む…</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="519" />
        <source>Trace the data sheet graph / edit…</source>
        <translation>データシートのグラフをなぞる・手動で修正…</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="520" />
        <source>How it was made</source>
        <translation>作成方法</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="521" />
        <source>Date</source>
        <translation>日付</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="522" />
        <source>Source</source>
        <translation>出典</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="523" />
        <source>e.g. the calibration file or data sheet</source>
        <translation>例：校正ファイル名、データシート名</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="526" />
        <source>none</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="530" />
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="531" />
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="532" />
        <source>Suggest calibrating again</source>
        <translation>再校正の通知</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="535" />
        <source>Never</source>
        <translation>しない</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="536" />
        <source>After 6 months</source>
        <translation>6 か月後</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="537" />
        <source>After 1 year</source>
        <translation>1 年後</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="538" />
        <source>After 2 years</source>
        <translation>2 年後</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="541" />
        <source>No microphones yet. Press "＋ New microphone" to register one, or "Import…" to read a microphone file.</source>
        <translation>マイクはまだありません。［＋ 新しいマイク］で登録するか、［読み込み…］でマイクのファイルを読み込みます。</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="553" />
        <location filename="../src/app/MicDialog.cpp" line="559" />
        <source>Not known</source>
        <translation>不明</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="554" />
        <source>Measurement microphone</source>
        <translation>測定用マイク</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="555" />
        <source>Condenser</source>
        <translation>コンデンサー</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="556" />
        <source>Electret condenser</source>
        <translation>エレクトレット・コンデンサー</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="557" />
        <source>Dynamic</source>
        <translation>ダイナミック</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="558" />
        <location filename="../src/app/MicDialog.cpp" line="565" />
        <source>Other</source>
        <translation>その他</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="560" />
        <source>Omnidirectional</source>
        <translation>無指向性</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="561" />
        <source>Cardioid</source>
        <translation>単一指向性（カーディオイド）</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="562" />
        <source>Supercardioid</source>
        <translation>スーパーカーディオイド</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="563" />
        <source>Hypercardioid</source>
        <translation>ハイパーカーディオイド</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="564" />
        <source>Figure-8</source>
        <translation>双指向性</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="581" />
        <source>(no name)</source>
        <translation>（名前なし）</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="588" />
        <source>(new)</source>
        <translation>（新規）</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="687" />
        <source>Save the changes to "%1"?</source>
        <translation>「%1」の変更を保存しますか？</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="703" />
        <source>Enter the maker and model, or a name.</source>
        <translation>メーカーと型番、または名前を入力してください。</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="709" />
        <location filename="../src/app/MicDialog.cpp" line="794" />
        <source>The microphone could not be saved: %1</source>
        <translation>マイクを保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="727" />
        <source>No response yet: measurements with this microphone are not corrected. Read a calibration file, trace the data sheet graph, or make it from the specifications.</source>
        <translation>特性はまだありません。このマイクでの測定は補正されません。校正ファイルを読み込むか、データシートのグラフをなぞるか、仕様から作成します。</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="751" />
        <source>Delete the microphone "%1"?</source>
        <translation>マイク「%1」を削除しますか？</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/MicDialog.cpp" line="755" />
        <source>It is used on %n input(s). It is taken off those inputs, and their sound pressure calibration made with it is removed too.</source>
        <translation>
            <numerusform>%n 個の入力で使用中です。それらの入力からこのマイクを外し、このマイクで行った音圧基準の校正も削除します。</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="780" />
        <source>Import microphone</source>
        <translation>マイクの読み込み</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="781" />
        <location filename="../src/app/MicDialog.cpp" line="812" />
        <source>AudioProbe microphone (*.apmic)</source>
        <translation>AudioProbe のマイク (*.apmic)</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="788" />
        <source>The file could not be read: %1</source>
        <translation>ファイルを読めませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="810" />
        <source>Export microphone</source>
        <translation>マイクの書き出し</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="818" />
        <source>The file could not be written: %1</source>
        <translation>ファイルに書き込めませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="824" />
        <source>Read calibration file</source>
        <translation>校正ファイルを読み込む</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="825" />
        <source>Calibration files (*.txt *.cal *.frd *.csv *.mic);;All files (*)</source>
        <translation>校正ファイル (*.txt *.cal *.frd *.csv *.mic);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="875" />
        <source>Enter the frequency range from the data sheet first (for example 50 – 15000 Hz).</source>
        <translation>先に、データシートにある周波数特性の範囲を入力してください（例：50 – 15000 Hz）。</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="880" />
        <source>Replace the present response with one made from the specifications?</source>
        <translation>今の特性を、仕様から作った特性に置き換えますか？</translation>
    </message>
    <message>
        <location filename="../src/app/MicDialog.cpp" line="888" />
        <source>Specifications</source>
        <translation>仕様</translation>
    </message>
</context>
<context>
    <name>ap::app::MicProfile</name>
    <message>
        <location filename="../src/app/MicProfile.cpp" line="24" />
        <source>Maker calibration</source>
        <translation>メーカー校正</translation>
    </message>
    <message>
        <location filename="../src/app/MicProfile.cpp" line="25" />
        <source>Comparison calibration</source>
        <translation>比較校正</translation>
    </message>
    <message>
        <location filename="../src/app/MicProfile.cpp" line="26" />
        <source>Relative calibration</source>
        <translation>相対校正</translation>
    </message>
    <message>
        <location filename="../src/app/MicProfile.cpp" line="27" />
        <source>Typical response (guide)</source>
        <translation>代表的な特性（目安）</translation>
    </message>
    <message>
        <location filename="../src/app/MicProfile.cpp" line="28" />
        <source>Traced from the data sheet (guide)</source>
        <translation>データシートのグラフから（目安）</translation>
    </message>
    <message>
        <location filename="../src/app/MicProfile.cpp" line="29" />
        <source>From the specifications (rough)</source>
        <translation>仕様の数値から（大まか）</translation>
    </message>
    <message>
        <location filename="../src/app/MicProfile.cpp" line="31" />
        <source>No correction</source>
        <translation>補正なし</translation>
    </message>
    <message>
        <location filename="../src/app/MicProfile.cpp" line="369" />
        <source>No lines with numbers (frequency and dB) were found in the file.</source>
        <translation>ファイルに、数値（周波数と dB）の行が見つかりませんでした。</translation>
    </message>
</context>
<context>
    <name>ap::app::NeedsPage</name>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="136" />
        <source>What you need</source>
        <translation>用意するもの</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="137" />
        <source>Equipment</source>
        <translation>用意するもの</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="139" />
        <source>&lt;b&gt;1. An audio interface&lt;/b&gt; with at least two inputs and two outputs, connected to this computer by USB (install its driver first, if the maker offers one).&lt;br&gt;&lt;br&gt;&lt;b&gt;2. A measurement microphone&lt;/b&gt; (an omnidirectional microphone made for measuring) and a microphone cable (XLR). Most measurement microphones need &lt;b&gt;phantom power (+48V)&lt;/b&gt; from the interface.&lt;br&gt;&lt;br&gt;&lt;b&gt;3. A short cable for the reference&lt;/b&gt;: from an output of the interface back to one of its inputs (for example TRS–TRS or XLR). It lets AudioProbe compare what it sends with what the microphone hears.&lt;br&gt;&lt;br&gt;&lt;b&gt;4. A cable to the sound system&lt;/b&gt;: from another output of the interface to the mixer (a line input) or to the loudspeaker's amplifier.&lt;br&gt;&lt;br&gt;Only want to read levels (spectrum, sound level)? Then 1 and 2 are enough.</source>
        <translation>&lt;b&gt;1. オーディオインターフェース&lt;/b&gt;：入力と出力が 2 つ以上あり、USB でこのパソコンにつなぎます（メーカーのドライバーがあれば先にインストールします）。&lt;br&gt;&lt;br&gt;&lt;b&gt;2. 測定マイク&lt;/b&gt;（測定用の無指向性マイク）とマイクケーブル（XLR）。測定マイクの多くは、インターフェースからの&lt;b&gt;ファンタム電源（+48V）&lt;/b&gt;が必要です。&lt;br&gt;&lt;br&gt;&lt;b&gt;3. リファレンス用の短いケーブル&lt;/b&gt;：インターフェースの出力から、自分の入力へ戻します（例：TRS–TRS や XLR）。AudioProbe が、出した信号とマイクが拾った音を比べるために使います。&lt;br&gt;&lt;br&gt;&lt;b&gt;4. 音響システムへのケーブル&lt;/b&gt;：インターフェースの別の出力から、ミキサー（ライン入力）またはスピーカーのアンプへつなぎます。&lt;br&gt;&lt;br&gt;レベルを見るだけ（スペクトラム・SPL）なら、1 と 2 だけで足ります。</translation>
    </message>
</context>
<context>
    <name>ap::app::PurposeDialog</name>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="17" />
        <source>What do you want to measure?</source>
        <translation>何を測りますか？</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="21" />
        <source>Choose a purpose: the measurement and its settings are prepared for it. The signal generator is not started; you start it when you are ready.</source>
        <translation>目的を選ぶと、その測定と設定を準備します。シグナルジェネレーターは自動では出力しません。準備ができたら手動で出力してください。</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="36" />
        <source>Frequency response of a loudspeaker</source>
        <translation>スピーカーの周波数特性</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="37" />
        <source>Transfer function with pink noise. Needs one input set to "Reference signal" (the generator output connected back to an input). Then: start the signal generator.</source>
        <translation>ピンクノイズでトランスファーを測定します。「リファレンス」にした入力（シグナルジェネレーターの出力を入力に戻したもの）が必要です。このあと：シグナルジェネレーターを出力します。</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="40" />
        <source>Align two sounds (delay)</source>
        <translation>ディレイ合わせ（2 つの音の時間差）</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="41" />
        <source>Transfer function with pink noise and automatic delay: shows how late the sound of each loudspeaker arrives. Needs a reference signal input. Then: start the signal generator.</source>
        <translation>ピンクノイズとディレイの自動検出でトランスファーを測定します。各スピーカーの音の到達時間（ディレイ）が分かります。リファレンスの入力が必要です。このあと：シグナルジェネレーターを出力します。</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="48" />
        <source>Reverberation of a space</source>
        <translation>空間の響き（残響）</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="49" />
        <source>Impulse response with a sweep: reverberation time, clarity and STI. Then: press ● Measure with a sweep.</source>
        <translation>スイープでインパルス応答を測定します。残響時間・明瞭度・STI が分かります。このあと：● スイープで測定 を押します。</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="44" />
        <source>Sound level</source>
        <translation>SPL（音圧）</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="45" />
        <source>Sound level meters (A-weighted, Fast) and Leq. For dB SPL, calibrate the microphone first (Settings → SPL calibration).</source>
        <translation>音圧レベルのメーター（A 特性・Fast）と Leq です。dB SPL で測るには、先にマイクを校正します（設定 → 音圧基準の校正）。</translation>
    </message>
    <message>
        <location filename="../src/app/PurposeDialog.cpp" line="84" />
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
</context>
<context>
    <name>ap::app::ReadyPage</name>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="731" />
        <source>Ready to measure</source>
        <translation>測定の準備ができました</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="732" />
        <source>Next steps</source>
        <translation>このあとの手順</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="734" />
        <source>Measurement mic: IN %1</source>
        <translation>測定マイク：IN %1</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="736" />
        <source>Reference: IN %1</source>
        <translation>リファレンス：IN %1</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="737" />
        <source> (from OUT %1)</source>
        <translation>（OUT %1 から）</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="739" />
        <source>To the system: OUT %1</source>
        <translation>音響システムへ：OUT %1</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="742" />
        <source>Press &lt;b&gt;Finish&lt;/b&gt;. Then:&lt;br&gt;&lt;b&gt;1.&lt;/b&gt; Press &lt;b&gt;▶ Measure&lt;/b&gt; at the top right.&lt;br&gt;&lt;b&gt;2.&lt;/b&gt; Choose what to measure with &lt;b&gt;Choose by purpose…&lt;/b&gt;, or one of the tabs.&lt;br&gt;&lt;b&gt;3.&lt;/b&gt; For the transfer function or the impulse response, start the signal generator (&lt;b&gt;▶ Generate&lt;/b&gt;, pink noise) at a &lt;b&gt;low level&lt;/b&gt;, then slowly raise the mixer or the amplifier until the sound is clearly louder than the room.&lt;br&gt;&lt;br&gt;You can run this wizard again at any time: &lt;b&gt;Settings → Setup wizard&lt;/b&gt;.</source>
        <translation>&lt;b&gt;完了&lt;/b&gt;を押します。そのあと：&lt;br&gt;&lt;b&gt;1.&lt;/b&gt; 右上の&lt;b&gt;▶ 測定&lt;/b&gt;を押します。&lt;br&gt;&lt;b&gt;2.&lt;/b&gt; &lt;b&gt;目的別選択&lt;/b&gt;か、タブで測る内容を選びます。&lt;br&gt;&lt;b&gt;3.&lt;/b&gt; トランスファーやインパルス応答では、シグナルジェネレーター（&lt;b&gt;▶ 出力&lt;/b&gt;、ピンクノイズ）を&lt;b&gt;小さいレベル&lt;/b&gt;で出し始め、ミキサーやアンプをゆっくり上げて、部屋の音よりはっきり大きくします。&lt;br&gt;&lt;br&gt;このウィザードは、いつでも&lt;b&gt;設定 → セットアップウィザード&lt;/b&gt;からやり直せます。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="749" />
        <source>Use these connections in the I/O setup</source>
        <translation>この接続を I/Oセットアップに反映する</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="751" />
        <source>The audio interface, the uses of the inputs above, the generator's outputs and the microphone chosen here are set. Other inputs and settings stay as they are.</source>
        <translation>ここで選んだオーディオインターフェース、上の入力の役割、ジェネレーターの出力先、マイクを設定します。ほかの入力や設定はそのままです。</translation>
    </message>
    <message>
        <location filename="../src/app/FirstRunWizard.cpp" line="753" />
        <source>Nothing is changed: set the inputs and outputs yourself in &lt;b&gt;I/O setup&lt;/b&gt;.</source>
        <translation>何も変わりません。入出力は&lt;b&gt;I/Oセットアップ&lt;/b&gt;で設定してください。</translation>
    </message>
</context>
<context>
    <name>ap::app::Report</name>
    <message>
        <location filename="../src/app/Report.cpp" line="344" />
        <source>Comparison: spectrum (generator stopped)</source>
        <translation>比較：スペクトラム（ジェネレーター停止中）</translation>
    </message>
    <message>
        <location filename="../src/app/Report.cpp" line="345" />
        <source>Comparison: spectrum (pink noise)</source>
        <translation>比較：スペクトラム（ピンクノイズ出力中）</translation>
    </message>
    <message>
        <location filename="../src/app/Report.cpp" line="346" />
        <source>Comparison: spectrum (white noise)</source>
        <translation>比較：スペクトラム（ホワイトノイズ出力中）</translation>
    </message>
    <message>
        <location filename="../src/app/Report.cpp" line="347" />
        <source>Comparison: spectrum (sine wave)</source>
        <translation>比較：スペクトラム（サイン波出力中）</translation>
    </message>
    <message>
        <location filename="../src/app/Report.cpp" line="349" />
        <source>Comparison: transfer function</source>
        <translation>比較：トランスファー（周波数特性）</translation>
    </message>
    <message>
        <location filename="../src/app/Report.cpp" line="356" />
        <source>1/3 octave levels by place</source>
        <translation>場所ごとの 1/3 オクターブのレベル</translation>
    </message>
    <message>
        <location filename="../src/app/Report.cpp" line="357" />
        <source>Band (Hz)</source>
        <translation>バンド（Hz）</translation>
    </message>
    <message>
        <location filename="../src/app/Report.cpp" line="459" />
        <source>The report of the snapshot could not be read (not this format, or saved by a newer version of AudioProbe).</source>
        <translation>スナップショットのレポート用の内容を読み込めませんでした（形式が違うか、新しい版の AudioProbe で保存したものです）。</translation>
    </message>
</context>
<context>
    <name>ap::app::ResponseEditor</name>
    <message>
        <location filename="../src/app/ResponseEditor.cpp" line="218" />
        <source>Open a picture of the response graph first.</source>
        <translation>先に、周波数特性のグラフの画像を開いてください。</translation>
    </message>
</context>
<context>
    <name>ap::app::ResponseTracerDialog</name>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="256" />
        <source>Microphone response</source>
        <translation>マイクの周波数特性</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="257" />
        <source>Open a picture of the data sheet…</source>
        <translation>データシートの画像を開く…</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="258" />
        <source>1  Line up the graph</source>
        <translation>1  位置合わせ</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="259" />
        <source>2  Trace</source>
        <translation>2  なぞる</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="260" />
        <source>A (lower left)</source>
        <translation>A（左下）</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="261" />
        <source>B (upper right)</source>
        <translation>B（右上）</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="262" />
        <source>Wheel: zoom   Right button: move</source>
        <translation>ホイール：拡大　右ボタン：移動</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="263" />
        <source>Trace automatically</source>
        <translation>自動でなぞる</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="264" />
        <source>Points</source>
        <translation>点の数</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="265" />
        <source>Range</source>
        <translation>範囲</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="266" />
        <source>Picture</source>
        <translation>画像</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="267" />
        <source>Hide faint marks</source>
        <translation>薄い線を消す</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="268" />
        <source>Set 1 kHz to 0 dB</source>
        <translation>1 kHz を 0 dB に</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="269" />
        <source>Make flat</source>
        <translation>フラットにする</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="270" />
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="271" />
        <source>Use this response</source>
        <translation>この特性を使う</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="275" />
        <source>1/%1 octave</source>
        <translation>1/%1 オクターブ</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="298" />
        <source>Drag the pink marker A to the lower left corner of the graph's grid and the teal marker B to the upper right corner. Enter the frequency and the dB value printed there (often 20 Hz, -20 dB and 20 kHz, +20 dB). The wheel zooms in for exact placing. Then go to "2  Trace".</source>
        <translation>ピンクのマーカー A をグラフの目盛りの左下の角へ、ティールのマーカー B を右上の角へドラッグします。そこに記載されている周波数と dB を入力します（多くは 20 Hz・-20 dB と 20 kHz・+20 dB）。ホイールで拡大すると正確に置けます。終わったら「2  なぞる」へ進みます。</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="303" />
        <source>Check that the picture's grid lies on the grid here (if not, go back to step 1). Press "Trace automatically", then drag over the curve with the mouse to correct it: every point you pass over follows the pointer.</source>
        <translation>データシートの目盛りが、ここの目盛りに重なっているか確認します（ずれていたら手順 1 に戻ります）。［自動でなぞる］を押し、マウスで曲線の上をなぞって修正します。なぞった所の点がマウスの位置に移動します。</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="307" />
        <source>Drag over the graph with the mouse to draw the microphone's response: every point you pass over follows the pointer. To trace the graph of a data sheet, open a picture of it first (a screenshot of the graph is enough).</source>
        <translation>マウスでグラフの上をなぞって、マイクの特性を描きます。なぞった所の点がマウスの位置に移動します。データシートのグラフをなぞるときは、先にその画像を開きます（グラフのスクリーンショットで十分です）。</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="318" />
        <source>Pictures (*.png *.jpg *.jpeg *.bmp *.webp)</source>
        <translation>画像 (*.png *.jpg *.jpeg *.bmp *.webp)</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="319" />
        <source>Open data sheet</source>
        <translation>データシートを開く</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="332" />
        <source>The file could not be opened as a picture.</source>
        <translation>このファイルは画像として開けませんでした。</translation>
    </message>
    <message>
        <location filename="../src/app/ResponseTracerDialog.cpp" line="365" />
        <source>No line was found. Check the markers in step 1, or trace by hand.</source>
        <translation>線が見つかりませんでした。手順 1 のマーカーの位置を確認するか、手動でなぞってください。</translation>
    </message>
</context>
<context>
    <name>ap::app::RtaPanel</name>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="332" />
        <source>FFT (finest)</source>
        <translation>FFT（最も細かい）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="332" />
        <source>1/%1 octave</source>
        <translation>1/%1 オクターブ</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="334" />
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/RtaPanel.cpp" line="338" />
        <location filename="../src/app/RtaPanel.cpp" line="339" />
        <source>Last %n frame(s)</source>
        <translation>
            <numerusform>直近 %n 回</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="340" />
        <source>Until reset</source>
        <translation>リセットまで累積</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="345" />
        <source>Hann (general)</source>
        <translation>ハニング（汎用）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="346" />
        <source>Blackman-Harris (low leakage)</source>
        <translation>ブラックマン・ハリス（漏れが少ない）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="347" />
        <source>Flat top (accurate tone level)</source>
        <translation>フラットトップ（正弦波のレベルが正確）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="348" />
        <source>Rectangular (none)</source>
        <translation>矩形（窓なし）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="350" />
        <source>Z (none)</source>
        <translation>Z（なし）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="351" />
        <source>A</source>
        <translation>A</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="352" />
        <source>C</source>
        <translation>C</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="355" />
        <source>0 to %1 dB</source>
        <translation>0 〜 %1 dB</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="615" />
        <source>Reference  (dBFS)</source>
        <translation>リファレンス（dBFS）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="616" />
        <location filename="../src/app/RtaPanel.cpp" line="824" />
        <source>Reference</source>
        <translation>リファレンス</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="617" />
        <source>No input is set to "Reference" in I/O setup, or it has no signal yet.</source>
        <translation>I/Oセットアップでリファレンスに設定した入力がないか、まだ信号が来ていません。</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="619" />
        <source>Measurement mics</source>
        <translation>測定マイク</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="621" />
        <source>Difference: live − snapshot  (dB)</source>
        <translation>差：今 − スナップショット  (dB)</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="622" />
        <source>Reference: live − snapshot  (dB)</source>
        <translation>リファレンスの差：今 − スナップショット  (dB)</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="721" />
        <location filename="../src/app/RtaPanel.cpp" line="906" />
        <source>Mic average</source>
        <translation>マイクの平均</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="611" />
        <source>Level</source>
        <translation>レベル</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="946" />
        <source>Resolution</source>
        <translation>分解能</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="947" />
        <source>Averaging</source>
        <translation>アベレージ</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="950" />
        <source>now</source>
        <translation>現在</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="951" />
        <source>Compare with reference</source>
        <translation>リファレンスと比較</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="952" />
        <source>Shows the reference signal in a graph of its own above the measurement mics.</source>
        <translation>リファレンスを、測定マイクのグラフの上に別のグラフで表示します。</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="954" />
        <source>FFT size</source>
        <translation>FFT サイズ</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="955" />
        <source>Window</source>
        <translation>窓関数</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="956" />
        <source>Weighting</source>
        <translation>重み付け</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="957" />
        <source>Level range</source>
        <translation>表示範囲</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="958" />
        <source>Spectrogram input</source>
        <translation>スペクトログラムの入力</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="948" />
        <source>Restart average</source>
        <translation>アベレージをリセット</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="335" />
        <source>Short (0.25 s)</source>
        <translation>短い（0.25 秒）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="336" />
        <source>Medium (1 s)</source>
        <translation>標準（1 秒）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="337" />
        <source>Long (4 s)</source>
        <translation>長い（4 秒）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="612" />
        <location filename="../src/app/RtaPanel.cpp" line="747" />
        <location filename="../src/app/RtaPanel.cpp" line="825" />
        <source>Spectrum</source>
        <translation>スペクトラム</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="749" />
        <source>Resolution: %1</source>
        <translation>分解能：%1</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="750" />
        <source>Averaging: %1</source>
        <translation>アベレージ：%1</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="751" />
        <source>FFT size: %1 · Window: %2</source>
        <translation>FFT サイズ：%1 · 窓関数：%2</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="752" />
        <source>Frequency weighting: %1</source>
        <translation>周波数重み付け：%1</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="753" />
        <source>Levels: %1 (%2)</source>
        <translation>レベル：%1（%2）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="753" />
        <source>calibrated sound pressure level</source>
        <translation>校正した音圧レベル</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="754" />
        <source>0 dBFS = full-scale sine; not calibrated</source>
        <translation>0 dBFS = フルスケールのサイン波。音圧基準は未校正</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="758" />
        <source>Frames in the average: %1</source>
        <translation>アベレージのフレーム数：%1</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="827" />
        <source>Spectrogram (%1)</source>
        <translation>スペクトログラム（%1）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="844" />
        <source>Band (Hz)</source>
        <translation>バンド（Hz）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="854" />
        <source>1/3 octave band levels (%1%2)</source>
        <translation>1/3 オクターブバンドのレベル（%1%2）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="854" />
        <source>Octave band levels (%1%2)</source>
        <translation>オクターブバンドのレベル（%1%2）</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="865" />
        <source>Total 20 Hz–20 kHz</source>
        <translation>合計 20 Hz〜20 kHz</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="613" />
        <location filename="../src/app/RtaPanel.cpp" line="949" />
        <location filename="../src/app/RtaPanel.cpp" line="967" />
        <source>Spectrogram</source>
        <translation>スペクトログラム</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="953" />
        <source>Details</source>
        <translation>詳しい設定</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="959" />
        <source>1/3 octave is the usual view. Finer resolutions show more detail.</source>
        <translation>通常は 1/3 オクターブで見ます。細かくすると、より詳細に見えます。</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="960" />
        <source>Averaging steadies the display. Slow averaging is calmer but reacts later.</source>
        <translation>アベレージで表示が安定します。長くするほど安定しますが、変化への追従は遅くなります。</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="961" />
        <source>Larger sizes give finer frequency detail but react more slowly.</source>
        <translation>大きいほど周波数分解能が上がりますが、反応は遅くなります。</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="962" />
        <source>Press Measure to see the spectrum.</source>
        <translation>［測定］を押すと、スペクトラムが表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="963" />
        <source>Waiting for audio…</source>
        <translation>入力信号を待っています…</translation>
    </message>
    <message>
        <location filename="../src/app/RtaPanel.cpp" line="966" />
        <source>Spectrogram: %1</source>
        <translation>スペクトログラム：%1</translation>
    </message>
</context>
<context>
    <name>ap::app::SnapshotBar</name>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="37" />
        <source>Spectrum</source>
        <translation>スペクトラム</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="39" />
        <source>Transfer function</source>
        <translation>トランスファー</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/SnapshotBar.cpp" line="41" />
        <source>Sound level (%n meter(s))</source>
        <translation>
            <numerusform>SPL（メーター %n 個）</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="42" />
        <source>Settings only</source>
        <translation>設定のみ</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="138" />
        <location filename="../src/app/SnapshotBar.cpp" line="254" />
        <source>Snapshots</source>
        <translation>スナップショット</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="140" />
        <source>Overlay</source>
        <translation>重ねる</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="141" />
        <source>Difference</source>
        <translation>差</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="142" />
        <source>A/B</source>
        <translation>A/B</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="143" />
        <source>A: live</source>
        <translation>A：今</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="144" />
        <source>B: snapshot</source>
        <translation>B：スナップショット</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="145" />
        <location filename="../src/app/SnapshotBar.cpp" line="294" />
        <source>Restore its settings…</source>
        <translation>設定も戻す…</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="146" />
        <location filename="../src/app/SnapshotBar.cpp" line="182" />
        <source>End comparison</source>
        <translation>比較をやめる</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="162" />
        <source>＋ Take a snapshot now</source>
        <translation>＋ 今の状態を記憶</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="167" />
        <source>No snapshots yet</source>
        <translation>スナップショットはまだありません</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="169" />
        <source>Compare with</source>
        <translation>比べる</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="185" />
        <source>Manage snapshots…</source>
        <translation>スナップショットの管理…</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="224" />
        <source>Comparing with &lt;b&gt;%1&lt;/b&gt;  &lt;span style="color:%2"&gt;%3&lt;/span&gt;</source>
        <translation>比較中：&lt;b&gt;%1&lt;/b&gt;  &lt;span style="color:%2"&gt;%3&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="257" />
        <source>Snapshots kept on this computer. Each holds the measurement settings and the results of one moment.</source>
        <translation>このパソコンに記憶したスナップショットです。それぞれに、ある瞬間の測定の設定と結果が入っています。</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="291" />
        <source>Compare</source>
        <translation>比べる</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="292" />
        <source>Rename…</source>
        <translation>名前の変更…</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="293" />
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="296" />
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="319" />
        <source>Rename snapshot</source>
        <translation>スナップショットの名前の変更</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="319" />
        <source>Name:</source>
        <translation>名前：</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="329" />
        <source>Delete snapshot</source>
        <translation>スナップショットの削除</translation>
    </message>
    <message>
        <location filename="../src/app/SnapshotBar.cpp" line="329" />
        <source>Delete "%1"? This cannot be undone.</source>
        <translation>「%1」を削除しますか？元に戻せません。</translation>
    </message>
</context>
<context>
    <name>ap::app::SnapshotStore</name>
    <message>
        <location filename="../src/app/Snapshot.cpp" line="174" />
        <source>This is not an AudioProbe snapshot.</source>
        <translation>AudioProbe のスナップショットではありません。</translation>
    </message>
    <message>
        <location filename="../src/app/Snapshot.cpp" line="179" />
        <source>The snapshot was saved by a newer version of AudioProbe.</source>
        <translation>新しいバージョンの AudioProbe で保存されたスナップショットです。</translation>
    </message>
    <message>
        <location filename="../src/app/Snapshot.cpp" line="260" />
        <source>%1 (snapshot)</source>
        <translation>%1（スナップショット）</translation>
    </message>
    <message>
        <location filename="../src/app/Snapshot.cpp" line="349" />
        <source>The folder could not be created: %1</source>
        <translation>フォルダーを作れませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/Snapshot.cpp" line="415" />
        <source>Snapshot %1</source>
        <translation>スナップショット %1</translation>
    </message>
</context>
<context>
    <name>ap::app::SpectrogramView</name>
    <message>
        <location filename="../src/app/SpectrogramView.cpp" line="179" />
        <source>Colour = level (%1)</source>
        <translation>色 = レベル（%1）</translation>
    </message>
</context>
<context>
    <name>ap::app::SplCalibrationDialog</name>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="157" />
        <source>Enter the calibrator's level (for example 94).</source>
        <translation>音響校正器の音圧レベルを入力してください（例：94）。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="161" />
        <location filename="../src/app/SplCalibrationDialog.cpp" line="251" />
        <source>No sound is coming in on this input.</source>
        <translation>この入力に信号が来ていません。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="247" />
        <source>Enter the value the sound level meter shows.</source>
        <translation>騒音計に表示された値を入力してください。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="293" />
        <source>SPL calibration</source>
        <translation>音圧基準の校正</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="294" />
        <source>Input</source>
        <translation>入力</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="295" />
        <source>Sound calibrator</source>
        <translation>音響校正器</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="296" />
        <source>From the sensitivity</source>
        <translation>感度から計算</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="297" />
        <source>Sound level meter</source>
        <translation>騒音計</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="298" />
        <source>Calibrator level</source>
        <translation>校正器の音圧レベル</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="299" />
        <source>Calibrate to this level</source>
        <translation>このレベルに校正</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="300" />
        <source>Microphone sensitivity</source>
        <translation>マイクの感度</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="301" />
        <source>Interface input level at 0 dBFS</source>
        <translation>インターフェースの 0 dBFS の入力レベル</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="302" />
        <source>Input gain</source>
        <translation>入力ゲイン</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="303" />
        <source>Use this value</source>
        <translation>この値にする</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="304" />
        <source>Weighting on the meter</source>
        <translation>騒音計の重み付け</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="305" />
        <source>Value on the meter</source>
        <translation>騒音計の値</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="306" />
        <source>Match the meter</source>
        <translation>騒音計に合わせる</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="307" />
        <source>Remove calibration</source>
        <translation>校正を削除</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="308" />
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="309" />
        <source>After calibrating, do not change the input gain of this input: the levels would be wrong. Microphones that need phantom power (48 V) must have it switched on before calibrating.</source>
        <translation>校正したあとは、この入力の入力ゲインを変えないでください。値がずれます。ファンタム電源（48 V）が必要なマイクは、電源を入れてから校正します。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="320" />
        <source>Put the sound calibrator on the microphone, switch it on and wait until the level below is steady. Choose the level printed on the calibrator and press "Calibrate to this level". This is the most exact way.</source>
        <translation>音響校正器をマイクに装着して電源を入れ、下のレベルが安定するまで待ちます。校正器に記載の音圧レベルを選び、［このレベルに校正］を押します。最も正確な方法です。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="325" />
        <source>Without a calibrator: the level is calculated from the microphone's sensitivity and the interface's input level (from its manual) and gain. Gain knobs are not exact, so the result is a guide (often within a few dB).</source>
        <translation>音響校正器がないとき：マイクの感度と、インターフェースの入力レベル（取扱説明書の値）とゲインから計算します。ゲインつまみの目盛りは正確ではないので、結果は目安です（数 dB 以内のことが多い）。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="330" />
        <source>Without a calibrator: play steady noise (pink noise) from a loudspeaker, put the microphone and the sound level meter at the same place, and enter the value the meter shows (with the same weighting). The result is as good as the meter (a guide).</source>
        <translation>音響校正器がないとき：スピーカーから定常的なノイズ（ピンクノイズ）を流し、マイクと騒音計を同じ場所に置いて、騒音計の値を（同じ重み付けで）入力します。精度は騒音計しだいです（目安）。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="367" />
        <source>Not calibrated yet</source>
        <translation>まだ校正していません</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="369" />
        <source>0 dBFS = %1 dB SPL  ·  %2  ·  %3</source>
        <translation>0 dBFS ＝ %1 dB SPL  ·  %2  ·  %3</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="441" />
        <source>Press ▶ Measure first</source>
        <translation>先に ▶ 測定 を押してください</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="451" />
        <source>Too loud: lower the input gain (the sound is close to clipping).</source>
        <translation>大きすぎます：入力ゲインを下げてください（クリップ寸前です）。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="453" />
        <source>Very quiet: is the calibrator on, and phantom power switched on if the microphone needs it?</source>
        <translation>レベルが低すぎます：校正器の電源は入っていますか？ マイクに必要ならファンタム電源は入っていますか？</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="455" />
        <source>Steady: ready to calibrate.</source>
        <translation>安定しました：校正できます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="455" />
        <location filename="../src/app/SplCalibrationDialog.cpp" line="463" />
        <source>Waiting for a steady level…</source>
        <translation>レベルが安定するのを待っています…</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="463" />
        <source>Steady: ready to match.</source>
        <translation>安定しました：合わせられます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="487" />
        <source>0 dBFS = %1 dB SPL</source>
        <translation>0 dBFS ＝ %1 dB SPL</translation>
    </message>
    <message>
        <location filename="../src/app/SplCalibrationDialog.cpp" line="510" />
        <source>Remove the SPL calibration of "%1"?</source>
        <translation>「%1」の音圧基準の校正を削除しますか？</translation>
    </message>
</context>
<context>
    <name>ap::app::SplLogDialog</name>
    <message numerus="yes">
        <location filename="../src/app/SplLogDialog.cpp" line="87" />
        <source>%n s</source>
        <translation>
            <numerusform>%n 秒</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="476" />
        <source>Sound level logs</source>
        <translation>音圧レベルのログ</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="477" />
        <source>Logs</source>
        <translation>ログ</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="478" />
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="479" />
        <source>Weighting</source>
        <translation>重み付け</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="484" />
        <location filename="../src/app/SplLogDialog.cpp" line="722" />
        <source>Whole log</source>
        <translation>全体</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="485" />
        <source>Level over time</source>
        <translation>レベルの変化</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="486" />
        <source>Every interval</source>
        <translation>間隔ごと</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="487" />
        <source>Export CSV…</source>
        <translation>CSV で書き出す…</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="488" />
        <source>Save report (PDF)…</source>
        <translation>レポートを保存（PDF）…</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="489" />
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="490" />
        <source>No logs yet. On the Sound level tab, press "● Record" to start one.</source>
        <translation>ログはまだありません。SPL（音圧）タブで［● 記録］を押すと始まります。</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="518" />
        <source>The log could not be read: %1</source>
        <translation>ログを読めませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="540" />
        <source>Length %1</source>
        <translation>長さ %1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="540" />
        <source>Interval %1</source>
        <translation>間隔 %1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="552" />
        <source>not calibrated: dBFS</source>
        <translation>未校正：dBFS</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="560" />
        <location filename="../src/app/SplLogDialog.cpp" line="724" />
        <source>Input</source>
        <translation>入力</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="149" />
        <location filename="../src/app/SplLogDialog.cpp" line="167" />
        <location filename="../src/app/SplLogDialog.cpp" line="568" />
        <location filename="../src/app/SplLogDialog.cpp" line="732" />
        <source>Overload</source>
        <translation>過大入力</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="157" />
        <source>Time</source>
        <translation>時刻</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="585" />
        <location filename="../src/app/SplLogDialog.cpp" line="758" />
        <source>Yes</source>
        <translation>あり</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="585" />
        <location filename="../src/app/SplLogDialog.cpp" line="758" />
        <source>No</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="611" />
        <source>Export CSV</source>
        <translation>CSV で書き出す</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="614" />
        <source>CSV (*.csv)</source>
        <translation>CSV (*.csv)</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="620" />
        <location filename="../src/app/SplLogDialog.cpp" line="641" />
        <source>The file could not be saved: %1</source>
        <translation>ファイルを保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="630" />
        <source>Save report</source>
        <translation>レポートを保存</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="633" />
        <source>PDF (*.pdf)</source>
        <translation>PDF (*.pdf)</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="661" />
        <location filename="../src/app/SplLogDialog.cpp" line="695" />
        <source>Sound level report</source>
        <translation>音圧レベルのレポート</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="700" />
        <source>Start: %1</source>
        <translation>開始：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="700" />
        <source>End: %1</source>
        <translation>終了：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="701" />
        <source>Length: %1</source>
        <translation>長さ：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="702" />
        <source>Logging interval: %1</source>
        <translation>記録間隔：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="704" />
        <source>Audio interface: %1</source>
        <translation>オーディオインターフェース：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="708" />
        <source>no microphone registered</source>
        <translation>マイクの登録なし</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="773" />
        <source>Level over time: %1 per row (line), %2 (faint line)</source>
        <translation>レベルの変化：行ごとの %1（線）、%2（薄い線）</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="781" />
        <source>Fast and Slow time weighting, A, C and Z frequency weighting as in sound level meter standards. LAF10, LAF50 and LAF90: the A-weighted Fast level exceeded 10, 50 and 90 % of the time. Levels in dB SPL come from the SPL calibration of each input; levels in dBFS are not calibrated.</source>
        <translation>時間重み付け Fast・Slow と周波数重み付け A・C・Z は、騒音計の規格に準拠しています。LAF10・LAF50・LAF90：A 特性・Fast のレベルが、測定時間の 10・50・90 % で超えた値。dB SPL の値は各入力の音圧基準の校正によるもので、dBFS の値は校正していません。</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="801" />
        <source>Levels every %1</source>
        <translation>%1ごとのレベル</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="808" />
        <source>Start</source>
        <translation>開始</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="845" />
        <source>Units as on page 1. "!": the input was overloaded in this row.</source>
        <translation>単位は 1 ページ目のとおり。「!」：この行で過大入力がありました。</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="639" />
        <source>The report was saved:
%1</source>
        <translation>レポートを保存しました：
%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplLogDialog.cpp" line="859" />
        <source>Delete the log "%1"?</source>
        <translation>ログ「%1」を削除しますか？</translation>
    </message>
</context>
<context>
    <name>ap::app::SplPanel</name>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="81" />
        <source>%1 h</source>
        <translation>%1 時間</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="83" />
        <source>%1 min</source>
        <translation>%1分</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="84" />
        <source>%1 s</source>
        <translation>%1秒</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="135" />
        <source>Since the start</source>
        <translation>測定開始から</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="135" />
        <source>Last %1</source>
        <translation>直近 %1</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="199" />
        <source>%1-weighted</source>
        <translation>%1 特性</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="202" />
        <source>%1 · Fast</source>
        <translation>%1 · Fast</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="204" />
        <source>%1 · Slow</source>
        <translation>%1 · Slow</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="206" />
        <source>%1 · Peak (highest)</source>
        <translation>%1 · ピーク（最大）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="208" />
        <source>%1 · Leq · %2</source>
        <translation>%1 · Leq · %2</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="210" />
        <source>%1 · Maximum (Fast)</source>
        <translation>%1 · 最大（Fast）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="212" />
        <source>%1 · Minimum (Fast)</source>
        <translation>%1 · 最小（Fast）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="607" />
        <source>Fast</source>
        <translation>Fast</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="608" />
        <source>Slow</source>
        <translation>Slow</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="611" />
        <source>Frequency weighting of this meter</source>
        <translation>このメーターの周波数重み付け</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="615" />
        <source>What this meter shows: Fast or Slow time weighting, or Leq</source>
        <translation>このメーターに表示する値：時間重み付け Fast・Slow、または Leq</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="690" />
        <source>Add a meter</source>
        <translation>メーターを追加</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="690" />
        <source>Change the meter</source>
        <translation>メーターを変更</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="708" />
        <location filename="../src/app/SplPanel.cpp" line="1240" />
        <location filename="../src/app/SplPanel.cpp" line="1855" />
        <source>Input %1</source>
        <translation>入力 %1</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="710" />
        <location filename="../src/app/SplPanel.cpp" line="1767" />
        <location filename="../src/app/SplPanel.cpp" line="1852" />
        <source>Input</source>
        <translation>入力</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="713" />
        <source>Fast (the usual reading)</source>
        <translation>Fast（通常はこれ）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="714" />
        <source>Slow (calmer)</source>
        <translation>Slow（遅い応答）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="715" />
        <source>Leq (equivalent level)</source>
        <translation>Leq（等価騒音レベル）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="716" />
        <source>Maximum (Fast)</source>
        <translation>最大（Fast）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="717" />
        <source>Minimum (Fast)</source>
        <translation>最小（Fast）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="718" />
        <source>Peak (highest)</source>
        <translation>ピーク（最大）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="720" />
        <location filename="../src/app/SplPanel.cpp" line="1829" />
        <location filename="../src/app/SplPanel.cpp" line="1852" />
        <source>Reading</source>
        <translation>値</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="723" />
        <source>A (as the ear hears; the usual one)</source>
        <translation>A（聴感に近い。通常はこれ）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="724" />
        <source>C (keeps the low frequencies)</source>
        <translation>C（低域も含む）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="725" />
        <source>Z (no weighting)</source>
        <translation>Z（重み付けなし）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="727" />
        <location filename="../src/app/SplPanel.cpp" line="1096" />
        <source>Weighting</source>
        <translation>重み付け</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="733" />
        <source>Leq time</source>
        <translation>Leq の積分時間</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="735" />
        <location filename="../src/app/SplPanel.cpp" line="1293" />
        <source>Show large</source>
        <translation>大きく表示</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="774" />
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="776" />
        <source>Add</source>
        <translation>追加</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="776" />
        <source>Change</source>
        <translation>変更</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1067" />
        <source>1/1 octave</source>
        <translation>1/1 オクターブ</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1067" />
        <source>1/3 octave</source>
        <translation>1/3 オクターブ</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1072" />
        <source>Sound level meters</source>
        <translation>音圧レベルのメーター</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1073" />
        <source>Sound level graph</source>
        <translation>音圧レベルのグラフ</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1074" />
        <source>＋  Add a meter</source>
        <translation>＋  メーターを追加</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1075" />
        <source>Reset</source>
        <translation>リセット</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1076" />
        <source>Log every</source>
        <translation>記録の間隔</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1079" />
        <source>1 s</source>
        <translation>1 秒</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1080" />
        <source>10 s</source>
        <translation>10 秒</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1081" />
        <source>1 min</source>
        <translation>1 分</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1082" />
        <source>5 min</source>
        <translation>5 分</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1083" />
        <source>15 min</source>
        <translation>15 分</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1086" />
        <source>Logs…</source>
        <translation>ログ…</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1088" />
        <location filename="../src/app/SplPanel.cpp" line="2025" />
        <source>▴ Details</source>
        <translation>▴ 詳細</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1088" />
        <location filename="../src/app/SplPanel.cpp" line="2025" />
        <source>▾ Details</source>
        <translation>▾ 詳細</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1089" />
        <source>Open the meters with all their buttons, or fold them to one line each.</source>
        <translation>メーターをすべてのボタン付きで開くか、1 行ずつにたたみます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1094" />
        <location filename="../src/app/SplPanel.cpp" line="1876" />
        <source>Level over time</source>
        <translation>レベルの変化</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1095" />
        <source>Octave bands</source>
        <translation>オクターブバンド</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1097" />
        <source>Time shown</source>
        <translation>表示する時間</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1098" />
        <location filename="../src/app/SplPanel.cpp" line="1873" />
        <source>Long trend</source>
        <translation>長時間トレンド</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1104" />
        <source>Bands</source>
        <translation>帯域</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1106" />
        <source>Press ▶ Measure with at least one input set to "Measurement mic" (I/O setup) to see the sound level.</source>
        <translation>I/Oセットアップで少なくとも 1 つの入力を「測定マイク」にして、▶ 測定 を押すと、音圧レベルが表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1108" />
        <source>No meters. Press "＋ Add a meter".</source>
        <translation>メーターがありません。［＋ メーターを追加］を押してください。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1109" />
        <source>Press ▶ Measure to see the level.</source>
        <translation>▶ 測定 を押すと、レベルが表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1110" />
        <source>Press ▶ Measure to see the octave band levels.</source>
        <translation>▶ 測定 を押すと、オクターブバンドのレベルが表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1115" />
        <location filename="../src/app/SplPanel.cpp" line="1200" />
        <source>Edit</source>
        <translation>編集</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1290" />
        <source>Change…</source>
        <translation>変更…</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1291" />
        <source>Move earlier</source>
        <translation>前へ移動</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1292" />
        <source>Move later</source>
        <translation>後ろへ移動</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1297" />
        <source>Remove</source>
        <translation>削除</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1344" />
        <source>Remove meter</source>
        <translation>メーターの削除</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1344" />
        <source>Remove this meter?</source>
        <translation>このメーターを削除しますか？</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1371" />
        <source>Logging stopped (the inputs changed). The log was saved.</source>
        <translation>入力が変わったため記録を停止し、ログを保存しました。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1449" />
        <source>Sound level log</source>
        <translation>音圧レベルのログ</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1450" />
        <source>Start the measurement (▶ Measure) with at least one input set to "Measurement mic" first.</source>
        <translation>先に、少なくとも 1 つの入力を「測定マイク」にして、測定（▶ 測定）を始めてください。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1488" />
        <source>The log was saved. Press "Logs…" to look at it.</source>
        <translation>ログを保存しました。［ログ…］で見られます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1506" />
        <source>The log could not be saved: %1</source>
        <translation>ログを保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1515" />
        <source>■  Stop logging</source>
        <translation>■  記録を停止</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1515" />
        <source>●  Record</source>
        <translation>●  記録</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1519" />
        <source>Logging %1:%2:%3</source>
        <translation>記録中 %1:%2:%3</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1576" />
        <source>Measuring for %1</source>
        <translation>測定時間 %1</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1582" />
        <location filename="../src/app/SplPanel.cpp" line="1789" />
        <source>Overload during this measurement: %1</source>
        <translation>この測定中に過大入力がありました：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1587" />
        <source>Not a measurement mic now</source>
        <translation>現在は測定マイクではありません</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1605" />
        <source>Snapshot: %1</source>
        <translation>スナップショット：%1</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1610" />
        <location filename="../src/app/SplPanel.cpp" line="1691" />
        <source>SPL not calibrated</source>
        <translation>音圧基準は未校正</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1615" />
        <source>Filling: %1 of %2</source>
        <translation>途中：%1／%2</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1620" />
        <source>Overload</source>
        <translation>過大入力</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1625" />
        <source>Not in the snapshot</source>
        <translation>スナップショットにありません</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1629" />
        <source>Snapshot</source>
        <translation>スナップショット</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1632" />
        <source>Difference from the snapshot</source>
        <translation>スナップショットとの差</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1641" />
        <source>Max %1</source>
        <translation>最大 %1</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1716" />
        <source>Level over time: L%1F  (%2)</source>
        <translation>レベルの変化：L%1F  （%2）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1735" />
        <source>1/3 octave bands: %1-weighted  (%2)</source>
        <translation>1/3 オクターブバンド：%1 特性  （%2）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1736" />
        <source>Octave bands: %1-weighted  (%2)</source>
        <translation>オクターブバンド：%1 特性  （%2）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1766" />
        <source>Long trend: statistics over the last %1 (%2)</source>
        <translation>長い流れ：直近 %1 の統計（%2）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1767" />
        <source>Max</source>
        <translation>最大</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1772" />
        <source>From the 1 s values of the long trend. L10, L50, L90: the level exceeded 10, 50 and 90 % of the time. Max: the highest Fast level.</source>
        <translation>長い流れの 1 秒ごとの値から求めます。L10・L50・L90：時間の 10・50・90 % で超えていたレベル。最大：Fast の最大値。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1783" />
        <source>Sound level</source>
        <translation>SPL（音圧）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1784" />
        <source>Measuring time: %1 (since the last reset)</source>
        <translation>測定時間：%1（最後のリセットから）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1789" />
        <source>Overload: none</source>
        <translation>過大入力：なし</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1791" />
        <source>A sound level log is being recorded (interval %1).</source>
        <translation>音圧レベルのログを記録中です（間隔 %1）。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1793" />
        <source>%1: %2</source>
        <translation>%1：%2</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1794" />
        <source>dB SPL (calibration %1 dB at 0 dBFS)</source>
        <translation>dB SPL（校正：0 dBFS = %1 dB）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1795" />
        <source>dBFS (SPL not calibrated)</source>
        <translation>dBFS（音圧基準は未校正）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1828" />
        <source>All readings</source>
        <translation>すべての読み値</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1846" />
        <source>F = Fast, S = Slow: the value at the time of the report. eq, max, min and peak: since the last reset.</source>
        <translation>F = Fast、S = Slow：レポート作成時の値。eq・max・min・peak：最後のリセットからの値。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1851" />
        <source>Meters on the screen</source>
        <translation>画面のメーター</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1852" />
        <source>Value</source>
        <translation>値</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1877" />
        <source>Band levels</source>
        <translation>帯域ごとのレベル</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1889" />
        <source>Band (Hz)</source>
        <translation>バンド（Hz）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1903" />
        <source>Octave band levels, %1-weighted (%2)</source>
        <translation>オクターブバンドのレベル、%1 特性（%2）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1903" />
        <source>1/3 octave band levels, %1-weighted (%2)</source>
        <translation>1/3 オクターブバンドのレベル、%1 特性（%2）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1915" />
        <source>Band levels with Slow averaging, at the time of the report.</source>
        <translation>バンドレベルは Slow 相当の平均で、レポート作成時の値です。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1944" />
        <source>Long trend: L%1eq per %2  (%3)</source>
        <translation>長時間トレンド：%2 ごとの L%1eq（%3）</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="1946" />
        <source>The long trend starts after the first seconds of measuring.</source>
        <translation>長時間トレンドは、測定を始めて数秒後から表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="2000" />
        <source>L%1eq &lt;b&gt;%2&lt;/b&gt; &amp;nbsp; Max &lt;b&gt;%3&lt;/b&gt; &amp;nbsp; L10 &lt;b&gt;%4&lt;/b&gt; &amp;nbsp; L50 &lt;b&gt;%5&lt;/b&gt; &amp;nbsp; L90 &lt;b&gt;%6&lt;/b&gt;</source>
        <translation>L%1eq &lt;b&gt;%2&lt;/b&gt; &amp;nbsp; 最大 &lt;b&gt;%3&lt;/b&gt; &amp;nbsp; L10 &lt;b&gt;%4&lt;/b&gt; &amp;nbsp; L50 &lt;b&gt;%5&lt;/b&gt; &amp;nbsp; L90 &lt;b&gt;%6&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="2007" />
        <source>Statistics of the long trend appear after the first seconds of measuring.</source>
        <translation>長時間トレンドの統計値は、測定を始めて数秒後から表示されます。</translation>
    </message>
    <message>
        <location filename="../src/app/SplPanel.cpp" line="2008" />
        <source>Over the last %1 (%2):</source>
        <translation>直近 %1 の値（%2）：</translation>
    </message>
</context>
<context>
    <name>ap::app::TimerDialog</name>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="193" />
        <source>Transfer function: capture traces</source>
        <translation>トランスファー：トレースを取り込む</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="194" />
        <source>Spectrum: save the band levels</source>
        <translation>スペクトラム：バンドレベルを保存する</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="195" />
        <source>Impulse response: measure again and again</source>
        <translation>インパルス応答：測定を繰り返す</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="196" />
        <source>Sound level: record a log at set times</source>
        <translation>音圧レベル：設定した時刻にログを記録する</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/TimerDialog.cpp" line="205" />
        <source>Every %n second(s)</source>
        <translation>
            <numerusform>%n 秒ごと</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/TimerDialog.cpp" line="205" />
        <source>Every %n minute(s)</source>
        <translation>
            <numerusform>%n 分ごと</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/TimerDialog.cpp" line="206" />
        <source>Every %n hour(s)</source>
        <translation>
            <numerusform>%n 時間ごと</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="251" />
        <source>Every time, the present result of every shown measurement mic is added to the traces and saved as CSV. The first capture is one interval after the start.</source>
        <translation>毎回、表示している測定マイクの現在の結果をトレースに追加し、CSV にも保存します。最初の取り込みは、開始から 1 間隔後です。</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="255" />
        <source>Every time, the 1/3 octave and octave band levels of every input are saved as one CSV file. The first one is one interval after the start.</source>
        <translation>毎回、すべての入力の 1/3 オクターブとオクターブのバンドレベルを、1 つの CSV ファイルに保存します。最初の保存は、開始から 1 間隔後です。</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="259" />
        <source>The impulse response is measured with the settings of its tab: the sweep (or noise) comes out of the loudspeakers every time. Each result is saved as WAV, and its values are added to one table (CSV). The first measurement starts at once.</source>
        <translation>インパルス応答のタブの設定で測定します。毎回、スピーカーからスイープ（またはノイズ）が出ます。結果は 1 回ごとに WAV で保存し、値を 1 つの表（CSV）に追加していきます。最初の測定はすぐに始まります。</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="264" />
        <source>A sound level log, with the interval chosen on the Sound level tab, is started and stopped at these times. Open it afterwards with Logs… on that tab.</source>
        <translation>SPL（音圧）タブで選んだ間隔のログを、この時刻に開始・停止します。あとで、そのタブの［ログ…］で開けます。</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="274" />
        <source>Folder for the timer</source>
        <translation>タイマーの保存先</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="311" />
        <source>■  Stop</source>
        <translation>■  停止</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="311" />
        <source>▶  Start</source>
        <translation>▶  開始</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="314" />
        <source>Not running</source>
        <translation>停止中</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="317" />
        <source>Saving in: %1</source>
        <translation>保存先：%1</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="330" />
        <source>Timer</source>
        <translation>タイマー</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="331" />
        <source>Measurement</source>
        <translation>測定</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="332" />
        <source>Interval</source>
        <translation>間隔</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="333" />
        <source>Number of times</source>
        <translation>回数</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="334" />
        <source> times</source>
        <translation> 回</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="335" />
        <source>Start</source>
        <translation>開始</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="336" />
        <source>End</source>
        <translation>終了</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="337" />
        <source>Folder</source>
        <translation>保存先</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="338" />
        <source>Change…</source>
        <translation>変更…</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="339" />
        <source>Now</source>
        <translation>現在の状態</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="340" />
        <source>Open the folder</source>
        <translation>フォルダーを開く</translation>
    </message>
    <message>
        <location filename="../src/app/TimerDialog.cpp" line="341" />
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
</context>
<context>
    <name>ap::app::TracesPanel</name>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="105" />
        <source>Click to rename.</source>
        <translation>クリックすると名前を変えられます。</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="113" />
        <source>Show</source>
        <translation>表示</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="120" />
        <source>Export…</source>
        <translation>書き出し…</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="124" />
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="128" />
        <source>Delete trace</source>
        <translation>トレースの削除</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="128" />
        <source>Delete "%1"?</source>
        <translation>「%1」を削除しますか？</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="138" />
        <source>delay %1 ms</source>
        <translation>ディレイ %1 ms</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="143" />
        <source>No traces yet. Press "＋ Capture" to keep the current result for comparison.</source>
        <translation>トレースはまだありません。［＋ 取り込み］を押すと、現在の結果を保持して、あとで比較できます。</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="145" />
        <source>Import…</source>
        <translation>読み込み…</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="146" />
        <source>Average / difference…</source>
        <translation>平均・差分…</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="160" />
        <location filename="../src/app/TracesPanel.cpp" line="168" />
        <source>Import a trace</source>
        <translation>トレースの読み込み</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="161" />
        <source>Text and CSV files (*.txt *.csv *.frd *.dat);;All files (*)</source>
        <translation>テキスト・CSV ファイル (*.txt *.csv *.frd *.dat);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="168" />
        <source>The file could not be read: %1</source>
        <translation>ファイルを読めませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="185" />
        <source>CSV (*.csv)</source>
        <translation>CSV (*.csv)</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="185" />
        <source>Text (*.txt)</source>
        <translation>テキスト (*.txt)</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="187" />
        <location filename="../src/app/TracesPanel.cpp" line="195" />
        <source>Export the trace</source>
        <translation>トレースの書き出し</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="195" />
        <source>The file could not be saved: %1</source>
        <translation>ファイルを保存できませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="204" />
        <location filename="../src/app/TracesPanel.cpp" line="271" />
        <location filename="../src/app/TracesPanel.cpp" line="278" />
        <source>Average / difference</source>
        <translation>平均・差分</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="208" />
        <source>Average of the ticked traces</source>
        <translation>チェックしたトレースの平均</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="209" />
        <source>Difference of two traces</source>
        <translation>2 本のトレースの差</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="233" />
        <source>The result is added as a new trace. The difference shows how much the first trace is above the second (dB) at each frequency.</source>
        <translation>結果は新しいトレースとして追加されます。差分は、周波数ごとに 1 本目が 2 本目より何 dB 大きいかを示します。</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="244" />
        <source>Add the trace</source>
        <translation>トレースを追加</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="271" />
        <source>Tick at least two traces.</source>
        <translation>2 本以上にチェックを入れてください。</translation>
    </message>
    <message>
        <location filename="../src/app/TracesPanel.cpp" line="278" />
        <source>Choose two different traces.</source>
        <translation>違う 2 本のトレースを選んでください。</translation>
    </message>
</context>
<context>
    <name>ap::app::TransferPanel</name>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1229" />
        <source>not found</source>
        <translation>見つかりません</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1149" />
        <location filename="../src/app/TransferPanel.cpp" line="1231" />
        <source>%1 ms</source>
        <translation>%1 ms</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="796" />
        <source>To measure a transfer function, set one input to "Reference signal" and at least one to "Measurement mic" in I/O setup.</source>
        <translation>トランスファーを測定するには、I/Oセットアップで、入力の 1 つを「リファレンス」に、1 つ以上を「測定マイク」にしてください。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="799" />
        <source>Waiting for sound. Press ▶ Generate in the signal generator.</source>
        <translation>信号を待っています。シグナルジェネレーターの［▶ 出力］を押してください。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="883" />
        <source>Capture</source>
        <translation>取り込み</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="883" />
        <source>There is no result to capture yet. Start the measurement and the signal generator first.</source>
        <translation>取り込める結果がまだありません。先に測定を始め、シグナルジェネレーターを出力してください。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="976" />
        <source>Transfer function</source>
        <translation>トランスファー</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="977" />
        <source>none</source>
        <translation>なし</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="981" />
        <source>Reference signal: %1</source>
        <translation>リファレンス：%1</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="982" />
        <source>Smoothing: %1 · Averaging: %2 · FFT size: %3</source>
        <translation>スムージング：%1 · アベレージ：%2 · FFT サイズ：%3</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="984" />
        <source>Delay: %1</source>
        <translation>ディレイ：%1</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="984" />
        <source>followed automatically</source>
        <translation>自動で追従</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="984" />
        <source>fixed</source>
        <translation>固定</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="991" />
        <source>%1 (present result)</source>
        <translation>%1（現在の結果）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="992" />
        <source>%1: delay %2 ms · %3 frames averaged · %4%5</source>
        <translation>%1：ディレイ %2 ms · アベレージ %3 フレーム · %4%5</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="995" />
        <source>no microphone registered</source>
        <translation>マイクの登録なし</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1025" />
        <source>Time of the values: the traces shown (measured at the time in the table of traces).</source>
        <translation>値の時間：表示しているトレースの値です（測定日時はトレースの表にあります）。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1055" />
        <source>Traces shown</source>
        <translation>表示しているトレース</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1056" />
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1056" />
        <source>Measured</source>
        <translation>測定日時</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1056" />
        <source>Microphone</source>
        <translation>マイク</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1056" />
        <source>Calibration</source>
        <translation>校正</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1056" />
        <source>Delay (ms)</source>
        <translation>ディレイ（ms）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1057" />
        <source>Frames</source>
        <translation>フレーム数</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1071" />
        <source>Magnitude per octave band (dB)</source>
        <translation>オクターブバンドごとのマグニチュード（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1072" />
        <location filename="../src/app/TransferPanel.cpp" line="1091" />
        <source>Band (Hz)</source>
        <translation>バンド（Hz）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1090" />
        <source>%1: values per 1/3 octave band</source>
        <translation>%1：1/3 オクターブバンドごとの値</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1091" />
        <source>Magnitude (dB)</source>
        <translation>マグニチュード（dB）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1091" />
        <source>Phase (°)</source>
        <translation>位相（°）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1097" />
        <source>Magnitude: power average of the frequency response in the band, after the microphone correction. Phase: of the sum in the band. Coherence: mean in the band (1 = fully explained by the reference).</source>
        <translation>マグニチュード：バンド内の周波数特性のパワー平均（マイクの補正後）。位相：バンド内の合成の位相。コヒーレンス：バンド内の平均（1 = リファレンスですべて説明できる）。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1105" />
        <source>Magnitude: live − snapshot</source>
        <translation>マグニチュードの差：今 − スナップショット</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1106" />
        <source>Phase: live − snapshot</source>
        <translation>位相の差：今 − スナップショット</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1124" />
        <source>Smoothing</source>
        <translation>スムージング</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1125" />
        <source>Averaging</source>
        <translation>アベレージ</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1126" />
        <source>Restart average</source>
        <translation>アベレージをリセット</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1127" />
        <source>Delay</source>
        <translation>ディレイ</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1128" />
        <source>Auto</source>
        <translation>自動</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1129" />
        <source>Follow changes of the delay automatically (e.g. when the mic is moved).</source>
        <translation>ディレイの変化に自動で追従します（マイクを動かしたときなど）。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1130" />
        <source>Find delay</source>
        <translation>ディレイ測定</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1131" />
        <source>Measure the delay between the reference signal and the mic now.</source>
        <translation>リファレンスとマイクの間のディレイを、今すぐ測定します。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1132" />
        <source>Time the sound needs from the reference signal to the mic. The reference is delayed by this much so that both line up.</source>
        <translation>リファレンスからマイクまで、音が届くのにかかる時間です。リファレンスをこの分だけ遅らせて、時間軸をそろえます。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1134" />
        <source>Details</source>
        <translation>詳しい設定</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1135" />
        <source>FFT size</source>
        <translation>FFT サイズ</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1136" />
        <source>Magnitude range</source>
        <translation>マグニチュードの表示範囲</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1137" />
        <source>Graphs</source>
        <translation>グラフ</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1141" />
        <source>Coherence on magnitude</source>
        <translation>コヒーレンスをマグニチュードに重ねる</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1142" />
        <source>Draws the coherence on the magnitude graph too (dashed, right-hand axis 0–100 %).</source>
        <translation>コヒーレンスをマグニチュードのグラフにも描きます（点線、右側の軸が 0〜100 %）。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1143" />
        <source>RTA</source>
        <translation>RTA</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1144" />
        <source>Shows the spectrum (RTA) of the inputs under the transfer graphs.</source>
        <translation>入力のスペクトラム（RTA）を、トランスファーのグラフの下に表示します。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1051" />
        <location filename="../src/app/TransferPanel.cpp" line="1145" />
        <location filename="../src/app/TransferPanel.cpp" line="1286" />
        <source>Spectrum (RTA)</source>
        <translation>スペクトラム（RTA）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1147" />
        <source>Transfer function: spectrum (RTA)</source>
        <translation>トランスファー：スペクトラム（RTA）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1171" />
        <source>Short (0.25 s)</source>
        <translation>短い（0.25 秒）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1172" />
        <source>Medium (1 s)</source>
        <translation>標準（1 秒）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1173" />
        <source>Long (4 s)</source>
        <translation>長い（4 秒）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1213" />
        <source>Transfer function: the reference input (%1) receives almost no signal (%2 dBFS), so the graphs mean nothing. Connect the signal that goes to the speaker also to this input (a loopback cable from the output, or the mixer's send), and start the signal generator.</source>
        <translation>トランスファー：リファレンスの入力（%1）に信号がほとんど来ていません（%2 dBFS）。このままではグラフに意味がありません。スピーカーへ送る信号を、この入力にも入れてください（出力からのループバックケーブル、またはミキサーの送り）。そのうえでシグナルジェネレーターを出力します。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1219" />
        <source>Transfer function: the coherence is very low (%1 %), so the graphs are not reliable. The mic does not hear the reference signal: check that the speaker plays it, that the mic and the reference are the right inputs, and that the delay is found.</source>
        <translation>トランスファー：コヒーレンスが非常に低く（%1 %）、グラフは信頼できません。マイクがリファレンスの信号を拾っていません。スピーカーから出ているか、マイクとリファレンスの入力が正しいか、ディレイが検出されているかを確認してください。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1045" />
        <location filename="../src/app/TransferPanel.cpp" line="1109" />
        <location filename="../src/app/TransferPanel.cpp" line="1138" />
        <source>Phase</source>
        <translation>位相</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1047" />
        <location filename="../src/app/TransferPanel.cpp" line="1091" />
        <location filename="../src/app/TransferPanel.cpp" line="1139" />
        <location filename="../src/app/TransferPanel.cpp" line="1155" />
        <source>Coherence</source>
        <translation>コヒーレンス</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1140" />
        <source>Impulse response</source>
        <translation>インパルス応答</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1049" />
        <location filename="../src/app/TransferPanel.cpp" line="1150" />
        <source>Impulse response (after the delay)</source>
        <translation>インパルス応答（ディレイ補正後）</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1151" />
        <source>How reliable the result is at each frequency (100 % = fully reliable). Low values mean noise, reverberation or a missing signal.</source>
        <translation>周波数ごとの結果の信頼性です（100 % ＝ 十分に信頼できる）。低い所は、ノイズ・残響・信号不足などの影響を受けています。</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1043" />
        <location filename="../src/app/TransferPanel.cpp" line="1108" />
        <source>Magnitude</source>
        <translation>マグニチュード</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1156" />
        <source>Transfer function: magnitude</source>
        <translation>トランスファー：マグニチュード</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1157" />
        <source>Transfer function: phase</source>
        <translation>トランスファー：位相</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1158" />
        <source>Transfer function: coherence</source>
        <translation>トランスファー：コヒーレンス</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1159" />
        <source>Transfer function: impulse response</source>
        <translation>トランスファー：インパルス応答</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1168" />
        <source>1/%1 octave</source>
        <translation>1/%1 オクターブ</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1170" />
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/TransferPanel.cpp" line="1174" />
        <location filename="../src/app/TransferPanel.cpp" line="1175" />
        <source>Last %n frame(s)</source>
        <translation>
            <numerusform>直近 %n 回</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1176" />
        <source>Until reset</source>
        <translation>リセットまで累積</translation>
    </message>
    <message>
        <location filename="../src/app/TransferPanel.cpp" line="1179" />
        <source>±%1 dB</source>
        <translation>±%1 dB</translation>
    </message>
</context>
<context>
    <name>ap::app::TransferReadout</name>
    <message>
        <location filename="../src/app/TransferReadout.cpp" line="90" />
        <source>Mic level</source>
        <translation>マイクのレベル</translation>
    </message>
    <message>
        <location filename="../src/app/TransferReadout.cpp" line="91" />
        <source>Reference level</source>
        <translation>リファレンスのレベル</translation>
    </message>
    <message>
        <location filename="../src/app/TransferReadout.cpp" line="92" />
        <source>Delay</source>
        <translation>ディレイ</translation>
    </message>
    <message>
        <location filename="../src/app/TransferReadout.cpp" line="103" />
        <source>Point at a graph to read its values here.</source>
        <translation>グラフの上にマウスを置くと、その周波数の値がここに表示されます。</translation>
    </message>
</context>
<context>
    <name>ap::app::WaterfallView</name>
    <message>
        <location filename="../src/app/WaterfallView.cpp" line="184" />
        <source>Colour = time after the start (ms)</source>
        <translation>色 = 始まりからの時間（ms）</translation>
    </message>
</context>
<context>
    <name>ap::app::WebViewerDialog</name>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="195" />
        <source>The web viewer could not start on port %1: %2. Choose another port.</source>
        <translation>ポート %1 で Web ビューアを始められませんでした：%2。別のポートを選んでください。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="205" />
        <source>■  Stop</source>
        <translation>■  停止</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="205" />
        <source>▶  Start</source>
        <translation>▶  開始</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/app/WebViewerDialog.cpp" line="223" />
        <source>%n browser(s)</source>
        <translation>
            <numerusform>%n 台</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="224" />
        <source>This computer has no network address: connect it to a network.</source>
        <translation>このパソコンにネットワークアドレスがありません。ネットワークに接続してください。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="179" />
        <source>The temporary firewall permission was not removed: %1</source>
        <translation>一時的なファイアウォールの許可を取り消せませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="189" />
        <source>The certificate for HTTPS could not be made: %1</source>
        <translation>HTTPS の証明書を作れませんでした：%1</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="211" />
        <source>Self-signed. SHA-256: %1</source>
        <translation>自己署名。SHA-256：%1</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="225" />
        <source>Open the address in a browser on the same network, or scan the QR code. The browser warns once about the certificate: continue to the page. The web viewer stops when AudioProbe closes.</source>
        <translation>同じネットワークの機器のブラウザでアドレスを開くか、QR コードを読み取ります。最初に証明書の警告が出たら、ページへ進んでください。AudioProbe を閉じると Web ビューアも止まります。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="232" />
        <source>Off. Nobody can see the measurement from another device.</source>
        <translation>停止中。ほかの機器からは測定を見られません。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="244" />
        <source>Not allowed by AudioProbe. If Windows asked and you allowed it, nothing more is needed.</source>
        <translation>AudioProbe からは許可していません。Windows の確認で許可した場合は、このままで使えます。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="247" />
        <source>Allowed until the web viewer stops (all networks).</source>
        <translation>Web ビューアを止めるまで許可しています（すべてのネットワーク）。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="250" />
        <source>Always allowed (private and domain networks).</source>
        <translation>常に許可しています（プライベートとドメインのネットワーク）。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="281" />
        <source>Web viewer</source>
        <translation>Web ビューア</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="282" />
        <source>See the sound level, the spectrum and the transfer function in a browser on a phone, tablet or computer on the same network (LAN), and capture traces or start a log from there. The signal generator and the measurement are only controlled here.</source>
        <translation>同じネットワーク（LAN）のスマートフォン・タブレット・パソコンのブラウザで、音圧レベル・スペクトラム・トランスファーを見られます。そこからトレースの取り込みやログの記録もできます。シグナルジェネレーターと測定の操作は、この画面だけで行います。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="285" />
        <source>Port</source>
        <translation>ポート</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="286" />
        <source>Connection code</source>
        <translation>接続コード</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="287" />
        <source>Address</source>
        <translation>アドレス</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="288" />
        <source>Looking now</source>
        <translation>接続中の機器</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="289" />
        <source>Certificate</source>
        <translation>証明書</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="290" />
        <source>Windows firewall</source>
        <translation>Windows ファイアウォール</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="291" />
        <source>Allow for now</source>
        <translation>一時的に許可</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="292" />
        <source>Lets browsers in until the web viewer stops. Windows asks for administrator rights.</source>
        <translation>Web ビューアを止めるまでブラウザを通します。Windows が管理者の権限を求めます。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="293" />
        <source>Always allow</source>
        <translation>常に許可</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="294" />
        <source>Lets browsers in on private networks from now on. Windows asks for administrator rights.</source>
        <translation>これから先、プライベート ネットワークのブラウザを通します。Windows が管理者の権限を求めます。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="295" />
        <source>Remove permission</source>
        <translation>許可を取り消す</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="296" />
        <source>Removes the firewall rule of AudioProbe. Windows asks for administrator rights.</source>
        <translation>AudioProbe のファイアウォールのルールを削除します。Windows が管理者の権限を求めます。</translation>
    </message>
    <message>
        <location filename="../src/app/WebViewerDialog.cpp" line="298" />
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
</context>
<context>
    <name>ap::app::firewall</name>
    <message>
        <location filename="../src/app/FirewallWin.cpp" line="58" />
        <source>Windows did not give administrator rights.</source>
        <translation>Windows で管理者の権限が得られませんでした。</translation>
    </message>
    <message>
        <location filename="../src/app/FirewallWin.cpp" line="59" />
        <source>Windows error %1.</source>
        <translation>Windows のエラー %1。</translation>
    </message>
    <message>
        <location filename="../src/app/FirewallWin.cpp" line="70" />
        <source>The firewall rule could not be changed (%1).</source>
        <translation>ファイアウォールのルールを変えられませんでした（%1）。</translation>
    </message>
</context>
<context>
    <name>ap::app::tracetools</name>
    <message>
        <location filename="../src/app/TraceTools.cpp" line="107" />
        <source>No frequency and level columns were found.</source>
        <translation>周波数とレベルの列が見つかりませんでした。</translation>
    </message>
    <message>
        <location filename="../src/app/TraceTools.cpp" line="149" />
        <source>Imported from %1</source>
        <translation>%1 から読み込み</translation>
    </message>
    <message>
        <location filename="../src/app/TraceTools.cpp" line="177" />
        <source>Average of %n trace(s)</source>
        <translation>%n 本のトレースの平均</translation>
    </message>
</context>
<context>
    <name>ap::app::wav</name>
    <message>
        <location filename="../src/app/WavFile.cpp" line="86" />
        <source>This is not a WAV file.</source>
        <translation>WAV ファイルではありません。</translation>
    </message>
    <message>
        <location filename="../src/app/WavFile.cpp" line="111" />
        <source>The WAV file has no audio data.</source>
        <translation>WAV ファイルにオーディオデータがありません。</translation>
    </message>
    <message>
        <location filename="../src/app/WavFile.cpp" line="115" />
        <source>This kind of WAV file cannot be read (%1-bit, format %2).</source>
        <translation>この種類の WAV ファイルは読めません（%1 ビット、形式 %2）。</translation>
    </message>
</context>
</TS>