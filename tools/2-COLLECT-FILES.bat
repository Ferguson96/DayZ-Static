@echo off
setlocal DisableDelayedExpansion
title Collect files for Claude
rem Copies the newest server log and the KOTH and BBP settings into one zip. Changes nothing on the server.
set "SERVER="
if exist "%~dp0DayZServer_x64.exe" set "SERVER=%~dp0."
if defined SERVER goto found
if exist "%~dp0..\DayZServer_x64.exe" set "SERVER=%~dp0.."
if defined SERVER goto found
if exist "%ProgramFiles(x86)%\Steam\steamapps\common\DayZServer\DayZServer_x64.exe" set "SERVER=%ProgramFiles(x86)%\Steam\steamapps\common\DayZServer"
if defined SERVER goto found
echo Paste the path of the folder that has DayZServer_x64.exe in it, then press Enter.
set /p "SERVER=Path: "
if not defined SERVER goto noserver
set "SERVER=%SERVER:"=%"
:found
for %%I in ("%SERVER%") do set "SERVER=%%~fI"
if not exist "%SERVER%\profiles\" goto noserver
set "PROF=%SERVER%\profiles"

set N=0
:nextout
set /a N+=1
set "OUT=%~dp0send-to-claude_%N%"
if exist "%OUT%\" goto nextout
if exist "%OUT%.zip" goto nextout
mkdir "%OUT%"
if errorlevel 1 goto failed

set "RPT="
for /f "delims=" %%F in ('dir /b /a-d /o-d "%PROF%\*.RPT" 2^>nul') do if not defined RPT set "RPT=%%F"
if not defined RPT goto norpt
echo Newest log: "%RPT%"
copy /Y "%PROF%\%RPT%" "%OUT%\" >nul
findstr /I /C:"will be ignored" /C:"ValidateQuestConfiguration" /C:"Unknown loadout" /C:"[Trader]" /C:"SCRIPT    (E)" /C:"Can't compile" "%PROF%\%RPT%" > "%OUT%\possible_problems.txt"
goto settings
:norpt
echo No .RPT log found in profiles.
:settings
pushd "%PROF%"
for /d %%D in (*KOTH* *BBP* *BaseBuildingPlus*) do call :grab "%%D"
popd

powershell -NoProfile -Command "Compress-Archive -Path (Join-Path $env:OUT '*') -DestinationPath ($env:OUT + '.zip')" 2>nul
echo.
if exist "%OUT%.zip" echo DONE. Send Claude this file: "%OUT%.zip"
if not exist "%OUT%.zip" echo Couldn't make a zip. Send Claude the files in "%OUT%"
echo Note: the log can contain player names and Steam IDs, so don't post it publicly.
goto end
:noserver
echo Couldn't find a server folder with a "profiles" folder in it.
goto end
:failed
echo Couldn't create "%OUT%". Send Claude a screenshot of this window.
:end
echo.
pause
exit /b

:grab
echo Settings: %1
xcopy "%PROF%\%~1" "%OUT%\%~1" /E /I /Y /Q >nul
exit /b
