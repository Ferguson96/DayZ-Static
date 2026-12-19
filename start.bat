@echo off
title DayZ-StaticP Server (Chernarus)

:: Server Configuration
set SERVER_NAME=DayZ-StaticP
set SERVER_PORT=2302
set SERVER_CONFIG=serverDZ.cfg
set SERVER_CPU=4
set PROFILES_DIR=profiles
set MODS=@CF;@Dabs Framework;@ZenModCore;@DayZ-Expansion-Licensed;@DayZ-Expansion-Core;@DayZ-Expansion-Quests;@BaseBuildingPlus;@CodeLock;@MMG_Base_Storage;@TreeHouse;@ZensSkillPerkTree;@CannabisPlus;@Trader;@SF_KOTH

:: Keep server running in a loop (auto-restarts on crash/shutdown)
:start
echo [%date% %time%] Starting %SERVER_NAME% on port %SERVER_PORT%...

DayZServer_x64.exe -config=%SERVER_CONFIG% -port=%SERVER_PORT% -BEpath=battleye -profiles=%PROFILES_DIR% -cpuCount=%SERVER_CPU% -dologs -adminlog -netlog -freezecheck "-mod=%MODS%"

echo [%date% %time%] Server stopped or crashed. Restarting in 15 seconds...
timeout /t 15 /nobreak > nul
goto start