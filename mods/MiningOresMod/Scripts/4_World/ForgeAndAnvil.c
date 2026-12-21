// Place this file in: P:\MiningOresMod\Scripts\4_World\ForgeAndAnvil.c

// ======================================================================
// 1. Refined Ingot Classes
// ======================================================================
class Ingot_Base extends ItemBase
{
    override bool IsSplitable()
    {
        return true;
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionSmithItem);
    }
};

class Ingot_Iron extends Ingot_Base {};
class Ingot_Copper extends Ingot_Base {};
class Ingot_Bronze extends Ingot_Base {};
class Ingot_Steel extends Ingot_Base {};

// Hook smelting action onto raw ores (Ore_Base is defined in MiningOres.c)
modded class Ore_Base
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionSmeltOre);
    }
};

// ======================================================================
// 2. Placeable Base-Building Kits (Deploy with Vanilla Hologram)
// ======================================================================
class Forge_Kit extends ItemBase
{
    override bool IsBasebuildingKit()
    {
        return true;
    }

    override bool IsDeployable()
    {
        return true;
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionTogglePlaceObject);
        AddAction(ActionPlaceObject);
    }

    override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
    {
        super.OnPlacementComplete(player, position, orientation);

        if (GetGame().IsServer())
        {
            Object station = GetGame().CreateObjectEx("Forge_Station", position, ECE_PLACE_ON_SURFACE);
            if (station)
            {
                station.SetOrientation(orientation);
                station.Update();
                GetGame().ObjectDelete(this);
            }
        }
    }
};

class Anvil_Kit extends ItemBase
{
    override bool IsBasebuildingKit()
    {
        return true;
    }

    override bool IsDeployable()
    {
        return true;
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionTogglePlaceObject);
        AddAction(ActionPlaceObject);
    }

    override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
    {
        super.OnPlacementComplete(player, position, orientation);

        if (GetGame().IsServer())
        {
            Object station = GetGame().CreateObjectEx("Anvil_Station", position, ECE_PLACE_ON_SURFACE);
            if (station)
            {
                station.SetOrientation(orientation);
                station.Update();
                GetGame().ObjectDelete(this);
            }
        }
    }
};

// ======================================================================
// 3. Placed Station Classes
// ======================================================================
class Forge_Station extends ItemBase
{
    override bool CanPutInCargo(EntityAI parent)
    {
        return false;
    }

    override bool CanPutIntoHands(EntityAI parent)
    {
        return false;
    }
};

class Anvil_Station extends ItemBase
{
    override bool CanPutInCargo(EntityAI parent)
    {
        return false;
    }

    override bool CanPutIntoHands(EntityAI parent)
    {
        return false;
    }
};

// ======================================================================
// 4. Smelting Action (Raw Ore in Hands -> Look at Forge_Station -> Ingot)
// ======================================================================
class ActionSmeltOreCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        // Seconds to smelt 1 ore into 1 ingot
        m_ActionData.m_ActionComponent = new CAContinuousTime(5.0);
    }
};

class ActionSmeltOre : ActionContinuousBase
{
    void ActionSmeltOre()
    {
        m_CallbackClass = ActionSmeltOreCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_MEDIUM;
        m_Text = "Smelt Ore";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    string GetResultIngot(ItemBase oreItem)
    {
        if (!oreItem) return "";
        if (oreItem.IsKindOf("Ore_Iron"))   return "Ingot_Iron";
        if (oreItem.IsKindOf("Ore_Copper")) return "Ingot_Copper";
        if (oreItem.IsKindOf("Ore_Bronze")) return "Ingot_Bronze";
        if (oreItem.IsKindOf("Ore_Steel"))  return "Ingot_Steel";
        return "";
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string ingotClass = GetResultIngot(item);
        if (ingotClass != "")
        {
            m_Text = "Smelt into " + MiscGameplayFunctions.GetItemDisplayName(ingotClass);
        }
        else
        {
            m_Text = "Smelt Ore";
        }
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!item || GetResultIngot(item) == "")
        {
            return false;
        }

        Forge_Station forge = Forge_Station.Cast(target.GetObject());
        return forge != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        ItemBase ore = action_data.m_MainItem;
        Forge_Station forge = Forge_Station.Cast(action_data.m_Target.GetObject());
        if (!ore || !forge)
        {
            return;
        }

        string ingotClass = GetResultIngot(ore);
        if (ingotClass == "")
        {
            return;
        }

        vector spawnPos = forge.GetPosition() + Vector(Math.RandomFloat(-0.4, 0.4), 0.15, Math.RandomFloat(-0.4, 0.4));
        spawnPos[1] = GetGame().SurfaceY(spawnPos[0], spawnPos[2]);

        Object spawned = GetGame().CreateObjectEx(ingotClass, spawnPos, ECE_PLACE_ON_SURFACE);
        ItemBase ingot = ItemBase.Cast(spawned);
        if (ingot)
        {
            ingot.SetQuantity(1);
        }

        // Consume 1 raw ore from the held stack
        ore.AddQuantity(-1);
        if (ore.GetQuantity() <= 0)
        {
            GetGame().ObjectDelete(ore);
        }
    }
};

// ======================================================================
// 5. Smithing Action (Ingot in Hands -> Look at Anvil_Station -> Gear)
// ======================================================================
class ActionSmithItemCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        // Seconds to forge 1 item at the anvil
        m_ActionData.m_ActionComponent = new CAContinuousTime(6.0);
    }
};

class ActionSmithItem : ActionContinuousBase
{
    void ActionSmithItem()
    {
        m_CallbackClass = ActionSmithItemCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_HIGH;
        m_Text = "Forge Item";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    // Add or change recipes right here (ClassName, RequiredIngotCount)
    bool GetRecipe(ItemBase ingotItem, out string resultClass, out int requiredQty)
    {
        resultClass = "";
        requiredQty = 1;

        if (!ingotItem) return false;

        if (ingotItem.IsKindOf("Ingot_Iron"))
        {
            resultClass = "Smith_IronPickaxe";
            requiredQty = 2;
            return true;
        }
        if (ingotItem.IsKindOf("Ingot_Copper"))
        {
            resultClass = "Smith_IronPickaxe"; // Swap for your own copper item class
            requiredQty = 2;
            return true;
        }
        if (ingotItem.IsKindOf("Ingot_Bronze"))
        {
            resultClass = "Smith_BronzeChest";
            requiredQty = 4;
            return true;
        }
        if (ingotItem.IsKindOf("Ingot_Steel"))
        {
            resultClass = "Smith_SteelVest";
            requiredQty = 4;
            return true;
        }
        return false;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        int reqQty;
        if (GetRecipe(item, resultClass, reqQty))
        {
            m_Text = "Forge " + MiscGameplayFunctions.GetItemDisplayName(resultClass) + " (" + reqQty.ToString() + "x)";
        }
        else
        {
            m_Text = "Forge Item";
        }
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        int reqQty;
        if (!GetRecipe(item, resultClass, reqQty))
        {
            return false;
        }

        if (item.GetQuantity() < reqQty)
        {
            return false;
        }

        Anvil_Station anvil = Anvil_Station.Cast(target.GetObject());
        return anvil != null;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        ItemBase ingot = action_data.m_MainItem;
        Anvil_Station anvil = Anvil_Station.Cast(action_data.m_Target.GetObject());
        if (!ingot || !anvil)
        {
            return;
        }

        string resultClass;
        int reqQty;
        if (!GetRecipe(ingot, resultClass, reqQty) || ingot.GetQuantity() < reqQty)
        {
            return;
        }

        vector spawnPos = anvil.GetPosition() + Vector(Math.RandomFloat(-0.5, 0.5), 0.15, Math.RandomFloat(-0.5, 0.5));
        spawnPos[1] = GetGame().SurfaceY(spawnPos[0], spawnPos[2]);

        GetGame().CreateObjectEx(resultClass, spawnPos, ECE_PLACE_ON_SURFACE);

        ingot.AddQuantity(-reqQty);
        if (ingot.GetQuantity() <= 0)
        {
            GetGame().ObjectDelete(ingot);
        }
    }
};

// ======================================================================
// 6. Register New Actions
// ======================================================================
modded class ActionConstructor
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);
        actions.Insert(ActionSmeltOre);
        actions.Insert(ActionSmithItem);
    }
};
