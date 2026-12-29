# Test Checklist

_Updated 2026-12-29. Work from top to bottom and tick a box once it works in game._
If something fails, note what happened and save the newest `.RPT` from the server's `profiles` folder.
Don't upload raw logs to GitHub: this repo is public, and logs can contain Steam IDs and IP addresses.

## Done
- [x] Server boots and can be joined with no mods
- [x] Default spawn gear and unlimited sprint
- [x] Server boots and can be joined with all 16 mods
- [x] VPP Admin Tools opens
- [x] Loot, Trader and quest files installed, and the server boots with them
- [x] KOTH zones, timings and crate loot set up, and tested on a separate test world

## 1. Loot
- [ ] Stop the server, delete `storage_1`, start it and join. **This wipes the test world.** Skip it if already done since the loot update
- [ ] The newest `.RPT` has no `will be ignored` lines naming `BBP_`, `mmg_`, `CP_`, `AC_` or `CodeLock`
- [ ] Industrial areas and farms: code locks, BBP cement or blueprints, MMG kits
- [ ] Farms and hunting spots: cannabis seed packs
- [ ] Towns, farms and hunting stands: hunting rifles or shotguns, with ammo
- [ ] Military areas: M4A1, AKM, FAL or SVD, with matching mags

## 2. Saving across a restart
Place these, wait a few minutes, restart the server, then check they're still there.
- [ ] BBP wall or floor
- [ ] MMG locker with an item inside
- [ ] Code lock on a door or gate, with its code still set

## 3. Trader
Setup: stop the server, back up its `profiles\Trader\TraderConfig.txt`, then copy in the new one from this repo.
Do the same for `profiles\SF_KOTH\Loot.json` and the `profiles\ExpansionMod\Quests\Quests` folder. Prices are explained in [`ECONOMY.md`](ECONOMY.md).
- [ ] The `.RPT` has no Trader errors
- [ ] Kumyrna: 4 traders stand on the ground, not floating or sunk
- [ ] Green Mountain: 3 Black Market traders stand on the ground
- [ ] Every category opens at all 7 traders
- [ ] Spawn `MoneyRuble100` with VPP, then buy a pistol, a magazine, an ammo box and a barrel
- [ ] Sell a rifle and 10 loose rounds
- [ ] Cannabis sells at the Black Market drug dealer, and no Kumyrna trader buys it
- [ ] Kumyrna: you can't be hurt in the safe zone. Green Mountain: you can
- [ ] The Black Market traders can't be killed
- [ ] Kumyrna sells SMGs and basic AKs (AKM 12,000). The Black Market only buys them
- [ ] Big purchase: spawn 50,000 in `MoneyRuble100` and buy an SVD. Check the price is taken correctly and the cash fits in your inventory
- [ ] Sell a drug brick (Skunk 18,000) and check you get the full amount

## 4. Quests
- [ ] The `.RPT` has no `ValidateQuestConfiguration` errors
- [ ] The Quartermaster (Kumyrna) and the Fixer (Green Mountain) stand on the ground and open a quest menu
- [ ] Starter Supply Run: take it, turn it in, and get the items plus 500 rubles
- [ ] Clean Streets: kills count up
- [ ] Base Builder's Contract: lets you choose the Code Lock or the cement
- [ ] A Word at Green Mountain: completes at the Fixer and unlocks the Fixer's quests
- [ ] Airfield clearance: kills count at the airfield and don't count elsewhere
- [ ] A daily quest disappears after turning it in and comes back after the 08:00 reset

## 5. KOTH
Solo setup: in the server's `profiles\SF_KOTH\General.json`, set `MinimumPlayersOnline` to `1` and
`InitialSpawnDelaySeconds` to `60`, then restart the server.
- [ ] The server's `profiles\SF_KOTH` files match the ones in this repo
- [ ] An event starts and is announced
- [ ] The flag stands on the ground and infected waves spawn
- [ ] Holding the zone captures it (about 15 minutes alone)
- [ ] The reward crate appears, opens and has loot
- [ ] Green Mountain: the traders can still be used during an event
- [ ] Afterward, set the two values back to `3` and `600`

## 6. Other mod features (spawn the items with VPP)
- [ ] BBP: pieces snap together and can be built up
- [ ] Code Lock: set a code, lock, and unlock
- [ ] Code Lock and MMG's own lock feature don't clash
- [ ] MMG: a locker kit places, opens, and stores items
- [ ] Zen's skill tree opens with **U** and a perk can be earned
- [ ] CannabisPlus: plant a seed, harvest, dry on a drying post, then bag it
- [ ] AgricultureCore: craft a compost bin (10 planks + 20 nails)
- [ ] TreeHouse: a treehouse part spawns with VPP

## 7. With friends
- [ ] A friend can join with the password and isn't kicked for mods
- [ ] A friend can't open your code lock
- [ ] KOTH starts with 3 players online on the normal settings
- [ ] Play a few sessions and note any loot or prices that feel wrong

## Next steps after testing
- [ ] Fix whatever failed above, then tune loot and prices
- [ ] Decide if build-anywhere stays, since it also lets players build through walls and rocks
- [ ] MiningOresMod: install DayZ Tools, pack the mod and fix compile errors
- [ ] MiningOresMod: pick real rock locations and decide how players get station kits
- [ ] MiningOresMod: run the test table in [`mods/MiningOresMod/README.md`](../mods/MiningOresMod/README.md)
- [ ] AI Survivors, once MiningOresMod works

## Optional files to send Claude
- [ ] `BBP_Settings.json` from the BBP folder in `profiles`
- [ ] BBP's trader file, if there's one in `@BaseBuildingPlus\info`
