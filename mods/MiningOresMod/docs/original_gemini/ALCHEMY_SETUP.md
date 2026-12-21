# System 2 of 3 — Medicine & Field Alchemy Setup Guide

## 1. Place the Files in `P:\MiningOresMod\`

```text
P:\MiningOresMod\
├── config.cpp                         (merge config_alchemy.cpp into this)
└── Scripts\
    ├── 4_World\
    │   ├── MiningOres.c
    │   ├── ForgeAndAnvil.c
    │   ├── SkillSystem.c
    │   ├── Munitions.c
    │   └── Alchemy.c                  <-- NEW
    └── 5_Mission\
        ├── MiningSpawner.c
        ├── SkillSystem_Mission.c
        └── MunitionsSpawner.c
```

*(No extra map spawner is needed — every recipe uses vanilla loot players already find.)*

## 2. Update `config.cpp`

- Add `"DZ_Gear_Medical"` to `CfgPatches -> MiningOresMod -> requiredAddons[]`.
- Add `"Apothecary_Kit"`, `"Apothecary_Station"`, `"FieldTonic_Stamina"`, `"Salve_Infection"`, and `"Injector_Adrenaline"` to `CfgPatches -> MiningOresMod -> units[]`.
- Paste the classes from `config_alchemy.cpp` inside your existing `class CfgVehicles { ... };` block (declare `class ItemBase;`, `class WoodenCrate;`, `class VitaminBottle;`, `class BandageDressing;`, and `class Epinephrine;` only once).

## 3. Add `AlchemyXP` to `SkillSystem.c` (2 quick lines)

1. Inside `class SkillPlayerData`:
   ```c
   int AlchemyXP;
   ```
   and inside the constructor:
   ```c
   AlchemyXP = 0;
   ```
2. Inside `SkillManager.AwardXP` `switch (skillName)`:
   ```c
   case "Alchemy": data.AlchemyXP += amount; break;
   ```

## 4. Repack & Test in DayZ Tools

1. Pack `P:\MiningOresMod` with **Addon Builder** and re-sign with **DS Utils**.
2. In-game quick test (via admin tool):
   - Spawn `Apothecary_Kit`, `PlantMaterial`, `CharcoalTablets`, `Rag`, `DisinfectantAlcohol`, and `Lard`.
   - Place `Apothecary_Kit` with the hologram → turns into `Apothecary_Station`.
   - Hold `PlantMaterial` + have `CharcoalTablets` → **Brew Field Stamina Tonic** (`+20 Alchemy XP`).
   - Hold `Rag` + have `DisinfectantAlcohol` (or `DisinfectantSpray`) → **Brew Antiseptic Field Salve** (`+25 Alchemy XP`).
   - Hold `Lard` + have `CharcoalTablets` → **Brew Crafted Adrenaline Injector** (`+35 Alchemy XP`).

## 5. Built-in Perk IDs
- `alchemy_potent` — increases healing, shock, energy, and hydration restored by brewed medicine by 50%+.
- `alchemy_steady` — 25% chance to brew a bonus item at the Apothecary Table.
