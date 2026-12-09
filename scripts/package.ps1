# AudioProbe release package for Windows: build, stage (Qt, VC runtime, manual,
# licenses), optionally sign, and compile the installer.
#
#   pwsh scripts\package.ps1
#   $env:AUDIOPROBE_SIGN_THUMBPRINT = '<thumbprint>'; pwsh scripts\package.ps1   # signed
#
# Signing uses a code signing certificate in the current user's store (for a
# cloud key, its desktop client must be signed in).
[CmdletBinding()]
param(
    [string]$QtRoot = $(if ($env:QT_ROOT) { $env:QT_ROOT } else { 'C:\Qt-oss\6.8.3\msvc2022_64' })
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
Set-Location $root

# --- version from CMakeLists.txt
$version = (Select-String -Path CMakeLists.txt -Pattern '^\s*VERSION ([0-9.]+)').Matches[0].Groups[1].Value
Write-Host "AudioProbe $version"

# --- build (also runs the tests)
cmd /c "scripts\build.cmd Release"
if ($LASTEXITCODE) { throw 'build failed' }
$build = Join-Path $root 'build-win-Release'

# --- stage
$stage = Join-Path $build 'package\AudioProbe'
if (Test-Path $stage) { Remove-Item -Recurse -Force $stage }
New-Item -ItemType Directory -Force $stage | Out-Null
Copy-Item (Join-Path $build 'AudioProbe.exe') $stage
& "$QtRoot\bin\windeployqt.exe" --release --no-translations --no-system-d3d-compiler --no-opengl-sw --no-compiler-runtime `
    --skip-plugin-types generic,networkinformation,iconengines `
    --exclude-plugins qpdf,qsvg,qgif,qjpeg,qtga,qtiff,qwbmp,qwebp,qicns,qcertonlybackend,qopensslbackend `
    (Join-Path $stage 'AudioProbe.exe') | Out-Null
if ($LASTEXITCODE) { throw 'windeployqt failed' }
# The Qt translation for Japanese (standard dialogs), loaded as qtbase_ja from translations.
$tr = New-Item -ItemType Directory -Force (Join-Path $stage 'translations')
Copy-Item "$QtRoot\translations\qtbase_ja.qm" $tr

# App-local VC++ runtime (no separate redistributable install needed).
$crt = Get-ChildItem 'C:\Program Files (x86)\Microsoft Visual Studio\2022\*\VC\Redist\MSVC\*\x64\Microsoft.VC143.CRT' -Directory |
    Sort-Object FullName -Descending | Select-Object -First 1
if (-not $crt) { throw 'VC runtime redist folder not found' }
foreach ($dll in 'msvcp140.dll', 'msvcp140_1.dll', 'msvcp140_2.dll', 'vcruntime140.dll', 'vcruntime140_1.dll') {
    Copy-Item (Join-Path $crt.FullName $dll) $stage
}

# --- user manual
Copy-Item -Recurse docs\manual (Join-Path $stage 'manual')

# --- licenses
$lic = Join-Path $stage 'licenses'
New-Item -ItemType Directory -Force $lic | Out-Null
Copy-Item LICENSE (Join-Path $lic 'AudioProbe-LICENSE-GPL-3.0.txt')
Copy-Item THIRD_PARTY.md (Join-Path $lic 'THIRD-PARTY-NOTICES.md')
Copy-Item -Recurse licenses\qt (Join-Path $lic 'qt')
Copy-Item third_party\rtaudio\LICENSE (Join-Path $lic 'RtAudio-LICENSE.txt')
Copy-Item third_party\pocketfft\LICENSE.md (Join-Path $lic 'pocketfft-LICENSE.md')
Copy-Item third_party\qrcodegen\LICENSE (Join-Path $lic 'qrcodegen-LICENSE.txt')
Copy-Item third_party\asiosdk\LICENSE.txt (Join-Path $lic 'Steinberg-Audio-Stream-IO-SDK-LICENSE.txt')
@"
AudioProbe $version
Source: https://github.com/toshiyaaa/AudioProbe/tree/v$version
Built:  $(Get-Date -Format 'yyyy-MM-dd HH:mm')
Qt:     $(Split-Path -Leaf (Split-Path -Parent $QtRoot))
"@ | Out-File -Encoding utf8 (Join-Path $lic 'BUILD-INFO.txt')

# --- sign (optional)
$thumb = $env:AUDIOPROBE_SIGN_THUMBPRINT
$signtool = Get-ChildItem 'C:\Program Files (x86)\Windows Kits\10\bin\10.*\x64\signtool.exe' |
    Sort-Object FullName -Descending | Select-Object -First 1
$isccArgs = @("/DAppVersion=$version", "/DStageDir=$stage", "/DOutputDir=$(Join-Path $build 'installer')")
if ($thumb) {
    if (-not $signtool) { throw 'signtool.exe not found' }
    # Sign every unsigned exe/dll so Smart App Control and SmartScreen trust them.
    $unsigned = Get-ChildItem $stage -Recurse -Include *.exe, *.dll |
        Where-Object { (Get-AuthenticodeSignature $_.FullName).Status -ne 'Valid' }
    foreach ($f in $unsigned) {
        & $signtool.FullName sign /sha1 $thumb /fd sha256 /tr http://time.certum.pl /td sha256 /d AudioProbe $f.FullName | Out-Null
        if ($LASTEXITCODE) { throw "signing failed: $($f.FullName)" }
    }
    Write-Host "signed $($unsigned.Count) file(s)"
    $isccArgs += '/DSign'
    $isccArgs += "/Saudioprobesign=`$q$($signtool.FullName)`$q sign /sha1 $thumb /fd sha256 /tr http://time.certum.pl /td sha256 /d `$qAudioProbe`$q `$f"
} else {
    Write-Warning 'AUDIOPROBE_SIGN_THUMBPRINT is not set: building an UNSIGNED installer'
}

# --- installer
$iscc = @("$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe", "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe") |
    Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $iscc) { throw 'ISCC.exe (Inno Setup 6) not found' }
& $iscc /Q @isccArgs installer\AudioProbe.iss
if ($LASTEXITCODE) { throw 'ISCC failed' }

$setup = Join-Path $build "installer\AudioProbe-$version-Setup.exe"
if ($thumb) {
    & $signtool.FullName verify /pa $setup | Out-Null
    if ($LASTEXITCODE) { throw 'installer signature does not verify' }
}
$size = '{0:N1} MB' -f ((Get-Item $setup).Length / 1MB)
Write-Host "OK: $setup ($size)"
