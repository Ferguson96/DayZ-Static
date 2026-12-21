# System 3 of 3 — Engineering & Power Setup Guide

## 1. Place the Files in `P:\MiningOresMod\`

```text
P:\MiningOresMod\
├── config.cpp                         (merge config_engineering.cpp into this)
└── Scripts\
    ├── 4_World\
    │   ├── MiningOres.c
    │   ├── ForgeAndAnvil.c
    │   ├── SkillSystem.c
    │   ├── Munitions.c
    │   ├── Alchemy.c
    │   └── Engineering.c              <-- NEW
    └── 5_Mission\
        ├── MiningSpawner.c
        ├── SkillSystem_Mission.c
        └── MunitionsSpawner.c
```

## 2. Update `config.cpp`

- Ensure `"DZ_Gear_Camping"` and `"DZ_Structures_Signs"` are listed in `CfgPatches -> MiningOresMod -> requiredAddons[]`.
- Add `"Copper_Wire"`, `"Engineering_Kit"`, `"Engineering_Station"`, `"Base_Alarm_Kit"`, `"Base_Alarm"`, and `"Base_ReinforceKit"` to `CfgPatches -> MiningOresMod -> units[]`.
- Paste the classes from `config_engineering.cpp` inside your existing `class CfgVehicles { ... };` block (declare `class Stone;`, `class ItemBase;`, `class WoodenCrate;`, and `class MetalWire;` only once).

## 3. Add `EngineeringXP` to `SkillSystem.c` (2 quick lines)

1. Inside `class SkillPlayerData`:
   ```c
   int EngineeringXP;
   ```
   and inside the constructor:
   ```c
   EngineeringXP = 0;
   ```
2. Inside `SkillManager.AwardXP` `switch (skillName)`:
   ```c
   case "Engineering": data.EngineeringXP += amount; break;
   ```

## 4. Repack & Test in DayZ Tools

1. Pack `P:\MiningOresMod` with **Addon Builder** and re-sign with **DS Utils**.
2. In-game quick test:
   - Spawn `Engineering_Kit`, `Ingot_Copper`, `Ingot_Iron`, and `Ingot_Steel`.
   - Place `Engineering_Kit` → turns into `Engineering_Station`.
   - Hold `Ingot_Copper` at the bench → **Craft Copper Wire** (`+15 Engineering XP`).
   - Hold `Ingot_Iron` + have `Copper_Wire` → **Craft Motion Alarm Kit** (`+35 Engineering XP`).
   - Hold `Ingot_Steel` + have `Copper_Wire` → **Craft Base Reinforcement Kit** (`+40 Engineering XP`).
   - Place `Base_Alarm_Kit` near your base — it scans every 5 seconds for nearby **players or AI Survivors** and sends an alert message to the owner (30-second cooldown).

## 5. Built-in Perk IDs
- `eng_efficient` — crafts 2× `Copper_Wire` per copper ingot and boosts `Base_ReinforceKit` repair strength from `250` to `400`.
- `eng_range` — expands `Base_Alarm` detection radius from `25 m` to `40 m`.
