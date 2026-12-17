# DayZ-StaticP

Private 15-player **Chernarus** PC DayZ server configured for coastal progression, boosted high-tier military PvP, base raiding, a drug-running economy, trading posts, and dynamic KOTH events.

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

## Fresh Spawn Loadout (`init.c`)
Every new spawn starts with:
- **Bag:** `AssaultBag_Green`
- **Survival:** `BandageDressing`, `WaterBottle`, `TacticalBaconCan`, `CombatKnife`, and `4x Rag`
- **Sidearm:** `IJ70` pistol with attached `Mag_IJ70_8Rnd` + `1x` extra `Mag_IJ70_8Rnd`

## Repository Structure
```text
DayZ-StaticP/
├── README.md
├── MODS.md
├── serverDZ.cfg
└── mpmissions/
    └── dayzOffline.chernarusplus/
        ├── cfgeconomycore.xml
        ├── cfggameplay.json
        ├── init.c
        └── custom/
            └── types_custom.xml