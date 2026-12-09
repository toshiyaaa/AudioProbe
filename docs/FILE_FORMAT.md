# AudioProbe — 保存形式の設計（段階 0、2026-12-07）

保存したデータが、将来の版でも必ず開けるようにするため、最初の版から次の形にする。

## 共通の決まり

- すべての保存ファイルは **UTF-8 の JSON**。先頭に必ず形式の識別子と版番号を持つ
  ```json
  { "format": "audioprobe-<種類>", "version": 1, "app": "AudioProbe 0.1.0", "saved": "2026-12-07T12:34:56Z", ... }
  ```
- `format` の名前は一度決めたら変えない。`version` は整数で、形を本当に変えたときだけ上げる
- 読み込みは、過去のすべての `version` を受け付ける。古い版は読み込むときに新しい形に変換する（元のファイルは、利用者が保存するまで書き換えない）
- 知らない項目は消さずに残す（新しい版で保存したファイルを古い版で開いて保存しても、項目が消えないように）
- 新しい項目は「なくても動く」ようにし、ない場合の既定値を決めておく
- 数値の単位はキーの名前に入れる（例：`frequencyHz`、`levelDb`、`delayMs`）。dB の基準（dBFS、dB SPL など）も書く
- 大きな数列（スペクトル・インパルス応答）は、JSON の中に数値の配列で持つ。大きすぎる場合は、同じ名前の WAV などを横に置いて参照する（段階 6 で決める）
- 版ごとの見本ファイルを `tests/fixtures/` に置き、互換性テストで毎回開けることを確かめる。見本は、今のアプリに合わせて書き換えない

## ファイルの種類

| 種類 | `format` | 拡張子 | 中身 | 作る段階 |
|---|---|---|---|---|
| 設定 | `audioprobe-settings` | （アプリの設定フォルダ） | 言語・テーマ・機器の選択・チャンネルの役割 | 1 |
| マイクのプロファイル | `audioprobe-mic` | `.apmic` | マイクの情報・感度・周波数ごとの補正値・校正のしかた | 4 |
| トレース | `audioprobe-trace` | `.aptrace` | 1つの測定結果（周波数・振幅・位相・コヒーレンス）と測った条件 | 3 |
| セッション | `audioprobe-session` | `.apsession` | 測定の設定・画面の並び・トレースの一覧 | 6 |
| SPL ログ | `audioprobe-spllog` | `.apspl` | 音圧レベルの記録 | 4 |
| スナップショット | `audioprobe-snapshot` | `.apsnap` | ある瞬間の測定の設定と結果（スペクトラム・トランスファー・SPL のメーター） | 8 |
| スナップショットのレポート | `audioprobe-snapshot-report` | `.apreport` | スナップショットを取った瞬間の、結果のある測定（インパルス応答を除く）のレポートの内容 | 8 |

- 画面の言語・機器の選択のような小さな設定は、Qt の設定（QSettings）に保存する。キーの名前は変えない

| キー | 内容 |
|---|---|
| `ui/language` | 画面の言語（`en`・`ja`） |
| `ui/firstRunDone` | 初回の案内を終えたか |
| `calibration/remindMonths` | 校正のし直しをすすめるまでの月数（0 = すすめない、初期値 12） |
| `audio/api` | 音の窓口（RtAudio の API 名。例：`pulse`、`alsa`、`jack`、`wasapi`、`asio`） |
| `audio/inputDevice`・`audio/outputDevice` | 機器の名前（空＝使わない） |
| `audio/sampleRate`・`audio/bufferFrames` | サンプリング周波数（Hz）、バッファの大きさ（サンプル） |
| `inputs/<機器名>/<番号>/name`・`role` | 入力の名前（空＝既定の名前）と使い方（0＝使わない、1＝測定マイク、2＝基準信号）。番号は 1 から |
| `inputs/<機器名>/<番号>/mic` | その入力のマイク（マイクのプロファイルの ID。空＝なし） |
| `inputs/<機器名>/<番号>/splOffset`・`splMethod`・`splDate` | 音圧基準の校正：0 dBFS が何 dB SPL か、校正のしかた（1 音響校正器、2 感度から計算、3 騒音計に合わせる）、校正した日時（ISO 8601、UTC）。ないとき＝未校正 |
| `outputs/<機器名>/<番号>/name` | 出力の名前 |
| `outputs/<機器名>/generator` | シグナルジェネレーターの出力先（ビット n ＝ 出力 n+1） |

| `rta/resolution` | 細かさ（1・3・6・12・24・48 ＝ 1/N オクターブ、0 ＝ FFT） |
| `rta/average` | 平均の選択肢の番号（0 なし、1〜3 指数 0.25/1/4 秒、4・5 直近 8/32 回、6 リセットまで） |
| `rta/fftSize`・`rta/window`・`rta/weighting` | FFT の大きさ、窓関数（0 ハン、1 ブラックマン・ハリス、2 フラットトップ、3 矩形）、重み付け（0 Z、1 A、2 C） |
| `rta/rangeBottom` | 表示範囲の下限（dB） |
| `rta/spectrogram`・`rta/spectrogramInput` | スペクトログラムの表示、対象の入力（0 から） |
| `rta/detailsOpen` | 詳しい設定を開いているか |
| `rta/show/<番号>`・`rta/showAverage` | 表示する入力（番号は 1 から）、マイクの平均の表示 |
| `ui/mode` | 開いている欄（0 スペクトラム、1 伝達関数、2 音圧レベル、3 インパルス応答） |
| `transfer/smoothing` | スムージング（3・6・12・24・48 ＝ 1/N オクターブ） |
| `transfer/average` | 平均の選択肢の番号（`rta/average` と同じ並び） |
| `transfer/fftSize` | FFT の大きさ（8192〜65536、既定 16384） |
| `transfer/range` | 振幅の表示範囲（±15・±30・±60 dB） |
| `transfer/autoDelay` | ディレイを自動で合わせるか |
| `transfer/detailsOpen`・`transfer/showPhase`・`transfer/showCoherence` | 詳しい設定の開閉、位相・コヒーレンスのグラフの表示 |
| `transfer/showImpulse` | インパルス応答のグラフを出すか |
| `transfer/impulseSpanMs` | インパルス応答のグラフの時間（ms：20・50・100・200・500） |
| `spl/logInterval` | 音圧レベルのログの間隔（秒：1・10・60・300・900） |
| `impulse/sweepSeconds` | 測定の信号の長さ（秒：1・2・5・10・20） |
| `impulse/tailSeconds` | 減衰を待つ時間（秒：1・2・4・8） |
| `impulse/signal` | 測定の信号（0 スイープ、1 ピンクノイズ） |
| `impulse/fraction` | 帯域（1 オクターブ、3 は 1/3 オクターブ、0 は自分で決めた帯域） |
| `impulse/customBands` | 自分で決めた帯域（「低い周波数-高い周波数」をコンマで区切った文字列。例：`100-400, 400-1.6k`） |
| `impulse/view` | グラフの表示（0 減衰、1 波形、2 ウォーターフォール） |
| `impulse/folder` | WAV を開く・保存するときのフォルダー |
| `spl/meters` | 音圧レベルのメーターの並び（文字列のリスト。1 つが `入力,値,重み付け,秒,大きさ`：入力は 0 から数えた入力番号、値は 0 Fast・1 Slow・2 ピーク・3 Leq・4 最大（Fast）・5 最小（Fast）、重み付けは 0 Z・1 A・2 C、秒は Leq の直近の時間（0＝測定の始めから）、大きさは 1 で大きく表示）。ないときは測定マイクから既定の並びを作る |
| `spl/graph`・`spl/graphWeighting`・`spl/graphSpan`・`spl/bands`・`spl/splitter` | 音圧レベルの下のグラフ（0 レベルの変化、1 オクターブ帯域）、その重み付け、表示する時間（秒）、帯域（1・3）、メーターとグラフの境目 |
| `spl/maxInputLevel`・`spl/maxInputUnit`・`spl/gain` | 感度から音圧を計算するときに入れた値（0 dBFS の入力レベル、その単位 0 dBu・1 dBV、入力ゲイン dB） |
| `mics/lastFolder` | マイク・校正ファイル・資料を最後に開いたフォルダ |

- `<機器名>` はパーセントエンコードする（`/` をグループの区切りにしないため）

## トレース（`audioprobe-trace`、版 1）

伝達関数の結果を 1 つずつ保存する。置き場所はアプリのデータフォルダの `traces/`（1 トレース＝ 1 ファイル、拡張子 `.aptrace`）。見本：`tests/fixtures/trace_v1.aptrace`。

| キー | 型 | 内容 |
|---|---|---|
| `name` | 文字列 | 画面に出す名前 |
| `color` | 文字列 | 線の色（`#rrggbb`） |
| `visible` | 真偽 | グラフに表示するか（ない場合は `true`） |
| `measured` | 文字列 | 測った日時（ISO 8601、UTC） |
| `measurement.type` | 文字列 | `transfer` |
| `measurement.device` | 文字列 | 機器の名前 |
| `measurement.reference`・`measurement.mic` | 文字列 | 基準信号と測定マイクの入力の名前 |
| `measurement.sampleRateHz` | 数値 | サンプリング周波数 |
| `measurement.fftSize` | 数値 | FFT の大きさ |
| `measurement.averageFrames` | 数値 | 平均したフレームの数 |
| `measurement.delayMs` | 数値 | 合わせたディレイ（ミリ秒） |
| `data.binSpacingHz` | 数値 | 配列の 1 つ分の周波数の幅（Hz）。要素 k の周波数は `k × binSpacingHz` |
| `data.magnitudeReference` | 文字列 | 振幅の基準（基準信号に対する dB） |
| `data.magnitudeDb` | 数値の配列 | 振幅（dB） |
| `data.phaseDeg` | 数値の配列 | 位相（度、−180〜180） |
| `data.coherence` | 数値の配列 | コヒーレンス（0〜1） |

- 配列はスムージング前の値（FFT の 1 本ずつ）。表示するときに、選んだスムージングをかける
- 3 つの配列の長さは同じ。短い配列があれば、そこまでを使う
- `measurement.micProfile`・`measurement.micCalibration`（文字列、なくてもよい）：使ったマイクの名前と、マイクの校正のしかた。振幅・位相は、このマイクの周波数特性で補正した値
- 知らない項目は読み込んで残し、保存するときにそのまま書き戻す

### トレースの書き出し・読み込み（テキスト）

- 書き出し（CSV）：1 行目は見出し `Frequency (Hz),Magnitude (dB),Phase (degrees),Coherence`。2 行目から FFT の 1 本ずつ（0 Hz は除く）。小数点は「.」
- 書き出し（テキスト）：`*` で始まる注釈の行（名前・測った日時・マイク）のあと、周波数（Hz）・振幅（dB）・位相（度）をタブで区切る
- 読み込み：校正ファイルと同じ読み方（数字でない行は飛ばす。区切りはスペース・タブ・コンマ・セミコロン）。列は周波数・dB・位相（あれば）。対数の周波数軸で補間して、48 kHz・32768 点の FFT の並びに直す
- `traces/folder`（QSettings）：書き出し・読み込みで最後に使ったフォルダ

## マイクのプロファイル（`audioprobe-mic`、版 1）

マイク 1 本を 1 ファイルで表す。置き場所はアプリのデータフォルダの `mics/`（ファイル名＝ ID、拡張子 `.apmic`）。書き出し・読み込みで、ほかの PC と共有する。見本：`tests/fixtures/mic_v1.apmic`。

| キー | 型 | 内容 |
|---|---|---|
| `name`・`maker`・`model`・`serial` | 文字列 | 名前、メーカー、型番、シリアル番号 |
| `sensitivityMvPerPa` | 数値（なくてもよい） | 感度（mV/Pa）。dBV/Pa は `20·log10(mV/1000)` |
| `calibration.method` | 文字列 | 周波数特性の作り方：`maker`（メーカー校正）、`comparison`（比較校正）、`relative`（相対校正）、`typical`（代表的な特性）、`datasheet`（資料のグラフをなぞった）、`specification`（仕様の数値から）、`none`（補正なし） |
| `calibration.date` | 文字列 | 作った日（`YYYY-MM-DD`） |
| `calibration.source` | 文字列 | 出どころ（校正ファイル名・資料名など） |
| `notes` | 文字列 | メモ |
| `specification.type` | 文字列 | 種類：`measurement`・`condenser`・`electret`・`dynamic`・`other`・空 |
| `specification.pattern` | 文字列 | 指向性：`omni`・`cardioid`・`supercardioid`・`hypercardioid`・`figure8`・`other`・空 |
| `specification.lowHz`・`highHz` | 数値（なくてもよい） | 周波数特性の範囲 |
| `specification.toleranceDb` | 数値（なくてもよい） | 許容差（±dB） |
| `specification.presenceHz`・`presenceDb` | 数値（なくてもよい） | 高域の持ち上がりの中心と高さ |
| `response.frequencyHz`・`response.db` | 数値の配列 | 周波数特性：周波数ごとの、マイクの感じ方（dB）。測定からこの値を引く |
| `response.phaseDeg` | 数値の配列（なくてもよい） | 位相（度） |

- 点と点の間は、対数の周波数軸で直線補間する。範囲の外は、端の値を使う
- `specification` から作る特性：範囲の中は 0 dB、範囲の外は 2 次のフィルターのように下がり、範囲の端で −許容差（書いていなければ 3 dB）。高域の持ち上がりは、幅約 1.5 オクターブのなだらかな山
- 知らない項目は読み込んで残し、保存するときにそのまま書き戻す

### 校正ファイル（読み込みのみ）

メーカーの校正ファイル（テキスト）を読む。1 行に周波数・dB（・位相）の数値が並ぶ。

- 区切り：空白・タブ・カンマ・セミコロン。セミコロンかタブで区切られた行では、カンマを小数点とみなす
- 数値でない行（見出し）、`*`・`#`・`;`・`//`・`"` で始まる行は飛ばす
- 感度：`mV/Pa`、または `sens` を含む行の `dBV`（/Pa）を読む
- 列：周波数は、上から下へ増えていく列。dB はその次の列、位相はさらに次の列（値がすべて ±360 以内のとき）。画面で列を選び直せる
- 値が補正値（足す値）で書かれたファイルは、読み込むときに符号を反転する

## 音圧レベルのログ（`audioprobe-spllog`、版 1）

- 1 回の記録が 1 ファイル。アプリのデータフォルダーの `logs/` に、記録を始めた時刻の名前（`yyyyMMdd-HHmmss.apspl`）で保存する。記録中は 1 分ごとに書き直す
- レベルはすべて 0 dBFS（フルスケールのサイン波）を基準とした dB。各チャンネルの `offsetDb` を足すと dB SPL（`null` は未校正）
- 重み付けの配列はいつも Z・A・C の順（`weightings`）

| キー | 内容 |
|---|---|
| `format`・`version`・`app` | `audioprobe-spllog`・1・`AudioProbe` |
| `name` | 一覧に出す名前 |
| `device` | オーディオインターフェースの名前 |
| `start` | 最初の行の始まり（UTC、ISO 8601、ミリ秒まで） |
| `intervalSeconds` | 1 行の長さ（秒） |
| `blockSeconds` | `fastA` の 1 つの値の長さ（0.1 秒） |
| `seconds` | 記録の長さ（秒） |
| `weightings` | `["Z","A","C"]` |
| `channels` | チャンネルごとに `name`（入力名）・`mic`（マイク名）・`calibration`（校正のしかたの表示）・`offsetDb`・`fastA`（0.1 秒ごとの A 特性 Fast のレベル。符号つき 16 ビット・リトルエンディアンの 1/100 dB を Base64。-32768 は値なし） |
| `rows` | 行ごとに `t`（始まり、UTC）・`s`（長さ、秒）・`v`（チャンネルごとに `leq`・`max`・`min`・`peak` の配列〔Z・A・C〕、音割れした行は `overload: true`） |

- 書き出し：CSV（UTF-8、BOM つき、区切り「,」、小数点「.」）。先頭の `#` の行に開始時刻・間隔・チャンネルごとのマイク・校正・単位。値は dB SPL（校正済み）または dBFS
- レポート：PDF（A4）。条件、全体の値（Leq・LFmax・LFmin・LCpeak・LAF10・LAF50・LAF90・音割れ）、レベルの変化のグラフ、レベルの表（長いときは行をまとめる）

## セッション（`audioprobe-session`、版 1）

測定の設定・画面の並び・トレースを 1 つのファイルにまとめる（拡張子 `.apsession`、JSON）。メニューの［ファイル］→［セッションの保存］［セッションを開く］。

| 項目 | 型 | 内容 |
|---|---|---|
| `format` | 文字列 | `audioprobe-session` |
| `version` | 整数 | `1` |
| `saved` | 文字列 | 保存した日時（ISO 8601、UTC） |
| `settings` | オブジェクト | 設定のキー（QSettings の名前）と値。バイト列は `{"bytes": "<Base64>"}`、文字列の一覧は配列 |
| `traces` | 配列 | `{"id": トレースの ID, "trace": トレースの中身（`audioprobe-trace` と同じ）}` |

- セッションに入る設定：`rta/`・`transfer/`・`impulse/`・`spl/`・`custom/`（カスタム画面の配置）で始まるキー、`ui/mode`、入力の名前と使い方（`inputs/…/name`・`inputs/…/role`）
- 入らない設定：オーディオインターフェース（`audio/`）、マイクの割り当てと音圧の校正（`inputs/…/mic`・`spl…`）、画面の言語、フォルダ
- 開くとき：セッションに入る設定をいったん消してから、ファイルの値を書く（ファイルにないキーは初期値に戻る）。トレースは、同じ ID がなければ加える（ID は英数字・`-`・`_` の 64 文字まで。ほかは新しい ID にする）。表示するトレースはセッションで表示していたものだけにする。そのあと画面を作り直し、測定を始め直す
- `files/folder`（QSettings）：セッション・PNG・PDF で最後に使ったフォルダ

## スナップショット（`audioprobe-snapshot`、版 1）

ある瞬間の測定の設定と結果を 1 つにまとめる（拡張子 `.apsnap`、JSON）。アプリのデータフォルダーの `snapshots` に、ID（英数字・`-`・`_`）をファイル名にして保存する。セッションには入らない。

| 項目 | 型 | 内容 |
|---|---|---|
| `format` | 文字列 | `audioprobe-snapshot` |
| `version` | 整数 | `1` |
| `name` | 文字列 | 名前（初めは「Snapshot 1」のような番号） |
| `taken` | 文字列 | 記憶した日時（ISO 8601、UTC） |
| `settings` | オブジェクト | 測定の設定（セッションの `settings` と同じ決まり） |
| `spectrum` | オブジェクト | `unit`（`dBFS` または `dB SPL`）、`traces`（測定マイクなどの線）、`reference`（リファレンスの線） |
| `transfer` | オブジェクト | `magnitude`（dB）・`phase`（度）・`coherence`（%）の線 |
| `spl` | 配列 | メーターごとに `key`（`<入力名>|<指標>`、例 `In 1|Aeq`）・`label`・`value`（値がなければ null）・`unit` |
| `reportKinds` | 配列（なくてもよい） | レポートの内容を一緒に保存した測定（0 スペクトラム、1 トランスファー、2 SPL。以前の版では 3 インパルス応答も入れていたが、レポートでは使わない）。ないものはレポートに使えない |

- 線：`name`・`color`（`#rrggbb`）・`hz`・`db`。値の並びは 32 ビット浮動小数点（リトルエンディアン）を Base64 にしたもの。帯域の線は `bands: true` と `lo`・`hi`（帯域の端）、点の線は `points: true`、位相は `wrap: true`、塗りなしは `fill: false`、太線は `emphasised: true`、点ごとの信頼度（コヒーレンス）は `weight`
- 比べ方：重ねる（スナップショットを細い線で下に）、差（今 − スナップショット。同じ名前の線どうし、なければ同じ順番の線。周波数は対数で補間し、位相の差は ±180° に折り返す。コヒーレンスは引かずに重ねる）、A/B（今とスナップショットを切り替え）
- 設定も戻す：`settings` をセッションを開くときと同じ方法で書き戻し、画面を作り直す

### スナップショットのレポート（`audioprobe-snapshot-report`、版 1）

スナップショットを取るとき、結果のある測定（スペクトラム・トランスファー・SPL）のレポートの内容を、スナップショットと同じ ID・拡張子 `.apreport` の JSON に保存する（スナップショットを消すと一緒に消える）。レポートを作るときだけ読む。文章はそのときの画面の言語のまま。

| 項目 | 型 | 内容 |
|---|---|---|
| `format` | 文字列 | `audioprobe-snapshot-report` |
| `version` | 整数 | `1` |
| `title` | 文字列 | 見出し（レポートでは今のスナップショットの名前に置き換える） |
| `conditions` | 文字列の配列 | 測定日時・ソフトウェアの版・オーディオインターフェース・マイクと校正・シグナルジェネレーター |
| `sections` | 配列 | 測定ごとに `kind`（0〜3）・`title`・`lines`・`findings`（`kind`：0 見出し・1 良い・2 確認・3 問題・4 参考、`text`）・`pictures`（`title`・`png`：PNG を Base64）・`tables`（`title`・`rows`：文字列の配列の配列・`notes`）・`notes`・`bands` |

- `bands`：場所どうしの比較に使う 1/3 オクターブのレベル。`name`（マイク・トレースの名前）・`condition`（スペクトラムはジェネレーターの状態：0 停止・1 ピンクノイズ・2 ホワイトノイズ・3 サイン波、トランスファーは 0）・`hz`（公称の中心周波数）・`db`（値がなければ null）。スペクトラムは重み付けなし（マイクの補正と音圧の校正を含む）、トランスファーはマグニチュード
- インパルス応答は、その瞬間の結果ではなく別に測るものなので、レポートには常に今の結果から入れる（スナップショットのあとに「インパルス応答（今の結果）」として）
- レポートでスナップショットを選ぶと、それぞれを見出しと条件つきで新しいページから並べ、最後に「場所どうしの比較」：同じ測定・同じ条件（`condition`）が 2 か所以上あれば、全体のレベルの差と、それを除いた 125 Hz〜8 kHz の形の差、場所ごとの 1/3 オクターブのレベルの表

## カスタム画面の配置（QSettings）

- `custom/layouts`：配置の一覧（JSON の文字列）。`[{"name": 名前, "tiles": [[計器の ID, 列, 行, 幅, 高さ], …]}, …]`。格子は 12 列、行の高さは一定。タイルは重ならない
- `custom/current`：表示している配置の名前
- 計器の ID：`rta.level`・`rta.reference`・`rta.spectrogram`・`transfer.magnitude`・`transfer.phase`・`transfer.coherence`・`transfer.impulse`・`transfer.rta`・`spl.meters`・`spl.graphs`
- 各画面のグラフの順番：`rta/graphs/order`・`transfer/graphs/order`・`spl/graphs/order`（計器の ID の並び）。大きさ：`rta/graphs/sizes`・`transfer/graphs/sizes`（QSplitter の状態）

## 画面の保存（PNG）・レポート（PDF）

- PNG：測定の部分（タブ・設定・グラフ）をそのまま画像にする
- PDF（A4）：保存のときに、入れるスナップショット（レポートの内容があるもの。複数選べる。初めは最新の 1 つ）と測定を選ぶ。スペクトラム・トランスファー・SPL は選んだスナップショットから、インパルス応答は今の結果から入れる。共通の条件として、日時・ソフトウェアの版・オーディオインターフェース（入力・出力・音の窓口）・サンプリング周波数とバッファ・入力ごとのマイク（名前・メーカー・型番・シリアル番号・感度・周波数特性の校正のしかたと日付）と音圧の校正（方法・0 dBFS の dB SPL・日付・校正し直しの案内）・シグナルジェネレーター（信号・出力レベル・出力先）。測定ごとに次を入れる
  - スペクトラム：設定（分解能・平均・FFT サイズ・窓関数・重み付け・単位・平均したフレーム数）、スペクトル（リファレンスと比較のときはリファレンスも）とスペクトログラムのグラフ、入力ごと（とマイクの平均）の 1/3 オクターブ・オクターブ帯域のレベルと合計
  - 伝達関数：設定（基準信号・スムージング・平均・FFT サイズ・ディレイの追従）、マイクごとのディレイ・平均したフレーム数・マイクと校正、振幅・位相・コヒーレンス・インパルス応答・RTA のグラフ（表示しているもの）、表示しているトレースの一覧、オクターブ帯域ごとの振幅（今の結果と表示しているトレース）、それぞれの 1/3 オクターブ帯域ごとの振幅・位相・コヒーレンス
  - SPL（音圧）：測定時間・過大入力・ログの記録中か・入力ごとの単位と校正、A・C・Z 特性の Fast・Slow・Leq・最大・最小・ピークのすべての読み値、画面のメーターの読み値、長時間トレンドのグラフとその統計（Leq・最大・L10・L50・L90）、レベルの変化と帯域のグラフ、オクターブ・1/3 オクターブ帯域のレベル
  - インパルス応答：設定（信号・長さ・減衰を待つ時間・帯域）、結果ごとに全体の値（出どころ・サンプリング周波数・長さ・STI・STIPA・D/R）、減衰・波形・ウォーターフォールのグラフ、帯域ごとの値（EDT・T20・T30・C50・C80・D50・ダイナミックレンジ）、オクターブ帯域ごとの変調伝達指標
- グラフの画像には、画面では一番下のグラフにだけある周波数の目盛りも必ず入れる
- 表は、列がページの幅に入らなければ次の段に分け、行がページをまたぐときは見出しの行を繰り返す

## インパルス応答（WAV）

インパルス応答は WAV ファイルで保存する（32 ビット浮動小数点、モノラル、サンプリング周波数は測定と同じ）。直接音の 10 ms 前から始まる。値の大きさは、スイープの出力レベルと入力のゲインで決まる（校正していない）。読み込みは PCM 16・24・32 ビットと浮動小数点 32・64 ビット、複数チャンネル（チャンネルごとに 1 つの結果）。

## タイマーの出力

タイマーを始めるたびに、選んだフォルダー（初期値はドキュメントの `AudioProbe timer`）の中に `<年-月-日> <時分秒> <種類>` のフォルダーを作り、その中に保存する。CSV はすべて UTF-8（BOM つき）、区切り「,」、小数点「.」。

| 種類 | ファイル | 中身 |
|---|---|---|
| `transfer` | `transfer-<回 3 桁>-<入力の名前>.csv` | トレースの書き出し（CSV）と同じ。トレースは一覧にも加える（名前の先頭に「Timer <回>」） |
| `spectrum` | `spectrum-<回 3 桁>.csv` | 1 行目に題、2 行目に時刻（ISO 8601）。空行のあとに表ごとの題と行（1/3 オクターブ、オクターブの帯域レベル。列は入力ごと、単位と重み付けは表の題）。値がないところは空 |
| `impulse` | `ir-<回 3 桁>-<入力の名前>.wav` | インパルス応答（WAV と同じ） |
| `impulse` | `impulse-values.csv` | 1 回・1 入力で 1 行：`Run,Time,Input,Signal,File,EDT (s),T20 (s),T30 (s),C50 (dB),C80 (dB),D50 (%),D/R (dB),STI,STIPA,Dynamic range (dB)`。全帯域の値。求められない値は空 |

音圧レベルのログの予約は、ふつうのログ（`audioprobe-spllog`）として保存する。
