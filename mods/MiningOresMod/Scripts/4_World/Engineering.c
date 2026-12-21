// Place this file in: P:\MiningOresMod\Scripts\4_World\Engineering.c
//
// System 3 of 3: Engineering & Power
// Includes Copper Wire, Engineering Bench, Motion Alarm Beacon (detects both
// players and AI Survivors), and Base Reinforcement Kit.

// ======================================================================
// 1. Engineering Items & Hook Ingots
// ======================================================================
class Copper_Wire extends ItemBase
{
    override bool IsSplitable() { return true; }
};

class Base_ReinforceKit extends ItemBase
{
    override bool IsSplitable() { return true; }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionReinforceBase);
    }
};

// Allow ingots held in hands to craft engineering items at Engineering_Station
modded class Ingot_Base
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionCraftEngineering);
    }
};

// ======================================================================
// 2. Placeable Engineering Bench (Kit -> Station)
// ======================================================================
class Engineering_Kit extends ItemBase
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
            Object station = GetGame().CreateObjectEx("Engineering_Station", position, ECE_PLACE_ON_SURFACE);
            if (station)
            {
                station.SetOrientation(orientation);
                station.Update();
                GetGame().ObjectDelete(this);
            }
        }
    }
};

class Engineering_Station extends ItemBase
{
    override bool CanPutInCargo(EntityAI parent) { return false; }
    override bool CanPutIntoHands(EntityAI parent) { return false; }
};

// ======================================================================
// 3. Placeable Base Motion Alarm (Detects Players & AI Survivors)
// ======================================================================
class Base_Alarm_Kit extends ItemBase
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
            Object obj = GetGame().CreateObjectEx("Base_Alarm", position, ECE_PLACE_ON_SURFACE);
            Base_Alarm alarm = Base_Alarm.Cast(obj);
            if (alarm)
            {
                alarm.SetOrientation(orientation);
                alarm.Update();

                PlayerBase pb = PlayerBase.Cast(player);
                if (SkillManager.IsRealPlayer(pb))
                {
                    alarm.SetOwner(pb);
                }

                GetGame().ObjectDelete(this);
            }
        }
    }
};

class Base_Alarm extends ItemBase
{
    protected string m_OwnerSteamID;
    protected float m_ScanRadius;
    protected float m_LastAlertTime;
    protected const float ALERT_COOLDOWN_SEC = 30.0;
    protected const int SCAN_INTERVAL_MS = 5000;

    void Base_Alarm()
    {
        m_OwnerSteamID = "";
        m_ScanRadius = 25.0;
        m_LastAlertTime = -999.0;

        if (GetGame().IsServer())
        {
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.ScanPerimeter, SCAN_INTERVAL_MS, true);
        }
    }

    void ~Base_Alarm()
    {
        if (GetGame() && GetGame().IsServer())
        {
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(this.ScanPerimeter);
        }
    }

    void SetOwner(PlayerBase owner)
    {
        if (!owner || !SkillManager.IsRealPlayer(owner)) return;

        m_OwnerSteamID = owner.GetIdentity().GetPlainId();
        if (SkillManager.HasPerk(owner, "eng_range"))
        {
            m_ScanRadius = 40.0;
        }
        else
        {
            m_ScanRadius = 25.0;
        }
    }

    override bool CanPutInCargo(EntityAI parent) { return false; }
    override bool CanPutIntoHands(EntityAI parent) { return false; }

    void ScanPerimeter()
    {
        if (!GetGame().IsServer() || m_OwnerSteamID == "") return;

        float nowSec = GetGame().GetTime() * 0.001;
        if ((nowSec - m_LastAlertTime) < ALERT_COOLDOWN_SEC) return;

        array<Object> nearby = new array<Object>;
        GetGame().GetObjectsAtPosition(GetPosition(), m_ScanRadius, nearby, null);

        bool intruderDetected = false;
        string intruderType = "Intruder";

        foreach (Object obj : nearby)
        {
            PlayerBase pb = PlayerBase.Cast(obj);
            if (!pb || !pb.IsAlive()) continue;

            // Skip owner
            if (SkillManager.IsRealPlayer(pb) && pb.GetIdentity().GetPlainId() == m_OwnerSteamID)
            {
                continue;
            }

            intruderDetected = true;
            if (!SkillManager.IsRealPlayer(pb))
            {
                intruderType = "AI Survivor";
            }
            else
            {
                intruderType = "Player";
            }
            break;
        }

        if (intruderDetected)
        {
            m_LastAlertTime = nowSec;
            NotifyOwner("[Base Alarm] " + intruderType + " detected near your base!");
            Print("[MiningOresMod] Base_Alarm triggered for owner " + m_OwnerSteamID + " (" + intruderType + ") at " + GetPosition().ToString());
        }
    }

    void NotifyOwner(string message)
    {
        array<Man> players = new array<Man>;
        GetGame().GetPlayers(players);

        foreach (Man m : players)
        {
            PlayerBase pb = PlayerBase.Cast(m);
            if (SkillManager.IsRealPlayer(pb) && pb.GetIdentity().GetPlainId() == m_OwnerSteamID)
            {
                pb.MessageAction(message);
                return;
            }
        }
    }
};

// ======================================================================
// 4. Helper: Inventory Search & Safe Consume
// ======================================================================
class EngineeringHelper
{
    static ItemBase FindItem(PlayerBase player, string className)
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

    static void ConsumeOne(ItemBase item)
    {
        if (!item) return;
        item.AddQuantity(-1);
        if (item.GetQuantity() <= 0)
        {
            GetGame().ObjectDelete(item);
        }
    }
};

// ======================================================================
// 5. Action: Craft Wiring, Base Alarm & Reinforce Kit at Bench
//    Recipes:
//      - Ingot_Copper               -> Copper_Wire       (+15 XP)
//      - Ingot_Iron  + Copper_Wire  -> Base_Alarm_Kit    (+35 XP)
//      - Ingot_Steel + Copper_Wire  -> Base_ReinforceKit (+40 XP)
// ======================================================================
class ActionCraftEngineeringCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(5.0);
    }
};

class ActionCraftEngineering : ActionContinuousBase
{
    void ActionCraftEngineering()
    {
        m_CallbackClass = ActionCraftEngineeringCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_HIGH;
        m_Text = "Craft Engineering Item";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    bool GetEngineeringRecipe(PlayerBase player, ItemBase held, out string resultClass, out bool needsWire, out int xpReward)
    {
        resultClass = "";
        needsWire = false;
        xpReward = 0;

        if (!player || !held) return false;

        if (held.IsKindOf("Ingot_Copper"))
        {
            resultClass = "Copper_Wire";
            needsWire = false;
            xpReward = 15;
            return true;
        }
        if (held.IsKindOf("Ingot_Iron"))
        {
            resultClass = "Base_Alarm_Kit";
            needsWire = true;
            xpReward = 35;
            return EngineeringHelper.FindItem(player, "Copper_Wire") != null;
        }
        if (held.IsKindOf("Ingot_Steel"))
        {
            resultClass = "Base_ReinforceKit";
            needsWire = true;
            xpReward = 40;
            return EngineeringHelper.FindItem(player, "Copper_Wire") != null;
        }
        return false;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        bool needsWire;
        int xpReward;
        if (GetEngineeringRecipe(player, item, resultClass, needsWire, xpReward))
        {
            m_Text = "Craft " + MiscGameplayFunctions.GetItemDisplayName(resultClass);
        }
        else
        {
            m_Text = "Craft Engineering Item";
        }
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!player || !item) return false;

        Engineering_Station bench = Engineering_Station.Cast(target.GetObject());
        if (!bench) return false;

        string resultClass;
        bool needsWire;
        int xpReward;
        return GetEngineeringRecipe(player, item, resultClass, needsWire, xpReward);
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase held = action_data.m_MainItem;
        Engineering_Station bench = Engineering_Station.Cast(action_data.m_Target.GetObject());
        if (!player || !held || !bench) return;

        string resultClass;
        bool needsWire;
        int xpReward;
        if (!GetEngineeringRecipe(player, held, resultClass, needsWire, xpReward)) return;

        EngineeringHelper.ConsumeOne(held);
        if (needsWire)
        {
            ItemBase wire = EngineeringHelper.FindItem(player, "Copper_Wire");
            if (!wire) return;
            EngineeringHelper.ConsumeOne(wire);
        }

        int spawnCount = 1;
        if (resultClass == "Copper_Wire" && SkillManager.HasPerk(player, "eng_efficient"))
        {
            spawnCount = 2;
        }

        for (int i = 0; i < spawnCount; i++)
        {
            vector spawnPos = bench.GetPosition() + Vector(Math.RandomFloat(-0.35, 0.35), 0.15, Math.RandomFloat(-0.35, 0.35));
            spawnPos[1] = GetGame().SurfaceY(spawnPos[0], spawnPos[2]);
            GetGame().CreateObjectEx(resultClass, spawnPos, ECE_PLACE_ON_SURFACE);
        }

        SkillManager.AwardXP(player, "Engineering", xpReward);
    }
};

// ======================================================================
// 6. Action: Reinforce Base Building Structures (Fence / Gate / Tower)
// ======================================================================
class ActionReinforceBaseCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(6.0);
    }
};

class ActionReinforceBase : ActionContinuousBase
{
    void ActionReinforceBase()
    {
        m_CallbackClass = ActionReinforceBaseCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_HIGH;
        m_Text = "Reinforce Base Structure";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!player || !item || !item.IsKindOf("Base_ReinforceKit")) return false;

        BaseBuildingBase bbb = BaseBuildingBase.Cast(target.GetObject());
        return bbb != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase kit = action_data.m_MainItem;
        BaseBuildingBase bbb = BaseBuildingBase.Cast(action_data.m_Target.GetObject());
        if (!player || !kit || !bbb) return;

        float boost = 250.0;
        if (SkillManager.HasPerk(player, "eng_efficient"))
        {
            boost = 400.0;
        }

        bbb.AddHealth("", "Health", boost);
        EngineeringHelper.ConsumeOne(kit);
        SkillManager.AwardXP(player, "Engineering", 30);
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
        actions.Insert(ActionCraftEngineering);
        actions.Insert(ActionReinforceBase);
    }
};
