// Merge these classes into your P:\MiningOresMod\config.cpp inside class CfgVehicles { ... };
// Also add these addons to CfgPatches -> MiningOresMod -> requiredAddons[]:
//   "DZ_Gear_Camping",
//   "DZ_Structures_Signs"
//
// Add the new unit class names to CfgPatches -> MiningOresMod -> units[]:
//   "Copper_Wire", "Engineering_Kit", "Engineering_Station",
//   "Base_Alarm_Kit", "Base_Alarm", "Base_ReinforceKit"

class CfgVehicles
{
    class Stone;
    class ItemBase;
    class WoodenCrate;
    class MetalWire;

    // ------------------------------------------------------------------
    // Crafted Engineering Material
    // ------------------------------------------------------------------
    class Copper_Wire: MetalWire
    {
        scope = 2;
        displayName = "Copper Wire";
        descriptionShort = "Refined copper wiring used at an Engineering Bench to build alarms and base upgrades.";
        weight = 300;
        itemSize[] = { 1, 2 };
        varQuantityInit = 1;
        varQuantityMin = 0;
        varQuantityMax = 10;
        varStackMax = 10;
        canBeSplit = 1;
    };

    // ------------------------------------------------------------------
    // Placeable Engineering Bench (Kit -> Station)
    // ------------------------------------------------------------------
    class Engineering_Kit: WoodenCrate
    {
        scope = 2;
        displayName = "Engineering Bench Kit";
        descriptionShort = "Place this kit to build an Engineering Bench for crafting copper wire, base alarms, and reinforcement kits.";
        weight = 8500;
        itemSize[] = { 4, 3 };
        itemsCargoSize[] = { 0, 0 };
        carveNavmesh = 1;
        canBeDigged = 0;
        simulation = "inventoryItem";
        physLayer = "item_large";
        placement = "ForceSlopeOnTerrain";
    };

    class Engineering_Station: ItemBase
    {
        scope = 2;
        displayName = "Engineering Bench";
        descriptionShort = "Hold Copper, Iron, or Steel ingots in your hands and interact to craft wiring and base defense equipment.";
        model = "\dz\gear\camping\wooden_crate.p3d";
        weight = 40000;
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

    // ------------------------------------------------------------------
    // Placeable Base Motion Alarm Beacon (detects Players & AI Survivors)
    // ------------------------------------------------------------------
    class Base_Alarm_Kit: WoodenCrate
    {
        scope = 2;
        displayName = "Motion Alarm Kit";
        descriptionShort = "Place near your base to detect approaching players or AI survivors and alert the owner.";
        weight = 2500;
        itemSize[] = { 2, 2 };
        itemsCargoSize[] = { 0, 0 };
        carveNavmesh = 1;
        canBeDigged = 0;
        simulation = "inventoryItem";
        physLayer = "item_large";
        placement = "ForceSlopeOnTerrain";
    };

    class Base_Alarm: ItemBase
    {
        scope = 2;
        displayName = "Base Motion Alarm";
        descriptionShort = "Scans nearby terrain for intruders (players or AI survivors) and notifies the owner.";
        model = "\dz\gear\camping\wooden_crate.p3d";
        weight = 10000;
        itemSize[] = { 4, 4 };
        carveNavmesh = 1;
        canBeDigged = 0;
        heavyItem = 1;
        physLayer = "item_large";
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health
                {
                    hitpoints = 1000;
                };
            };
        };
    };

    // ------------------------------------------------------------------
    // Base Reinforcement Kit (repairs/boosts fences, gates, watchtowers)
    // ------------------------------------------------------------------
    class Base_ReinforceKit: Stone
    {
        scope = 2;
        displayName = "Base Reinforcement Kit";
        descriptionShort = "Use on a fence, gate, or watchtower to reinforce and repair its structure.";
        model = "\dz\gear\consumables\stone.p3d";
        weight = 2000;
        itemSize[] = { 2, 2 };
        varQuantityInit = 1;
        varQuantityMin = 0;
        varQuantityMax = 5;
        varStackMax = 5;
        canBeSplit = 1;
    };
};
