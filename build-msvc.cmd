@echo off
rem Builds mw3ss.dll (the mod) and mw3ss.exe (the launcher) with Visual Studio 2022 (C++ desktop workload).
rem "build-msvc.cmd test": extra commands for testing, in build\test only; never packaged.
rem "build-msvc.cmd check": a program that tries the mod's hooks on a copy of the game in memory, see tests\check.cpp.
setlocal
set "ROOT=%~dp0"
set "VSROOT="
for %%e in (Community Professional Enterprise BuildTools) do if not defined VSROOT if exist "%ProgramFiles%\Microsoft Visual Studio\2022\%%e\VC\Auxiliary\Build\vcvars64.bat" set "VSROOT=%ProgramFiles%\Microsoft Visual Studio\2022\%%e"
if not defined VSROOT if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VSROOT=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools"
if not defined VSROOT echo Visual Studio 2022 with C++ was not found.& exit /b 1
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul

set "OUT=%ROOT%build"
set "EXTRA="
if /i "%~1"=="test" set "OUT=%ROOT%build\test"& set "EXTRA=/DMW3SS_TEST"
if /i "%~1"=="check" set "OUT=%ROOT%build\check"
if not exist "%OUT%\obj" mkdir "%OUT%\obj"
set "FLAGS=/nologo /std:c++20 /O2 /W3 /MT /EHsc /utf-8 /permissive /Zc:strictStrings- /D_CRT_SECURE_NO_WARNINGS %EXTRA%"

rem Built from the source folder with short names, so that no path of this computer ends up in the files.
pushd "%ROOT%src" || exit /b 1
if /i "%~1"=="check" goto check
cl %FLAGS% /FImsvc.h /LD /Fo"%OUT%\obj\\" /Fe"%OUT%\mw3ss.dll" mw3ss.cpp /link /INCREMENTAL:NO /IMPLIB:"%OUT%\obj\mw3ss.lib" hid.lib setupapi.lib ole32.lib oleaut32.lib uuid.lib windowscodecs.lib user32.lib gdi32.lib advapi32.lib || goto failed
cl %FLAGS% /DUNICODE /D_UNICODE /Fo"%OUT%\obj\\" /Fe"%OUT%\mw3ss.exe" launcher.cpp /link /INCREMENTAL:NO /SUBSYSTEM:WINDOWS user32.lib || goto failed
popd
echo Built in "%OUT%"
exit /b 0

:check
cl %FLAGS% /I. /FImsvc.h /Fo"%OUT%\obj\\" /Fe"%OUT%\check.exe" ..\tests\check.cpp /link /INCREMENTAL:NO hid.lib setupapi.lib ole32.lib oleaut32.lib uuid.lib windowscodecs.lib user32.lib gdi32.lib advapi32.lib || goto failed
popd
echo Built in "%OUT%"
exit /b 0

:failed
popd
echo The build failed.
exit /b 1
