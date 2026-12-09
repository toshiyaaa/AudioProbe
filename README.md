# AudioProbe

Free and open source (GPLv3).

AudioProbe measures sound systems and rooms with your own audio interface and
measurement microphone. It puts being easy to understand and quick to start first:
every control has a "?" that explains what it shows, how to read it and common mistakes.

## Features

- Real-time spectrum (RTA, FFT or 1/1 to 1/48 octave) and spectrogram
- Dual-channel transfer function: magnitude, phase, coherence, live impulse response, automatic delay
- Impulse response with several microphones at once: T20/T30/EDT, C50/C80/D50, STI, decay, waveform, waterfall
- Sound level meters: Fast/Slow, Leq, maximum, peak, A/C/Z weighting, long trend, L10/L50/L90, logging
- Signal generator: pink and white noise, sine, sweep (starts stopped and quiet, fades in)
- Microphone calibration: manufacturer files, SPL calibrator, comparison and relative calibration
- Snapshots (overlay, difference, A/B), traces, a custom screen of graph tiles, zoom, separate graph windows
- Sessions, PDF reports, a timer for automatic captures and logs, a web viewer for phones on your network
- English and Japanese user interface and user manual

## Download

Windows installer, release notes and licenses: https://apps.fhs.co.jp/audioprobe/

## User manual

The manual explains the app and the basics of acoustic measurement, with examples:
[English](docs/manual/manual_en.html) · [日本語](docs/manual/manual_ja.html).
In the app: **Help → User manual** (F1).

## Supported systems

| System | Package |
|---|---|
| Windows 11 (x64) | Installer |
| Linux (x86_64) | Flatpak |

Your audio interface works through its own driver (the manufacturer's driver, or Windows audio
in exclusive or shared mode on Windows; PipeWire, PulseAudio, JACK or ALSA on Linux).

## Building from source

Requirements: CMake 3.21+, a C++20 compiler, Qt 6.8+ (Widgets, Network, LinguistTools).
On Linux also the development files for PulseAudio, JACK and/or ALSA, and OpenSSL 3
(the web viewer's certificate).

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
./build/src/audioprobe
```

Windows (Visual Studio 2022 Build Tools, Qt for MSVC 2022 64-bit): `scripts\build.cmd Release`.
The installer is made with `pwsh scripts\package.ps1` (Inno Setup 6).

Flatpak:

```sh
flatpak-builder --user --install --force-clean --install-deps-from=flathub \
    build-flatpak flatpak/io.github.toshiyaaa.AudioProbe.yml
flatpak run io.github.toshiyaaa.AudioProbe
```

## License

Copyright (C) 2026 TOSHIYA INOUE.
GNU General Public License version 3 — see [LICENSE](LICENSE).
Third-party components and their licenses: [THIRD_PARTY.md](THIRD_PARTY.md).

## Contact

Questions and bug reports: apps@fhs.fukuoka.jp. This repository does not accept
pull requests and has issues turned off (see [CONTRIBUTING.md](CONTRIBUTING.md)).

---

## 日本語

オープンソースの無料ソフト（GPLv3）です。

手持ちのオーディオインターフェースと測定マイクで、スピーカーや空間の音を測ります。
「分かりやすく、すぐ使えること」をいちばん大事にしていて、すべての操作に、
何を表すか・見方・よくある失敗を説明する「？」があります。

- 測定：スペクトラム（RTA）、トランスファー（周波数特性）、SPL（音圧）、インパルス応答（空間の響き）
- 対応：Windows 11（x64、インストーラー）、Linux（x86_64、Flatpak）
- 画面の言語：英語・日本語（設定 → 言語 で切り替え）
- ユーザーマニュアル：[日本語](docs/manual/manual_ja.html)・[English](docs/manual/manual_en.html)（アプリでは ヘルプ → ユーザーマニュアル、F1）
- ダウンロード：https://apps.fhs.co.jp/audioprobe/
- お問い合わせ：apps@fhs.fukuoka.jp（Issue・プルリクエストは受け付けていません）
