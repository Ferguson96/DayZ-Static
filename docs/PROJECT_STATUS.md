# Project Status — DayZ-StaticP

_Last reviewed: 2026-12-21, against DayZ 1.30 vanilla mission files and scripts._

## Where the project is

| Phase | What | Status |
| :--- | :--- | :--- |
| 0. Planning | Server concept, mod list, economy/KOTH/quest drafts | ✅ Done |
| 1a. Server config | `serverDZ.cfg`, `start.bat`, mission overlay files | ✅ Written and reviewed (this pass) |
| 1b. First boot | Install server, download 16 Workshop mods, boot once | ✅ Boots and joinable with all mods |
| 1c. Mod configs | Trader / KOTH / Quests / BBP / CannabisPlus configs from generated files | ⬜ **Next step** |
| 1d. Playtest | Friends join, tune loot and prices | ⬜ |
| 2a. Custom mod source | `mods/MiningOresMod` (all systems + Expansion Pack 2) | 🟡 Consolidated and reviewed, **never compiled** |
| 2b. Build & test mod | DayZ Tools pack/sign, fix compile errors, in-game tests | ⬜ |
| 2c. AI Survivors | Expansion-AI + BaseBuilding + AI Survivors | ⬜ After 2b |
| 3. Backlog | Homesteading, logistics, hazards, social (see planning notes) | ⬜ Ideas only |

**In short:** planning and first boot are done.
The server boots with all 16 mods and is joinable. Next: mod loot files, then Trader, KOTH and quest configs.

## Fixed in this review

Server (Phase 1)
- `cfgeconomycore.xml` contained only the custom block. Copied over the vanilla file, it would have deleted the
  `<classes>` root classes and `<defaults>`, which breaks the Central Economy. It now has the full vanilla content plus our block.
- `init.c`: the pistol class is `MakarovIJ70`, not `IJ70` (players spawned with no gun). The magazine is now loaded with
  `SpawnAttachedMagazine()` (`CreateAttachment()` on a weapon leaves it unable to fire). Bandage and pistol go on the hotbar.
- `types_custom.xml`: `LAR` → `FAL` (the class name). NVGoggles/SeaChest/Barrel categories matched to vanilla.
  Removed SeaChest/Barrel/CombinationLock4/NailBox overrides, which had set spawns *lower* than vanilla.
  LargeTent and NVGoggles keep vanilla's anti-hoarding / heli-crash flags. M4A1/FAL can still spawn in contaminated zones.
- Trader draft and KOTH plan: `LAR` → `FAL`, `IJ70` → `MakarovIJ70`.
- `start.bat`: saved with Windows (CRLF) line endings, which `goto` loops need (`.gitattributes` keeps it that way). Added commented Phase 2 lines and `-servermod` support.
- `cfggameplay.json`: version bumped to 123 to match DayZ 1.30 (cosmetic; the value isn't enforced).
- `serverDZ.cfg`: warning that this GitHub repo is **public** — never commit real passwords.

Custom mod (Phase 2): see [`mods/MiningOresMod/README.md`](../mods/MiningOresMod/README.md#what-was-fixed-in-review-vs-the-generated-code).

## Things I could not verify from here

- **Workshop IDs and @folder names** (no access to Steam). Check each one before downloading.
- **Third-party class names** in the Trader draft and quest plan: `BBP_*`, `mmg_*`, `CP_Cannabis*`, `CodeLock`.
  Confirm against each mod's `types.xml` after first boot (the draft already says this).
- **Trader file format**: Dr-J0nes' Trader also needs the currency header and its other files
  (`TraderObjects.txt`, `TraderVariables.txt`). Start from the example files shipped with the mod.
- **MiningOresMod** was checked line by line against the 1.30 scripts, but only Workbench / a real boot can prove it compiles.
- **Mining rock coordinates** come from vanilla map data and the script looks for clear ground, but nobody has walked them in-game yet.

## Gameplay notes worth a decision

- Build-anywhere (all hologram/construction checks off) also lets raiders/defenders build through walls and rocks.
  Consider turning `disableIsCollidingBBoxCheck` / `disableIsClippingRoofCheck` back on if that gets abused.
- Night acceleration multiplies on top of day: nights run at 32× real time. With the date pinned to late September that is roughly 20 real minutes of night and about 3 real hours of daylight.
- `staminaMinCap = 90` + zero sprint drain is effectively infinite stamina, as intended.
- Only 4 loot overrides are active; mods like BBP / CannabisPlus / MMG ship their own `types.xml` to add to `custom/`.

## Next steps (in order)

1. Install DayZ Server (Steam → Tools) or rent a host; copy the vanilla `mpmissions/dayzOffline.chernarusplus`.
2. Copy this repo's `serverDZ.cfg`, `start.bat` and mission overlay files on top. Set real passwords locally only.
3. Subscribe/download the 16 mods, verify IDs, fix `@folder` names, copy all `.bikey` files to `keys\`.
4. Boot once with only CF + Dabs + Expansion to confirm the base works, then add the rest a few at a time.
5. Read the server `.RPT` for errors; then fill in Trader/KOTH/Quest configs from the generated profile files.
6. Phase 2: follow [`pc-setup/README.md`](../pc-setup/README.md) to pack, install and test `mods/MiningOresMod`, then fix compile errors.
7. Forge and anvil kits are in the Trader draft; decide how players get the other station kits (Trader, loot or recipe) and check the mining sites in-game.
