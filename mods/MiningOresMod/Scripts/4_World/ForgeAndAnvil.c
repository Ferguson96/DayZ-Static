// P:\MiningOresMod\Scripts\4_World\ForgeAndAnvil.c
//
// Ingots, Forge / Anvil kits + stations, smelting (ore -> ingot) and smithing (ingots -> gear).
// Smithing XP and the smithing_master perk are handled here directly.

// ======================================================================
// 1. Ingots
// ======================================================================
class Ingot_Base extends ItemBase
{
    override bool IsSplitable()
    {
        return true;
    }

    // Every station action that takes an ingot in hands. Each one checks which station
    // you are looking at, so only the matching action is shown.
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionSmithItem);          // Anvil_Station        (this file)
        AddAction(ActionCraftMunitions);     // Reloading_Station    (Munitions.c)
        AddAction(ActionCraftEngineering);   // Engineering_Station  (Engineering.c)
    }
};

class Ingot_Iron extends Ingot_Base {};
class Ingot_Copper extends Ingot_Base {};
class Ingot_Bronze extends Ingot_Base {};
class Ingot_Steel extends Ingot_Base {};

// ======================================================================
// 2. Kits & stations
// ======================================================================
class Forge_Kit extends MOM_KitBase
{
    override string GetStationType() { return "Forge_Station"; }
};

class Anvil_Kit extends MOM_KitBase
{
    override string GetStationType() { return "Anvil_Station"; }
};

class Forge_Station extends MOM_StationBase {};
class Anvil_Station extends MOM_StationBase {};

// ======================================================================
// 3. Smelting: raw ore in hands -> look at Forge_Station -> 1 ingot
// ======================================================================
class ActionSmeltOreCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(5.0);
    }
};

class ActionSmeltOre : ActionContinuousBase
{
    void ActionSmeltOre()
    {
        m_CallbackClass = ActionSmeltOreCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_MEDIUM;
        m_Text = "Smelt Ore";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    static string GetResultIngot(ItemBase oreItem)
    {
        if (!oreItem) return "";
        if (oreItem.IsKindOf("Ore_Iron"))   return "Ingot_Iron";
        if (oreItem.IsKindOf("Ore_Copper")) return "Ingot_Copper";
        if (oreItem.IsKindOf("Ore_Bronze")) return "Ingot_Bronze";
        if (oreItem.IsKindOf("Ore_Steel"))  return "Ingot_Steel";
        return "";
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string ingotClass = GetResultIngot(item);
        if (ingotClass != "")
            m_Text = "Smelt into " + MiscGameplayFunctions.GetItemDisplayName(ingotClass) + SkillManager.GetRequirementText(player, "Smithing", ingotClass);
        else
            m_Text = "Smelt Ore";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (GetResultIngot(item) == "")
            return false;

        return Forge_Station.Cast(target.GetObject()) != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        ItemBase ore = action_data.m_MainItem;
        Forge_Station forge = Forge_Station.Cast(action_data.m_Target.GetObject());
        string ingotClass = GetResultIngot(ore);
        if (!forge || ingotClass == "")
            return;

        if (!SkillManager.RequireLevel(action_data.m_Player, "Smithing", ingotClass))
            return;

        MOM_Util.SpawnNear(forge, ingotClass, 0.4, 1);
        MOM_Util.Consume(ore, 1);

        SkillManager.AwardXP(action_data.m_Player, "Smithing", 15);
    }
};

// ======================================================================
// 4. Smithing: ingots in hands -> look at Anvil_Station -> gear
// ======================================================================
class ActionSmithItemCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(6.0);
    }
};

class ActionSmithItem : ActionContinuousBase
{
    void ActionSmithItem()
    {
        m_CallbackClass = ActionSmithItemCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_HIGH;
        m_Text = "Forge Item";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    // Recipes: edit here. requiredBlueprint = "" means no blueprint needed.
    static bool GetRecipe(ItemBase ingotItem, out string resultClass, out int requiredQty, out string requiredBlueprint)
    {
        resultClass = "";
        requiredQty = 1;
        requiredBlueprint = "";

        if (!ingotItem)
            return false;

        if (ingotItem.IsKindOf("Ingot_Iron"))   { resultClass = "Smith_IronPickaxe";  requiredQty = 2; return true; }
        if (ingotItem.IsKindOf("Ingot_Copper")) { resultClass = "Smith_IronPickaxe";  requiredQty = 2; return true; } // placeholder: swap for your own copper item class
        if (ingotItem.IsKindOf("Ingot_Bronze")) { resultClass = "Smith_BronzeChest";  requiredQty = 4; return true; }
        if (ingotItem.IsKindOf("Ingot_Steel"))  { resultClass = "Smith_SteelVest";    requiredQty = 4; requiredBlueprint = "bp_steel_gear"; return true; }
        return false;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        int reqQty;
        string bp;
        if (GetRecipe(item, resultClass, reqQty, bp))
            m_Text = "Forge " + MiscGameplayFunctions.GetItemDisplayName(resultClass) + " (" + reqQty.ToString() + "x)" + SkillManager.GetRequirementText(player, "Smithing", resultClass);
        else
            m_Text = "Forge Item";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        int reqQty;
        string bp;
        if (!GetRecipe(item, resultClass, reqQty, bp) || item.GetQuantity() < reqQty)
            return false;

        return Anvil_Station.Cast(target.GetObject()) != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase ingot = action_data.m_MainItem;
        Anvil_Station anvil = Anvil_Station.Cast(action_data.m_Target.GetObject());
        if (!anvil || !ingot)
            return;

        string resultClass;
        int reqQty;
        string bp;
        if (!GetRecipe(ingot, resultClass, reqQty, bp) || ingot.GetQuantity() < reqQty)
            return;

        if (!SkillManager.RequireLevel(player, "Smithing", resultClass))
            return;

        if (!BlueprintManager.RequireBlueprint(player, bp))
            return;

        string ingotClass = ingot.GetType();

        MOM_Util.SpawnNear(anvil, resultClass, 0.5);
        MOM_Util.Consume(ingot, reqQty);

        // Perk: smithing_master -> 25% chance to refund 1 ingot
        if (SkillManager.HasPerk(player, "smithing_master") && Math.RandomFloat01() < 0.25)
        {
            MOM_Util.SpawnNear(player, ingotClass, 0.3, 1);
            MOM_Util.Notify(player, "[Smithing] Master Smith: 1 ingot refunded.");
        }

        SkillManager.AwardXP(player, "Smithing", 35);
    }
};
