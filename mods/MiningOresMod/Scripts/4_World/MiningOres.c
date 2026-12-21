// Place this file in: P:\MiningOresMod\Scripts\4_World\MiningOres.c

// ======================================================================
// 1. Mineable Ore Item Classes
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
    }
};

class Ore_Iron extends Ore_Base {};
class Ore_Copper extends Ore_Base {};
class Ore_Bronze extends Ore_Base {};
class Ore_Steel extends Ore_Base {};

// ======================================================================
// 2. Mineable Rock Node Classes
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

        RegisterNetSyncVariableInt("m_RemainingYield");
        RegisterNetSyncVariableBool("m_IsDepleted");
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

    // Server-side: consumes 1 charge and spawns the ore near the rock
    bool MineOnce(PlayerBase player)
    {
        if (!GetGame().IsServer() || IsDepleted())
        {
            return false;
        }

        m_RemainingYield--;

        // Spawn ore offset slightly toward the player so it doesn't clip inside the rock
        vector rockPos = GetPosition();
        vector dir = vector.Direction(rockPos, player.GetPosition());
        dir[1] = 0;
        dir.Normalize();

        float jitterX = Math.RandomFloat(-0.35, 0.35);
        float jitterZ = Math.RandomFloat(-0.35, 0.35);
        vector spawnPos = rockPos + (dir * 1.15) + Vector(jitterX, 0, jitterZ);
        spawnPos[1] = GetGame().SurfaceY(spawnPos[0], spawnPos[2]);

        Object spawned = GetGame().CreateObjectEx(m_OreClassName, spawnPos, ECE_PLACE_ON_SURFACE);
        ItemBase oreItem = ItemBase.Cast(spawned);
        if (oreItem)
        {
            oreItem.SetQuantity(1);
        }

        if (m_RemainingYield <= 0)
        {
            m_IsDepleted = true;
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.RespawnDeposit, m_RespawnTimeMs, false);
        }

        SetSynchDirty();
        return true;
    }

    void RespawnDeposit()
    {
        if (!GetGame().IsServer())
        {
            return;
        }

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
        m_RespawnTimeMs = 600000; // 10 min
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
        m_RespawnTimeMs = 600000; // 10 min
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
        m_RespawnTimeMs = 900000; // 15 min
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
// 3. Continuous Mining Action (Pickaxe / SledgeHammer)
// ======================================================================
class ActionMineOreRockCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        // Time in seconds per mined ore nugget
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
        {
            string oreName = MiscGameplayFunctions.GetItemDisplayName(rock.GetOreClassName());
            m_Text = "Mine " + oreName + " (" + rock.GetRemainingYield().ToString() + " left)";
        }
        else
        {
            m_Text = "Mine Ore";
        }
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (player.GetBrokenLegs() == eBrokenLegs.BROKEN_LEGS)
        {
            return false;
        }

        if (!item || (!item.IsKindOf("Pickaxe") && !item.IsKindOf("SledgeHammer")))
        {
            return false;
        }

        MiningRock_Base rock = MiningRock_Base.Cast(target.GetObject());
        if (!rock || rock.IsDepleted())
        {
            return false;
        }

        return true;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        MiningRock_Base rock = MiningRock_Base.Cast(action_data.m_Target.GetObject());
        if (!rock || rock.IsDepleted())
        {
            return;
        }

        PlayerBase player = action_data.m_Player;
        ItemBase tool = action_data.m_MainItem;

        if (rock.MineOnce(player) && tool)
        {
            tool.DecreaseHealth("", "", rock.GetToolDamagePerHit());
        }
    }
};

// ======================================================================
// 4. Register Action & Attach to Vanilla Mining Tools
// ======================================================================
modded class ActionConstructor
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);
        actions.Insert(ActionMineOreRock);
    }
};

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
