// Place at: P:\MiningOresMod\Scripts\5_Mission\SkillTree_Mission.c
// Hooks the K key on the client to toggle SkillTreeMenu and registers CF RPCs
// for syncing/unlocking perks on the server.

modded class MissionGameplay
{
	protected ref SkillTreeMenu m_SkillTreeMenu;

	override void OnInit()
	{
		super.OnInit();
		GetRPCManager().AddRPC("MiningOresMod", "SyncSkillTreeData", this, SingeplayerExecutionType.Client);
	}

	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);

		if (GetGame().GetInput().GetActionDown(UAUIBack, false) && m_SkillTreeMenu && m_SkillTreeMenu.IsVisible())
		{
			m_SkillTreeMenu.Close();
			return;
		}

		// Toggle Skill Tree with the K key when no other menu is open
		if (GetGame().GetUIManager().GetMenu() == null && KeyState(KeyCode.KC_K) == 1)
		{
			if (!m_SkillTreeMenu)
				m_SkillTreeMenu = new SkillTreeMenu;

			GetGame().GetUIManager().ShowScriptedMenu(m_SkillTreeMenu, null);
		}
	}

	void SyncSkillTreeData(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
	{
		if (type != CallType.Client)
			return;

		Param4<int, int, int, ref array<string>> data;
		if (!ctx.Read(data))
			return;

		SkillTreeSnapshot snap = new SkillTreeSnapshot;
		snap.Level = data.param1;
		snap.TotalXP = data.param2;
		snap.SkillPoints = data.param3;
		snap.UnlockedPerks = data.param4;

		if (m_SkillTreeMenu)
			m_SkillTreeMenu.ApplySnapshot(snap);
	}
}

modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		GetRPCManager().AddRPC("MiningOresMod", "RequestSkillTreeData", this, SingeplayerExecutionType.Server);
		GetRPCManager().AddRPC("MiningOresMod", "UnlockSkillPerkUI", this, SingeplayerExecutionType.Server);
	}

	void RequestSkillTreeData(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
	{
		if (type != CallType.Server || !sender)
			return;

		PlayerBase player = PlayerBase.Cast(GetPlayerByIdentity(sender));
		if (!player)
			return;

		SendSkillTreeSnapshot(player, sender);
	}

	void UnlockSkillPerkUI(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
	{
		if (type != CallType.Server || !sender)
			return;

		Param1<string> params;
		if (!ctx.Read(params))
			return;

		PlayerBase player = PlayerBase.Cast(GetPlayerByIdentity(sender));
		if (!player)
			return;

		// Connects directly to your SkillManager in SkillSystem.c
		// Replace the line below with your exact method name if different:
		SkillManager.TryUnlockPerk(player, params.param1);

		SendSkillTreeSnapshot(player, sender);
	}

	protected void SendSkillTreeSnapshot(PlayerBase player, PlayerIdentity identity)
	{
		// Pulls directly from SkillManager in SkillSystem.c
		// Adjust field names here if you renamed them in your SkillSystem.c
		int lvl = SkillManager.GetLevel(player);
		int xp = SkillManager.GetTotalXP(player);
		int pts = SkillManager.GetSkillPoints(player);
		ref array<string> perks = SkillManager.GetUnlockedPerks(player);

		GetRPCManager().SendRPC("MiningOresMod", "SyncSkillTreeData", new Param4<int, int, int, ref array<string>>(lvl, xp, pts, perks), true, identity);
	}

	protected PlayerBase GetPlayerByIdentity(PlayerIdentity identity)
	{
		array<Man> players = new array<Man>;
		GetGame().GetPlayers(players);
		for (int i = 0; i < players.Count(); i++)
		{
			PlayerBase pb = PlayerBase.Cast(players.Get(i));
			if (pb && pb.GetIdentity() && pb.GetIdentity().GetPlainId() == identity.GetPlainId())
				return pb;
		}
		return null;
	}
}
