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
    int SkillPoints;   // unspent perk points

    // Total XP per skill. Levels are always worked out from these, never saved.
    int MiningXP;
    int SmithingXP;
    int FishingXP;
    int HuntingXP;
    int BuildingXP;
    int CraftingXP;
    int GunsmithingXP;
    int AlchemyXP;
    int EngineeringXP;
    int SurvivalXP;
    int GatheringXP;

    ref array<string> UnlockedPerks;

    void SkillPlayerData(string steamId = "")
    {
        SteamID = steamId;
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
        SurvivalXP = 0;
        GatheringXP = 0;

        UnlockedPerks = new array<string>;
    }

    static void GetSkillNames(notnull array<string> names)
    {
        names.Insert("Mining");
        names.Insert("Smithing");
        names.Insert("Fishing");
        names.Insert("Hunting");
        names.Insert("Building");
        names.Insert("Crafting");
        names.Insert("Gunsmithing");
        names.Insert("Alchemy");
        names.Insert("Engineering");
        names.Insert("Survival");
        names.Insert("Gathering");
    }

    // -1 = unknown skill
    int GetSkillXP(string skillName)
    {
        switch (skillName)
        {
            case "Mining":      return MiningXP;
            case "Smithing":    return SmithingXP;
            case "Fishing":     return FishingXP;
            case "Hunting":     return HuntingXP;
            case "Building":    return BuildingXP;
            case "Crafting":    return CraftingXP;
            case "Gunsmithing": return GunsmithingXP;
            case "Alchemy":     return AlchemyXP;
            case "Engineering": return EngineeringXP;
            case "Survival":    return SurvivalXP;
            case "Gathering":   return GatheringXP;
        }
        return -1;
    }

    void AddSkillXP(string skillName, int amount)
    {
        switch (skillName)
        {
            case "Mining":      MiningXP      += amount; break;
            case "Smithing":    SmithingXP    += amount; break;
            case "Fishing":     FishingXP     += amount; break;
            case "Hunting":     HuntingXP     += amount; break;
            case "Building":    BuildingXP    += amount; break;
            case "Crafting":    CraftingXP    += amount; break;
            case "Gunsmithing": GunsmithingXP += amount; break;
            case "Alchemy":     AlchemyXP     += amount; break;
            case "Engineering": EngineeringXP += amount; break;
            case "Survival":    SurvivalXP    += amount; break;
            case "Gathering":   GatheringXP   += amount; break;
        }
    }

    int GetSkillLevel(string skillName)
    {
        return SkillManager.GetLevelForXP(GetSkillXP(skillName));
    }

    // 0 at level 1, 1 at the level cap, including progress inside the current level
    float GetSkillProgress(string skillName)
    {
        int level = GetSkillLevel(skillName);
        if (level >= MOM_SkillConfig.MAX_LEVEL)
            return 1.0;

        float levelStart = SkillManager.GetXPForLevel(level);
        float levelEnd = SkillManager.GetXPForLevel(level + 1);
        float within = (GetSkillXP(skillName) - levelStart) / (levelEnd - levelStart);
        return (level - 1 + within) / (MOM_SkillConfig.MAX_LEVEL - 1);
    }

    // Sum of every skill's level (like RuneScape's total level)
    int GetTotalLevel()
    {
        array<string> names = new array<string>;
        GetSkillNames(names);

        int total = 0;
        foreach (string skillName : names)
            total += GetSkillLevel(skillName);
        return total;
    }

    // Lifetime XP across all skills
    int GetTotalXP()
    {
        return MiningXP + SmithingXP + FishingXP + HuntingXP + BuildingXP + CraftingXP + GunsmithingXP + AlchemyXP + EngineeringXP + SurvivalXP + GatheringXP;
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
    protected static ref array<int> m_XPTable;   // index = level, value = total XP needed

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

    // ---------------- levels (RuneScape curve) ----------------
    // Total XP needed to be `level`
    static int GetXPForLevel(int level)
    {
        if (!m_XPTable)
        {
            m_XPTable = new array<int>;
            m_XPTable.Insert(0);   // level 0 (unused)
            m_XPTable.Insert(0);   // level 1

            int points = 0;
            for (int i = 1; i < MOM_SkillConfig.MAX_LEVEL; i++)
            {
                float exponent = i / 7.0;
                int step = Math.Floor(i + 300.0 * Math.Pow(2.0, exponent));
                points += step;
                int required = points / 4;
                m_XPTable.Insert(required);
            }
        }

        if (level < 1)
            level = 1;
        if (level > MOM_SkillConfig.MAX_LEVEL)
            level = MOM_SkillConfig.MAX_LEVEL;
        return m_XPTable.Get(level);
    }

    static int GetLevelForXP(int xp)
    {
        int level = 1;
        while (level < MOM_SkillConfig.MAX_LEVEL && xp >= GetXPForLevel(level + 1))
            level++;
        return level;
    }

    // Works on both sides: the server reads the save, the client its last synced copy
    static int GetSkillLevel(PlayerBase player, string skillName)
    {
        SkillPlayerData data;
        if (GetGame().IsServer())
            data = GetOrLoadPlayer(player);
        else
            data = m_ClientData;

        if (!data)
            return 1;
        return data.GetSkillLevel(skillName);
    }

    static bool MeetsLevel(PlayerBase player, string skillName, string className)
    {
        return GetSkillLevel(player, skillName) >= MOM_SkillConfig.GetRequiredLevel(className);
    }

    // Server: same check, but tells the player why they were refused
    static bool RequireLevel(PlayerBase player, string skillName, string className)
    {
        if (MeetsLevel(player, skillName, className))
            return true;

        MOM_Util.Notify(player, "You need " + skillName + " level " + MOM_SkillConfig.GetRequiredLevel(className).ToString() + " to do that.");
        return false;
    }

    // Action prompt suffix, e.g. " [needs Mining 15]" ("" when the level is high enough)
    static string GetRequirementText(PlayerBase player, string skillName, string className)
    {
        if (MeetsLevel(player, skillName, className))
            return "";
        return " [needs " + skillName + " " + MOM_SkillConfig.GetRequiredLevel(className).ToString() + "]";
    }

    // Names of everything unlocked between two levels, comma separated
    protected static string GetUnlockText(string skillName, int oldLevel, int newLevel)
    {
        array<string> classNames = new array<string>;
        MOM_SkillConfig.GetUnlockables(skillName, classNames);

        string text = "";
        foreach (string className : classNames)
        {
            int required = MOM_SkillConfig.GetRequiredLevel(className);
            if (required <= oldLevel || required > newLevel)
                continue;

            if (text != "")
                text += ", ";
            text += MiscGameplayFunctions.GetItemDisplayName(className);
        }
        return text;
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

        if (data.GetSkillXP(skillName) < 0)
        {
            Print("[MiningOresMod] WARNING: unknown skill '" + skillName + "'");
            return;
        }

        int gained = amount * MOM_SkillConfig.XP_RATE;
        int oldLevel = data.GetSkillLevel(skillName);
        data.AddSkillXP(skillName, gained);
        int newLevel = data.GetSkillLevel(skillName);

        string msg = "+" + gained.ToString() + " " + skillName + " XP";
        if (newLevel < MOM_SkillConfig.MAX_LEVEL)
        {
            int nextLevel = newLevel + 1;
            int remaining = GetXPForLevel(nextLevel) - data.GetSkillXP(skillName);
            msg += " (" + remaining.ToString() + " to level " + nextLevel.ToString() + ")";
        }
        player.MessageAction(msg);

        if (newLevel > oldLevel)
        {
            player.MessageAction("Congratulations! Your " + skillName + " level is now " + newLevel.ToString() + ".");

            string unlocked = GetUnlockText(skillName, oldLevel, newLevel);
            if (unlocked != "")
                player.MessageAction("Unlocked: " + unlocked);

            int newPoints = (newLevel / MOM_SkillConfig.LEVELS_PER_PERK_POINT) - (oldLevel / MOM_SkillConfig.LEVELS_PER_PERK_POINT);
            if (newPoints > 0 && MOM_ZenBridge.GetZenKey(skillName) == "")   // Zen skills earn Zen perk points instead
            {
                data.SkillPoints += newPoints;
                player.MessageAction("Perk point earned! " + data.SkillPoints.ToString() + " available - press K.");
            }

            SavePlayer(player);
        }

        MOM_ZenBridge.SyncPerkPoints(player, skillName, data);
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
//    Survival, Crafting, Hunting and Gathering XP comes from Zen's mod (ZenBridge.c).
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

modded class ActionBuildPart
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data)
            SkillManager.AwardXP(action_data.m_Player, "Building", 40);
    }
};
