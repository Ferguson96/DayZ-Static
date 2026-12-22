// P:\MiningOresMod\Scripts\4_World\Munitions.c
//
// System 1 of 3: Black Powder & Munitions
//   Ore_Sulfur + Ore_Saltpeter -> BlackPowder (at Reloading_Station)
//   Ingot + BlackPowder        -> ammo boxes / grenade (at Reloading_Station)
// Ingot_Base already carries ActionCraftMunitions (see ForgeAndAnvil.c).

// ======================================================================
// 1. Items
// ======================================================================
class Ore_Sulfur extends Ore_Base
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionMakeBlackPowder);
    }
};

class Ore_Saltpeter extends Ore_Base
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionMakeBlackPowder);
    }
};

class BlackPowder extends ItemBase
{
    override bool IsSplitable() { return true; }
};

// Not used by any recipe yet (reserved for future reloading recipes)
class Brass_Casing extends ItemBase
{
    override bool IsSplitable() { return true; }
};

// ======================================================================
// 2. Rock nodes (mined with the normal ActionMineOreRock)
// ======================================================================
class MiningRock_Sulfur extends MiningRock_Base
{
    void MiningRock_Sulfur()
    {
        m_OreClassName = "Ore_Sulfur";
        m_MaxYield = 6;
        m_RemainingYield = m_MaxYield;
        m_RespawnTimeMs = 600000; // 10 min
        m_ToolDamagePerHit = 10.0;
    }
};

class MiningRock_Saltpeter extends MiningRock_Base
{
    void MiningRock_Saltpeter()
    {
        m_OreClassName = "Ore_Saltpeter";
        m_MaxYield = 6;
        m_RemainingYield = m_MaxYield;
        m_RespawnTimeMs = 600000; // 10 min
        m_ToolDamagePerHit = 10.0;
    }
};

// ======================================================================
// 3. Reloading Bench
// ======================================================================
class Reloading_Kit extends MOM_KitBase
{
    override string GetStationType() { return "Reloading_Station"; }
};

class Reloading_Station extends MOM_StationBase {};

// ======================================================================
// 4. Mix Sulfur + Saltpeter -> Black Powder
// ======================================================================
class ActionMakeBlackPowderCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(4.0);
    }
};

class ActionMakeBlackPowder : ActionContinuousBase
{
    void ActionMakeBlackPowder()
    {
        m_CallbackClass = ActionMakeBlackPowderCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_MEDIUM;
        m_Text = "Mix Black Powder (1 Sulfur + 1 Saltpeter)";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    static string GetPartnerOre(ItemBase held)
    {
        if (!held) return "";
        if (held.IsKindOf("Ore_Sulfur"))    return "Ore_Saltpeter";
        if (held.IsKindOf("Ore_Saltpeter")) return "Ore_Sulfur";
        return "";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!Reloading_Station.Cast(target.GetObject()))
            return false;

        string partner = GetPartnerOre(item);
        return partner != "" && MOM_Util.FindItem(player, partner) != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase held = action_data.m_MainItem;
        Reloading_Station bench = Reloading_Station.Cast(action_data.m_Target.GetObject());
        if (!bench)
            return;

        string partner = GetPartnerOre(held);
        ItemBase other = MOM_Util.FindItem(player, partner);
        if (partner == "" || !other)
            return;

        MOM_Util.Consume(held, 1);
        MOM_Util.Consume(other, 1);

        // Perk: gunsmith_bulk -> 3 powder instead of 2
        int yieldQty = 2;
        if (SkillManager.HasPerk(player, "gunsmith_bulk"))
            yieldQty = 3;

        MOM_Util.SpawnNear(bench, "BlackPowder", 0.35, yieldQty);
        SkillManager.AwardXP(player, "Gunsmithing", 20);
    }
};

// ======================================================================
// 5. Ingot + Black Powder -> ammo / grenade
//      Ingot_Copper + 1 powder -> AmmoBox_762x39_20Rnd
//      Ingot_Bronze + 1 powder -> AmmoBox_556x45_20Rnd
//      Ingot_Iron   + 1 powder -> AmmoBox_308Win_20Rnd
//      Ingot_Steel  + 2 powder -> M67Grenade   (requires the "Advanced Munitions" blueprint)
// ======================================================================
class ActionCraftMunitionsCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(5.0);
    }
};

class ActionCraftMunitions : ActionContinuousBase
{
    void ActionCraftMunitions()
    {
        m_CallbackClass = ActionCraftMunitionsCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_HIGH;
        m_Text = "Craft Munitions";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    static bool GetMunitionsRecipe(ItemBase ingot, out string resultClass, out int powderCost, out string requiredBlueprint)
    {
        resultClass = "";
        powderCost = 1;
        requiredBlueprint = "";
        if (!ingot)
            return false;

        if (ingot.IsKindOf("Ingot_Copper")) { resultClass = "AmmoBox_762x39_20Rnd"; powderCost = 1; return true; }
        if (ingot.IsKindOf("Ingot_Bronze")) { resultClass = "AmmoBox_556x45_20Rnd"; powderCost = 1; return true; }
        if (ingot.IsKindOf("Ingot_Iron"))   { resultClass = "AmmoBox_308Win_20Rnd"; powderCost = 1; return true; }
        if (ingot.IsKindOf("Ingot_Steel"))  { resultClass = "M67Grenade"; powderCost = 2; requiredBlueprint = "bp_munitions_ap"; return true; }
        return false;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        int powderCost;
        string bp;
        if (GetMunitionsRecipe(item, resultClass, powderCost, bp))
            m_Text = "Craft " + MiscGameplayFunctions.GetItemDisplayName(resultClass) + " (" + powderCost.ToString() + " Powder)" + SkillManager.GetRequirementText(player, "Gunsmithing", resultClass);
        else
            m_Text = "Craft Munitions";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!Reloading_Station.Cast(target.GetObject()))
            return false;

        string resultClass;
        int powderCost;
        string bp;
        if (!GetMunitionsRecipe(item, resultClass, powderCost, bp))
            return false;

        return MOM_Util.HasEnough(MOM_Util.FindItem(player, "BlackPowder"), powderCost);
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase ingot = action_data.m_MainItem;
        Reloading_Station bench = Reloading_Station.Cast(action_data.m_Target.GetObject());
        if (!bench)
            return;

        string resultClass;
        int powderCost;
        string bp;
        if (!GetMunitionsRecipe(ingot, resultClass, powderCost, bp))
            return;

        ItemBase powder = MOM_Util.FindItem(player, "BlackPowder");
        if (!MOM_Util.HasEnough(powder, powderCost))
            return;

        if (!SkillManager.RequireLevel(player, "Gunsmithing", resultClass))
            return;

        if (!BlueprintManager.RequireBlueprint(player, bp))
            return;

        MOM_Util.Consume(ingot, 1);
        MOM_Util.Consume(powder, powderCost);

        // Perk: gunsmith_bulk -> 35% chance for a bonus result
        int spawnCount = 1;
        if (SkillManager.HasPerk(player, "gunsmith_bulk") && Math.RandomFloat01() < 0.35)
            spawnCount = 2;

        for (int i = 0; i < spawnCount; i++)
            MOM_Util.SpawnNear(bench, resultClass, 0.4);

        SkillManager.AwardXP(player, "Gunsmithing", 35);
    }
};
