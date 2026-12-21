# Expansion Pack 2 Setup Guide
(Trophy Mounts + Blueprints & Research Desk + Visual Skill Tree UI)

All three systems drop straight into your existing `P:\MiningOresMod\` folder alongside Mining, Forge/Anvil, Munitions, Alchemy, Engineering, and `SkillSystem.c`. No 3D modeling is required—everything uses vanilla DayZ `.p3d` and default UI widget styles as placeholders.

## 1. Folder Placement on `P:\MiningOresMod\`

Copy each file into its exact spot:

```
P:\MiningOresMod\
├── config.cpp                           (merge the 3 config_*.cpp snippets into CfgVehicles)
├── GUI\
│   └── layouts\
│       └── SkillTree.layout
└── Scripts\
    ├── 4_World\
    │   ├── TrophyMounts.c
    │   └── Blueprints.c
    └── 5_Mission\
        ├── SkillTreeMenu.c
        └── SkillTree_Mission.c
```

## 2. Merging the Config Snippets into `config.cpp`

1. Paste the classes from:
   - `config_trophies.cpp`
   - `config_blueprints.cpp`
   - `config_skilltree.cpp`
   inside the existing `class CfgVehicles { ... };` block in `P:\MiningOresMod\config.cpp`.
2. Keep `class Inventory_Base;` and `class Container_Base;` **once** at the top of `CfgVehicles` (don't duplicate them).
3. Confirm `CfgPatches -> MiningOresMod -> requiredAddons[]` contains:
   `"DZ_Data"`, `"DZ_Gear_Camping"`, `"DZ_Gear_Consumables"`, `"DZ_Characters_Tops"`, `"JM_CF_Scripts"`.

## 3. Hooking Into `SkillSystem.c`

- **Trophy Mounts (`TrophyMounts.c`)**: Once `SkillSystem.c` is active, uncomment the `SkillManager.AwardXP(player, "Hunting", xp);` line inside `ActionMountTrophy::OnFinishProgressServer`.
- **Blueprints (`Blueprints.c`)**: Once `SkillSystem.c` is active, uncomment `SkillManager.AwardXP(player, "Crafting", 100);` inside `ActionStudyBlueprint::OnFinishProgressServer`.
- **Skill Tree UI (`SkillTree_Mission.c`)**: Make sure `SkillManager` exposes these static helpers (rename the calls in `SkillTree_Mission.c` if your method names differ):
  - `SkillManager.GetLevel(player)`
  - `SkillManager.GetTotalXP(player)`
  - `SkillManager.GetSkillPoints(player)`
  - `SkillManager.GetUnlockedPerks(player)` (returns `array<string>`)
  - `SkillManager.TryUnlockPerk(player, perkID)`

## 4. Repack, Sign & Test in DayZ Tools

1. Open **Addon Builder**:
   - Source: `P:\MiningOresMod`
   - Destination: `P:\Mods\@MiningOresMod\addons\`
   - Make sure **Copy directly** includes `*.layout` under **Options → List of files to copy directly** (e.g., `*.layout;*.paa;*.edds;*.ptc`).
   - Click **Pack**.
2. Sign the updated `MiningOresMod.pbo` with your `.biprivatekey` in **DS Utils**.
3. Copy the updated `@MiningOresMod` folder to both your server and client.
4. **In-game quick test (using VPP Admin Tools)**:
   - Spawn `Trophy_Stand_Kit` + `Trophy_ClanDogtag` → place the stand, mount the dogtag, then inspect the stand.
   - Spawn `ResearchDesk_Kit` + `BP_SteelGear` → place the desk, study the blueprint, then review unlocked blueprints (saves under `$profile:MiningOresMod\Blueprints\`).
   - Press **`K`** in-game to open the **Survivor Skill Tree** UI and verify your level, XP, points, and unlock buttons sync from the server.
