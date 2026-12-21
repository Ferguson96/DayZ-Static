// Place this file in: P:\MiningOresMod\Scripts\4_World\Munitions.c
//
// System 1 of 3: Black Powder & Munitions
// Works seamlessly with MiningOres.c, ForgeAndAnvil.c, and SkillSystem.c
// AI Survivors safe: SkillManager.AwardXP already guards against AI identities.

// ======================================================================
// 1. New Ore & Ingredient Item Classes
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

class Brass_Casing extends ItemBase
{
    override bool IsSplitable() { return true; }
};

// Allow ingots held in hands to craft ammo/explosives at Reloading_Station
modded class Ingot_Base
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionCraftMunitions);
    }
};

// ======================================================================
// 2. New Mineable Rock Node Classes (auto-mined by ActionMineOreRock)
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
// 3. Placeable Reloading Bench (Kit -> Station)
// ======================================================================
class Reloading_Kit extends ItemBase
{
    override bool IsBasebuildingKit() { return true; }
    override bool IsDeployable() { return true; }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionTogglePlaceObject);
        AddAction(ActionPlaceObject);
    }

    override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
    {
        super.OnPlacementComplete(player, position, orientation);

        if (GetGame().IsServer())
        {
            Object station = GetGame().CreateObjectEx("Reloading_Station", position, ECE_PLACE_ON_SURFACE);
            if (station)
            {
                station.SetOrientation(orientation);
                station.Update();
                GetGame().ObjectDelete(this);
            }
        }
    }
};

class Reloading_Station extends ItemBase
{
    override bool CanPutInCargo(EntityAI parent) { return false; }
    override bool CanPutIntoHands(EntityAI parent) { return false; }
};

// ======================================================================
// 4. Helper: Inventory Search & Consume by ClassName
// ======================================================================
class MunitionsHelper
{
    static ItemBase FindItemInInventory(PlayerBase player, string className)
    {
        if (!player) return null;

        array<EntityAI> items = new array<EntityAI>;
        player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);

        foreach (EntityAI ent : items)
        {
            if (ent && ent.IsKindOf(className))
            {
                ItemBase ib = ItemBase.Cast(ent);
                if (ib && !ib.IsRuined() && ib.GetQuantity() > 0)
                {
                    return ib;
                }
            }
        }
        return null;
    }

    static bool ConsumeOne(ItemBase item)
    {
        if (!item || item.GetQuantity() <= 0) return false;
        item.AddQuantity(-1);
        if (item.GetQuantity() <= 0)
        {
            GetGame().ObjectDelete(item);
        }
        return true;
    }
};

// ======================================================================
// 5. Action: Mix Sulfur + Saltpeter -> Black Powder at Reloading Bench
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

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!player || !item) return false;

        Reloading_Station bench = Reloading_Station.Cast(target.GetObject());
        if (!bench) return false;

        bool isSulfur = item.IsKindOf("Ore_Sulfur");
        bool isSaltpeter = item.IsKindOf("Ore_Saltpeter");
        if (!isSulfur && !isSaltpeter) return false;

        string neededOther = "Ore_Saltpeter";
        if (isSaltpeter) neededOther = "Ore_Sulfur";

        return MunitionsHelper.FindItemInInventory(player, neededOther) != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase held = action_data.m_MainItem;
        Reloading_Station bench = Reloading_Station.Cast(action_data.m_Target.GetObject());
        if (!player || !held || !bench) return;

        string neededOther = "Ore_Saltpeter";
        if (held.IsKindOf("Ore_Saltpeter")) neededOther = "Ore_Sulfur";

        ItemBase other = MunitionsHelper.FindItemInInventory(player, neededOther);
        if (!other) return;

        MunitionsHelper.ConsumeOne(held);
        MunitionsHelper.ConsumeOne(other);

        int yieldQty = 2;
        if (SkillManager.HasPerk(player, "gunsmith_bulk"))
        {
            yieldQty = 3;
        }

        vector spawnPos = bench.GetPosition() + Vector(Math.RandomFloat(-0.35, 0.35), 0.15, Math.RandomFloat(-0.35, 0.35));
        spawnPos[1] = GetGame().SurfaceY(spawnPos[0], spawnPos[2]);

        Object bpObj = GetGame().CreateObjectEx("BlackPowder", spawnPos, ECE_PLACE_ON_SURFACE);
        ItemBase bpItem = ItemBase.Cast(bpObj);
        if (bpItem)
        {
            bpItem.SetQuantity(yieldQty);
        }

        SkillManager.AwardXP(player, "Gunsmithing", 20);
    }
};

// ======================================================================
// 6. Action: Craft Ammo / Grenades from Ingot + Black Powder at Bench
//    Recipes (easily edit or expand below):
//      - 1x Ingot_Copper + 1x BlackPowder -> AmmoBox_762x39_20Rnd
//      - 1x Ingot_Bronze + 1x BlackPowder -> AmmoBox_556x45_20Rnd
//      - 1x Ingot_Iron   + 1x BlackPowder -> AmmoBox_308Win_20Rnd
//      - 1x Ingot_Steel  + 1x BlackPowder -> M67Grenade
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

    bool GetMunitionsRecipe(ItemBase ingot, out string resultClass, out int powderCost)
    {
        resultClass = "";
        powderCost = 1;
        if (!ingot) return false;

        if (ingot.IsKindOf("Ingot_Copper")) { resultClass = "AmmoBox_762x39_20Rnd"; powderCost = 1; return true; }
        if (ingot.IsKindOf("Ingot_Bronze")) { resultClass = "AmmoBox_556x45_20Rnd"; powderCost = 1; return true; }
        if (ingot.IsKindOf("Ingot_Iron"))   { resultClass = "AmmoBox_308Win_20Rnd"; powderCost = 1; return true; }
        if (ingot.IsKindOf("Ingot_Steel"))  { resultClass = "M67Grenade";           powderCost = 2; return true; }
        return false;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        int powderCost;
        if (GetMunitionsRecipe(item, resultClass, powderCost))
        {
            m_Text = "Craft " + MiscGameplayFunctions.GetItemDisplayName(resultClass) + " (" + powderCost.ToString() + " Powder)";
        }
        else
        {
            m_Text = "Craft Munitions";
        }
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!player || !item) return false;

        Reloading_Station bench = Reloading_Station.Cast(target.GetObject());
        if (!bench) return false;

        string resultClass;
        int powderCost;
        if (!GetMunitionsRecipe(item, resultClass, powderCost)) return false;

        ItemBase powder = MunitionsHelper.FindItemInInventory(player, "BlackPowder");
        return powder && powder.GetQuantity() >= powderCost;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase ingot = action_data.m_MainItem;
        Reloading_Station bench = Reloading_Station.Cast(action_data.m_Target.GetObject());
        if (!player || !ingot || !bench) return;

        string resultClass;
        int powderCost;
        if (!GetMunitionsRecipe(ingot, resultClass, powderCost)) return;

        ItemBase powder = MunitionsHelper.FindItemInInventory(player, "BlackPowder");
        if (!powder || powder.GetQuantity() < powderCost) return;

        // Consume ingot + black powder
        MunitionsHelper.ConsumeOne(ingot);
        powder.AddQuantity(-powderCost);
        if (powder.GetQuantity() <= 0)
        {
            GetGame().ObjectDelete(powder);
        }

        // Spawn crafted ammo box or grenade
        int spawnCount = 1;
        if (SkillManager.HasPerk(player, "gunsmith_bulk") && Math.RandomFloat01() < 0.35)
        {
            spawnCount = 2;
        }

        for (int i = 0; i < spawnCount; i++)
        {
            vector spawnPos = bench.GetPosition() + Vector(Math.RandomFloat(-0.4, 0.4), 0.15, Math.RandomFloat(-0.4, 0.4));
            spawnPos[1] = GetGame().SurfaceY(spawnPos[0], spawnPos[2]);
            GetGame().CreateObjectEx(resultClass, spawnPos, ECE_PLACE_ON_SURFACE);
        }

        SkillManager.AwardXP(player, "Gunsmithing", 35);
    }
};

// ======================================================================
// 7. Register New Actions
// ======================================================================
modded class ActionConstructor
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);
        actions.Insert(ActionMakeBlackPowder);
        actions.Insert(ActionCraftMunitions);
    }
};
