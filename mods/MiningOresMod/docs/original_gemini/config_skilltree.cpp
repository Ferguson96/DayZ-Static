// Merge this optional item class into class CfgVehicles { ... }; in P:\MiningOresMod\config.cpp
// Players can open the Skill Tree by pressing K OR by inspecting/holding the Field Journal.

class Inventory_Base;

class Field_Journal: Inventory_Base
{
	scope = 2;
	displayName = "Survivor Field Journal";
	descriptionShort = "Your personal progression log. Press K anytime to open your Skill Tree.";
	model = "\dz\gear\consumables\paper.p3d";
	weight = 150;
	itemSize[] = {1, 2};
	varQuantityInit = 1;
	varQuantityMin = 0;
	varQuantityMax = 1;
};
