// Place this file in: P:\MiningOresMod\Scripts\5_Mission\SkillSystem_Mission.c
//
// Registers CF RPCs for client/server syncing and loads/saves player
// progression JSON on connect/disconnect (skipping AI Survivors).

modded class MissionServer
{
    override void OnInit()
    {
        super.OnInit();
        SkillManager.EnsureDirectories();
        GetRPCManager().AddRPC(SkillManager.RPC_NAMESPACE, "RequestUnlockPerk", this, SingleplayerExecutionType.Server);
    }

    override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
    {
        super.InvokeOnConnect(player, identity);
        if (player && identity)
        {
            SkillPlayerData data = SkillManager.GetOrLoadPlayer(player);
            if (data)
            {
                SkillManager.SyncToClient(player, data);
            }
        }
    }

    override void InvokeOnDisconnect(PlayerBase player)
    {
        if (SkillManager.IsRealPlayer(player))
        {
            SkillManager.UnloadPlayer(player);
        }
        super.InvokeOnDisconnect(player);
    }

    // Server RPC handler: client asks to spend skill points on a perk
    void RequestUnlockPerk(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
    {
        if (type != CallType.Server || !sender) return;

        Param2<string, int> params;
        if (!ctx.Read(params)) return;

        string perkId = params.param1;
        int cost = params.param2;
        if (cost < 1) cost = 1;

        PlayerBase player = PlayerBase.Cast(sender.GetPlayer());
        if (player)
        {
            SkillManager.UnlockPerk(player, perkId, cost);
        }
    }
};

modded class MissionGameplay
{
    override void OnInit()
    {
        super.OnInit();
        GetRPCManager().AddRPC(SkillManager.RPC_NAMESPACE, "SyncSkillData", this, SingleplayerExecutionType.Client);
    }

    // Client RPC receiver: caches latest Level, XP, SkillPoints, and UnlockedPerks
    void SyncSkillData(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
    {
        if (type != CallType.Client) return;

        Param1<ref SkillPlayerData> params;
        if (!ctx.Read(params)) return;

        SkillManager.SetClientData(params.param1);
    }
};
