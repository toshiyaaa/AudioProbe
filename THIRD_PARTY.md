# Third-party software in AudioProbe

AudioProbe is licensed under the GNU General Public License version 3 (see LICENSE).
It includes or uses the following software. Their licenses are compatible with GPLv3.

## Qt 6
- Use: user interface
- License: GNU Lesser General Public License v3 (LGPLv3)
- https://www.qt.io/

## RtAudio 6.0.1
- Use: audio input and output (Windows: manufacturers' drivers, WASAPI shared, DirectSound; Linux: PulseAudio/PipeWire, JACK, ALSA)
- License: MIT-style (third_party/rtaudio/LICENSE)
- AudioProbe adds third_party/rtaudio/iasiothiscallresolver.h (empty for 64-bit MSVC builds)
- Copyright (c) 2001-2023 Gary P. Scavone
- https://github.com/thestk/rtaudio

## pocketfft (C++ header-only version)
- Use: fast Fourier transform
- License: BSD 3-Clause (third_party/pocketfft/LICENSE.md)
- Copyright (C) 2010-2024 Max-Planck-Society; (C) 2019-2020 Peter Bell; (C) 2003, 2007-14 Matteo Frigo; (C) 2003, 2007-14 Massachusetts Institute of Technology; (C) 2024 Tan Ping Liang, Peter Bell; (C) 2024 Cris Luengo
- https://github.com/mreineck/pocketfft (branch "cpp", commit 2b80f5e8f323e5c5f5aa8f4f579265d9c364728d)

## QR Code generator library (C++) 1.8.0
- Use: the QR code that opens the web viewer on a phone or tablet
- License: MIT (third_party/qrcodegen/LICENSE)
- Copyright (c) Project Nayuki
- https://www.nayuki.io/page/qr-code-generator-library

## Steinberg Audio Stream I/O SDK 2.3.4 (Windows only)
- Use: the manufacturers' low-latency drivers on Windows (host files only: third_party/asiosdk)
- License: used under the GNU General Public License v3 (the SDK is dual-licensed; see third_party/asiosdk/LICENSE.txt). The full GPLv3 text is in LICENSE.
- (c) 2025 Steinberg Media Technologies GmbH
- https://www.steinberg.net/developers/

## In the Windows installer

### Qt 6.8.3
- Files: `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, `Qt6Network.dll` and plugins (`platforms/`, `styles/`, `imageformats/`, `tls/`), and the Qt translations `translations/qtbase_*.qm`
- Copyright (C) The Qt Company Ltd. and other contributors
- License: used under the LGPLv3 (`licenses/qt/LGPL-3.0-only.txt`, which refers to `licenses/qt/GPL-3.0-only.txt`). Qt EntryPoint is BSD-3-Clause (`licenses/qt/BSD-3-Clause.txt`)
- Code included in Qt (FreeType, HarfBuzz, libpng, PCRE2 and others), with copyrights and license texts: `licenses/qt/ATTRIBUTIONS.md`
- Source: https://download.qt.io/archive/qt/6.8/6.8.3/single/
- Qt is used as shared libraries. The DLLs in the installation folder can be replaced with compatible modified versions.

### Microsoft Visual C++ runtime
- Files: `msvcp140*.dll`, `vcruntime140*.dll`
- Redistributable files under the Microsoft Visual Studio license terms, placed next to the application.

### Inno Setup
- The installer and uninstaller are made with Inno Setup (Copyright (C) 1997-2025 Jordan Russell, Martijn Laan), under the Inno Setup License.

### Source code
The source of AudioProbe is published at https://github.com/toshiyaaa/AudioProbe. The source of each released version is its tag (for example `v1.0.0`), also recorded in `licenses/BUILD-INFO.txt`.

For the GPL and LGPL software included in a distributed version, the corresponding source is provided on request. This offer is valid for at least three years from the last distribution of that version. Contact the distributor, Fukuoka Shimin Hall Service, Inc., at `apps@fhs.fukuoka.jp` with the product name, the version and the software needed. Electronic delivery is free of charge.

---

## Full license texts

### RtAudio

```
RtAudio: a set of realtime audio i/o C++ classes
Copyright (c) 2001-2023 Gary P. Scavone

Permission is hereby granted, free of charge, to any person
obtaining a copy of this software and associated documentation files
(the "Software"), to deal in the Software without restriction,
including without limitation the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of the Software,
and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be
included in all copies or substantial portions of the Software.

Any person wishing to distribute modifications to the Software is
asked to send the modifications to the original developer so that
they can be incorporated into the canonical version.  This is,
however, not a binding provision of this license.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR
ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```

### pocketfft

```
Copyright (C) 2010-2024 Max-Planck-Society
Copyright (C) 2019-2020 Peter Bell

For the odd-sized DCT-IV transforms:
  Copyright (C) 2003, 2007-14 Matteo Frigo
  Copyright (C) 2003, 2007-14 Massachusetts Institute of Technology

For the prev_good_size search:
  Copyright (C) 2024 Tan Ping Liang, Peter Bell

For the safeguards against integer overflow in good_size search:
  Copyright (C) 2024 Cris Luengo

Authors: Martin Reinecke, Peter Bell

All rights reserved.

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

* Redistributions of source code must retain the above copyright notice, this
  list of conditions and the following disclaimer.
* Redistributions in binary form must reproduce the above copyright notice, this
  list of conditions and the following disclaimer in the documentation and/or
  other materials provided with the distribution.
* Neither the name of the copyright holder nor the names of its contributors may
  be used to endorse or promote products derived from this software without
  specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### QR Code generator library

```
Copyright © 2022 Project Nayuki. (MIT License)  
[https://www.nayuki.io/page/qr-code-generator-library](https://www.nayuki.io/page/qr-code-generator-library)

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

* The above copyright notice and this permission notice shall be included in
  all copies or substantial portions of the Software.

* The Software is provided "as is", without warranty of any kind, express or
  implied, including but not limited to the warranties of merchantability,
  fitness for a particular purpose and noninfringement. In no event shall the
  authors or copyright holders be liable for any claim, damages or other
  liability, whether in an action of contract, tort or otherwise, arising from,
  out of or in connection with the Software or the use or other dealings in the
  Software.
```
