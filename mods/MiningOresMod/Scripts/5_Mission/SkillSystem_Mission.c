// P:\MiningOresMod\Scripts\5_Mission\SkillSystem_Mission.c
//
// Server side of the mission: rock spawning, skill data load/save on connect/disconnect,
// and the CF RPCs the Skill Tree UI calls. (All MissionServer hooks live in this one file.)

modded class MissionServer
{
    override void OnInit()
    {
        super.OnInit();

        SkillManager.EnsureDirectories();
        BlueprintManager.EnsureDirectories();
        // Delayed 2 minutes: map objects can ignore collision checks for about a minute after
        // startup, and saved player bases must be loaded so rocks can avoid them
        GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(this.SpawnMiningRocks, 120000, false);

        GetRPCManager().AddRPC(SkillManager.RPC_NAMESPACE, "RequestSkillTreeData", this, SingleplayerExecutionType.Server);
        GetRPCManager().AddRPC(SkillManager.RPC_NAMESPACE, "UnlockSkillPerkUI", this, SingleplayerExecutionType.Server);
    }

    void SpawnMiningRocks()
    {
        MiningSpawner.SpawnAll();
    }

    override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
    {
        super.InvokeOnConnect(player, identity);

        SkillPlayerData data = SkillManager.GetOrLoadPlayer(player);
        if (data)
            SkillManager.SyncToClient(player, data);
    }

    override void InvokeOnDisconnect(PlayerBase player)
    {
        if (SkillManager.IsRealPlayer(player))
        {
            BlueprintManager.ClearCache(player.GetIdentity().GetPlainId());
            SkillManager.UnloadPlayer(player);
        }

        super.InvokeOnDisconnect(player);
    }

    // Client opened the Skill Tree: send fresh data
    void RequestSkillTreeData(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
    {
        if (type != CallType.Server || !sender)
            return;

        PlayerBase player = PlayerBase.Cast(sender.GetPlayer());
        SkillPlayerData data = SkillManager.GetOrLoadPlayer(player);
        if (data)
            SkillManager.SyncToClient(player, data);
    }

    // Client clicked an UNLOCK button. Cost is fixed server-side and the perk ID is
    // validated against SkillManager.IsValidPerk(), so a modified client can't cheat.
    void UnlockSkillPerkUI(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
    {
        if (type != CallType.Server || !sender)
            return;

        Param1<string> params;
        if (!ctx.Read(params))
            return;

        PlayerBase player = PlayerBase.Cast(sender.GetPlayer());
        if (!player)
            return;

        if (!SkillManager.TryUnlockPerk(player, params.param1))
        {
            // Still re-sync so the UI shows the real state
            SkillPlayerData data = SkillManager.GetOrLoadPlayer(player);
            if (data)
                SkillManager.SyncToClient(player, data);
        }
    }
};
