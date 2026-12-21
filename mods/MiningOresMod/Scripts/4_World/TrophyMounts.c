// Place at: P:\MiningOresMod\Scripts\4_World\TrophyMounts.c
// Implements placeable Trophy_Stand_Kit -> Trophy_Stand_Station,
// mounting action for Trophy_* items, and optional AI Survivor dogtag drops.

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
}

class Trophy_StagAntlers : Trophy_Item_Base
{
	override int GetTrophyXP() { return 60; }
	override string GetTrophyLabel() { return "Stag Antlers"; }
}

class Trophy_BearClaw : Trophy_Item_Base
{
	override int GetTrophyXP() { return 100; }
	override string GetTrophyLabel() { return "Bear Claw"; }
}

class Trophy_WolfFang : Trophy_Item_Base
{
	override int GetTrophyXP() { return 55; }
	override string GetTrophyLabel() { return "Alpha Wolf Fang"; }
}

class Trophy_BoarTusk : Trophy_Item_Base
{
	override int GetTrophyXP() { return 45; }
	override string GetTrophyLabel() { return "Boar Tusk"; }
}

class Trophy_ClanDogtag : Trophy_Item_Base
{
	override int GetTrophyXP() { return 75; }
	override string GetTrophyLabel() { return "AI Clan Dogtag"; }
}

// ---------- Placeable Kit ----------
class Trophy_Stand_Kit : ItemBase
{
	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
	{
		super.OnPlacementComplete(player, position, orientation);
		if (GetGame().IsServer())
		{
			Trophy_Stand_Station stand = Trophy_Stand_Station.Cast(GetGame().CreateObject("Trophy_Stand_Station", position));
			if (stand)
			{
				stand.SetOrientation(orientation);
				stand.SetPosition(position);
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

// ---------- Display Stand ----------
class Trophy_Stand_Station : Container_Base
{
	protected int m_MountedCount;
	protected ref array&lt;string&gt; m_MountedTypes;

	void Trophy_Stand_Station()
	{
		m_MountedCount = 0;
		m_MountedTypes = new array<string>;
		RegisterNetSyncVariableInt("m_MountedCount");
	}

	int GetMountedCount()
	{
		return m_MountedCount;
	}

	void AddMountedTrophy(string className)
	{
		if (!m_MountedTypes)
			m_MountedTypes = new array<string>;

		m_MountedTypes.Insert(className);
		m_MountedCount = m_MountedTypes.Count();
		SetSynchDirty();
	}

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
		AddAction(ActionMountTrophy);
		AddAction(ActionInspectTrophyStand);
	}
}

// ---------- Action: Mount Trophy ----------
class ActionMountTrophyCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(2.5);
	}
}

class ActionMountTrophy : ActionContinuousBase
{
	void ActionMountTrophy()
	{
		m_CallbackClass = ActionMountTrophyCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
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
		if (!player || !target || !item)
			return false;

		Trophy_Stand_Station stand = Trophy_Stand_Station.Cast(target.GetObject());
		Trophy_Item_Base trophy = Trophy_Item_Base.Cast(item);
		if (!stand || !trophy)
			return false;

		return true;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		PlayerBase player = action_data.m_Player;
		// Guard against AI Survivors (they inherit from PlayerBase without a real player identity)
		if (!player || !player.GetIdentity())
			return;

		Trophy_Stand_Station stand = Trophy_Stand_Station.Cast(action_data.m_Target.GetObject());
		Trophy_Item_Base trophy = Trophy_Item_Base.Cast(action_data.m_MainItem);
		if (!stand || !trophy)
			return;

		string label = trophy.GetTrophyLabel();
		string tType = trophy.GetType();
		int xp = trophy.GetTrophyXP();

		// Store mounted count on stand and place trophy inside stand cargo if space exists
		stand.AddMountedTrophy(tType);
		if (!stand.GetInventory().AddEntityToInventory(trophy))
		{
			GetGame().ObjectDelete(trophy);
		}

		// Notify player
		Param1<string> msg = new Param1<string>("[Trophy] Mounted " + label + " (Total: " + stand.GetMountedCount().ToString() + ") +" + xp.ToString() + " Hunting XP");
		GetGame().RPCSingleParam(player, ERPCs.RPC_USER_ACTION_MESSAGE, msg, true, player.GetIdentity());

		// Award XP if SkillSystem.c is installed
		// Uncomment once SkillSystem.c is in 4_World:
		// SkillManager.AwardXP(player, "Hunting", xp);
	}
}

// ---------- Action: Check Mounted Trophy Count ----------
class ActionInspectTrophyStand : ActionInteractBase
{
	void ActionInspectTrophyStand()
	{
		m_Text = "Inspect Trophy Stand";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target)
			return false;
		return Trophy_Stand_Station.Cast(target.GetObject()) != null;
	}

	override void OnExecuteServer(ActionData action_data)
	{
		PlayerBase player = action_data.m_Player;
		if (!player || !player.GetIdentity())
			return;

		Trophy_Stand_Station stand = Trophy_Stand_Station.Cast(action_data.m_Target.GetObject());
		if (!stand)
			return;

		Param1<string> msg = new Param1<string>("[Trophy Stand] Mounted trophies: " + stand.GetMountedCount().ToString());
		GetGame().RPCSingleParam(player, ERPCs.RPC_USER_ACTION_MESSAGE, msg, true, player.GetIdentity());
	}
}

// ---------- Optional: Drop Dogtag on AI Survivor Kill ----------
modded class PlayerBase
{
	override void EEKilled(Object killer)
	{
		super.EEKilled(killer);

		if (GetGame().IsServer() && !GetIdentity())
		{
			// Bodies without a Steam64 PlayerIdentity are Expansion AI / AI Survivors
			if (Math.RandomFloat01() <= 0.65)
			{
				GetGame().CreateObject("Trophy_ClanDogtag", GetPosition() + "0 0.2 0");
			}
		}
	}
}

// ---------- Register Custom Actions ----------
modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(ActionMountTrophy);
		actions.Insert(ActionInspectTrophyStand);
	}
}
