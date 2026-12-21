# MiningOresMod — Complete Drop-In Setup Guide

## 1. Final Folder Structure on `P:\`

```text
P:\MiningOresMod\
├── config.cpp
└── Scripts\
    ├── 4_World\
    │   ├── MiningOres.c
    │   ├── ForgeAndAnvil.c
    │   └── SkillSystem.c
    └── 5_Mission\
        ├── MiningSpawner.c
        └── SkillSystem_Mission.c
```

## 2. Update `config.cpp`

1. Merge the classes from `config_forge_addition.cpp` inside your `class CfgVehicles { ... };` block (keep `class Stone;` and `class HouseNoDestruct;` declared only once).
2. Add `"JM_CF_Scripts"` (for **CF**) and the vanilla gear addons to `CfgPatches -> MiningOresMod -> requiredAddons[]`:

```cpp
requiredAddons[] =
{
    "DZ_Data",
    "DZ_Gear_Consumables",
    "DZ_Rocks",
    "DZ_Gear_Tools",
    "DZ_Gear_Camping",
    "DZ_Characters_Vests",
    "DZ_Weapons_Melee",
    "JM_CF_Scripts"
};
```

## 3. Pack & Sign with DayZ Tools

1. Verify `\dz\rocks\stone6_lava_boulder.p3d`, `\dz\gear\cooking\fireplace.p3d`, and `\dz\gear\camping\wooden_crate.p3d` exist under your extracted `P:\dz\` folder.
2. Replace the example XYZ coordinates in `MiningSpawner.c` with real positions from your map.
3. Open **Addon Builder**:
   - Source: `P:\MiningOresMod`
   - Destination: `P:\Mods\@MiningOresMod\addons\`
   - Options → Project folder: `P:\`
   - Click **Pack**.
4. Open **DS Utils** → sign `MiningOresMod.pbo` with your `.biprivatekey`, and copy your public `.bikey` to your server's `keys\` folder.

## 4. Server Launch Parameters (with CF, Expansion & AI Survivors)

- **Client + Server mods (`-mod=`)**:
  `-mod=@CF;@DayZ-Expansion-Core;@DayZ-Expansion-AI;@MiningOresMod`
  *(Add the optional AI Survivors client mod to `-mod=` if you want survivor names/clan tags displayed.)*
- **Server-only mods (`-servermod=`)**:
  `-servermod=@AISurvivors`

## 5. Where Player XP Saves & How Perks Work

- Progression files auto-generate on the server at:
  `profiles\MiningOresMod\Players\<Steam64ID>.json`
- **AI Survivors safety**: Every XP award, JSON load/save, and CF RPC call checks `player.GetIdentity() != null`, so Expansion AI / AI Survivors never create junk JSON files or throw RPC errors.
- **Built-in XP awards**: Mining (`+20`), Smelting (`+15`), Smithing (`+35`), Fishing (`+25`), Hunting/Skinning (`+30`), Building (`+40`), Crafting (`+15`).
- **Built-in Perk IDs**:
  - `mining_efficiency` — 25% less pickaxe/sledgehammer durability loss.
  - `mining_yield` — 25% chance to drop a bonus ore nugget.
  - `smithing_master` — 25% chance to refund 1 ingot when forging at the anvil.
