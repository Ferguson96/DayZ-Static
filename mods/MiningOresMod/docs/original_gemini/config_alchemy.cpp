// Merge these classes into your P:\MiningOresMod\config.cpp inside class CfgVehicles { ... };
// Also add this addon to CfgPatches -> MiningOresMod -> requiredAddons[]:
//   "DZ_Gear_Medical"
//
// Add the new unit class names to CfgPatches -> MiningOresMod -> units[]:
//   "Apothecary_Kit", "Apothecary_Station",
//   "FieldTonic_Stamina", "Salve_Infection", "Injector_Adrenaline"

class CfgVehicles
{
    class ItemBase;
    class WoodenCrate;
    class VitaminBottle;
    class BandageDressing;
    class Epinephrine;

    // ------------------------------------------------------------------
    // Placeable Apothecary Table (Kit -> Station)
    // ------------------------------------------------------------------
    class Apothecary_Kit: WoodenCrate
    {
        scope = 2;
        displayName = "Apothecary Table Kit";
        descriptionShort = "Place this kit to build an Apothecary Table for brewing field tonics, salves, and injectors.";
        weight = 7500;
        itemSize[] = { 4, 3 };
        itemsCargoSize[] = { 0, 0 };
        carveNavmesh = 1;
        canBeDigged = 0;
        simulation = "inventoryItem";
        physLayer = "item_large";
        placement = "ForceSlopeOnTerrain";
    };

    class Apothecary_Station: ItemBase
    {
        scope = 2;
        displayName = "Apothecary Table";
        descriptionShort = "Hold Plant Material, Rags, or Lard in your hands and interact to brew field medicine.";
        model = "\dz\gear\camping\wooden_crate.p3d";
        weight = 35000;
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
                    hitpoints = 1500;
                };
            };
        };
    };

    // ------------------------------------------------------------------
    // Brewed Field Medicine (inherits vanilla models/animations)
    // ------------------------------------------------------------------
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
};
