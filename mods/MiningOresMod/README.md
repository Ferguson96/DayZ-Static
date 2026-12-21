# MiningOresMod

Custom DayZ mod for DayZ-StaticP: mining, smelting/smithing, black powder & munitions, field alchemy,
engineering (motion alarm, reinforce kits), trophy mounts, blueprints and a skill tree (key **K**).

**Status: source consolidated and reviewed against the DayZ 1.30 scripts, but never compiled or tested in-game.**
The first Workbench / server boot will almost certainly surface a few errors. Fix them one RPT line at a time.

## Folder layout (copy this whole folder to `P:\MiningOresMod\`)

```text
MiningOresMod/
├── config.cpp                     all item classes (one merged CfgVehicles)
├── GUI/layouts/SkillTree.layout
├── Scripts/
│   ├── 4_World/
│   │   ├── Common.c               shared helpers + kit/station base classes
│   │   ├── ActionRegistry.c       registers every custom action (one place)
│   │   ├── MiningOres.c           ores, rock nodes, Mine Ore action
│   │   ├── ForgeAndAnvil.c        ingots, forge/anvil, smelt + smith actions
│   │   ├── SkillSystem.c          XP, levels, perks, JSON saves
│   │   ├── Munitions.c            sulfur/saltpeter, black powder, ammo
│   │   ├── Alchemy.c              apothecary table, tonics/salves/injectors
│   │   ├── Engineering.c          copper wire, motion alarm, reinforce kit
│   │   ├── TrophyMounts.c         trophy stand, trophy drops, AI dogtags
│   │   └── Blueprints.c           research desk, blueprint unlocks + recipe gates
│   └── 5_Mission/
│       ├── MiningSpawner.c        spawns all rock nodes (placeholder coordinates!)
│       ├── SkillSystem_Mission.c  server: load/save on connect, RPCs
│       ├── SkillTreeMenu.c        the K window
│       └── SkillTree_Mission.c    client: K key + data sync
└── docs/original_gemini/          the original generated guides/snippets, for reference only
```

The server economy file for these items is `mpmissions/dayzOffline.chernarusplus/custom/types_miningoresmod.xml`
(commented out in `cfgeconomycore.xml` until the mod is installed).

## Build & install

1. DayZ Tools → **Workdrive**: mount `P:\` and extract game data (needed so the `\dz\...` model paths resolve).
2. Copy this folder to `P:\MiningOresMod\`.
3. **Addon Builder**: source `P:\MiningOresMod`, destination `P:\Mods\@MiningOresMod\addons\`.
   Under *Options → List of files to copy directly* make sure `*.layout` is included
   (e.g. `*.layout;*.paa;*.edds;*.ptc`), otherwise the Skill Tree window won't load. Pack.
4. **DS Utils**: create a key pair once, sign `MiningOresMod.pbo`, copy the `.bikey` to the server's `keys\`.
5. Copy `@MiningOresMod` to the server and to every player's client.
6. In `start.bat`, uncomment the two PHASE 2 lines (adds Expansion-AI, Expansion-BaseBuilding,
   `@MiningOresMod` and `-servermod=@AISurvivors`).
7. In `cfgeconomycore.xml`, uncomment the `types_miningoresmod.xml` line.
8. Replace the placeholder coordinates in `Scripts/5_Mission/MiningSpawner.c` with real spots.

## Quick in-game test (admin tool)

| Test | Spawn | Expect |
| :--- | :--- | :--- |
| Mining | `Pickaxe`, stand at a rock from `MiningSpawner.c` | "Mine Iron Ore (6 left)", ore drops, +20 Mining XP |
| Forge | `Forge_Kit`, `Anvil_Kit`, `Ore_Iron` x4 | Kits place via hologram → stations; smelt ore → ingot; 2 iron ingots → Forged Iron Pickaxe |
| Munitions | `Reloading_Kit`, `Ore_Sulfur`, `Ore_Saltpeter`, `Ingot_Copper` | Mix Black Powder, then ingot + powder → 7.62 ammo box |
| Alchemy | `Apothecary_Kit`, `PlantMaterial`, `CharcoalTablets` | Brew Field Stamina Tonic |
| Engineering | `Engineering_Kit`, `Ingot_Copper`, `Ingot_Iron` | Copper Wire, then Motion Alarm Kit; alarm warns you when another player/AI comes within 25 m |
| Blueprints | `ResearchDesk_Kit`, `BP_SteelGear`, `Ingot_Steel` x4 | Steel vest is refused before studying, allowed after |
| Trophies | `Trophy_Stand_Kit`, `Trophy_ClanDogtag` | Mount → +75 Hunting XP, trophy is consumed |
| Skill tree | press **K** | Level / XP / points shown; unlocking a perk spends a point |

Check the server `.RPT` for `[MiningOresMod]` lines and `profiles\MiningOresMod\Players\<Steam64ID>.json`.

## What was fixed in review (vs. the generated code)

Compile/load blockers
- HTML entities (`array&lt;string&gt;`) pasted into 5 files instead of `<` `>`.
- `SkillTree_Mission.c` called 5 `SkillManager` methods that didn't exist (`GetLevel`, `GetTotalXP`, `GetSkillPoints`, `GetUnlockedPerks`, `TryUnlockPerk`) and `GetInput().GetActionDown(UAUIBack)`, which isn't in DayZ 1.30.
- Config classes inherited from `ItemBase` (a script class); config must use `Inventory_Base`.
- Eight separate `CfgVehicles` snippets with duplicate base declarations; unverified `requiredAddons` names.
- `modded class` of the mod's own classes from other files of the same module (e.g. `Engineering.c` modding `Ingot_Base` from `ForgeAndAnvil.c`), which depends on file load order. The actions are now added directly in the original classes.
- `ActionMineOreRock` was implemented twice (once in `MiningOres.c`, again in `SkillSystem.c`); there is now one copy.

Things that would have compiled but not worked
- All 8 placeable kits returned `IsBasebuildingKit() = true`, which makes the vanilla hologram look for a missing `<Kit>Placing` class: **nothing could be placed**.
- "Mount Trophy" and "Study Blueprint" were registered on the stand/desk instead of the held item, so they never appeared.
- Skill-tree buttons unlocked `mining_speed` / `smith_master`, which no code checks; 3 real perks had no button. The UI now has all 8 real perks.
- The antiseptic salve bonus used `OnApply()`, which vanilla bandaging never calls.
- Fishing XP fired on every bite roll (including misses), not on a catch.
- The motion alarm forgot its owner after every server restart (owner wasn't saved).
- Loose ores were spawned on every restart and are persisted, so piles would grow forever.
- Trophies mounted into the stand's cargo could be taken back out and re-mounted for infinite XP.
- Animal trophies had no source at all (now dropped by skinning stag/bear/wolf/boar).
- Blueprints unlocked nothing; they now gate the steel vest, M67, adrenaline injector and reinforce kit.
- Respec blueprint didn't refund points; `SkillManager.ResetPerks()` now does.
- The perk-unlock RPC let the client choose the cost and any perk name.
- Engineering consumed the ingot before checking for copper wire.

## Known gaps (design decisions for you)

- **No way to obtain the station kits** (`Forge_Kit`, `Anvil_Kit`, ...) except admin spawn. Pick one: sell them at the
  Trader, add them as loot in `types_miningoresmod.xml`, or add crafting recipes.
- `Smith_SteelMachete` and `Brass_Casing` exist but no recipe produces/uses them. Copper ingots at the anvil make an
  iron pickaxe (placeholder).
- All models are vanilla placeholders (crate, fireplace, stone, bone, paper).
- `Base_ReinforceKit` only targets vanilla `BaseBuildingBase` (fences/watchtowers). BaseBuildingPlus parts may not count.
- Two progression systems: this mod's Skill Tree (K) and Zen's Skill Perk Tree (U). Decide if you want both.
