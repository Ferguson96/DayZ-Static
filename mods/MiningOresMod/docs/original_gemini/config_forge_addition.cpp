// Merge these classes into your P:\MiningOresMod\config.cpp
// Also add these addons to CfgPatches -> requiredAddons[]:
//   "DZ_Gear_Tools",
//   "DZ_Gear_Camping",
//   "DZ_Characters_Vests",
//   "DZ_Weapons_Melee"
//
// Replace placeholder vanilla models with custom .p3d files whenever ready.

class CfgVehicles
{
    class Stone;
    class ItemBase;
    class WoodenCrate;
    class SeaChest;
    class Pickaxe;
    class Machete;
    class PlateCarrierVest;

    // ------------------------------------------------------------------
    // Refined Ingots (smelted from raw ores at the Forge)
    // ------------------------------------------------------------------
    class Ingot_Base: Stone
    {
        scope = 0;
        displayName = "Metal Ingot";
        descriptionShort = "A smelted metal bar ready for forging at an anvil.";
        model = "\dz\gear\consumables\stone.p3d";
        weight = 1000;
        itemSize[] = { 2, 1 };
        varQuantityInit = 1;
        varQuantityMin = 0;
        varQuantityMax = 10;
        varStackMax = 10;
        canBeSplit = 1;
        absorbency = 0;
        rotationFlags = 17;
    };

    class Ingot_Iron: Ingot_Base
    {
        scope = 2;
        displayName = "Iron Ingot";
        descriptionShort = "Refined iron bar. Used at an anvil to forge tools.";
    };

    class Ingot_Copper: Ingot_Base
    {
        scope = 2;
        displayName = "Copper Ingot";
        descriptionShort = "Refined copper bar. Malleable and conductive.";
    };

    class Ingot_Bronze: Ingot_Base
    {
        scope = 2;
        displayName = "Bronze Ingot";
        descriptionShort = "Refined bronze bar. Used at an anvil to forge storage chests.";
    };

    class Ingot_Steel: Ingot_Base
    {
        scope = 2;
        displayName = "Steel Ingot";
        descriptionShort = "High-strength steel bar. Used at an anvil for weapons and armor.";
    };

    // ------------------------------------------------------------------
    // Placeable Base-Building Kits & Stations
    // ------------------------------------------------------------------
    class Forge_Kit: WoodenCrate
    {
        scope = 2;
        displayName = "Forge Kit";
        descriptionShort = "Place this kit to build a smelting forge for turning raw ores into ingots.";
        weight = 8000;
        itemSize[] = { 4, 3 };
        itemsCargoSize[] = { 0, 0 };
        carveNavmesh = 1;
        canBeDigged = 0;
        simulation = "inventoryItem";
        physLayer = "item_large";
        placement = "ForceSlopeOnTerrain";
    };

    class Forge_Station: ItemBase
    {
        scope = 2;
        displayName = "Smithing Forge";
        descriptionShort = "Hold raw ore in your hands and interact to smelt it into ingots.";
        model = "\dz\gear\cooking\fireplace.p3d";
        weight = 50000;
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

    class Anvil_Kit: WoodenCrate
    {
        scope = 2;
        displayName = "Anvil Kit";
        descriptionShort = "Place this kit to set up a smithing anvil for forging gear from ingots.";
        weight = 10000;
        itemSize[] = { 4, 3 };
        itemsCargoSize[] = { 0, 0 };
        carveNavmesh = 1;
        canBeDigged = 0;
        simulation = "inventoryItem";
        physLayer = "item_large";
        placement = "ForceSlopeOnTerrain";
    };

    class Anvil_Station: ItemBase
    {
        scope = 2;
        displayName = "Smithing Anvil";
        descriptionShort = "Hold refined ingots in your hands and interact to forge gear.";
        model = "\dz\gear\camping\wooden_crate.p3d";
        weight = 50000;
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
                    hitpoints = 2500;
                };
            };
        };
    };

    // ------------------------------------------------------------------
    // Example Crafted Gear (Tools, Weapons, Storage, Armor)
    // ------------------------------------------------------------------
    class Smith_IronPickaxe: Pickaxe
    {
        scope = 2;
        displayName = "Forged Iron Pickaxe";
        descriptionShort = "A reinforced pickaxe forged at an anvil. Lasts much longer than standard tools.";
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health
                {
                    hitpoints = 500;
                };
            };
        };
    };

    class Smith_SteelMachete: Machete
    {
        scope = 2;
        displayName = "Forged Steel Machete";
        descriptionShort = "A balanced blade smithed from refined steel ingots.";
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health
                {
                    hitpoints = 450;
                };
            };
        };
    };

    class Smith_BronzeChest: SeaChest
    {
        scope = 2;
        displayName = "Bronze-Bound Chest";
        descriptionShort = "A heavy storage chest reinforced with bronze ingots.";
        itemsCargoSize[] = { 10, 12 };
    };

    class Smith_SteelVest: PlateCarrierVest
    {
        scope = 2;
        displayName = "Forged Steel Plate Vest";
        descriptionShort = "Reinforced plate armor forged from steel ingots.";
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health
                {
                    hitpoints = 600;
                };
            };
            class GlobalArmor
            {
                class Projectile
                {
                    class Health { damage = 0.20; };
                    class Blood { damage = 0.0; };
                    class Shock { damage = 0.25; };
                };
                class Melee
                {
                    class Health { damage = 0.25; };
                    class Blood { damage = 0.0; };
                    class Shock { damage = 0.20; };
                };
            };
        };
    };
};
