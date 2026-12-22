@echo off
setlocal DisableDelayedExpansion
title DayZ-StaticP installer
echo ==============================================
echo  DayZ-StaticP: install loot, Trader and quests
echo ==============================================
echo.

if not exist "%~dp0files\profiles\Trader\TraderConfig.txt" goto nofiles
if not exist "%~dp0files\mpmissions\dayzOffline.chernarusplus\cfgeconomycore.xml" goto nofiles

rem --- Find the server folder ---
set "SERVER="
if exist "%~dp0DayZServer_x64.exe" set "SERVER=%~dp0."
if defined SERVER goto found
if exist "%~dp0..\DayZServer_x64.exe" set "SERVER=%~dp0.."
if defined SERVER goto found
if exist "%ProgramFiles(x86)%\Steam\steamapps\common\DayZServer\DayZServer_x64.exe" set "SERVER=%ProgramFiles(x86)%\Steam\steamapps\common\DayZServer"
if defined SERVER goto found
echo Couldn't find the server folder by itself.
echo Paste the path of the folder that has DayZServer_x64.exe in it, then press Enter.
set /p "SERVER=Path: "
if not defined SERVER goto noserver
set "SERVER=%SERVER:"=%"
if not exist "%SERVER%\DayZServer_x64.exe" goto noserver

:found
for %%I in ("%SERVER%") do set "SERVER=%%~fI"
echo Server folder: "%SERVER%"
set "MISSION=%SERVER%\mpmissions\dayzOffline.chernarusplus"
set "PROF=%SERVER%\profiles"
set "QUESTS=%PROF%\ExpansionMod\Quests"
if not exist "%MISSION%\db\types.xml" goto nomission
if not exist "%PROF%\" goto noprofiles

rem --- The server must be off ---
tasklist /FI "IMAGENAME eq DayZServer_x64.exe" 2>nul <nul | find /I "DayZServer_x64" >nul
if not errorlevel 1 goto running
echo.
echo Is the black server window (start.bat) closed too? It restarts the server by itself.
set "ANS="
set /p "ANS=Type Y and press Enter to install: "
if /I not "%ANS%"=="Y" goto cancelled

rem --- Backup: everything that gets replaced goes here. Nothing is deleted. ---
set N=0
:nextbackup
set /a N+=1
set "BACKUP=%SERVER%\_backup_%N%"
if exist "%BACKUP%\" goto nextbackup
mkdir "%BACKUP%"
if errorlevel 1 goto failed
echo.
echo [1/4] Backing up to "%BACKUP%"
if not exist "%MISSION%\cfgeconomycore.xml" goto skipeco
copy /Y "%MISSION%\cfgeconomycore.xml" "%BACKUP%\" >nul
if errorlevel 1 goto failed
:skipeco
if not exist "%MISSION%\custom\" goto skipcustom
xcopy "%MISSION%\custom" "%BACKUP%\custom" /E /I /Y /Q >nul
if errorlevel 1 goto failed
:skipcustom
if not exist "%PROF%\Trader\" goto skiptrader
xcopy "%PROF%\Trader" "%BACKUP%\Trader" /E /I /Y /Q >nul
if errorlevel 1 goto failed
:skiptrader

echo [2/4] Moving the old quest files out of the way
mkdir "%BACKUP%\Quests"
for %%D in (Quests Objectives NPCs) do if exist "%QUESTS%\%%D\" move "%QUESTS%\%%D" "%BACKUP%\Quests\%%D" >nul
for %%D in (Quests Objectives NPCs) do if exist "%QUESTS%\%%D\" goto failed

echo [3/4] Copying the new files in
xcopy "%~dp0files\mpmissions" "%SERVER%\mpmissions" /E /I /Y /Q >nul
if errorlevel 1 goto failed
xcopy "%~dp0files\profiles" "%PROF%" /E /I /Y /Q >nul
if errorlevel 1 goto failed
if not exist "%QUESTS%\Quests\Quest_206.json" goto failed
if not exist "%MISSION%\custom\types_trader.xml" goto failed

echo [4/4] World reset
if not exist "%MISSION%\storage_1\" goto done
echo.
echo Resetting the test world makes the new loot show up right away.
echo It removes characters, bases and stored items. A copy is kept in the backup.
set "ANS="
set /p "ANS=Reset the test world? Type Y for yes, or just press Enter for no: "
if /I not "%ANS%"=="Y" goto done
move "%MISSION%\storage_1" "%BACKUP%\storage_1" >nul
if exist "%MISSION%\storage_1\" goto failed
echo World reset.

:done
echo.
echo DONE. Start the server with start.bat and join.
echo To undo, copy things back from "%BACKUP%"
goto end

:nofiles
echo The "files" folder is missing. Unzip the whole zip first, then run this from the unzipped folder.
goto end
:noserver
echo That folder has no DayZServer_x64.exe in it. Nothing was changed.
goto end
:nomission
echo Missing "%MISSION%\db\types.xml". The vanilla mission isn't there. Nothing was changed.
goto end
:noprofiles
echo There is no "profiles" folder yet. Start the server once first. Nothing was changed.
goto end
:running
echo.
echo The server is still running. Close it and its black window, then run this again. Nothing was changed.
goto end
:cancelled
echo Cancelled. Nothing was changed.
goto end
:failed
echo.
echo SOMETHING WENT WRONG, so the install may be incomplete. Don't start the server yet.
echo Send Claude a screenshot of this window. Your old files are in "%BACKUP%"
:end
echo.
pause
