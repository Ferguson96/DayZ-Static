// P:\MiningOresMod\Scripts\4_World\ZenBridge.c
//
// Connects Zen's Skill Perk Tree (@ZensSkillPerkTree) to this mod's 1-50 leveling:
//  - XP Zen awards for survival / crafting / hunting / gathering goes to SkillManager instead
//  - the resulting level is turned into Zen perk points: level 1 = none, level 50 = every
//    point allowed by MaxAllowedPerks (default 20, so one point about every 2.5 levels)
//
// Zen's own menu (U), perks and per-action XP amounts (ZenSkillsEXP.json) keep working.
// Zen settings that no longer do anything here: EXP_Perk_Modifier, StartingEXP, ShareExpRange.
// XP lost on death / perk reset in Zen comes back with the next XP gain, because the points
// are always worked out from the level. Set PercentOfExpLostOnDeath to 0 to avoid confusion.

class MOM_ZenBridge
{
    // Zen's skill key -> our skill name ("" = not a Zen skill we know)
    static string GetSkillName(string zenKey)
    {
        switch (zenKey)
        {
            case "survival":  return "Survival";
            case "crafting":  return "Crafting";
            case "hunting":   return "Hunting";
            case "gathering": return "Gathering";
        }
        return "";
    }

    // Our skill name -> Zen's skill key ("" = skill has no Zen perk tree)
    static string GetZenKey(string skillName)
    {
        switch (skillName)
        {
            case "Survival":  return "survival";
            case "Crafting":  return "crafting";
            case "Hunting":   return "hunting";
            case "Gathering": return "gathering";
        }
        return "";
    }

    // Server: top up the player's Zen perk points to match their level. Never takes any away.
    static void SyncPerkPoints(PlayerBase player, string skillName, SkillPlayerData data)
    {
        string zenKey = GetZenKey(skillName);
        if (zenKey == "" || !data || !SkillManager.IsRealPlayer(player) || !GetZenSkillsPlugin())
            return;

        ZenSkillsPlayerDB db = GetZenSkillsPlugin().GetSkillsDB(player.GetIdentity().GetId());
        if (!db || !db.Skills)
            return;

        ZenSkill skill = db.Skills.Get(zenKey);
        if (!skill || !skill.GetDef())
            return;

        int perPerk = skill.GetDef().EXP_Per_Perk;
        int earned = Math.Floor(skill.GetDef().MaxAllowedPerks * perPerk * data.GetSkillProgress(skillName));
        int unspent = earned - (skill.CountPerksUnlocked() * perPerk);
        if (unspent <= skill.EXP)
            return;

        skill.EXP = unspent;
        GetRPCManager().SendRPC(ZenSkillConstants.RPC, ZenSkillConstants.RPC_ClientReceive_ExpUpdate, new Param2<string, int>(zenKey, skill.EXP), true, player.GetIdentity());
    }
};

modded class PluginZenSkills
{
    override void AddEXP(notnull PlayerBase player, string skillKey, int origEXP, string actionKey = "", bool dontApplyNerf = false, bool dontApplyBoosts = false)
    {
        string skillName = MOM_ZenBridge.GetSkillName(skillKey);
        if (skillName == "")
        {
            super.AddEXP(player, skillKey, origEXP, actionKey, dontApplyNerf, dontApplyBoosts);
            return;
        }

        if (!SkillManager.IsRealPlayer(player))
            return;

        string uid = player.GetIdentity().GetId();
        ZenSkillsPlayerDB db = GetSkillsDB(uid);
        if (!db)
            return;

        // Same multipliers Zen uses: global rate, anti-farming nerf, XP perk, XP injector
        float multiplier = GetZenSkillsEXP().ExpNerfConfig.GlobalExpMultiplier;

        bool useNerf = !dontApplyNerf && actionKey != "" && GetZenSkillsEXP().ExpNerfConfig.EnableExpNerf;
        if (useNerf)
            multiplier = multiplier * Math.Clamp(GetExpNerfFactor(uid, actionKey), 0.0, 1.0);

        if (!dontApplyBoosts)
        {
            multiplier = multiplier * (1.0 + db.GetPerkRewardPercent01(skillKey, "1_1"));
            if (player.GetModifiersManager().IsModifierActive(ZenSkillsModifiers.MDF_EXPBOOST))
                multiplier = multiplier * GetZenSkillsConfig().SharedConfig.EXP_InjectorBoostMulti;
        }

        int amount = Math.Round(origEXP * multiplier);

        // Skill books give the XP written in ZenSkillsEXP.json, without our XP_RATE on top
        string lowerKey = actionKey;
        lowerKey.ToLower();
        if (lowerKey.Contains("readskillbook"))
            amount = amount / MOM_SkillConfig.XP_RATE;

        if (amount <= 0)
            return;

        if (useNerf)
            UpdateExpNerf(uid, player.GetPosition(), actionKey);

        if (GetZenSkillsAnalyticsPlugin())
            GetZenSkillsAnalyticsPlugin().OnExpAdded(skillKey, amount * MOM_SkillConfig.XP_RATE, uid, actionKey);

        SkillManager.AwardXP(player, skillName, amount);
    }
};
