# DayZ-StaticP

Private 15-player **Chernarus** PC DayZ server configured for coastal progression, Ark-style snap-to-grid base building, boosted high-tier military PvP, base raiding, a drug-running economy, trading posts, dynamic KOTH events, custom quest NPCs, and a custom crafting/skill mod (MiningOresMod).

## Server Overview
- **Map:** Chernarus (`dayzOffline.chernarusplus`)
- **Max Players:** 15
- **Progression:** Vanilla coastal spawns — gear up on the coast and push north/west for Tier 3 & 4 military loot.
- **Time Cycle:** Accelerated day/night (`serverTimeAcceleration = 4`, `serverNightTimeAcceleration = 8`, persistent time enabled).
- **Gameplay Rules (`cfggameplay.json`):**
  - Practically infinite stamina with a 12 kg carry-weight threshold before penalties kick in.
  - Build-anywhere enabled (collision/roof/angle checks disabled).
  - Base and container damage enabled (raiding & PvP active).
  - In-game map unlocked without needing a physical map item, with player position & nav info displayed.

## Key Mods & Features
Full load order and Steam Workshop IDs are tracked in [`MODS.md`](MODS.md).
- **Base Building & Storage:** **BaseBuildingPlus (BBP)** for snap-to-grid structures with multi-tier upgrades (Wood → Metal → Concrete), **Code Lock** for digital PIN-code doors/gates, and **MMG Base Storage** for gun racks, lockers, and safes.
- **Illicit Economy & Trading:** **CannabisPlus** for growing, drying, and packaging drugs to sell at the high-risk **Black Market**, the only place that buys them (**Trader** by Dr-J0nes).
- **Dynamic Events:** **SF KOTH** for King of the Hill zones with custom loot crates and hazards.
- **Quests:** **DayZ-Expansion-Quests** NPC contracts (see `profiles/ExpansionMod/Quests/Quests_Plan.md`).
- **Custom mod (Phase 2):** [`mods/MiningOresMod`](mods/MiningOresMod/README.md) adds mining, smithing, munitions, alchemy, engineering, trophies, blueprints and a skill tree. Not built yet.

Project status and the review checklist live in [`docs/PROJECT_STATUS.md`](docs/PROJECT_STATUS.md).

## Fresh Spawn Loadout (`init.c`)
Every new spawn starts with:
- **Bag:** `AssaultBag_Green`
- **Survival:** `BandageDressing`, `WaterBottle`, `TacticalBaconCan`, `CombatKnife`, and `4x Rag`
- **Sidearm:** IJ-70 pistol (`MakarovIJ70`) with a loaded `Mag_IJ70_8Rnd` + `1x` extra `Mag_IJ70_8Rnd`

## Repository Structure
```text
DayZ-Static/
├── README.md
├── MODS.md
├── docs/
│   └── PROJECT_STATUS.md          current stage, open issues, next steps
├── serverDZ.cfg
├── start.bat
├── mpmissions/
│   └── dayzOffline.chernarusplus/  only the files we CHANGE; copy them over the vanilla mission folder
│       ├── cfgeconomycore.xml
│       ├── cfggameplay.json
│       ├── init.c
│       └── custom/
│           ├── types_custom.xml
│           ├── types_trader.xml          (money items)
│           └── types_miningoresmod.xml   (Phase 2, disabled by default)
├── mods/
│   └── MiningOresMod/              source for the custom mod (pack with DayZ Tools)
└── profiles/
    ├── Trader/
    │   ├── TraderConfig.txt        shops and prices
    │   ├── TraderObjects.txt       trader positions and scenery
    │   └── mod_price_lists/        price lists shipped with the mods (reference)
    ├── SF_KOTH/
    │   └── KOTH_Plan.md
    └── ExpansionMod/
        └── Quests/
            ├── Quests_Plan.md          quest overview
            ├── NPCs/
            ├── Quests/
            └── Objectives/
```

> The mission folder here is an **overlay**: start from the vanilla `dayzOffline.chernarusplus` that ships with
> DayZ Server, then copy these files on top. Don't use it as a standalone mission.
