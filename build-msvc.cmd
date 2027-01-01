@echo off
rem Builds mw3ss.dll (the mod) and mw3ss.exe (the launcher) with Visual Studio 2022 (C++ desktop workload).
rem "build-msvc.cmd test": extra commands for testing, in build\test only; never packaged.
rem "build-msvc.cmd check": a program that tries the mod's hooks on a copy of the game in memory, see tests\check.cpp.
rem "build-msvc.cmd setup v1.2.3": the mod, and build\release\mw3-splitscreen-setup-v1.2.3.exe with everything inside. Nothing is fetched.
rem It is deleted again when test commands or private paths are in it.
setlocal
if /i "%~1"=="setup" if "%~2"=="" echo usage: build-msvc.cmd setup VERSION& exit /b 1
set "ROOT=%~dp0"
set "VSROOT="
for %%v in (2026 2022 18) do for %%e in (Community Professional Enterprise BuildTools) do if not defined VSROOT if exist "%ProgramFiles%\Microsoft Visual Studio\%%v\%%e\VC\Auxiliary\Build\vcvars64.bat" set "VSROOT=%ProgramFiles%\Microsoft Visual Studio\%%v\%%e"
if not defined VSROOT for %%v in (2026 2022 18) do if not defined VSROOT if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\%%v\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VSROOT=%ProgramFiles(x86)%\Microsoft Visual Studio\%%v\BuildTools"
if not defined VSROOT echo Visual Studio 2022 or 2026 with C++ was not found.& exit /b 1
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
if /i "%~1"=="setup" goto setup
echo Built in "%OUT%"
exit /b 0

:setup
set "S=%OUT%\setup"
set "EXE=%OUT%\release\mw3-splitscreen-setup-%~2.exe"
if exist "%S%" rmdir /s /q "%S%"
mkdir "%S%"
if not exist "%OUT%\release" mkdir "%OUT%\release"
if exist "%EXE%" del "%EXE%"
for %%f in ("%OUT%\mw3ss.exe" "%OUT%\mw3ss.dll" "%ROOT%packaging\README.txt" "%ROOT%packaging\setup\setup.manifest" "%ROOT%packaging\setup\setup.rc") do copy /y "%%~f" "%S%\" >nul || exit /b 1
pushd "%S%" || exit /b 1
rc /nologo /fo setup.res setup.rc || goto failed
popd
pushd "%ROOT%src" || exit /b 1
cl %FLAGS% /DUNICODE /D_UNICODE /DSETUP_VERSION=L\"%~2\" /Fo"%S%\\" /Fe"%EXE%" setup.cpp "%S%\setup.res" /link /INCREMENTAL:NO /MANIFEST:NO /SUBSYSTEM:WINDOWS comctl32.lib shell32.lib ole32.lib uuid.lib advapi32.lib user32.lib || goto failed
popd
powershell -NoProfile -Command "$t=[Text.Encoding]::GetEncoding(28591).GetString([IO.File]::ReadAllBytes($env:EXE)).Replace([string][char]0,''); if($t -match 'mw3ss_cmd|!pad|!start|!god|!aim|!ssao|[Uu]sers[/\\]'){exit 1}"
if errorlevel 1 echo NOT FOR RELEASE: test commands or private paths inside.& del "%EXE%"& exit /b 1
echo Checked: no test commands, no private paths.
echo Built "%EXE%"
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
