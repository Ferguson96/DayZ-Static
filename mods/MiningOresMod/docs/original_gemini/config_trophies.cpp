// Merge these classes into the existing class CfgVehicles { ... }; block in P:\MiningOresMod\config.cpp
// Make sure your CfgPatches -> MiningOresMod -> requiredAddons[] includes:
//   "DZ_Data", "DZ_Gear_Camping", "DZ_Gear_Consumables", "DZ_Characters_Tops"

class Inventory_Base;
class Container_Base;

class Trophy_Stand_Kit: Inventory_Base
{
	scope = 2;
	displayName = "Trophy Stand Kit";
	descriptionShort = "Placeable wooden display kit for mounting hunting and AI clan trophies in your base.";
	model = "\dz\gear\camping\wooden_crate.p3d";
	weight = 4000;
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

class Trophy_Stand_Station: Container_Base
{
	scope = 2;
	displayName = "Trophy Mount Stand";
	descriptionShort = "Displays trophies from hunts and defeated AI Survivors. Hold a trophy and interact to mount it.";
	model = "\dz\gear\camping\wooden_crate.p3d";
	weight = 20000;
	itemSize[] = {8, 6};
	itemsCargoSize[] = {6, 4};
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
	model = "\dz\gear\consumables\paper.p3d";
	weight = 500;
	itemSize[] = {2, 2};
	varQuantityInit = 1;
	varQuantityMin = 0;
	varQuantityMax = 1;
};

class Trophy_StagAntlers: Trophy_Item_Base
{
	scope = 2;
	displayName = "Mounted Stag Antlers";
	descriptionShort = "A prized set of stag antlers. Mount it on a Trophy Stand in your base.";
	model = "\dz\gear\consumables\bone.p3d";
	weight = 1800;
	itemSize[] = {3, 2};
};

class Trophy_BearClaw: Trophy_Item_Base
{
	scope = 2;
	displayName = "Bear Claw Trophy";
	descriptionShort = "Proof you survived a brown bear encounter. Mount it on a Trophy Stand.";
	model = "\dz\gear\consumables\bone.p3d";
	weight = 900;
	itemSize[] = {2, 2};
};

class Trophy_WolfFang: Trophy_Item_Base
{
	scope = 2;
	displayName = "Alpha Wolf Fang Trophy";
	descriptionShort = "A sharp fang trophy taken from a pack wolf. Mount it on a Trophy Stand.";
	model = "\dz\gear\consumables\bone.p3d";
	weight = 400;
	itemSize[] = {2, 1};
};

class Trophy_BoarTusk: Trophy_Item_Base
{
	scope = 2;
	displayName = "Boar Tusk Trophy";
	descriptionShort = "Curved tusks from a wild boar. Mount it on a Trophy Stand.";
	model = "\dz\gear\consumables\bone.p3d";
	weight = 600;
	itemSize[] = {2, 1};
};

class Trophy_ClanDogtag: Trophy_Item_Base
{
	scope = 2;
	displayName = "AI Clan Dogtag";
	descriptionShort = "Recovered dogtag from a fallen AI Survivor. Mount it on a Trophy Stand to record your kills.";
	model = "\dz\gear\consumables\paper.p3d";
	weight = 100;
	itemSize[] = {1, 1};
};
