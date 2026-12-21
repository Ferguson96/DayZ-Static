// Merge these classes into your P:\MiningOresMod\config.cpp inside class CfgVehicles { ... };
// Also add these addons to CfgPatches -> MiningOresMod -> requiredAddons[]:
//   "DZ_Weapons_Ammunition",
//   "DZ_Weapons_Explosives"
//
// Add the new unit class names to CfgPatches -> MiningOresMod -> units[]:
//   "Ore_Sulfur", "Ore_Saltpeter", "MiningRock_Sulfur", "MiningRock_Saltpeter",
//   "BlackPowder", "Brass_Casing", "Reloading_Kit", "Reloading_Station"

class CfgVehicles
{
    class Ore_Base;
    class MiningRock_Base;
    class Stone;
    class ItemBase;
    class WoodenCrate;

    // ------------------------------------------------------------------
    // New Mineable Ores for Black Powder
    // ------------------------------------------------------------------
    class Ore_Sulfur: Ore_Base
    {
        scope = 2;
        displayName = "Sulfur Ore";
        descriptionShort = "Yellow mineral ore with a sharp smell. Essential for making black powder.";
        weight = 800;
    };

    class Ore_Saltpeter: Ore_Base
    {
        scope = 2;
        displayName = "Saltpeter Ore";
        descriptionShort = "Crystalline mineral salt used to mix black powder at a reloading bench.";
        weight = 750;
    };

    // ------------------------------------------------------------------
    // New Mineable Rock Nodes (uses existing MiningRock_Base & ActionMineOreRock)
    // ------------------------------------------------------------------
    class MiningRock_Sulfur: MiningRock_Base
    {
        scope = 2;
        displayName = "Sulfur Deposit";
        descriptionShort = "A rock formation rich in yellow sulfur ore.";
    };

    class MiningRock_Saltpeter: MiningRock_Base
    {
        scope = 2;
        displayName = "Saltpeter Deposit";
        descriptionShort = "A crusted mineral rock rich in saltpeter.";
    };

    // ------------------------------------------------------------------
    // Crafted Munitions Ingredients
    // ------------------------------------------------------------------
    class BlackPowder: Stone
    {
        scope = 2;
        displayName = "Black Powder";
        descriptionShort = "Volatile powder mixed from sulfur and saltpeter. Used at a Reloading Bench.";
        model = "\dz\gear\consumables\stone.p3d";
        weight = 250;
        itemSize[] = { 1, 2 };
        varQuantityInit = 1;
        varQuantityMin = 0;
        varQuantityMax = 20;
        varStackMax = 20;
        canBeSplit = 1;
        absorbency = 0.8;
    };

    class Brass_Casing: Stone
    {
        scope = 2;
        displayName = "Brass Casings";
        descriptionShort = "Reusable brass shell casings for reloading ammo.";
        model = "\dz\gear\consumables\stone.p3d";
        weight = 150;
        itemSize[] = { 1, 1 };
        varQuantityInit = 1;
        varQuantityMin = 0;
        varQuantityMax = 30;
        varStackMax = 30;
        canBeSplit = 1;
        absorbency = 0;
    };

    // ------------------------------------------------------------------
    // Placeable Reloading Bench (Kit -> Station)
    // ------------------------------------------------------------------
    class Reloading_Kit: WoodenCrate
    {
        scope = 2;
        displayName = "Reloading Bench Kit";
        descriptionShort = "Place this kit to build a Reloading Bench for mixing black powder and crafting ammo.";
        weight = 9000;
        itemSize[] = { 4, 3 };
        itemsCargoSize[] = { 0, 0 };
        carveNavmesh = 1;
        canBeDigged = 0;
        simulation = "inventoryItem";
        physLayer = "item_large";
        placement = "ForceSlopeOnTerrain";
    };

    class Reloading_Station: ItemBase
    {
        scope = 2;
        displayName = "Reloading Bench";
        descriptionShort = "Mix sulfur and saltpeter into black powder, then combine ingots with black powder to craft ammo and grenades.";
        model = "\dz\gear\camping\wooden_crate.p3d";
        weight = 45000;
        itemSize[] = { 10, 10 };
        carveNavmesh = 1;
        canBeDigged = 0;
        heavyItem = 1;
        slopeTolerance = 0.25;
        yawPitchRollLimit[] = { 45, 45, 45 };
        physLayer = "item_large";
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health
                {
                    hitpoints = 2000;
                };
            };
        };
    };
};
