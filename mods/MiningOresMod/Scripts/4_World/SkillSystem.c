// Place this file in: P:\MiningOresMod\Scripts\4_World\SkillSystem.c
//
// Requires: CF (Community Framework) -> "JM_CF_Scripts" in config.cpp requiredAddons[]
// Safe for DayZ Expansion AI & AI Survivors (3841359763):
//   Every XP, save, load, and RPC call checks player.GetIdentity() != null so
//   AI bodies (which inherit from PlayerBase) never trigger JSON saves or RPCs.

// ======================================================================
// 1. Per-Player Serializable Data (saved to $profile:MiningOresMod\Players\)
// ======================================================================
class SkillPlayerData
{
    string SteamID;
    int Level;
    int XP;
    int SkillPoints;

    int MiningXP;
    int SmithingXP;
    int FishingXP;
    int HuntingXP;
    int BuildingXP;
    int CraftingXP;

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

        UnlockedPerks = new array<string>;
    }
};

// ======================================================================
// 2. Central Skill & XP Manager (Server Authoritative + Client Cache)
// ======================================================================
class SkillManager
{
    static const string PROFILE_ROOT    = "$profile:MiningOresMod";
    static const string PLAYERS_FOLDER  = "$profile:MiningOresMod\\Players";
    static const string RPC_NAMESPACE   = "MiningOresMod";

    // Server-side in-memory cache keyed by Steam64 ID
    protected static ref map<string, ref SkillPlayerData> m_ServerCache = new map<string, ref SkillPlayerData>;

    // Client-side cache (populated via CF RPC)
    protected static ref SkillPlayerData m_ClientData;

    static void EnsureDirectories()
    {
        if (!FileExist(PROFILE_ROOT))
        {
            MakeDirectory(PROFILE_ROOT);
        }
        if (!FileExist(PLAYERS_FOLDER))
        {
            MakeDirectory(PLAYERS_FOLDER);
        }
    }

    static string GetPlayerFilePath(string steamId)
    {
        return PLAYERS_FOLDER + "\\" + steamId + ".json";
    }

    // Helper: returns true only for real connected human players (skips AI Survivors)
    static bool IsRealPlayer(PlayerBase player)
    {
        if (!player) return false;
        PlayerIdentity identity = player.GetIdentity();
        if (!identity) return false;
        if (identity.GetPlainId() == "") return false;
        return true;
    }

    static int GetXPForNextLevel(int currentLevel)
    {
        return 100 * currentLevel;
    }

    static SkillPlayerData GetOrLoadPlayer(PlayerBase player)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player))
        {
            return null;
        }

        string steamId = player.GetIdentity().GetPlainId();
        if (m_ServerCache.Contains(steamId))
        {
            return m_ServerCache.Get(steamId);
        }

        EnsureDirectories();
        string path = GetPlayerFilePath(steamId);
        ref SkillPlayerData data = new SkillPlayerData(steamId);

        if (FileExist(path))
        {
            JsonFileLoader<SkillPlayerData>.JsonLoadFile(path, data);
        }
        else
        {
            JsonFileLoader<SkillPlayerData>.JsonSaveFile(path, data);
        }

        m_ServerCache.Set(steamId, data);
        return data;
    }

    static void SavePlayer(PlayerBase player)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player))
        {
            return;
        }

        string steamId = player.GetIdentity().GetPlainId();
        if (!m_ServerCache.Contains(steamId))
        {
            return;
        }

        EnsureDirectories();
        SkillPlayerData data = m_ServerCache.Get(steamId);
        JsonFileLoader<SkillPlayerData>.JsonSaveFile(GetPlayerFilePath(steamId), data);
    }

    static void UnloadPlayer(PlayerBase player)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player))
        {
            return;
        }

        SavePlayer(player);
        m_ServerCache.Remove(player.GetIdentity().GetPlainId());
    }

    static void AwardXP(PlayerBase player, string skillName, int amount)
    {
        if (!GetGame().IsServer() || amount <= 0 || !IsRealPlayer(player))
        {
            return;
        }

        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data) return;

        data.XP += amount;

        switch (skillName)
        {
            case "Mining":   data.MiningXP   += amount; break;
            case "Smithing": data.SmithingXP += amount; break;
            case "Fishing":  data.FishingXP  += amount; break;
            case "Hunting":  data.HuntingXP  += amount; break;
            case "Building": data.BuildingXP += amount; break;
            case "Crafting": data.CraftingXP += amount; break;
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
            player.MessageAction("Level Up! You are now Level " + data.Level.ToString() + " (" + data.SkillPoints.ToString() + " skill point(s) available).");
        }
        else
        {
            player.MessageAction("+" + amount.ToString() + " " + skillName + " XP");
        }

        SyncToClient(player, data);
    }

    static bool HasPerk(PlayerBase player, string perkId)
    {
        if (!player) return false;

        if (GetGame().IsServer())
        {
            SkillPlayerData data = GetOrLoadPlayer(player);
            if (!data || !data.UnlockedPerks) return false;
            return data.UnlockedPerks.Find(perkId) != -1;
        }

        if (!m_ClientData || !m_ClientData.UnlockedPerks) return false;
        return m_ClientData.UnlockedPerks.Find(perkId) != -1;
    }

    static bool UnlockPerk(PlayerBase player, string perkId, int cost = 1)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player))
        {
            return false;
        }

        SkillPlayerData data = GetOrLoadPlayer(player);
        if (!data) return false;

        if (data.UnlockedPerks.Find(perkId) != -1)
        {
            return false; // Already unlocked
        }

        if (data.SkillPoints < cost)
        {
            return false; // Not enough points
        }

        data.SkillPoints -= cost;
        data.UnlockedPerks.Insert(perkId);
        SavePlayer(player);
        SyncToClient(player, data);

        player.MessageAction("Unlocked perk: " + perkId);
        return true;
    }

    static void SyncToClient(PlayerBase player, SkillPlayerData data)
    {
        if (!GetGame().IsServer() || !IsRealPlayer(player) || !data)
        {
            return;
        }

        GetRPCManager().SendRPC(
            RPC_NAMESPACE,
            "SyncSkillData",
            new Param1<ref SkillPlayerData>(data),
            true,
            player.GetIdentity()
        );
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
// 3. Vanilla Activity XP Hooks (all guarded against AI Survivors)
// ======================================================================
modded class ActionFishingNew
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data && action_data.m_Player)
        {
            SkillManager.AwardXP(action_data.m_Player, "Fishing", 25);
        }
    }
};

modded class ActionSkinning
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data && action_data.m_Player)
        {
            SkillManager.AwardXP(action_data.m_Player, "Hunting", 30);
        }
    }
};

modded class ActionBuildPart
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data && action_data.m_Player)
        {
            SkillManager.AwardXP(action_data.m_Player, "Building", 40);
        }
    }
};

modded class ActionWorldCraft
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data && action_data.m_Player)
        {
            SkillManager.AwardXP(action_data.m_Player, "Crafting", 15);
        }
    }
};

// ======================================================================
// 4. Mining & Smithing XP + Perk Integration Hooks
//    (Overrides the actions from MiningOres.c and ForgeAndAnvil.c)
// ======================================================================
modded class ActionMineOreRock
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        MiningRock_Base rock = MiningRock_Base.Cast(action_data.m_Target.GetObject());
        if (!rock || rock.IsDepleted())
        {
            return;
        }

        PlayerBase player = action_data.m_Player;
        ItemBase tool = action_data.m_MainItem;

        if (rock.MineOnce(player))
        {
            // Perk: mining_efficiency -> 25% less tool durability loss
            float dmg = rock.GetToolDamagePerHit();
            if (SkillManager.HasPerk(player, "mining_efficiency"))
            {
                dmg = dmg * 0.75;
            }
            if (tool)
            {
                tool.DecreaseHealth("", "", dmg);
            }

            // Perk: mining_yield -> 25% chance for a bonus ore nugget
            if (SkillManager.HasPerk(player, "mining_yield") && Math.RandomFloat01() < 0.25)
            {
                vector bonusPos = player.GetPosition() + Vector(Math.RandomFloat(-0.3, 0.3), 0.1, Math.RandomFloat(-0.3, 0.3));
                bonusPos[1] = GetGame().SurfaceY(bonusPos[0], bonusPos[2]);
                Object bonusObj = GetGame().CreateObjectEx(rock.GetOreClassName(), bonusPos, ECE_PLACE_ON_SURFACE);
                ItemBase bonusOre = ItemBase.Cast(bonusObj);
                if (bonusOre) bonusOre.SetQuantity(1);
            }

            SkillManager.AwardXP(player, "Mining", 20);
        }
    }
};

modded class ActionSmeltOre
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        super.OnFinishProgressServer(action_data);
        if (action_data && action_data.m_Player)
        {
            SkillManager.AwardXP(action_data.m_Player, "Smithing", 15);
        }
    }
};

modded class ActionSmithItem
{
    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase ingot = action_data.m_MainItem;
        string ingotClass = "";
        if (ingot) ingotClass = ingot.GetType();

        super.OnFinishProgressServer(action_data);

        if (player)
        {
            // Perk: smithing_master -> 25% chance to refund 1 ingot on forge
            if (ingotClass != "" && SkillManager.HasPerk(player, "smithing_master") && Math.RandomFloat01() < 0.25)
            {
                vector refundPos = player.GetPosition() + Vector(Math.RandomFloat(-0.3, 0.3), 0.1, Math.RandomFloat(-0.3, 0.3));
                refundPos[1] = GetGame().SurfaceY(refundPos[0], refundPos[2]);
                Object refObj = GetGame().CreateObjectEx(ingotClass, refundPos, ECE_PLACE_ON_SURFACE);
                ItemBase refIngot = ItemBase.Cast(refObj);
                if (refIngot) refIngot.SetQuantity(1);
            }

            SkillManager.AwardXP(player, "Smithing", 35);
        }
    }
};
