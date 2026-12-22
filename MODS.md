# Mod List & Load Order

All mods below are sourced from the Steam Workshop for **PC**.

| Load Order | Mod Name | Workshop ID | Purpose |
| :--- | :--- | :--- | :--- |
| 1 | **Community Framework (CF)** | `1559212036` | Core dependency required by most DayZ mods |
| 2 | **Dabs Framework** | `2545327648` | Required framework for DayZ Expansion mods |
| 3 | **ZenModCore** | `3702420204` | Core dependency required by Zen's Skill Perk Tree |
| 4 | **DayZ-Expansion-Licensed** | `2116157322` | Licensed assets required by DayZ Expansion |
| 5 | **DayZ-Expansion-Core** | `2291785308` | Foundation mod required by Expansion Quests |
| 6 | **DayZ-Expansion-Quests** | `2828486817` | Custom quest NPCs, objectives, and rewards |
| 7 | **AgricultureCore** | *(confirm on Workshop)* | Required by CannabisPlus |
| 8 | **BaseBuildingPlus (BBP)** | `1710977250` | Snap-to-grid Ark-style building (Wood → Metal → Concrete) |
| 9 | **Code Lock** | `1646187754` | Digital PIN-code locks for doors, gates, and storage |
| 10 | **MMG Base Storage** | *(re-uploaded; old `2819118824` was removed)* | Gun racks, lockers, safes, and base storage cabinets |
| 11 | **TreeHouse** | `3467458480` | Static treehouse props & stairs for custom map spots/outposts |
| 12 | **Zens Skill Perk Tree** | `3601119520` | Survival progression & perks (key: `U`) — candidate for custom fork |
| 13 | **CannabisPlus** | `1932611410` | Growing, drying, packaging, and selling drugs |
| 14 | **Trader** (by Dr-J0nes) | `1590841260` | Safe-zone Trading Posts and high-risk Black Market trader |
| 15 | **SF KOTH** | `3726971390` | Dynamic King of the Hill events with loot crates & hazards |
| 16 | **VPP Admin Tools** | *(confirm on Workshop)* | Admin menu: item spawning, teleport (End = login, Home = menu) |

> Workshop IDs above were copied from the planning notes and have **not** been re-checked. Before first boot,
> open each one on the Steam Workshop and confirm the name/author, then make the `@folder` names in `start.bat`
> match what's on disk and copy every mod's `.bikey` into the server's `keys\` folder.

## Phase 2 — MiningOresMod + AI Survivors (not active yet)

These are already listed (commented out) in `start.bat`. Enable only after the custom mod is built.

| Load Order | Mod Name | Workshop ID | Purpose |
| :--- | :--- | :--- | :--- |
| after 6 | **DayZ-Expansion-AI** | *(look up)* | Required by AI Survivors |
| after 6 | **DayZ-Expansion-BaseBuilding** | *(look up)* | Required by AI Survivors v0.3.1+ |
| last | **@MiningOresMod** | local build | Custom mod in [`mods/MiningOresMod`](mods/MiningOresMod/README.md) |
| `-servermod` | **AI Survivors** | `3841359763` | Server-side AI survivor groups |

**Compatibility to test before going live:**
- Expansion-BaseBuilding alongside **BaseBuildingPlus** and **Code Lock** (overlapping base-building/lock systems).
- Two progression systems: **Zens Skill Perk Tree** (key `U`) and MiningOresMod's skill tree (key `K`).
- **Trader** (Dr-J0nes) is an older mod; Expansion-Market is the Expansion-native alternative if Trader breaks on the current DayZ version.

## Planned Economy & Quest Loop
1. **Build & Defend:** Establish bases using **BaseBuildingPlus**, **Code Lock**, and **MMG Base Storage**. Upgrade from Tier 1 Wood up to Tier 3 Concrete to resist raiders.
2. **Survival Progression:** Level up perks via **Zens Skill Perk Tree** (with potential custom perks added later via DayZ Tools).
3. **Grow & Package:** Cultivate strains using `CannabisPlus`, dry on Drying Posts, and package into bags/bricks.
4. **Sell & Gear Up:** Haul product to a safe-zone **Trading Post** or a no-safe-zone **Black Market** (`Trader`) for higher payouts, high-tier gear, and raiding explosives.
5. **Custom Quests:** Complete **DayZ-Expansion-Quests** contracts (deliveries, collections, target eliminations) from NPCs for bonus cash, raid gear, and progression rewards.
6. **Events:** Contend over **SF KOTH** zones for top-tier weapons, armor, and raid loot.