// P:\MiningOresMod\Scripts\4_World\TrophyMounts.c
//
// Trophy_Stand_Kit -> Trophy_Stand_Station, "Mount Trophy" (hold a trophy, look at the stand),
// trophy drops from skinning animals, and dogtag drops from AI Survivors.

// ======================================================================
// 1. Trophy items
// ======================================================================
class Trophy_Item_Base : ItemBase
{
    int GetTrophyXP()
    {
        return 35;
    }

    string GetTrophyLabel()
    {
        return GetDisplayName();
    }

    // Continuous actions that need an item in hands must be registered on the HELD item.
    // (Registering ActionMountTrophy on the stand, as before, meant it never showed up.)
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionMountTrophy);
    }
};

class Trophy_StagAntlers : Trophy_Item_Base
{
    override int GetTrophyXP() { return 60; }
    override string GetTrophyLabel() { return "Stag Antlers"; }
};

class Trophy_BearClaw : Trophy_Item_Base
{
    override int GetTrophyXP() { return 100; }
    override string GetTrophyLabel() { return "Bear Claw"; }
};

class Trophy_WolfFang : Trophy_Item_Base
{
    override int GetTrophyXP() { return 55; }
    override string GetTrophyLabel() { return "Alpha Wolf Fang"; }
};

class Trophy_BoarTusk : Trophy_Item_Base
{
    override int GetTrophyXP() { return 45; }
    override string GetTrophyLabel() { return "Boar Tusk"; }
};

class Trophy_ClanDogtag : Trophy_Item_Base
{
    override int GetTrophyXP() { return 75; }
    override string GetTrophyLabel() { return "AI Clan Dogtag"; }
};

// ======================================================================
// 2. Kit + stand
// ======================================================================
class Trophy_Stand_Kit : MOM_KitBase
{
    override string GetStationType() { return "Trophy_Stand_Station"; }
};

class Trophy_Stand_Station : Container_Base
{
    protected int m_MountedCount;

    void Trophy_Stand_Station()
    {
        m_MountedCount = 0;
        RegisterNetSyncVariableInt("m_MountedCount", 0, 100000);
    }

    int GetMountedCount()
    {
        return m_MountedCount;
    }

    void AddMountedTrophy()
    {
        m_MountedCount++;
        SetSynchDirty();
    }

    override bool CanPutInCargo(EntityAI parent) { return false; }
    override bool CanPutIntoHands(EntityAI parent) { return false; }

    override void OnStoreSave(ParamsWriteContext ctx)
    {
        super.OnStoreSave(ctx);
        ctx.Write(m_MountedCount);
    }

    override bool OnStoreLoad(ParamsReadContext ctx, int version)
    {
        if (!super.OnStoreLoad(ctx, version))
            return false;

        if (!ctx.Read(m_MountedCount))
            m_MountedCount = 0;

        return true;
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionInspectTrophyStand);   // interact action (no item needed) -> lives on the target
    }
};

// ======================================================================
// 3. Mount Trophy (trophy in hands -> look at stand)
// ======================================================================
class ActionMountTrophyCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(2.5);
    }
};

class ActionMountTrophy : ActionContinuousBase
{
    void ActionMountTrophy()
    {
        m_CallbackClass = ActionMountTrophyCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;  // looping animation (INTERACT is one-shot)
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
        m_Text = "Mount Trophy";
    }

    override void CreateConditionComponents()
    {
        m_ConditionItem = new CCINonRuined;
        m_ConditionTarget = new CCTNonRuined(UAMaxDistances.DEFAULT);
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!target || !item)
            return false;

        return Trophy_Stand_Station.Cast(target.GetObject()) != null && Trophy_Item_Base.Cast(item) != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        if (!SkillManager.IsRealPlayer(player))
            return;

        Trophy_Stand_Station stand = Trophy_Stand_Station.Cast(action_data.m_Target.GetObject());
        Trophy_Item_Base trophy = Trophy_Item_Base.Cast(action_data.m_MainItem);
        if (!stand || !trophy)
            return;

        string label = trophy.GetTrophyLabel();
        int xp = trophy.GetTrophyXP();

        // The trophy is always consumed. Previously it was moved into the stand's cargo,
        // so it could be taken back out and mounted again for unlimited XP.
        stand.AddMountedTrophy();
        trophy.Delete();

        MOM_Util.Notify(player, "[Trophy] Mounted " + label + " (Total on this stand: " + stand.GetMountedCount().ToString() + ")");
        SkillManager.AwardXP(player, "Hunting", xp);
    }
};

// ======================================================================
// 4. Inspect stand (interact, no item)
// ======================================================================
class ActionInspectTrophyStand : ActionInteractBase
{
    void ActionInspectTrophyStand()
    {
        m_Text = "Inspect Trophy Stand";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        return target != null && Trophy_Stand_Station.Cast(target.GetObject()) != null;
    }

    override void OnExecuteServer(ActionData action_data)
    {
        Trophy_Stand_Station stand = Trophy_Stand_Station.Cast(action_data.m_Target.GetObject());
        if (stand)
            MOM_Util.Notify(action_data.m_Player, "[Trophy Stand] Mounted trophies: " + stand.GetMountedCount().ToString());
    }
};

// ======================================================================
// 5. Trophy sources
// ======================================================================

// Skinning big game can drop a trophy (the original code never dropped animal trophies at all)
modded class ActionSkinning
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        Object body = action_data.m_Target.GetObject();
        string trophyType = "";
        float chance = 0;

        if (body)
        {
            if (body.GetType() == "Animal_CervusElaphus")   { trophyType = "Trophy_StagAntlers"; chance = 0.35; } // male red deer only
            else if (body.IsKindOf("Animal_UrsusArctos"))   { trophyType = "Trophy_BearClaw";    chance = 0.50; }
            else if (body.IsKindOf("Animal_CanisLupus"))    { trophyType = "Trophy_WolfFang";    chance = 0.30; }
            else if (body.IsKindOf("Animal_SusScrofa"))     { trophyType = "Trophy_BoarTusk";    chance = 0.30; }
        }

        super.OnFinishProgressServer(action_data);

        if (trophyType != "" && SkillManager.IsRealPlayer(action_data.m_Player) && Math.RandomFloat01() < chance)
        {
            MOM_Util.SpawnNear(action_data.m_Player, trophyType, 0.3);
            MOM_Util.Notify(action_data.m_Player, "[Trophy] You found a trophy while skinning!");
        }
    }
};

// AI Survivors / Expansion AI have no PlayerIdentity: 65% chance to drop a dogtag
modded class PlayerBase
{
    override void EEKilled(Object killer)
    {
        super.EEKilled(killer);

        if (GetGame().IsServer() && !GetIdentity() && Math.RandomFloat01() <= 0.65)
            GetGame().CreateObjectEx("Trophy_ClanDogtag", GetPosition() + "0 0.2 0", ECE_PLACE_ON_SURFACE);
    }
};
