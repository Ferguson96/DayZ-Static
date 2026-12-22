// P:\MiningOresMod\Scripts\4_World\MiningOres.c
//
// Ores, mineable rock nodes and the "Mine Ore" action (Pickaxe / SledgeHammer).
// Mining XP + the mining_efficiency / mining_yield perks are handled here directly
// (the old SkillSystem.c re-implemented this whole action a second time).

// ======================================================================
// 1. Ore items (Ore_Sulfur / Ore_Saltpeter live in Munitions.c)
// ======================================================================
class Ore_Base extends ItemBase
{
    override bool IsSplitable()
    {
        return true;
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionSmeltOre);   // ForgeAndAnvil.c (only valid for iron/copper/bronze/steel)
    }
};

class Ore_Iron extends Ore_Base {};
class Ore_Copper extends Ore_Base {};
class Ore_Bronze extends Ore_Base {};
class Ore_Steel extends Ore_Base {};

// ======================================================================
// 2. Mineable rock nodes (spawned by MiningSpawner.c / MunitionsSpawner.c)
// ======================================================================
class MiningRock_Base extends House
{
    protected string m_OreClassName;
    protected int m_MaxYield;
    protected int m_RemainingYield;
    protected int m_RespawnTimeMs;
    protected bool m_IsDepleted;
    protected float m_ToolDamagePerHit;

    void MiningRock_Base()
    {
        m_OreClassName = "Ore_Iron";
        m_MaxYield = 5;
        m_RemainingYield = m_MaxYield;
        m_RespawnTimeMs = 600000; // 10 minutes
        m_IsDepleted = false;
        m_ToolDamagePerHit = 12.0;

        RegisterNetSyncVariableInt("m_RemainingYield", 0, 100);
        RegisterNetSyncVariableBool("m_IsDepleted");
    }

    void ~MiningRock_Base()
    {
        if (GetGame())
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(RespawnDeposit);
    }

    string GetOreClassName()
    {
        return m_OreClassName;
    }

    bool IsDepleted()
    {
        return m_IsDepleted || m_RemainingYield <= 0;
    }

    int GetRemainingYield()
    {
        return m_RemainingYield;
    }

    float GetToolDamagePerHit()
    {
        return m_ToolDamagePerHit;
    }

    // Server-side: consumes 1 charge and spawns the ore between the rock and the player
    bool MineOnce(PlayerBase player)
    {
        if (!GetGame().IsServer() || IsDepleted() || !player)
            return false;

        m_RemainingYield--;

        vector rockPos = GetPosition();
        vector dir = vector.Direction(rockPos, player.GetPosition());
        dir[1] = 0;
        dir.Normalize();

        vector spawnPos = rockPos + (dir * 1.15) + Vector(Math.RandomFloat(-0.35, 0.35), 0, Math.RandomFloat(-0.35, 0.35));
        spawnPos[1] = GetGame().SurfaceY(spawnPos[0], spawnPos[2]);

        ItemBase oreItem = ItemBase.Cast(GetGame().CreateObjectEx(m_OreClassName, spawnPos, ECE_PLACE_ON_SURFACE));
        if (oreItem)
            oreItem.SetQuantity(1);

        if (m_RemainingYield <= 0)
        {
            m_IsDepleted = true;
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(RespawnDeposit, m_RespawnTimeMs, false);
        }

        SetSynchDirty();
        return true;
    }

    void RespawnDeposit()
    {
        if (!GetGame().IsServer())
            return;

        m_RemainingYield = m_MaxYield;
        m_IsDepleted = false;
        SetSynchDirty();
    }
};

class MiningRock_Iron extends MiningRock_Base
{
    void MiningRock_Iron()
    {
        m_OreClassName = "Ore_Iron";
        m_MaxYield = 6;
        m_RemainingYield = m_MaxYield;
        m_RespawnTimeMs = 600000;  // 10 min
        m_ToolDamagePerHit = 12.0;
    }
};

class MiningRock_Copper extends MiningRock_Base
{
    void MiningRock_Copper()
    {
        m_OreClassName = "Ore_Copper";
        m_MaxYield = 5;
        m_RemainingYield = m_MaxYield;
        m_RespawnTimeMs = 600000;  // 10 min
        m_ToolDamagePerHit = 10.0;
    }
};

class MiningRock_Bronze extends MiningRock_Base
{
    void MiningRock_Bronze()
    {
        m_OreClassName = "Ore_Bronze";
        m_MaxYield = 4;
        m_RemainingYield = m_MaxYield;
        m_RespawnTimeMs = 900000;  // 15 min
        m_ToolDamagePerHit = 14.0;
    }
};

class MiningRock_Steel extends MiningRock_Base
{
    void MiningRock_Steel()
    {
        m_OreClassName = "Ore_Steel";
        m_MaxYield = 3;
        m_RemainingYield = m_MaxYield;
        m_RespawnTimeMs = 1200000; // 20 min
        m_ToolDamagePerHit = 18.0;
    }
};

// ======================================================================
// 3. Continuous mining action (Pickaxe / SledgeHammer in hands, look at a deposit)
// ======================================================================
class ActionMineOreRockCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        // Seconds per mined ore nugget
        m_ActionData.m_ActionComponent = new CAContinuousTime(4.0);
    }
};

class ActionMineOreRock : ActionContinuousBase
{
    void ActionMineOreRock()
    {
        m_CallbackClass = ActionMineOreRockCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_MINEROCK;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_HIGH;
        m_Text = "Mine Ore";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        MiningRock_Base rock = MiningRock_Base.Cast(target.GetObject());
        if (rock)
            m_Text = "Mine " + MiscGameplayFunctions.GetItemDisplayName(rock.GetOreClassName()) + " (" + rock.GetRemainingYield().ToString() + " left)" + SkillManager.GetRequirementText(player, "Mining", rock.GetOreClassName());
        else
            m_Text = "Mine Ore";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!item || (!item.IsKindOf("Pickaxe") && !item.IsKindOf("SledgeHammer")))
            return false;

        MiningRock_Base rock = MiningRock_Base.Cast(target.GetObject());
        return rock != null && !rock.IsDepleted();
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        MiningRock_Base rock = MiningRock_Base.Cast(action_data.m_Target.GetObject());
        PlayerBase player = action_data.m_Player;
        ItemBase tool = action_data.m_MainItem;

        if (!rock || !SkillManager.RequireLevel(player, "Mining", rock.GetOreClassName()))
            return;

        if (!rock.MineOnce(player))
            return;

        // Perk: mining_efficiency -> 25% less tool wear
        float dmg = rock.GetToolDamagePerHit();
        if (SkillManager.HasPerk(player, "mining_efficiency"))
            dmg = dmg * 0.75;

        if (tool)
            tool.DecreaseHealth("", "", dmg);

        // Bonus ore nugget: grows with Mining level, perk mining_yield adds 25%
        float bonusChance = 0;
        int miningLevel = SkillManager.GetSkillLevel(player, "Mining");
        if (miningLevel >= MOM_SkillConfig.BONUS_ORE_LEVEL)
            bonusChance = MOM_SkillConfig.BONUS_ORE_BASE + (miningLevel - MOM_SkillConfig.BONUS_ORE_LEVEL) * MOM_SkillConfig.BONUS_ORE_PER_LEVEL;
        if (SkillManager.HasPerk(player, "mining_yield"))
            bonusChance += 0.25;

        if (Math.RandomFloat01() < bonusChance)
            MOM_Util.SpawnNear(player, rock.GetOreClassName(), 0.3, 1);

        SkillManager.AwardXP(player, "Mining", 20);   // x MOM_SkillConfig.XP_RATE = 100 XP
    }
};

// ======================================================================
// 4. Attach the action to the vanilla mining tools
//    (Smith_IronPickaxe inherits it from Pickaxe automatically)
// ======================================================================
modded class Pickaxe
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionMineOreRock);
    }
};

modded class SledgeHammer
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionMineOreRock);
    }
};
