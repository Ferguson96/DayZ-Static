// P:\MiningOresMod\Scripts\4_World\SkillConfig.c
//
// Every number you are likely to tune for leveling lives here. Re-pack the mod after editing.
//
// Levels use the RuneScape XP curve (each level costs roughly 10% more than the last):
//   level 2 = 83 XP, level 10 = 1,154, level 30 = 13,363, level 50 = 101,333 (total, per skill)

class MOM_SkillConfig
{
    static const int MAX_LEVEL = 50;

    // Every AwardXP() amount in the mod is multiplied by this.
    // Mining awards a base of 20, so 20 x 5 = 100 XP per ore.
    static const int XP_RATE = 5;

    // One perk point each time any skill reaches a multiple of this (10, 20, 30, 40, 50)
    // (except Survival / Crafting / Hunting / Gathering, which earn points in Zen's tree)
    static const int LEVELS_PER_PERK_POINT = 10;

    // Mining: chance of a bonus ore. Starts at BONUS_ORE_LEVEL and grows 1% per level
    // (level 40 = 10%, level 50 = 20%). Adds to the "Prospector" perk.
    static const int BONUS_ORE_LEVEL = 40;
    static const float BONUS_ORE_BASE = 0.10;
    static const float BONUS_ORE_PER_LEVEL = 0.01;

    // Level needed to mine an ore, smelt an ingot, or craft an item. Unlisted = level 1.
    static int GetRequiredLevel(string className)
    {
        switch (className)
        {
            // Mining level
            case "Ore_Copper":         return 1;
            case "Ore_Bronze":         return 10;
            case "Ore_Iron":           return 15;
            case "Ore_Sulfur":         return 30;
            case "Ore_Saltpeter":      return 30;
            case "Ore_Steel":          return 40;

            // Smithing level
            case "Ingot_Copper":       return 1;
            case "Ingot_Bronze":       return 10;
            case "Ingot_Iron":         return 15;
            case "Smith_IronPickaxe":  return 15;
            case "Smith_BronzeChest":  return 20;
            case "Ingot_Steel":        return 30;
            case "Smith_SteelVest":    return 40;

            // Gunsmithing level
            case "AmmoBox_762x39_20Rnd": return 1;
            case "AmmoBox_556x45_20Rnd": return 15;
            case "AmmoBox_308Win_20Rnd": return 25;
            case "M67Grenade":           return 40;

            // Alchemy level
            case "FieldTonic_Stamina":   return 1;
            case "Salve_Infection":      return 10;
            case "Injector_Adrenaline":  return 30;

            // Engineering level
            case "Copper_Wire":          return 1;
            case "Base_Alarm_Kit":       return 15;
            case "Base_ReinforceKit":    return 30;
        }
        return 1;
    }

    // Everything announced in the level-up message for a skill
    static void GetUnlockables(string skillName, notnull array<string> classNames)
    {
        if (skillName == "Mining")
        {
            classNames.Insert("Ore_Copper");
            classNames.Insert("Ore_Bronze");
            classNames.Insert("Ore_Iron");
            classNames.Insert("Ore_Sulfur");
            classNames.Insert("Ore_Saltpeter");
            classNames.Insert("Ore_Steel");
        }
        else if (skillName == "Smithing")
        {
            classNames.Insert("Ingot_Copper");
            classNames.Insert("Ingot_Bronze");
            classNames.Insert("Ingot_Iron");
            classNames.Insert("Smith_IronPickaxe");
            classNames.Insert("Smith_BronzeChest");
            classNames.Insert("Ingot_Steel");
            classNames.Insert("Smith_SteelVest");
        }
        else if (skillName == "Gunsmithing")
        {
            classNames.Insert("AmmoBox_762x39_20Rnd");
            classNames.Insert("AmmoBox_556x45_20Rnd");
            classNames.Insert("AmmoBox_308Win_20Rnd");
            classNames.Insert("M67Grenade");
        }
        else if (skillName == "Alchemy")
        {
            classNames.Insert("FieldTonic_Stamina");
            classNames.Insert("Salve_Infection");
            classNames.Insert("Injector_Adrenaline");
        }
        else if (skillName == "Engineering")
        {
            classNames.Insert("Copper_Wire");
            classNames.Insert("Base_Alarm_Kit");
            classNames.Insert("Base_ReinforceKit");
        }
    }
};
