// P:\MiningOresMod\Scripts\4_World\Blueprints.c
//
// Physical blueprints studied at a Research Desk unlock recipes permanently (per player),
// saved to $profile:MiningOresMod\Blueprints\<Steam64ID>.json
//
// Recipe gates (checked server-side when the craft finishes):
//   bp_steel_gear      -> Smith_SteelVest at the Anvil          (ForgeAndAnvil.c)
//   bp_munitions_ap    -> M67Grenade at the Reloading Bench     (Munitions.c)
//   bp_adrenaline      -> Injector_Adrenaline at the Apothecary (Alchemy.c)
//   bp_reinforced_gate -> Base_ReinforceKit at the Engineering Bench (Engineering.c)
//   bp_skill_respec    -> consumed on study, refunds all spent skill points

class PlayerBlueprintData
{
    string Steam64ID;
    ref array<string> UnlockedBlueprints;

    void PlayerBlueprintData()
    {
        UnlockedBlueprints = new array<string>;
    }
};

class BlueprintManager
{
    static const string ROOT_DIR = "$profile:MiningOresMod";
    static const string BP_DIR   = "$profile:MiningOresMod\\Blueprints";
    protected static ref map<string, ref PlayerBlueprintData> m_Cache = new map<string, ref PlayerBlueprintData>;

    static string GetFilePath(string uid)
    {
        return BP_DIR + "\\" + uid + ".json";
    }

    static void EnsureDirectories()
    {
        if (!FileExist(ROOT_DIR))
            MakeDirectory(ROOT_DIR);
        if (!FileExist(BP_DIR))
            MakeDirectory(BP_DIR);
    }

    static string GetBlueprintTitle(string bpID)
    {
        switch (bpID)
        {
            case "bp_steel_gear":      return "Steel Gear";
            case "bp_munitions_ap":    return "Advanced Munitions";
            case "bp_adrenaline":      return "Adrenaline Injector";
            case "bp_reinforced_gate": return "Reinforced Gates";
            case "bp_skill_respec":    return "Field Respec Notes";
        }
        return bpID;
    }

    static PlayerBlueprintData Load(PlayerBase player)
    {
        if (!GetGame().IsServer() || !SkillManager.IsRealPlayer(player))
            return null;

        string uid = player.GetIdentity().GetPlainId();
        if (m_Cache.Contains(uid))
            return m_Cache.Get(uid);

        EnsureDirectories();

        PlayerBlueprintData data = new PlayerBlueprintData;
        string path = GetFilePath(uid);
        string err;
        if (FileExist(path))
        {
            if (!JsonFileLoader<PlayerBlueprintData>.LoadFile(path, data, err))
                Print("[MiningOresMod] ERROR loading " + path + ": " + err);
            if (!data.UnlockedBlueprints)
                data.UnlockedBlueprints = new array<string>;
        }
        else
        {
            data.Steam64ID = uid;
            JsonFileLoader<PlayerBlueprintData>.SaveFile(path, data, err);
        }

        m_Cache.Set(uid, data);
        return data;
    }

    static void Save(PlayerBase player, PlayerBlueprintData data)
    {
        if (!SkillManager.IsRealPlayer(player) || !data)
            return;

        EnsureDirectories();
        string err;
        if (!JsonFileLoader<PlayerBlueprintData>.SaveFile(GetFilePath(player.GetIdentity().GetPlainId()), data, err))
            Print("[MiningOresMod] ERROR saving blueprints: " + err);
    }

    static bool HasBlueprint(PlayerBase player, string bpID)
    {
        PlayerBlueprintData data = Load(player);
        return data != null && data.UnlockedBlueprints.Find(bpID) != -1;
    }

    // Server-side recipe gate. Returns true when no blueprint is needed or the player has it;
    // otherwise tells the player what they are missing.
    static bool RequireBlueprint(PlayerBase player, string bpID)
    {
        if (bpID == "")
            return true;

        if (HasBlueprint(player, bpID))
            return true;

        MOM_Util.Notify(player, "[Research] You need to study the blueprint \"" + GetBlueprintTitle(bpID) + "\" at a Research Desk first.");
        return false;
    }

    static bool UnlockBlueprint(PlayerBase player, string bpID)
    {
        PlayerBlueprintData data = Load(player);
        if (!data || data.UnlockedBlueprints.Find(bpID) != -1)
            return false;

        data.UnlockedBlueprints.Insert(bpID);
        Save(player, data);
        return true;
    }

    static void ClearCache(string uid)
    {
        m_Cache.Remove(uid);
    }

    // Call from heli crash / crate / AI boss scripts if you want random blueprint drops
    static void TryDropRandomBlueprint(vector pos, float chance = 0.25)
    {
        if (!GetGame().IsServer() || Math.RandomFloat01() > chance)
            return;

        array<string> pool = new array<string>;
        pool.Insert("BP_SteelGear");
        pool.Insert("BP_MunitionsAP");
        pool.Insert("BP_Adrenaline");
        pool.Insert("BP_ReinforcedGate");
        pool.Insert("BP_SkillRespec");

        GetGame().CreateObjectEx(pool.GetRandomElement(), pos + "0 0.2 0", ECE_PLACE_ON_SURFACE);
    }
};

// ======================================================================
// Blueprint items
// ======================================================================
class Blueprint_Base : ItemBase
{
    string GetBlueprintID()
    {
        return "bp_unknown";
    }

    bool IsRespecToken()
    {
        return false;
    }

    // Held-item action: must live on the blueprint, not on the desk
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionStudyBlueprint);
    }
};

class BP_SteelGear : Blueprint_Base      { override string GetBlueprintID() { return "bp_steel_gear"; } };
class BP_MunitionsAP : Blueprint_Base    { override string GetBlueprintID() { return "bp_munitions_ap"; } };
class BP_Adrenaline : Blueprint_Base     { override string GetBlueprintID() { return "bp_adrenaline"; } };
class BP_ReinforcedGate : Blueprint_Base { override string GetBlueprintID() { return "bp_reinforced_gate"; } };

class BP_SkillRespec : Blueprint_Base
{
    override string GetBlueprintID() { return "bp_skill_respec"; }
    override bool IsRespecToken() { return true; }
};

// ======================================================================
// Research Desk
// ======================================================================
class ResearchDesk_Kit : MOM_KitBase
{
    override string GetStationType() { return "ResearchDesk_Station"; }
};

class ResearchDesk_Station : Container_Base
{
    override bool CanPutInCargo(EntityAI parent) { return false; }
    override bool CanPutIntoHands(EntityAI parent) { return false; }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionListBlueprints);   // interact action (no item needed) -> lives on the target
    }
};

// ======================================================================
// Study Blueprint (blueprint in hands -> look at desk)
// ======================================================================
class ActionStudyBlueprintCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(4.0);
    }
};

class ActionStudyBlueprint : ActionContinuousBase
{
    void ActionStudyBlueprint()
    {
        m_CallbackClass = ActionStudyBlueprintCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;  // looping animation (INTERACT is one-shot)
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
        m_Text = "Study Blueprint";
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

        return ResearchDesk_Station.Cast(target.GetObject()) != null && Blueprint_Base.Cast(item) != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        if (!SkillManager.IsRealPlayer(player))
            return;

        Blueprint_Base bp = Blueprint_Base.Cast(action_data.m_MainItem);
        if (!bp)
            return;

        string bpID = bp.GetBlueprintID();
        string bpTitle = BlueprintManager.GetBlueprintTitle(bpID);

        if (bp.IsRespecToken())
        {
            if (SkillManager.ResetPerks(player))
                bp.Delete();
            return;
        }

        if (!BlueprintManager.UnlockBlueprint(player, bpID))
        {
            MOM_Util.Notify(player, "[Research Desk] You already know: " + bpTitle);
            return;
        }

        bp.Delete();
        MOM_Util.Notify(player, "[Research Desk] Permanently unlocked blueprint: " + bpTitle);
        SkillManager.AwardXP(player, "Crafting", 100);
    }
};

// ======================================================================
// Review Unlocked Blueprints (interact with desk)
// ======================================================================
class ActionListBlueprints : ActionInteractBase
{
    void ActionListBlueprints()
    {
        m_Text = "Review Unlocked Blueprints";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        return target != null && ResearchDesk_Station.Cast(target.GetObject()) != null;
    }

    override void OnExecuteServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        PlayerBlueprintData data = BlueprintManager.Load(player);
        if (!data)
            return;

        if (data.UnlockedBlueprints.Count() == 0)
        {
            MOM_Util.Notify(player, "[Research Desk] No blueprints unlocked yet.");
            return;
        }

        string listStr = "";
        for (int i = 0; i < data.UnlockedBlueprints.Count(); i++)
        {
            if (i > 0)
                listStr += ", ";
            listStr += BlueprintManager.GetBlueprintTitle(data.UnlockedBlueprints.Get(i));
        }

        MOM_Util.Notify(player, "[Research Desk] Unlocked (" + data.UnlockedBlueprints.Count().ToString() + "): " + listStr);
    }
};
