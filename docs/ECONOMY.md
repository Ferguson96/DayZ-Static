# Economy

How prices are set in [`profiles/Trader/TraderConfig.txt`](../profiles/Trader/TraderConfig.txt).
The server uses **Trader by Dr-J0nes**, so TraderPlus rows and settings (such as `MaxStock`) don't apply. Not tested in game yet.

| Tier | Where | Buy price | Sells back for |
| :--- | :--- | :--- | :--- |
| 1. Food, medical, basic gear | Kumyrna | 100 - 3,000 | about 30% |
| 2. Building and storage | Kumyrna | 500 - 30,000 | about 30%; Code Locks 10%, MMG storage 500 flat |
| 3. Civilian guns, SMGs, basic AKs | Kumyrna | 600 - 12,000 | about 28% |
| 4. High-tier guns, armor, explosives | Black Market | 4,000 - 60,000 | about 35-40% |
| Drugs | Black Market, sell only | - | Brick 18,000 - 45,000 |

## Rules to keep
- Drugs only sell at the Black Market.
- The Black Market pays more for AKs and SMGs than Kumyrna does, but doesn't sell them.
- Nothing may sell for more than its cheapest buy price at any trader.
- A brick must beat selling the same product as bags. The mod's own price list values a brick at about 16 bags, so a bag pays about 1/24 of a brick.
- Only Skunk seeds are sold. Rarer strains come from loot, and KOTH crates can hold Stardawg and Black Frost seeds.
- Items that are common as loot (100 Code Locks, 200+ MMG items on the map) must sell for little.
- Quest cash stays at 100 notes (10,000) or less per quest.

## If money feels wrong
- **Too much:** lower Black Market gun sell prices first, then bricks.
- **Too little:** raise brick prices or daily quest cash first.
