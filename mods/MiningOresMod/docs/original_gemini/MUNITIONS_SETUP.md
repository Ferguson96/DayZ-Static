# System 1 of 3 — Black Powder & Munitions Setup Guide

## 1. Place the Files in `P:\MiningOresMod\`

```text
P:\MiningOresMod\
├── config.cpp                         (merge config_munitions.cpp into this)
└── Scripts\
    ├── 4_World\
    │   ├── MiningOres.c
    │   ├── ForgeAndAnvil.c
    │   ├── SkillSystem.c
    │   └── Munitions.c                <-- NEW
    └── 5_Mission\
        ├── MiningSpawner.c
        ├── SkillSystem_Mission.c
        └── MunitionsSpawner.c         <-- NEW
```

## 2. Update `config.cpp`

- Add `"DZ_Weapons_Ammunition"` and `"DZ_Weapons_Explosives"` to `CfgPatches -> MiningOresMod -> requiredAddons[]`.
- Add `"Ore_Sulfur"`, `"Ore_Saltpeter"`, `"MiningRock_Sulfur"`, `"MiningRock_Saltpeter"`, `"BlackPowder"`, `"Brass_Casing"`, `"Reloading_Kit"`, `"Reloading_Station"` to `CfgPatches -> MiningOresMod -> units[]`.
- Paste the classes from `config_munitions.cpp` inside your existing `class CfgVehicles { ... };` block (declare `class Ore_Base;`, `class MiningRock_Base;`, `class Stone;`, `class ItemBase;`, `class WoodenCrate;` only once).

## 3. Add `GunsmithingXP` to `SkillSystem.c` (2 quick lines)

1. Inside `class SkillPlayerData`:
   ```c
   int GunsmithingXP;
   ```
   and inside `SkillPlayerData(...)` constructor:
   ```c
   GunsmithingXP = 0;
   ```
2. Inside `SkillManager.AwardXP` `switch (skillName)`:
   ```c
   case "Gunsmithing": data.GunsmithingXP += amount; break;
   ```

## 4. Repack & Test in DayZ Tools

1. Swap the placeholder coordinates in `MunitionsSpawner.c` for real positions from your map.
2. Pack `P:\MiningOresMod` with **Addon Builder** and re-sign with **DS Utils**.
3. In-game quick test (via admin tool):
   - Spawn `Pickaxe`, `Reloading_Kit`, `Ore_Sulfur`, `Ore_Saltpeter`, `Ingot_Copper`, and `Ingot_Steel`.
   - Place `Reloading_Kit` with the hologram → turns into `Reloading_Station`.
   - Hold `Ore_Sulfur` (with `Ore_Saltpeter` in inventory) and look at the bench → **Mix Black Powder** (`+20 Gunsmithing XP`).
   - Hold `Ingot_Copper` / `Ingot_Bronze` / `Ingot_Iron` / `Ingot_Steel` (with `BlackPowder` in inventory) and look at the bench → crafts `7.62x39`, `5.56x45`, `.308 Win`, or `M67Grenade` (`+35 Gunsmithing XP`).

## 5. Built-in Perk ID
- `gunsmith_bulk` — yields 3× `BlackPowder` instead of 2× when mixing, and gives a 35% chance to craft a bonus ammo box or grenade.
