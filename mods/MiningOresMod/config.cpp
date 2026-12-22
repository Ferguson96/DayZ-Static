// MiningOresMod - merged config (all systems + Expansion Pack 2)
// Source of truth for P:\MiningOresMod\config.cpp
//
// Review notes (vs. the original Gemini snippets):
//  - All 8 config snippets merged into ONE CfgVehicles block; every base class declared once.
//  - "ItemBase" is a SCRIPT class, not a config class. Config classes must inherit from
//    Inventory_Base (or Container_Base). Using "class ItemBase;" fails when the PBO loads.
//  - requiredAddons: a single misspelled addon name stops the server from starting.
//    "DZ_Rocks", "DZ_Structures_Signs" and "DZ_Weapons_Ammunition" were removed (nothing here
//    inherits from them). The rest are needed so the parent classes (PlateCarrierVest,
//    Machete, VitaminBottle, Epinephrine...) are loaded first. If Addon Builder or the server
//    RPT complains about one, open P:\dz\<folder>\config.cpp and copy the exact CfgPatches name.
//  - units[] now lists every scope=2 class.

class CfgPatches
{
    class MiningOresMod
    {
        units[] =
        {
            "Ore_Iron", "Ore_Copper", "Ore_Bronze", "Ore_Steel", "Ore_Sulfur", "Ore_Saltpeter",
            "MiningRock_Iron", "MiningRock_Copper", "MiningRock_Bronze", "MiningRock_Steel",
            "MiningRock_Sulfur", "MiningRock_Saltpeter",
            "Ingot_Iron", "Ingot_Copper", "Ingot_Bronze", "Ingot_Steel",
            "Forge_Kit", "Forge_Station", "Anvil_Kit", "Anvil_Station",
            "Smith_IronPickaxe", "Smith_SteelMachete", "Smith_BronzeChest", "Smith_SteelVest",
            "BlackPowder", "Brass_Casing", "Reloading_Kit", "Reloading_Station",
            "Apothecary_Kit", "Apothecary_Station", "FieldTonic_Stamina", "Salve_Infection", "Injector_Adrenaline",
            "Copper_Wire", "Engineering_Kit", "Engineering_Station", "Base_Alarm_Kit", "Base_Alarm", "Base_ReinforceKit",
            "Trophy_Stand_Kit", "Trophy_Stand_Station",
            "Trophy_StagAntlers", "Trophy_BearClaw", "Trophy_WolfFang", "Trophy_BoarTusk", "Trophy_ClanDogtag",
            "ResearchDesk_Kit", "ResearchDesk_Station",
            "BP_SteelGear", "BP_MunitionsAP", "BP_Adrenaline", "BP_ReinforcedGate", "BP_SkillRespec",
            "Field_Journal"
        };
        weapons[] = {};
        requiredVersion = 0.1;
        requiredAddons[] =
        {
            "DZ_Data",
            "DZ_Scripts",
            "DZ_Gear_Consumables",
            "DZ_Gear_Tools",
            "DZ_Gear_Camping",
            "DZ_Gear_Cooking",
            "DZ_Gear_Medical",
            "DZ_Characters_Vests",
            "DZ_Weapons_Melee",
            "JM_CF_Scripts",
            "ZenSkills"            // Zen's Skill Perk Tree (see ZenBridge.c)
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

        dependencies[] = { "World", "Mission" };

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
    // ---- Vanilla base classes (declare each ONCE) ----
    class Inventory_Base;
    class Container_Base;
    class HouseNoDestruct;
    class Stone;
    class WoodenCrate;
    class SeaChest;
    class Pickaxe;
    class Machete;
    class PlateCarrierVest;
    class VitaminBottle;
    class BandageDressing;
    class Epinephrine;
    class MetalWire;

    // ==================================================================
    // MINING: Ores & Rock Nodes
    // ==================================================================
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
    class Ore_Iron: Ore_Base      { scope = 2; displayName = "Iron Ore";      descriptionShort = "Dense raw iron ore. Heavy and metallic."; weight = 1500; };
    class Ore_Copper: Ore_Base    { scope = 2; displayName = "Copper Ore";    descriptionShort = "Raw copper ore with faint greenish veins."; weight = 1300; };
    class Ore_Bronze: Ore_Base    { scope = 2; displayName = "Bronze Ore";    descriptionShort = "A naturally rich bronze-bearing ore nugget."; weight = 1400; };
    class Ore_Steel: Ore_Base     { scope = 2; displayName = "Steel Ore";     descriptionShort = "High-grade refined-ready steel ore deposit."; weight = 1600; };
    class Ore_Sulfur: Ore_Base    { scope = 2; displayName = "Sulfur Ore";    descriptionShort = "Yellow mineral ore with a sharp smell. Essential for making black powder."; weight = 800; };
    class Ore_Saltpeter: Ore_Base { scope = 2; displayName = "Saltpeter Ore"; descriptionShort = "Crystalline mineral salt used to mix black powder at a reloading bench."; weight = 750; };

    class MiningRock_Base: HouseNoDestruct
    {
        scope = 0;
        displayName = "Ore Deposit";
        descriptionShort = "A rich rock formation that can be mined with a pickaxe or sledgehammer.";
        model = "\dz\rocks\stone6_lava_boulder.p3d"; // placeholder - verify path exists under P:\dz\rocks\
        forceFarBubble = "true";
    };
    class MiningRock_Iron: MiningRock_Base      { scope = 2; displayName = "Iron Ore Deposit";    descriptionShort = "A dark metallic rock rich in iron ore."; };
    class MiningRock_Copper: MiningRock_Base    { scope = 2; displayName = "Copper Ore Deposit";  descriptionShort = "A weathered rock streaked with copper ore."; };
    class MiningRock_Bronze: MiningRock_Base    { scope = 2; displayName = "Bronze Ore Deposit";  descriptionShort = "A warm-toned mineral deposit containing bronze ore."; };
    class MiningRock_Steel: MiningRock_Base     { scope = 2; displayName = "Steel Ore Deposit";   descriptionShort = "A dense, high-grade rock formation yielding steel ore."; };
    class MiningRock_Sulfur: MiningRock_Base    { scope = 2; displayName = "Sulfur Deposit";      descriptionShort = "A rock formation rich in yellow sulfur ore."; };
    class MiningRock_Saltpeter: MiningRock_Base { scope = 2; displayName = "Saltpeter Deposit";   descriptionShort = "A crusted mineral rock rich in saltpeter."; };

    // ==================================================================
    // FORGE & ANVIL: Ingots, Kits, Stations, Smithed Gear
    // ==================================================================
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
    class Ingot_Iron: Ingot_Base   { scope = 2; displayName = "Iron Ingot";   descriptionShort = "Refined iron bar. Used at an anvil to forge tools."; };
    class Ingot_Copper: Ingot_Base { scope = 2; displayName = "Copper Ingot"; descriptionShort = "Refined copper bar. Malleable and conductive."; };
    class Ingot_Bronze: Ingot_Base { scope = 2; displayName = "Bronze Ingot"; descriptionShort = "Refined bronze bar. Used at an anvil to forge storage chests."; };
    class Ingot_Steel: Ingot_Base  { scope = 2; displayName = "Steel Ingot";  descriptionShort = "High-strength steel bar. Used at an anvil for weapons and armor."; };

    // Shared base for every placeable kit (uses the wooden crate model as the placement hologram)
    class MOM_Kit_Base: WoodenCrate
    {
        scope = 0;
        itemSize[] = { 4, 3 };
        itemsCargoSize[] = { 0, 0 };
        carveNavmesh = 1;
        canBeDigged = 0;
        physLayer = "item_large";
    };
    // Shared base for every placed crafting station (cannot be picked up, see scripts)
    class MOM_Station_Base: Inventory_Base
    {
        scope = 0;
        model = "\dz\gear\camping\wooden_crate.p3d";
        itemSize[] = { 10, 10 };
        carveNavmesh = 1;
        canBeDigged = 0;
        heavyItem = 1;
        physLayer = "item_large";
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 2000; };
            };
        };
    };

    class Forge_Kit: MOM_Kit_Base
    {
        scope = 2;
        displayName = "Forge Kit";
        descriptionShort = "Place this kit to build a smelting forge for turning raw ores into ingots.";
        weight = 8000;
    };
    class Forge_Station: MOM_Station_Base
    {
        scope = 2;
        displayName = "Smithing Forge";
        descriptionShort = "Hold raw ore in your hands and interact to smelt it into ingots.";
        model = "\dz\gear\cooking\fireplace.p3d";
        weight = 50000;
    };
    class Anvil_Kit: MOM_Kit_Base
    {
        scope = 2;
        displayName = "Anvil Kit";
        descriptionShort = "Place this kit to set up a smithing anvil for forging gear from ingots.";
        weight = 10000;
    };
    class Anvil_Station: MOM_Station_Base
    {
        scope = 2;
        displayName = "Smithing Anvil";
        descriptionShort = "Hold refined ingots in your hands and interact to forge gear.";
        weight = 50000;
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 2500; };
            };
        };
    };

    class Smith_IronPickaxe: Pickaxe
    {
        scope = 2;
        displayName = "Forged Iron Pickaxe";
        descriptionShort = "A reinforced pickaxe forged at an anvil. Lasts much longer than standard tools.";
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 500; };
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
                class Health { hitpoints = 450; };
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
                class Health { hitpoints = 600; };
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

    // ==================================================================
    // SYSTEM 1: Black Powder & Munitions
    // ==================================================================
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
    class Reloading_Kit: MOM_Kit_Base
    {
        scope = 2;
        displayName = "Reloading Bench Kit";
        descriptionShort = "Place this kit to build a Reloading Bench for mixing black powder and crafting ammo.";
        weight = 9000;
    };
    class Reloading_Station: MOM_Station_Base
    {
        scope = 2;
        displayName = "Reloading Bench";
        descriptionShort = "Mix sulfur and saltpeter into black powder, then combine ingots with black powder to craft ammo and grenades.";
        weight = 45000;
    };

    // ==================================================================
    // SYSTEM 2: Medicine & Field Alchemy
    // ==================================================================
    class Apothecary_Kit: MOM_Kit_Base
    {
        scope = 2;
        displayName = "Apothecary Table Kit";
        descriptionShort = "Place this kit to build an Apothecary Table for brewing field tonics, salves, and injectors.";
        weight = 7500;
    };
    class Apothecary_Station: MOM_Station_Base
    {
        scope = 2;
        displayName = "Apothecary Table";
        descriptionShort = "Hold Plant Material, Rags, or Lard in your hands and interact to brew field medicine.";
        weight = 35000;
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 1500; };
            };
        };
    };
    class FieldTonic_Stamina: VitaminBottle
    {
        scope = 2;
        displayName = "Field Stamina Tonic";
        descriptionShort = "A brewed herbal tonic that restores energy, hydration, and stamina.";
        varQuantityInit = 4;
        varQuantityMin = 0;
        varQuantityMax = 4;
    };
    class Salve_Infection: BandageDressing
    {
        scope = 2;
        displayName = "Antiseptic Field Salve";
        descriptionShort = "A herbal dressing that stops bleeding and helps clear wound infection.";
        varQuantityInit = 4;
        varQuantityMin = 0;
        varQuantityMax = 4;
    };
    class Injector_Adrenaline: Epinephrine
    {
        scope = 2;
        displayName = "Crafted Adrenaline Injector";
        descriptionShort = "A potent field stimulant that rapidly restores shock and stamina in combat.";
    };

    // ==================================================================
    // SYSTEM 3: Engineering & Power
    // ==================================================================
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
    class Engineering_Kit: MOM_Kit_Base
    {
        scope = 2;
        displayName = "Engineering Bench Kit";
        descriptionShort = "Place this kit to build an Engineering Bench for crafting copper wire, base alarms, and reinforcement kits.";
        weight = 8500;
    };
    class Engineering_Station: MOM_Station_Base
    {
        scope = 2;
        displayName = "Engineering Bench";
        descriptionShort = "Hold Copper, Iron, or Steel ingots in your hands and interact to craft wiring and base defense equipment.";
        weight = 40000;
    };
    class Base_Alarm_Kit: MOM_Kit_Base
    {
        scope = 2;
        displayName = "Motion Alarm Kit";
        descriptionShort = "Place near your base to detect approaching players or AI survivors and alert the owner.";
        weight = 2500;
        itemSize[] = { 2, 2 };
    };
    class Base_Alarm: MOM_Station_Base
    {
        scope = 2;
        displayName = "Base Motion Alarm";
        descriptionShort = "Scans nearby terrain for intruders (players or AI survivors) and notifies the owner.";
        weight = 10000;
        itemSize[] = { 4, 4 };
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 1000; };
            };
        };
    };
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

    // ==================================================================
    // EXPANSION PACK 2: Trophy Mounts
    // ==================================================================
    class Trophy_Stand_Kit: MOM_Kit_Base
    {
        scope = 2;
        displayName = "Trophy Stand Kit";
        descriptionShort = "Placeable wooden display kit for mounting hunting and AI clan trophies in your base.";
        weight = 4000;
    };
    class Trophy_Stand_Station: Container_Base
    {
        scope = 2;
        displayName = "Trophy Mount Stand";
        descriptionShort = "Displays trophies from hunts and defeated AI Survivors. Hold a trophy and interact to mount it.";
        model = "\dz\gear\camping\wooden_crate.p3d";
        weight = 20000;
        itemSize[] = { 8, 6 };
        itemsCargoSize[] = { 6, 4 };
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 1000; };
            };
        };
    };
    class Trophy_Item_Base: Inventory_Base
    {
        scope = 0;
        displayName = "Trophy";
        descriptionShort = "A trophy ready to mount on a Trophy Stand.";
        model = "\dz\gear\consumables\bone.p3d";
        weight = 500;
        itemSize[] = { 2, 2 };
    };
    class Trophy_StagAntlers: Trophy_Item_Base { scope = 2; displayName = "Mounted Stag Antlers";   descriptionShort = "A prized set of stag antlers. Mount it on a Trophy Stand in your base."; weight = 1800; itemSize[] = { 3, 2 }; };
    class Trophy_BearClaw: Trophy_Item_Base    { scope = 2; displayName = "Bear Claw Trophy";       descriptionShort = "Proof you survived a brown bear encounter. Mount it on a Trophy Stand."; weight = 900; };
    class Trophy_WolfFang: Trophy_Item_Base    { scope = 2; displayName = "Alpha Wolf Fang Trophy"; descriptionShort = "A sharp fang trophy taken from a pack wolf. Mount it on a Trophy Stand."; weight = 400; itemSize[] = { 2, 1 }; };
    class Trophy_BoarTusk: Trophy_Item_Base    { scope = 2; displayName = "Boar Tusk Trophy";       descriptionShort = "Curved tusks from a wild boar. Mount it on a Trophy Stand."; weight = 600; itemSize[] = { 2, 1 }; };
    class Trophy_ClanDogtag: Trophy_Item_Base
    {
        scope = 2;
        displayName = "AI Clan Dogtag";
        descriptionShort = "Recovered dogtag from a fallen AI Survivor. Mount it on a Trophy Stand to record your kills.";
        model = "\dz\gear\consumables\paper.p3d";
        weight = 100;
        itemSize[] = { 1, 1 };
    };

    // ==================================================================
    // EXPANSION PACK 2: Blueprints & Research Desk
    // ==================================================================
    class ResearchDesk_Kit: MOM_Kit_Base
    {
        scope = 2;
        displayName = "Research Desk Kit";
        descriptionShort = "Placeable desk used to study physical blueprints and permanently unlock advanced recipes.";
        weight = 5000;
    };
    class ResearchDesk_Station: Container_Base
    {
        scope = 2;
        displayName = "Research Desk";
        descriptionShort = "Hold any Blueprint page and interact with this desk to study and permanently unlock it.";
        model = "\dz\gear\camping\wooden_crate.p3d";
        weight = 25000;
        itemSize[] = { 8, 6 };
        itemsCargoSize[] = { 5, 4 };
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 1000; };
            };
        };
    };
    class Blueprint_Base: Inventory_Base
    {
        scope = 0;
        displayName = "Blueprint";
        descriptionShort = "Study this blueprint at a Research Desk to permanently unlock its recipe.";
        model = "\dz\gear\consumables\paper.p3d";
        weight = 50;
        itemSize[] = { 1, 2 };
    };
    class BP_SteelGear: Blueprint_Base      { scope = 2; displayName = "Blueprint: Steel Gear";               descriptionShort = "Unlocks forging the Steel Plate Vest at the Anvil when studied at a Research Desk."; };
    class BP_MunitionsAP: Blueprint_Base    { scope = 2; displayName = "Blueprint: Advanced Munitions";       descriptionShort = "Unlocks crafting M67 grenades at the Reloading Bench when studied at a Research Desk."; };
    class BP_Adrenaline: Blueprint_Base     { scope = 2; displayName = "Blueprint: Adrenaline Injector";      descriptionShort = "Unlocks the Adrenaline Injector brewing recipe at the Apothecary Table."; };
    class BP_ReinforcedGate: Blueprint_Base { scope = 2; displayName = "Blueprint: Reinforced Gates";         descriptionShort = "Unlocks the Base Reinforcement Kit at the Engineering Bench."; };
    class BP_SkillRespec: Blueprint_Base    { scope = 2; displayName = "Blueprint: Field Respec Notes";       descriptionShort = "Study at a Research Desk to reset your spent skill points for redistribution."; };

    // ==================================================================
    // EXPANSION PACK 2: Skill Tree journal (cosmetic; press K to open the Skill Tree)
    // ==================================================================
    class Field_Journal: Inventory_Base
    {
        scope = 2;
        displayName = "Survivor Field Journal";
        descriptionShort = "Your personal progression log. Press K anytime to open your Skill Tree.";
        model = "\dz\gear\consumables\paper.p3d";
        weight = 150;
        itemSize[] = { 1, 2 };
    };
};
