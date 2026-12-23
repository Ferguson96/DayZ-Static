# Test Checklist

Tick a box once it works in game. If something fails, note what happened and save the newest `.RPT` from the server's `profiles` folder.

## Already working
- [x] Server boots and can be joined with no mods
- [x] Default spawn gear and unlimited sprint
- [x] Server boots and can be joined with all 16 mods
- [x] VPP Admin Tools opens

## 0. Quick install (covers the setup for sections 1, 5 and 6)
- [ ] Close the server, unzip `DayZ-Update.zip`, and run `1-INSTALL.bat`. It backs up, installs the loot, Trader and quest files, and offers to reset the test world
- [ ] After testing, run `2-COLLECT-FILES.bat` and send Claude the zip it makes (newest log, KOTH and BBP settings)

## 1. Loot update (do this first)
Setup: `cfgeconomycore.xml` sits directly in the server's `mpmissions\dayzOffline.chernarusplus`, and its `custom` folder has 8 `types_...` files.
- [ ] Stop the server, delete `storage_1` (wipes the test world), start it again, and join
- [ ] The newest `.RPT` has no `will be ignored` lines naming `BBP_`, `mmg_`, `CP_`, `AC_` or `CodeLock`
- [ ] Industrial areas and farms: code locks, BBP cement or blueprints, MMG kits
- [ ] Farms and hunting spots: cannabis seed packs
- [ ] Towns, farms and hunting stands: hunting rifles or shotguns, with ammo (none found in the first 10 buildings, before the mod loot was added)
- [ ] Military areas: M4A1, AKM, FAL or SVD, with matching mags

## 2. Saving across a restart
Place these, wait a few minutes, restart the server, then check they're still there.
- [ ] BBP wall or floor
- [ ] MMG locker with an item inside
- [ ] Code lock on a door or gate, with its code still set

## 3. Mod features (spawn the items with VPP)
- [ ] BBP: pieces snap together and can be built up
- [ ] Code Lock: set a code, lock, and unlock
- [ ] Code Lock and MMG's own lock feature don't clash
- [ ] MMG: a locker kit places, opens, and stores items
- [ ] Zen's skill tree opens with **U** and a perk can be earned
- [ ] CannabisPlus: plant a seed, harvest, dry on a drying post, then bag it
- [ ] AgricultureCore: craft a compost bin (10 planks + 20 nails)
- [ ] TreeHouse: a treehouse part spawns with VPP

## 4. With a friend
- [ ] A friend can join with the password and isn't kicked for mods
- [ ] A friend can't open your code lock

## 5. Trader
Setup: copy `TraderConfig.txt` and `TraderObjects.txt` into the server's `profiles\Trader`. Keep the server's own `TraderVariables.txt`, `TraderVehicleParts.txt` and `TraderAdmins.txt`.
- [ ] Server boots with the new files, and the `.RPT` has no Trader errors
- [ ] Kumyrna: 4 traders standing on the ground, not floating or sunk
- [ ] Green Mountain: 3 Black Market traders standing on the ground
- [ ] Every category opens at all 7 traders
- [ ] Spawn `MoneyRuble100` with VPP, then buy a pistol, a magazine, an ammo box and a barrel
- [ ] Sell a rifle and 10 loose rounds
- [ ] Cannabis sells at the Black Market drug dealer, and no Kumyrna trader buys it
- [ ] Kumyrna: you can't be hurt in the safe zone. Green Mountain: you can
- [ ] The Black Market traders can't be killed

## 6. Quests
Setup: with the server stopped, delete the `Quests`, `Objectives` and `NPCs` folders inside the server's `profiles\ExpansionMod\Quests` (Expansion's examples), then copy ours in.
- [ ] The `.RPT` has no `ValidateQuestConfiguration` errors
- [ ] The Quartermaster (Kumyrna) and the Fixer (Green Mountain) stand on the ground and open a quest menu
- [ ] Starter Supply Run: take it, turn it in, and get the items plus 500 rubles
- [ ] Clean Streets: kills count up
- [ ] Base Builder's Contract: lets you choose the Code Lock or the cement
- [ ] A Word at Green Mountain: completes at the Fixer and unlocks the Fixer's quests
- [ ] Airfield clearance: kills count at the airfield and don't count elsewhere
- [ ] A daily quest disappears after turning it in and comes back the next day

## Later (needs setup first)
- [ ] KOTH: an event starts, can be captured, and drops its crate
- [ ] MiningOresMod: see the test table in [`mods/MiningOresMod/README.md`](../mods/MiningOresMod/README.md)

## Files still to send Claude
- [ ] The KOTH files from `profiles`
- [ ] `BBP_Settings.json` from the BBP folder in `profiles`
- [ ] BBP's trader file, if there's one in `@BaseBuildingPlus\info`
