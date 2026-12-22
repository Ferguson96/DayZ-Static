# Test Checklist

Tick a box once it works in game. If something fails, note what happened and save the newest `.RPT` from the server's `profiles` folder.

## Already working
- [x] Server boots and can be joined with no mods
- [x] Default spawn gear and unlimited sprint
- [x] Server boots and can be joined with all 16 mods
- [x] VPP Admin Tools opens

## 1. Loot update (do this first)
Setup: `cfgeconomycore.xml` sits directly in the server's `mpmissions\dayzOffline.chernarusplus`, and its `custom` folder has 7 `types_...` files.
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

## Later (needs setup first)
- [ ] Trader: buy and sell at both traders
- [ ] KOTH: an event starts, can be captured, and drops its crate
- [ ] Expansion quests: accept, complete, and get the reward
- [ ] MiningOresMod: see the test table in [`mods/MiningOresMod/README.md`](../mods/MiningOresMod/README.md)

## Files still to send Claude
- [ ] The Trader, KOTH and Expansion quest files from `profiles`
- [ ] `BBP_Settings.json` from the BBP folder in `profiles`
- [ ] BBP's trader file, if there's one in `@BaseBuildingPlus\info`
