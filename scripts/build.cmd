@echo off
rem AudioProbe Windows build and tests.
rem Usage: scripts\build.cmd [Debug^|Release]   (default: Release)
rem QT_ROOT: Qt for MSVC 2022 64-bit (default: C:\Qt-oss\6.8.3\msvc2022_64)
setlocal
set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Release"

set "VCVARS="
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VCVARS=%%i\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" (echo Visual Studio C++ tools not found & exit /b 1)
call "%VCVARS%" >nul || exit /b 1
rem UTF-8 console: the Japanese cl's /showIncludes prefix must match what ninja expects.
chcp 65001 >nul

if "%QT_ROOT%"=="" set "QT_ROOT=C:\Qt-oss\6.8.3\msvc2022_64"
set "SRC=%~dp0.."
set "BUILD=%SRC%\build-win-%CONFIG%"
cd /d "%SRC%" || exit /b 1
if not exist "%BUILD%\build.ninja" (
  cmake -S . -B "%BUILD%" -G Ninja -DCMAKE_BUILD_TYPE=%CONFIG% -DCMAKE_PREFIX_PATH="%QT_ROOT%" || exit /b 1
)
cmake --build "%BUILD%" --parallel || exit /b 1

rem Tests need the Qt DLLs on PATH.
set "PATH=%QT_ROOT%\bin;%PATH%"
ctest --test-dir "%BUILD%" --output-on-failure || exit /b 1
