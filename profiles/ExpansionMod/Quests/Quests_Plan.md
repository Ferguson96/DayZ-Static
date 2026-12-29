# Quests (DayZ-Expansion-Quests)

Overview of the quest files in this folder. Tested status is in [`docs/TEST_CHECKLIST.md`](../../../docs/TEST_CHECKLIST.md).

## Install
1. Stop the server.
2. In the server's `profiles\ExpansionMod\Quests`, delete the `Quests`, `Objectives` and `NPCs` folders. They hold Expansion's example quests, whose characters stand in our Black Market.
3. Copy our `Quests`, `Objectives` and `NPCs` folders in.

Our IDs start at 101, so they can't overlap the examples. Expansion recreates example objectives for types we don't use. No quest uses them.

## Quartermaster: Trading Post, Kumyrna (safe zone)
| ID | Quest | Task | Reward | Needs |
| :--- | :--- | :--- | :--- | :--- |
| 101 | Starter Supply Run | Tactical Bacon + Water Bottle (new spawns carry both) | Bandage, Duct Tape, Compass, 500 | - |
| 102 | Clean Streets | Kill 10 infected | Weapon Cleaning Kit, 3,000 | 101 |
| 103 | Base Builder's Contract | 2 Boxes of Nails | Choose: Code Lock or 3 Cement | 101 |
| 104 | Solid Foundations | Hammer, Hand Saw, Shovel | BBP Blueprint, Tape Measure, 2 Mortar Mix, 3,000 | 103 |
| 105 | Hunter's Order | Hunt 3 deer or boar | Hunting Scope, .308 ammo box, 5,000 | 102 |
| 106 | Wolf Trouble | Kill 5 wolves | Hunting Backpack, 7,500 | 105 |
| 107 | A Word at Green Mountain | Find the Fixer | AKM magazine, 5,000 | 104 |
| 108 | Daily: Gate Duty | Kill 20 infected | 5,000 | 102 |
| 109 | Daily: Medical Restock | Charcoal Tablets, Multivitamins, Disinfectant Spray | 900 | 102 |

## The Fixer: Black Market, Green Mountain (no safe zone)
| ID | Quest | Task | Reward | Needs |
| :--- | :--- | :--- | :--- | :--- |
| 201 | Sample Bag | 2 bags of Skunk | Plastic Wrapper, 2 Plastic Rolls, 5,000 | 107 |
| 202 | Hot Delivery | 1 brick of Purple Kush | 2 M67 Grenades, Claymore, 10,000 | 201 |
| 203 | High-Tier Clearance: Airfield | Kill 10 infected at NWAF | Plastic Explosive, Remote Detonator | 107 |
| 204 | High-Tier Clearance: Tisy | Kill 15 infected at Tisy | NV Goggles, Headstrap, Battery, 10,000 | 203 |
| 205 | Daily: Airfield Pest Control | Kill 15 infected at NWAF | 10,000 | 203 |
| 206 | Weekly: Standing Order | 2 bricks of Skunk | Plastic Explosive, Remote Detonator, 10,000 | 202 |

NWAF kills count within 1,000 m of the airfield's center, and Tisy kills within 700 m of the base's center.
Dailies reset at 08:00 and the weekly on Wednesday at 08:00 (server time). Change that in `profiles\ExpansionMod\Settings\QuestSettings.json`.
