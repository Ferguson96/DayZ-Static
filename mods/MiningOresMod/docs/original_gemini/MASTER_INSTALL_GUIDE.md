# Complete All-In-One Implementation Guide (Canvas → DayZ Tools → Server)

Follow this checklist to take every separate script from Canvas, drop them into **one clean `MiningOresMod` folder**, pack with DayZ Tools, and run them with **CF**, **DayZ Expansion**, and **AI Survivors (`3841359763`)**.

---

## Step 1 — Save Each File from Canvas to Your PC

For **each** file open in Canvas:
1. Click the file tab in Canvas (top bar of the Canvas panel).
2. Click inside the code, press `Ctrl + A` then `Ctrl + C` to copy (or use the Canvas **Download** icon if visible).
3. Open **Notepad++** or **VS Code**, paste (`Ctrl + V`), and save (`Ctrl + S`) with the exact filename and extension listed below into your `P:\MiningOresMod\` folders.

*(Tip: When saving in Windows Notepad, set "Save as type" to **All Files** so Windows doesn't add `.txt` at the end of `.c` or `.cpp` files!)*

### Complete File Checklist & Exact Destinations

```text
P:\MiningOresMod\
├── config.cpp                         <- Start with config.cpp, then merge additions below
└── Scripts\
    ├── 4_World\
    │   ├── MiningOres.c               <- Core ores, rocks, ActionMineOreRock
    │   ├── ForgeAndAnvil.c            <- Ingots, Forge/Anvil kits & stations
    │   ├── SkillSystem.c              <- XP, levels, JSON persistence, CF RPCs, AI guard
    │   ├── Munitions.c                <- System 1: Black Powder & Reloading Bench
    │   ├── Alchemy.c                  <- System 2: Apothecary Table & Field Medicine
    │   └── Engineering.c              <- System 3: Engineering Bench, Alarm & Reinforce Kit
    └── 5_Mission\
        ├── MiningSpawner.c            <- Spawns Iron, Copper, Bronze, Steel rocks
        ├── SkillSystem_Mission.c      <- Loads/saves XP JSON on connect/disconnect
        └── MunitionsSpawner.c         <- Spawns Sulfur & Saltpeter rocks
```

---

## Step 2 — Merge the 4 Config Snippets into `P:\MiningOresMod\config.cpp`

Open `P:\MiningOresMod\config.cpp` and combine:
1. **`requiredAddons[]`** inside `class CfgPatches -> class MiningOresMod`:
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
       "DZ_Weapons_Ammunition",
       "DZ_Weapons_Explosives",
       "DZ_Gear_Medical",
       "DZ_Structures_Signs",
       "JM_CF_Scripts"
   };
   ```
2. **`CfgVehicles` classes**: Paste the class definitions from these three Canvas files inside `class CfgVehicles { ... };` (keep each forward declaration like `class Stone;`, `class ItemBase;`, `class WoodenCrate;` only **once** at the top of `CfgVehicles`):
   - `config_forge_addition.cpp`
   - `config_munitions.cpp`
   - `config_alchemy.cpp`
   - `config_engineering.cpp`
3. **`units[]`**: Add all new class names (`Ore_*`, `MiningRock_*`, `Ingot_*`, `*_Kit`, `*_Station`, `BlackPowder`, `Brass_Casing`, `FieldTonic_Stamina`, `Salve_Infection`, `Injector_Adrenaline`, `Copper_Wire`, `Base_Alarm`, `Base_ReinforceKit`) to `units[]`.

---

## Step 3 — Add the 3 New Skill XP Fields to `SkillSystem.c`

Open `P:\MiningOresMod\Scripts\4_World\SkillSystem.c`:
1. Inside `class SkillPlayerData`:
   ```c
   int GunsmithingXP;
   int AlchemyXP;
   int EngineeringXP;
   ```
2. Inside the `SkillPlayerData(...)` constructor:
   ```c
   GunsmithingXP = 0;
   AlchemyXP = 0;
   EngineeringXP = 0;
   ```
3. Inside `SkillManager.AwardXP` → `switch (skillName)`:
   ```c
   case "Gunsmithing": data.GunsmithingXP += amount; break;
   case "Alchemy":     data.AlchemyXP     += amount; break;
   case "Engineering": data.EngineeringXP += amount; break;
   ```

---

## Step 4 — Verify Models & Coordinates

1. In `P:\dz\`, confirm these placeholder `.p3d` paths exist:
   - `\dz\rocks\stone6_lava_boulder.p3d`
   - `\dz\gear\cooking\fireplace.p3d`
   - `\dz\gear\camping\wooden_crate.p3d`
   - `\dz\gear\consumables\stone.p3d`
   *(Swap any missing path in `config.cpp` with a `.p3d` from the same folder.)*
2. Replace the example XYZ coordinates in `MiningSpawner.c` and `MunitionsSpawner.c` with real positions from your map (grabbed via VPP Admin Tools or DayZ Editor).

---

## Step 5 — Pack & Sign in DayZ Tools

1. **Mount `P:\`** (DayZ Tools → Settings → Project Drive → Extract Game Data).
2. **Addon Builder**:
   - **Addon source directory**: `P:\MiningOresMod`
   - **Destination directory**: `P:\Mods\@MiningOresMod\addons\`
   - **Options** → Path to project folder: `P:\`
   - Click **Pack**.
   *(If packing stops with an error, enable "Extended logging" and read the generated `.log` file.)*
3. **DS Utils**:
   - Create your key pair (`.bikey` + `.biprivatekey`) once.
   - Sign `MiningOresMod.pbo` with your `.biprivatekey`.
   - Copy the public `.bikey` into your server's `keys\` folder.

---

## Step 6 — Launch Parameters & First Test

Add `@MiningOresMod` alongside CF, DayZ Expansion, and AI Survivors:
- `-mod=@CF;@DayZ-Expansion-Core;@DayZ-Expansion-AI;@MiningOresMod`
- `-servermod=@AISurvivors`

Once loaded:
- Check your server `.RPT` log for `[MiningOresMod] Spawned ...` and `[MiningOresMod] MunitionsSpawner spawned ...`.
- Confirm a player JSON file appears at `profiles\MiningOresMod\Players\<Steam64ID>.json` when you connect or earn XP.
- Confirm AI Survivors **do not** create JSON files in that folder.
