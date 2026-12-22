@echo off
title DayZ-StaticP Server (Chernarus)

:: Server Configuration
set SERVER_NAME=DayZ-StaticP
set SERVER_PORT=2302
set SERVER_CONFIG=serverDZ.cfg
set SERVER_CPU=4
set PROFILES_DIR=profiles

:: Client + server mods (-mod=). Load order matters: frameworks first.
:: Folder names must match the @folders on disk exactly (note the space in "@Dabs Framework").
set MODS=@CF;@Dabs Framework;@ZenModCore;@DayZ-Expansion-Licensed;@DayZ-Expansion-Core;@DayZ-Expansion-Quests;@AgricultureCore;@BaseBuildingPlus;@CodeLock;@MMG_Base_Storage;@TreeHouse;@ZensSkillPerkTree;@CannabisPlus;@Trader;@SF_KOTH;@VPPAdminTools

:: Server-only mods (-servermod=). Empty for now.
set SERVERMODS=

:: ---------------------------------------------------------------------------
:: PHASE 2 (MiningOresMod + AI Survivors) - uncomment ONLY once these folders
:: exist on the server and their .bikey files are in keys\. A -mod folder that
:: does not exist will stop the server from starting.
:: Expansion-AI must load before MiningOresMod; Expansion-BaseBuilding is
:: required by AI Survivors v0.3.1+ (test it alongside BaseBuildingPlus/CodeLock).
:: ---------------------------------------------------------------------------
:: set MODS=%MODS%;@DayZ-Expansion-AI;@DayZ-Expansion-BaseBuilding;@MiningOresMod
:: set SERVERMODS=@AISurvivors

:: Keep server running in a loop (auto-restarts on crash/shutdown)
:start
set SERVERMOD_ARG=
if not "%SERVERMODS%"=="" set SERVERMOD_ARG="-servermod=%SERVERMODS%"

echo [%date% %time%] Starting %SERVER_NAME% on port %SERVER_PORT%...

DayZServer_x64.exe -config=%SERVER_CONFIG% -port=%SERVER_PORT% -BEpath=battleye -profiles=%PROFILES_DIR% -cpuCount=%SERVER_CPU% -dologs -adminlog -netlog -freezecheck "-mod=%MODS%" %SERVERMOD_ARG%

echo [%date% %time%] Server stopped or crashed. Restarting in 15 seconds...
timeout /t 15 /nobreak > nul
goto start
