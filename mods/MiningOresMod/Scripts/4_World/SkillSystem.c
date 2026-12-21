// P:\MiningOresMod\Scripts\4_World\SkillSystem.c
//
// XP, levels, skill points and perks. Server authoritative, saved per player to
// $profile:MiningOresMod\Players\<Steam64ID>.json, synced to the client with CF RPCs.
//
// AI Survivors / Expansion AI inherit from PlayerBase but have no PlayerIdentity:
// every entry point checks IsRealPlayer() so AI never creates JSON files or RPCs.

// ======================================================================
// 1. Per-player save data
// ======================================================================
class SkillPlayerData
{
    string SteamID;
    int Level;
    int XP;            // progress toward the NEXT level (resets on level-up)
    int SkillPoints;   // unspent points

    int MiningXP;
    int SmithingXP;
    int FishingXP;
    int HuntingXP;
    int BuildingXP;
    int CraftingXP;
    int GunsmithingXP;
    int AlchemyXP;
    int EngineeringXP;

    ref array<string> UnlockedPerks;

    void SkillPlayerData(string steamId = "")
    {
        SteamID = steamId;
        Level = 1;
        XP = 0;
        SkillPoints = 0;

        MiningXP = 0;
        SmithingXP = 0;
        FishingXP = 0;
        HuntingXP = 0;
        BuildingXP = 0;
        CraftingXP = 0;
        GunsmithingXP = 0;
        AlchemyXP = 0;
        EngineeringXP = 0;

        UnlockedPerks = new array<string>;
    }

    // Lifetime XP across all skills (shown in the Skill Tree UI)
    int GetTotalXP()
    {
        return MiningXP + SmithingXP + FishingXP + HuntingXP + BuildingXP + CraftingXP + GunsmithingXP + AlchemyXP + EngineeringXP;
    }
};

// ======================================================================
// 2. Skill manager
// ======================================================================
class SkillManager
{
    static const string PROFILE_ROOT   = "$profile:MiningOresMod";
    static const string PLAYERS_FOLDER = "$profile:MiningOresMod\\Players";
    static const string RPC_NAMESPACE  = "MiningOresMod";

    // Every perk the scripts actually check. Unlock requests for anything else are rejected,
    // so a modified client can't "unlock" arbitrary strings.
    static const int PERK_COST = 1;

    protected static ref map<string, ref SkillPlayerData> m_ServerCache = new map<string, ref SkillPlayerData>;
    protected static ref SkillPlayerData m_ClientData;

    static void EnsureDirectories()
    {
        if (!FileExist(PROFILE_ROOT))
            MakeDirectory(PROFILE_ROOT);
        if (!FileExist(PLAYERS_FOLDER))
            MakeDirectory(PLAYERS_FOLDER);
    }

    static string GetPlayerFilePath(string steamId)
    {
        return PLAYERS_FOLDER + "\\" + steamId + ".json";
    }

    // True only for connected human players (AI Survivors have no identity)
    static bool IsRealPlayer(PlayerBase player)
    {
        if (!player)
            return false;
        PlayerIdentity identity = player.GetIdentity();
        return identity != null && identity.GetPlainId() != "";
    }

    static int GetXPForNextLevel(int currentLevel)
    {
        return 100 * currentLevel;
    }

    static bool IsValidPerk(string perkId)
    {
        switch (perkId)
        {
            case "mining_efficiency":
            case "mining_yield":
            case "smithing_master":
            case "gunsmith_bulk":
            case "alchemy_potent":
            case "alchemy_steady":
            case "eng_efficient":
            case "eng_range":
                return true;
        }
        return false;
    }

    // ---------------- persistence ----------------
    static SkillPlayerData GetOrLoadPlayer(PlayerBase player)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player))
            return null;

        string steamId = player.GetIdentity().GetPlainId();
        if (m_ServerCache.Contains(steamId))
            return m_ServerCache.Get(steamId);

        EnsureDirectories();
        string path = GetPlayerFilePath(steamId);
        SkillPlayerData data = new SkillPlayerData(steamId);
        string err;

        if (FileExist(path))
        {
            if (!JsonFileLoader<SkillPlayerData>.LoadFile(path, data, err))
                Print("[MiningOresMod] ERROR loading " + path + ": " + err);
            if (!data.UnlockedPerks)
                data.UnlockedPerks = new array<string>;
        }
        else
        {
            JsonFileLoader<SkillPlayerData>.SaveFile(path, data, err);
        }

        m_ServerCache.Set(steamId, data);
        return data;
    }

    static void SavePlayer(PlayerBase player)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player))
            return;

        string steamId = player.GetIdentity().GetPlainId();
        if (!m_ServerCache.Contains(steamId))
            return;

        EnsureDirectories();
        string err;
        if (!JsonFileLoader<SkillPlayerData>.SaveFile(GetPlayerFilePath(steamId), m_ServerCache.Get(steamId), err))
            Print("[MiningOresMod] ERROR saving skills for " + steamId + ": " + err);
    }

    static void UnloadPlayer(PlayerBase player)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player))
            return;

        SavePlayer(player);
        m_ServerCache.Remove(player.GetIdentity().GetPlainId());
    }

    // ---------------- XP ----------------
    static void AwardXP(PlayerBase player, string skillName, int amount)
    {
        if (!GetGame().IsServer() || amount <= 0 || !IsRealPlayer(player))
            return;

        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data)
            return;

        data.XP += amount;

        switch (skillName)
        {
            case "Mining":      data.MiningXP      += amount; break;
            case "Smithing":    data.SmithingXP    += amount; break;
            case "Fishing":     data.FishingXP     += amount; break;
            case "Hunting":     data.HuntingXP     += amount; break;
            case "Building":    data.BuildingXP    += amount; break;
            case "Crafting":    data.CraftingXP    += amount; break;
            case "Gunsmithing": data.GunsmithingXP += amount; break;
            case "Alchemy":     data.AlchemyXP     += amount; break;
            case "Engineering": data.EngineeringXP += amount; break;
            default:
                Print("[MiningOresMod] WARNING: unknown skill '" + skillName + "'");
                break;
        }

        bool leveledUp = false;
        while (data.XP >= GetXPForNextLevel(data.Level))
        {
            data.XP -= GetXPForNextLevel(data.Level);
            data.Level++;
            data.SkillPoints++;
            leveledUp = true;
        }

        if (leveledUp)
        {
            SavePlayer(player);
            player.MessageAction("Level Up! You are now Level " + data.Level.ToString() + " (" + data.SkillPoints.ToString() + " skill point(s) available - press K).");
        }
        else
        {
            player.MessageAction("+" + amount.ToString() + " " + skillName + " XP");
        }

        SyncToClient(player, data);
    }

    // ---------------- perks ----------------
    static bool HasPerk(PlayerBase player, string perkId)
    {
        if (!player)
            return false;

        if (GetGame().IsServer())
        {
            SkillPlayerData data = GetOrLoadPlayer(player);
            return data != null && data.UnlockedPerks != null && data.UnlockedPerks.Find(perkId) != -1;
        }

        return m_ClientData != null && m_ClientData.UnlockedPerks != null && m_ClientData.UnlockedPerks.Find(perkId) != -1;
    }

    static bool UnlockPerk(PlayerBase player, string perkId, int cost = 1)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player) || !IsValidPerk(perkId))
            return false;

        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data || data.UnlockedPerks.Find(perkId) != -1 || data.SkillPoints < cost)
            return false;

        data.SkillPoints -= cost;
        data.UnlockedPerks.Insert(perkId);
        SavePlayer(player);
        SyncToClient(player, data);

        player.MessageAction("Unlocked perk: " + perkId);
        return true;
    }

    // Used by the Skill Tree UI (fixed cost; the client never chooses the price)
    static bool TryUnlockPerk(PlayerBase player, string perkId)
    {
        return UnlockPerk(player, perkId, PERK_COST);
    }

    // Field Respec Notes blueprint: refund every spent point and clear perks
    static bool ResetPerks(PlayerBase player)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player))
            return false;

        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data)
            return false;

        int refunded = data.UnlockedPerks.Count() * PERK_COST;
        data.SkillPoints += refunded;
        data.UnlockedPerks.Clear();
        SavePlayer(player);
        SyncToClient(player, data);

        player.MessageAction("[Skills] Respec complete: " + refunded.ToString() + " skill point(s) refunded.");
        return true;
    }

    // ---------------- read helpers (server) for the Skill Tree UI ----------------
    static int GetLevel(PlayerBase player)
    {
        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data)
            return 1;
        return data.Level;
    }

    static int GetTotalXP(PlayerBase player)
    {
        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data)
            return 0;
        return data.GetTotalXP();
    }

    static int GetSkillPoints(PlayerBase player)
    {
        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data)
            return 0;
        return data.SkillPoints;
    }

    static array<string> GetUnlockedPerks(PlayerBase player)
    {
        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data)
            return new array<string>;
        return data.UnlockedPerks;
    }

    // ---------------- client sync ----------------
    static void SyncToClient(PlayerBase player, SkillPlayerData data)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player) || !data)
            return;

        GetRPCManager().SendRPC(RPC_NAMESPACE, "SyncSkillData", new Param1<ref SkillPlayerData>(data), true, player.GetIdentity());
    }

    static void SetClientData(SkillPlayerData data)
    {
        m_ClientData = data;
    }

    static SkillPlayerData GetClientData()
    {
        return m_ClientData;
    }
};

// ======================================================================
// 3. XP hooks on vanilla activities (AwardXP ignores AI on its own)
//    Mining, smelting, smithing, gunsmithing, alchemy and engineering XP are
//    awarded inside their own actions (MiningOres.c, ForgeAndAnvil.c, ...).
// ======================================================================
modded class ActionFishingNew
{
    // Only called (server-side) when the player actually lands a catch. The old hook on
    // OnFinishProgressServer fired on every bite roll, including misses.
    override protected EntityAI TrySpawnCatch(FishingActionData action_data)
    {
        EntityAI fish = super.TrySpawnCatch(action_data);
        if (fish && action_data)
            SkillManager.AwardXP(action_data.m_Player, "Fishing", 25);
        return fish;
    }
};

modded class ActionSkinning
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data)
            SkillManager.AwardXP(action_data.m_Player, "Hunting", 30);
    }
};

modded class ActionBuildPart
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data)
            SkillManager.AwardXP(action_data.m_Player, "Building", 40);
    }
};

modded class ActionWorldCraft
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data)
            SkillManager.AwardXP(action_data.m_Player, "Crafting", 15);
    }
};
