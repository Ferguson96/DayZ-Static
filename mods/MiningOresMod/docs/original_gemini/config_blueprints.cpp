// Merge these classes into the existing class CfgVehicles { ... }; block in P:\MiningOresMod\config.cpp
// Make sure your CfgPatches -> MiningOresMod -> requiredAddons[] includes:
//   "DZ_Data", "DZ_Gear_Camping", "DZ_Gear_Consumables"

class Inventory_Base;
class Container_Base;

class ResearchDesk_Kit: Inventory_Base
{
	scope = 2;
	displayName = "Research Desk Kit";
	descriptionShort = "Placeable desk used to study physical blueprints and permanently unlock advanced recipes.";
	model = "\dz\gear\camping\wooden_crate.p3d";
	weight = 5000;
	itemSize[] = {4, 3};
	canBeSplit = 0;
	hologramMaterial = "wooden_crate";
	hologramMaterialPath = "dz\gear\camping\data";
	class DamageSystem
	{
		class GlobalHealth
		{
			class Health { hitpoints = 250; };
		};
	};
};

class ResearchDesk_Station: Container_Base
{
	scope = 2;
	displayName = "Research Desk";
	descriptionShort = "Hold any Blueprint page and interact with this desk to study and permanently unlock it.";
	model = "\dz\gear\camping\wooden_crate.p3d";
	weight = 25000;
	itemSize[] = {8, 6};
	itemsCargoSize[] = {5, 4};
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
	itemSize[] = {1, 2};
	varQuantityInit = 1;
	varQuantityMin = 0;
	varQuantityMax = 1;
};

class BP_SteelGear: Blueprint_Base
{
	scope = 2;
	displayName = "Blueprint: Steel Gear";
	descriptionShort = "Unlocks high-tier Steel forging recipes when studied at a Research Desk.";
};

class BP_MunitionsAP: Blueprint_Base
{
	scope = 2;
	displayName = "Blueprint: Armor-Piercing Munitions";
	descriptionShort = "Unlocks advanced reloading bench ammo recipes when studied at a Research Desk.";
};

class BP_Adrenaline: Blueprint_Base
{
	scope = 2;
	displayName = "Blueprint: Adrenaline Injector";
	descriptionShort = "Unlocks the Adrenaline Injector brewing recipe at the Apothecary Table.";
};

class BP_ReinforcedGate: Blueprint_Base
{
	scope = 2;
	displayName = "Blueprint: Reinforced Gates";
	descriptionShort = "Unlocks heavy gate reinforcement upgrades at the Engineering Bench.";
};

class BP_SkillRespec: Blueprint_Base
{
	scope = 2;
	displayName = "Blueprint: Field Respec Notes";
	descriptionShort = "Study at a Research Desk to reset your spent skill points for redistribution.";
};
