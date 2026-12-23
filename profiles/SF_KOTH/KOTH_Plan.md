# SF KOTH Event Plan

Original plan for **SF KOTH** (`3726971390`). See "What is installed" for the live settings.

## Recommended Settings
- **Min Players to Trigger:** 3 (keeps events from spawning when only 1–2 friends are on)
- **Event Duration:** 10–15 minutes to capture + brief warm-up countdown
- **Hazards:** Toggle dynamic gas/fog around outer edges for high-tier zones
- **Cooldown Between Events:** 45–60 minutes

## Target Locations (Chernarus)
| Zone | Map Area | Risk Tier | Notes |
| :--- | :--- | :--- | :--- |
| **Staryy Sobor** | Central | Medium | Open sightlines, good mid-map PvP |
| **Green Mountain** | West-Central | Medium–High | Tight hill defense, great for grenades |
| **NWAF (Bashnya)** | Northwest | High | End-game military compound fights |
| **Tisy Military** | Far Northwest | Extreme | Top-tier raid loot only |

> **Green Mountain is also the Black Market** (see `profiles/Trader/TraderObjects.txt`). This is on purpose: KOTH fights
> happen on top of the only place that buys drugs. When setting up the zone, keep its crate, gas and spawned objects off the traders and the Fixer.

## Reward Crate Loot Pools
### Tier 1 — Central Events (Staryy Sobor / Green Mountain)
- **Weapons:** `AKM`, `M4A1` + spare mags/ammo
- **Gear:** `PlateCarrierVest`, `NVGoggles`, `BandageDressing`
- **Base Supplies:** `NailBox`, `CombinationLock4`, `DuctTape`
- **Explosives:** `2x M67Grenade` or `RGD5Grenade`

### Tier 2 — NW Events (NWAF / Tisy)
- **Weapons:** `FAL` (LAR), `SVD` + optics/mags
- **Gear:** `PlateCarrierVest`, `NVGoggles`, high-tier storage (`SeaChest`)
- **Explosives / Raid Kit:** `Plastic_Explosive`, `RemoteDetonator`, `ClaymoreMine`
- **Bonus Economy Drop:** `1x` packaged drug brick to cash in at the Black Market
## What is installed (2026-12-23)
| Zone | Flag position | Radius | Gas | Extra infected waves |
| :--- | :--- | :--- | :--- | :--- |
| Staryy Sobor | 6050, 7750 | 140 m | No | 3 |
| Green Mountain | 3711, 6000 | 140 m | No (traders) | 3 |
| NWAF Bashnya | 4641, 10425 | 150 m | Outer edge | 5 |
| Tisy Military | 1645, 14045 | 150 m | Outer edge | 7 |

- 3 players online to start, 50 minutes between events, about 15 minutes to capture alone (faster with more players in the zone).
- **One loot pool:** the mod has a single `Loot.json` for all zones, so the two tiers above are merged and raid items are rare.
- **Vehicles allowed everywhere:** the mod's vehicle ban also wrecks empty parked cars in the zone.
- **Standing still:** bleeding after 3 minutes, broken legs after 6, death after 9 (default 1/2/3), so traders can be used during an event.
- Magazines are separate items: the mod attaches them in a way that can stop a gun firing.
