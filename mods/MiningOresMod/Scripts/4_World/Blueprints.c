// Place at: P:\MiningOresMod\Scripts\4_World\Blueprints.c
// Implements physical blueprints, placeable ResearchDesk_Kit -> ResearchDesk_Station,
// and persistent per-player JSON unlocking stored in $profile:MiningOresMod\Blueprints\

class PlayerBlueprintData
{
	string Steam64ID;
	ref array&lt;string&gt; UnlockedBlueprints;

	void PlayerBlueprintData()
	{
		UnlockedBlueprints = new array<string>;
	}
}

class BlueprintManager
{
	static const string BP_DIR = "$profile:MiningOresMod\\Blueprints\\";
	static ref map<string, ref PlayerBlueprintData> m_Cache = new map<string, ref PlayerBlueprintData>;

	static string GetFilePath(string uid)
	{
		return BP_DIR + uid + ".json";
	}

	static PlayerBlueprintData Load(PlayerBase player)
	{
		if (!player || !player.GetIdentity())
			return null;

		string uid = player.GetIdentity().GetPlainId();
		if (m_Cache.Contains(uid))
			return m_Cache.Get(uid);

		MakeDirectory("$profile:MiningOresMod");
		MakeDirectory(BP_DIR);

		PlayerBlueprintData data = new PlayerBlueprintData;
		string path = GetFilePath(uid);
		if (FileExist(path))
		{
			JsonFileLoader<PlayerBlueprintData>.JsonLoadFile(path, data);
		}
		else
		{
			data.Steam64ID = uid;
			Save(player, data);
		}

		m_Cache.Set(uid, data);
		return data;
	}

	static void Save(PlayerBase player, PlayerBlueprintData data)
	{
		if (!player || !player.GetIdentity() || !data)
			return;

		MakeDirectory("$profile:MiningOresMod");
		MakeDirectory(BP_DIR);
		JsonFileLoader<PlayerBlueprintData>.JsonSaveFile(GetFilePath(player.GetIdentity().GetPlainId()), data);
	}

	static bool HasBlueprint(PlayerBase player, string bpID)
	{
		PlayerBlueprintData data = Load(player);
		if (!data || !data.UnlockedBlueprints)
			return false;

		return data.UnlockedBlueprints.Find(bpID) != -1;
	}

	static bool UnlockBlueprint(PlayerBase player, string bpID)
	{
		PlayerBlueprintData data = Load(player);
		if (!data)
			return false;

		if (data.UnlockedBlueprints.Find(bpID) != -1)
			return false;

		data.UnlockedBlueprints.Insert(bpID);
		Save(player, data);
		return true;
	}

	static void ClearCache(string uid)
	{
		if (m_Cache.Contains(uid))
			m_Cache.Remove(uid);
	}

	// Utility helper you can call from heli crash, crate, or AI boss scripts
	static void TryDropRandomBlueprint(vector pos, float chance = 0.25)
	{
		if (!GetGame().IsServer())
			return;

		if (Math.RandomFloat01() > chance)
			return;

		array<string> pool = {"BP_SteelGear", "BP_MunitionsAP", "BP_Adrenaline", "BP_ReinforcedGate", "BP_SkillRespec"};
		string picked = pool.GetRandomElement();
		GetGame().CreateObject(picked, pos + "0 0.2 0");
	}
}

// ---------- Blueprint Item Base ----------
class Blueprint_Base : ItemBase
{
	string GetBlueprintID()
	{
		return "bp_unknown";
	}

	string GetBlueprintTitle()
	{
		return GetDisplayName();
	}

	bool IsRespecToken()
	{
		return false;
	}
}

class BP_SteelGear : Blueprint_Base
{
	override string GetBlueprintID() { return "bp_steel_gear"; }
	override string GetBlueprintTitle() { return "Steel Gear"; }
}

class BP_MunitionsAP : Blueprint_Base
{
	override string GetBlueprintID() { return "bp_munitions_ap"; }
	override string GetBlueprintTitle() { return "Armor-Piercing Munitions"; }
}

class BP_Adrenaline : Blueprint_Base
{
	override string GetBlueprintID() { return "bp_adrenaline"; }
	override string GetBlueprintTitle() { return "Adrenaline Injector"; }
}

class BP_ReinforcedGate : Blueprint_Base
{
	override string GetBlueprintID() { return "bp_reinforced_gate"; }
	override string GetBlueprintTitle() { return "Reinforced Gates"; }
}

class BP_SkillRespec : Blueprint_Base
{
	override string GetBlueprintID() { return "bp_skill_respec"; }
	override string GetBlueprintTitle() { return "Field Respec Notes"; }
	override bool IsRespecToken() { return true; }
}

// ---------- Placeable Research Desk Kit ----------
class ResearchDesk_Kit : ItemBase
{
	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
	{
		super.OnPlacementComplete(player, position, orientation);
		if (GetGame().IsServer())
		{
			ResearchDesk_Station desk = ResearchDesk_Station.Cast(GetGame().CreateObject("ResearchDesk_Station", position));
			if (desk)
			{
				desk.SetOrientation(orientation);
				desk.SetPosition(position);
			}
			GetGame().ObjectDelete(this);
		}
	}

	override bool IsBasebuildingKit()
	{
		return true;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
}

class ResearchDesk_Station : Container_Base
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionStudyBlueprint);
		AddAction(ActionListBlueprints);
	}
}

// ---------- Action: Study Blueprint ----------
class ActionStudyBlueprintCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(4.0);
	}
}

class ActionStudyBlueprint : ActionContinuousBase
{
	void ActionStudyBlueprint()
	{
		m_CallbackClass = ActionStudyBlueprintCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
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
		if (!player || !target || !item)
			return false;

		return ResearchDesk_Station.Cast(target.GetObject()) != null && Blueprint_Base.Cast(item) != null;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		PlayerBase player = action_data.m_Player;
		if (!player || !player.GetIdentity())
			return;

		Blueprint_Base bp = Blueprint_Base.Cast(action_data.m_MainItem);
		if (!bp)
			return;

		string bpID = bp.GetBlueprintID();
		string bpTitle = bp.GetBlueprintTitle();

		if (bp.IsRespecToken())
		{
			GetGame().ObjectDelete(bp);
			Param1<string> rmsg = new Param1<string>("[Research Desk] Skill respec consumed. Wire SkillManager.ResetPerks(player) in SkillSystem.c to refund points.");
			GetGame().RPCSingleParam(player, ERPCs.RPC_USER_ACTION_MESSAGE, rmsg, true, player.GetIdentity());
			return;
		}

		if (BlueprintManager.HasBlueprint(player, bpID))
		{
			Param1<string> dup = new Param1<string>("[Research Desk] You already know: " + bpTitle);
			GetGame().RPCSingleParam(player, ERPCs.RPC_USER_ACTION_MESSAGE, dup, true, player.GetIdentity());
			return;
		}

		if (BlueprintManager.UnlockBlueprint(player, bpID))
		{
			GetGame().ObjectDelete(bp);
			Param1<string> ok = new Param1<string>("[Research Desk] Permanently unlocked blueprint: " + bpTitle + " (+100 Crafting XP)");
			GetGame().RPCSingleParam(player, ERPCs.RPC_USER_ACTION_MESSAGE, ok, true, player.GetIdentity());

			// Uncomment once SkillSystem.c is installed:
			// SkillManager.AwardXP(player, "Crafting", 100);
		}
	}
}

// ---------- Action: Check Unlocked Blueprints ----------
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
		if (!player || !player.GetIdentity())
			return;

		PlayerBlueprintData data = BlueprintManager.Load(player);
		if (!data || data.UnlockedBlueprints.Count() == 0)
		{
			Param1<string> noneMsg = new Param1<string>("[Research Desk] No blueprints unlocked yet.");
			GetGame().RPCSingleParam(player, ERPCs.RPC_USER_ACTION_MESSAGE, noneMsg, true, player.GetIdentity());
			return;
		}

		string listStr = "";
		for (int i = 0; i < data.UnlockedBlueprints.Count(); i++)
		{
			if (i > 0) listStr += ", ";
			listStr += data.UnlockedBlueprints.Get(i);
		}

		Param1<string> msg = new Param1<string>("[Research Desk] Unlocked (" + data.UnlockedBlueprints.Count().ToString() + "): " + listStr);
		GetGame().RPCSingleParam(player, ERPCs.RPC_USER_ACTION_MESSAGE, msg, true, player.GetIdentity());
	}
}

// ---------- Register Custom Actions ----------
modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(ActionStudyBlueprint);
		actions.Insert(ActionListBlueprints);
	}
}
