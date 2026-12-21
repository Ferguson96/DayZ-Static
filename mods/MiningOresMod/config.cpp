class CfgPatches
{
    class MiningOresMod
    {
        units[] =
        {
            "Ore_Iron",
            "Ore_Copper",
            "Ore_Bronze",
            "Ore_Steel",
            "MiningRock_Iron",
            "MiningRock_Copper",
            "MiningRock_Bronze",
            "MiningRock_Steel"
        };
        weapons[] = {};
        requiredVersion = 0.1;
        requiredAddons[] =
        {
            "DZ_Data",
            "DZ_Gear_Consumables",
            "DZ_Rocks"
        };
    };
};

class CfgMods
{
    class MiningOresMod
    {
        dir = "MiningOresMod";
        picture = "";
        action = "";
        hideName = 1;
        hidePicture = 1;
        name = "Mining Ores Mod";
        credits = "";
        author = "";
        authorID = "0";
        version = "1.0";
        extra = 0;
        type = "mod";

        dependencies[] = { "Game", "World", "Mission" };

        class defs
        {
            class worldScriptModule
            {
                value = "";
                files[] = { "MiningOresMod/Scripts/4_World" };
            };
            class missionScriptModule
            {
                value = "";
                files[] = { "MiningOresMod/Scripts/5_Mission" };
            };
        };
    };
};

class CfgVehicles
{
    class Stone;
    class HouseNoDestruct;

    // ------------------------------------------------------------------
    // Mineable Ore Items (inherit from vanilla Stone)
    // Replace model / hiddenSelectionsTextures with custom .p3d/.paa later
    // ------------------------------------------------------------------
    class Ore_Base: Stone
    {
        scope = 0;
        displayName = "Raw Ore";
        descriptionShort = "Unrefined ore mined from a deposit.";
        model = "\dz\gear\consumables\stone.p3d";
        weight = 1200;
        itemSize[] = { 2, 2 };
        varQuantityInit = 1;
        varQuantityMin = 0;
        varQuantityMax = 10;
        varStackMax = 10;
        canBeSplit = 1;
        absorbency = 0;
        rotationFlags = 17;
        repairableWithKits[] = {};
        inventorySlot[] = {};
    };

    class Ore_Iron: Ore_Base
    {
        scope = 2;
        displayName = "Iron Ore";
        descriptionShort = "Dense raw iron ore. Heavy and metallic.";
        weight = 1500;
    };

    class Ore_Copper: Ore_Base
    {
        scope = 2;
        displayName = "Copper Ore";
        descriptionShort = "Raw copper ore with faint greenish veins.";
        weight = 1300;
    };

    class Ore_Bronze: Ore_Base
    {
        scope = 2;
        displayName = "Bronze Ore";
        descriptionShort = "A naturally rich bronze-bearing ore nugget.";
        weight = 1400;
    };

    class Ore_Steel: Ore_Base
    {
        scope = 2;
        displayName = "Steel Ore";
        descriptionShort = "High-grade refined-ready steel ore deposit.";
        weight = 1600;
    };

    // ------------------------------------------------------------------
    // Mineable Rock Nodes (dynamic objects spawnable via script/init.c)
    // Uses vanilla rock models; swap model paths as needed for your map
    // ------------------------------------------------------------------
    class MiningRock_Base: HouseNoDestruct
    {
        scope = 0;
        displayName = "Ore Deposit";
        descriptionShort = "A rich rock formation that can be mined with a pickaxe or sledgehammer.";
        model = "\dz\rocks\stone6_lava_boulder.p3d";
        forceFarBubble = "true";
    };

    class MiningRock_Iron: MiningRock_Base
    {
        scope = 2;
        displayName = "Iron Ore Deposit";
        descriptionShort = "A dark metallic rock rich in iron ore.";
    };

    class MiningRock_Copper: MiningRock_Base
    {
        scope = 2;
        displayName = "Copper Ore Deposit";
        descriptionShort = "A weathered rock streaked with copper ore.";
    };

    class MiningRock_Bronze: MiningRock_Base
    {
        scope = 2;
        displayName = "Bronze Ore Deposit";
        descriptionShort = "A warm-toned mineral deposit containing bronze ore.";
    };

    class MiningRock_Steel: MiningRock_Base
    {
        scope = 2;
        displayName = "Steel Ore Deposit";
        descriptionShort = "A dense, high-grade rock formation yielding steel ore.";
    };
};
