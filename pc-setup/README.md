# Testing MiningOresMod on your PC

Your normal `start.bat` and `serverDZ.cfg` are never changed. Nothing needs merging.

## Before you start

- Install **DayZ Tools** in Steam (Library > Tools, free) and start it once.
- Make sure your server is closed and already works with your normal `start.bat`.
- Download this branch and extract it anywhere:
  https://github.com/Ferguson96/DayZ-Static/archive/refs/heads/claude/keen-newton-7hla4d.zip

## Steps

1. Open `pc-setup` and double-click **`1-INSTALL-TEST.bat`**. If Windows warns you, choose *More info > Run anyway*.
   If it can't find your server or DayZ Tools, it asks you to paste the folder. Wait for the green **READY**.
2. In your server folder, double-click **`start_mining_test.bat`**.
3. In the DayZ Launcher, open **Mods**, add a **local mod**, and pick the `@MiningOresMod` folder inside your server folder.
   Turn it on with your usual mods and join.

If the server shows "Can't compile", close the server **and** its black window (it restarts itself otherwise),
double-click **`2-COLLECT-LOGS.bat`**, and send Claude the `mining-report.txt` it opens.
After a fix, download the branch again and repeat from step 1.

## Quick check in game

Wait 2 minutes after the server starts for the rocks to appear.

1. Spawn a `Pickaxe` with VPP Admin Tools and teleport near X 7064, Z 3813 (the Chernogorsk copper site).
2. Mine a copper rock: you should see `+100 Mining XP` and reach Mining level 2.
3. Go to an iron rock: the prompt should say `[needs Mining 15]`.
4. Press **K** for skill levels and **U** for Zen's perks.
5. Double-click `2-COLLECT-LOGS.bat`: the first line should say `Spawned 133/133` (a few less is fine).

The full test table is in [`mods/MiningOresMod/README.md`](../mods/MiningOresMod/README.md).

## What the installer does

- Backs up your world save, `cfgeconomycore.xml` and Zen's config to `backup_before_mining` in the server folder (first run only).
- Packs and signs the mod, and puts it and its public key on the server.
- Turns on the mod's item list in `cfgeconomycore.xml`, and sets Zen's XP loss on death to 0.
- Creates `start_mining_test.bat`: your `start.bat` plus this mod. Expansion-AI and AI Survivors stay off.

The private signing key is saved in `%LOCALAPPDATA%\MiningOresMod-keys`. Don't share it.

## Going back

Close the server. From `backup_before_mining`, copy `cfgeconomycore.xml` and the `storage_...` folder back into your mission
folder (delete the current `storage_...` folder first), and `ZenSkillsConfig.json` into `profiles\Zenarchist\Skills`.
Then use your normal `start.bat`. This returns the world to how it was before the test.
