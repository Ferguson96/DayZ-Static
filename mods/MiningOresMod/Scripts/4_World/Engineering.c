// P:\MiningOresMod\Scripts\4_World\Engineering.c
//
// System 3 of 3: Engineering & Power
//   Ingot_Copper               -> Copper_Wire
//   Ingot_Iron  + Copper_Wire  -> Base_Alarm_Kit
//   Ingot_Steel + Copper_Wire  -> Base_ReinforceKit (requires the Reinforced Gates blueprint)
// Ingot_Base already carries ActionCraftEngineering (see ForgeAndAnvil.c).

// ======================================================================
// 1. Items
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

// ======================================================================
// 2. Engineering Bench
// ======================================================================
class Engineering_Kit extends MOM_KitBase
{
    override string GetStationType() { return "Engineering_Station"; }
};

class Engineering_Station extends MOM_StationBase {};

// ======================================================================
// 3. Motion alarm (detects players AND AI Survivors)
// ======================================================================
class Base_Alarm_Kit extends MOM_KitBase
{
    override string GetStationType() { return "Base_Alarm"; }

    override void OnStationPlaced(EntityAI station, PlayerBase player)
    {
        Base_Alarm alarm = Base_Alarm.Cast(station);
        if (alarm && SkillManager.IsRealPlayer(player))
            alarm.SetOwner(player);
    }
};

class Base_Alarm extends MOM_StationBase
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
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(ScanPerimeter, SCAN_INTERVAL_MS, true);
    }

    void ~Base_Alarm()
    {
        if (GetGame())
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(ScanPerimeter);
    }

    void SetOwner(PlayerBase owner)
    {
        if (!SkillManager.IsRealPlayer(owner))
            return;

        m_OwnerSteamID = owner.GetIdentity().GetPlainId();

        // Perk: eng_range -> 40 m instead of 25 m (locked in when the alarm is placed)
        m_ScanRadius = 25.0;
        if (SkillManager.HasPerk(owner, "eng_range"))
            m_ScanRadius = 40.0;
    }

    // Persist owner + radius; previously the alarm forgot its owner on every restart
    override void OnStoreSave(ParamsWriteContext ctx)
    {
        super.OnStoreSave(ctx);
        ctx.Write(m_OwnerSteamID);
        ctx.Write(m_ScanRadius);
    }

    override bool OnStoreLoad(ParamsReadContext ctx, int version)
    {
        if (!super.OnStoreLoad(ctx, version))
            return false;

        if (!ctx.Read(m_OwnerSteamID))
            m_OwnerSteamID = "";
        if (!ctx.Read(m_ScanRadius))
            m_ScanRadius = 25.0;

        return true;
    }

    void ScanPerimeter()
    {
        if (!GetGame().IsServer() || m_OwnerSteamID == "" || IsRuined())
            return;

        float nowSec = GetGame().GetTime() * 0.001;
        if ((nowSec - m_LastAlertTime) < ALERT_COOLDOWN_SEC)
            return;

        array<Object> nearby = new array<Object>;
        GetGame().GetObjectsAtPosition(GetPosition(), m_ScanRadius, nearby, null);

        string intruderType = "";
        foreach (Object obj : nearby)
        {
            PlayerBase pb = PlayerBase.Cast(obj);
            if (!pb || !pb.IsAlive())
                continue;

            if (!SkillManager.IsRealPlayer(pb))
            {
                intruderType = "AI Survivor";
                break;
            }

            if (pb.GetIdentity().GetPlainId() != m_OwnerSteamID)
            {
                intruderType = "Player";
                break;
            }
        }

        if (intruderType != "")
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
// 4. Craft at the Engineering Bench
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

    static bool GetEngineeringRecipe(PlayerBase player, ItemBase held, out string resultClass, out bool needsWire, out int xpReward, out string requiredBlueprint)
    {
        resultClass = "";
        needsWire = false;
        xpReward = 0;
        requiredBlueprint = "";

        if (!player || !held)
            return false;

        if (held.IsKindOf("Ingot_Copper"))     { resultClass = "Copper_Wire";       xpReward = 15; }
        else if (held.IsKindOf("Ingot_Iron"))  { resultClass = "Base_Alarm_Kit";    xpReward = 35; needsWire = true; }
        else if (held.IsKindOf("Ingot_Steel")) { resultClass = "Base_ReinforceKit"; xpReward = 40; needsWire = true; requiredBlueprint = "bp_reinforced_gate"; }
        else
            return false;

        return !needsWire || MOM_Util.FindItem(player, "Copper_Wire") != null;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        bool needsWire;
        int xpReward;
        string bp;
        if (GetEngineeringRecipe(player, item, resultClass, needsWire, xpReward, bp))
            m_Text = "Craft " + MiscGameplayFunctions.GetItemDisplayName(resultClass) + SkillManager.GetRequirementText(player, "Engineering", resultClass);
        else
            m_Text = "Craft Engineering Item";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!Engineering_Station.Cast(target.GetObject()))
            return false;

        string resultClass;
        bool needsWire;
        int xpReward;
        string bp;
        return GetEngineeringRecipe(player, item, resultClass, needsWire, xpReward, bp);
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase held = action_data.m_MainItem;
        Engineering_Station bench = Engineering_Station.Cast(action_data.m_Target.GetObject());
        if (!bench)
            return;

        string resultClass;
        bool needsWire;
        int xpReward;
        string bp;
        if (!GetEngineeringRecipe(player, held, resultClass, needsWire, xpReward, bp))
            return;

        if (!SkillManager.RequireLevel(player, "Engineering", resultClass))
            return;

        if (!BlueprintManager.RequireBlueprint(player, bp))
            return;

        // Check the wire BEFORE consuming anything (the old code ate the ingot first)
        ItemBase wire = null;
        if (needsWire)
        {
            wire = MOM_Util.FindItem(player, "Copper_Wire");
            if (!wire)
                return;
        }

        MOM_Util.Consume(held, 1);
        if (wire)
            MOM_Util.Consume(wire, 1);

        // Perk: eng_efficient -> 2 copper wire per ingot
        int spawnCount = 1;
        if (resultClass == "Copper_Wire" && SkillManager.HasPerk(player, "eng_efficient"))
            spawnCount = 2;

        for (int i = 0; i < spawnCount; i++)
            MOM_Util.SpawnNear(bench, resultClass, 0.35);

        SkillManager.AwardXP(player, "Engineering", xpReward);
    }
};

// ======================================================================
// 5. Reinforce vanilla base-building structures (fence / gate / watchtower)
//    NOTE: BaseBuildingPlus structures may not inherit from BaseBuildingBase - test in game.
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
        if (!item || !item.IsKindOf("Base_ReinforceKit"))
            return false;

        return BaseBuildingBase.Cast(target.GetObject()) != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase kit = action_data.m_MainItem;
        BaseBuildingBase bbb = BaseBuildingBase.Cast(action_data.m_Target.GetObject());
        if (!kit || !bbb)
            return;

        float boost = 250.0;
        if (SkillManager.HasPerk(player, "eng_efficient"))
            boost = 400.0;

        bbb.AddHealth("", "Health", boost);
        MOM_Util.Consume(kit, 1);
        SkillManager.AwardXP(player, "Engineering", 30);
    }
};
