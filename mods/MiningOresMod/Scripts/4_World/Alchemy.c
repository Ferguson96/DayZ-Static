// Place this file in: P:\MiningOresMod\Scripts\4_World\Alchemy.c
//
// System 2 of 3: Medicine & Field Alchemy
// Uses vanilla loot ingredients (PlantMaterial, CharcoalTablets, Rag,
// DisinfectantAlcohol/Spray, Lard) so no extra map spawner is required.
// AI Survivors safe: SkillManager.AwardXP already guards against AI identities.

// ======================================================================
// 1. Placeable Apothecary Table (Kit -> Station)
// ======================================================================
class Apothecary_Kit extends ItemBase
{
    override bool IsBasebuildingKit() { return true; }
    override bool IsDeployable() { return true; }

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
            Object station = GetGame().CreateObjectEx("Apothecary_Station", position, ECE_PLACE_ON_SURFACE);
            if (station)
            {
                station.SetOrientation(orientation);
                station.Update();
                GetGame().ObjectDelete(this);
            }
        }
    }
};

class Apothecary_Station extends ItemBase
{
    override bool CanPutInCargo(EntityAI parent) { return false; }
    override bool CanPutIntoHands(EntityAI parent) { return false; }
};

// ======================================================================
// 2. Brewed Field Medicine Item Classes (with alchemy_potent bonus)
// ======================================================================
class FieldTonic_Stamina extends VitaminBottle
{
    override void OnConsume(float amount, PlayerBase consumer)
    {
        super.OnConsume(amount, consumer);

        if (!GetGame().IsServer() || !consumer) return;

        float mult = 1.0;
        if (SkillManager.HasPerk(consumer, "alchemy_potent"))
        {
            mult = 1.5;
        }

        consumer.GetStatEnergy().Add(150.0 * mult);
        consumer.GetStatWater().Add(150.0 * mult);
        consumer.GetStaminaHandler().SetStamina(consumer.GetStaminaHandler().GetStaminaMax());
        SkillManager.AwardXP(consumer, "Alchemy", 5);
    }
};

class Salve_Infection extends BandageDressing
{
    override void OnApply(PlayerBase player)
    {
        super.OnApply(player);

        if (!GetGame().IsServer() || !player) return;

        float healBonus = 8.0;
        if (SkillManager.HasPerk(player, "alchemy_potent"))
        {
            healBonus = 15.0;
        }

        player.AddHealth("", "Health", healBonus);
        player.RemoveAgent(eAgents.WOUND_AGENT);
        SkillManager.AwardXP(player, "Alchemy", 8);
    }
};

class Injector_Adrenaline extends Epinephrine
{
    override void OnApply(PlayerBase player)
    {
        super.OnApply(player);

        if (!GetGame().IsServer() || !player) return;

        float healthBonus = 12.0;
        float shockBonus = 40.0;
        if (SkillManager.HasPerk(player, "alchemy_potent"))
        {
            healthBonus = 22.0;
            shockBonus = 75.0;
        }

        player.AddHealth("", "Health", healthBonus);
        player.AddHealth("", "Shock", shockBonus);
        player.GetStaminaHandler().SetStamina(player.GetStaminaHandler().GetStaminaMax());
        SkillManager.AwardXP(player, "Alchemy", 10);
    }
};

// Attach brew action to vanilla base ingredients
modded class PlantMaterial
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionBrewAlchemy);
    }
};

modded class Rag
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionBrewAlchemy);
    }
};

modded class Lard
{
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionBrewAlchemy);
    }
};

// ======================================================================
// 3. Helper: Inventory Lookup & Safe Consume
// ======================================================================
class AlchemyHelper
{
    static ItemBase FindItem(PlayerBase player, string className)
    {
        if (!player) return null;

        array<EntityAI> items = new array<EntityAI>;
        player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);

        foreach (EntityAI ent : items)
        {
            if (ent && ent.IsKindOf(className))
            {
                ItemBase ib = ItemBase.Cast(ent);
                if (ib && !ib.IsRuined() && ib.GetQuantity() > 0)
                {
                    return ib;
                }
            }
        }
        return null;
    }

    static ItemBase FindDisinfectant(PlayerBase player)
    {
        ItemBase d = FindItem(player, "DisinfectantAlcohol");
        if (d) return d;
        return FindItem(player, "DisinfectantSpray");
    }

    static void ConsumeOne(ItemBase item)
    {
        if (!item) return;
        item.AddQuantity(-1);
        if (item.GetQuantity() <= 0)
        {
            GetGame().ObjectDelete(item);
        }
    }
};

// ======================================================================
// 4. Action: Brew Medicine at Apothecary_Station
//    Recipes:
//      - PlantMaterial + CharcoalTablets  -> FieldTonic_Stamina (+20 XP)
//      - Rag + Disinfectant (Alcohol/Spray) -> Salve_Infection  (+25 XP)
//      - Lard + CharcoalTablets           -> Injector_Adrenaline (+35 XP)
// ======================================================================
class ActionBrewAlchemyCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousTime(4.5);
    }
};

class ActionBrewAlchemy : ActionContinuousBase
{
    void ActionBrewAlchemy()
    {
        m_CallbackClass = ActionBrewAlchemyCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_MEDIUM;
        m_Text = "Brew Medicine";
    }

    override void CreateConditionComponents()
    {
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
        m_ConditionItem = new CCINonRuined;
    }

    bool GetAlchemyRecipe(PlayerBase player, ItemBase held, out string resultClass, out ItemBase secondItem, out int xpReward)
    {
        resultClass = "";
        secondItem = null;
        xpReward = 0;

        if (!player || !held) return false;

        if (held.IsKindOf("PlantMaterial"))
        {
            secondItem = AlchemyHelper.FindItem(player, "CharcoalTablets");
            resultClass = "FieldTonic_Stamina";
            xpReward = 20;
            return secondItem != null;
        }

        if (held.IsKindOf("Rag"))
        {
            secondItem = AlchemyHelper.FindDisinfectant(player);
            resultClass = "Salve_Infection";
            xpReward = 25;
            return secondItem != null;
        }

        if (held.IsKindOf("Lard"))
        {
            secondItem = AlchemyHelper.FindItem(player, "CharcoalTablets");
            resultClass = "Injector_Adrenaline";
            xpReward = 35;
            return secondItem != null;
        }

        return false;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        ItemBase secondItem;
        int xpReward;
        if (GetAlchemyRecipe(player, item, resultClass, secondItem, xpReward))
        {
            m_Text = "Brew " + MiscGameplayFunctions.GetItemDisplayName(resultClass);
        }
        else
        {
            m_Text = "Brew Medicine";
        }
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!player || !item) return false;

        Apothecary_Station table = Apothecary_Station.Cast(target.GetObject());
        if (!table) return false;

        string resultClass;
        ItemBase secondItem;
        int xpReward;
        return GetAlchemyRecipe(player, item, resultClass, secondItem, xpReward);
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase held = action_data.m_MainItem;
        Apothecary_Station table = Apothecary_Station.Cast(action_data.m_Target.GetObject());
        if (!player || !held || !table) return;

        string resultClass;
        ItemBase secondItem;
        int xpReward;
        if (!GetAlchemyRecipe(player, held, resultClass, secondItem, xpReward)) return;

        AlchemyHelper.ConsumeOne(held);
        AlchemyHelper.ConsumeOne(secondItem);

        int brewCount = 1;
        if (SkillManager.HasPerk(player, "alchemy_steady") && Math.RandomFloat01() < 0.25)
        {
            brewCount = 2;
        }

        for (int i = 0; i < brewCount; i++)
        {
            vector spawnPos = table.GetPosition() + Vector(Math.RandomFloat(-0.35, 0.35), 0.15, Math.RandomFloat(-0.35, 0.35));
            spawnPos[1] = GetGame().SurfaceY(spawnPos[0], spawnPos[2]);
            GetGame().CreateObjectEx(resultClass, spawnPos, ECE_PLACE_ON_SURFACE);
        }

        SkillManager.AwardXP(player, "Alchemy", xpReward);
    }
};

// ======================================================================
// 5. Register New Action
// ======================================================================
modded class ActionConstructor
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);
        actions.Insert(ActionBrewAlchemy);
    }
};
