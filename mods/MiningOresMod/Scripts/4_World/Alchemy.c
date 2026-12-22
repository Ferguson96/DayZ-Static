// P:\MiningOresMod\Scripts\4_World\Alchemy.c
//
// System 2 of 3: Medicine & Field Alchemy (vanilla ingredients, no spawner needed)
//   PlantMaterial + CharcoalTablets      -> FieldTonic_Stamina
//   Rag + DisinfectantAlcohol/Spray      -> Salve_Infection
//   Lard + CharcoalTablets               -> Injector_Adrenaline (requires the Adrenaline blueprint)

// ======================================================================
// 1. Apothecary Table
// ======================================================================
class Apothecary_Kit extends MOM_KitBase
{
    override string GetStationType() { return "Apothecary_Station"; }
};

class Apothecary_Station extends MOM_StationBase {};

// ======================================================================
// 2. Brewed medicine (alchemy_potent boosts the effect)
// ======================================================================
class FieldTonic_Stamina extends VitaminBottle
{
    override void OnConsume(float amount, PlayerBase consumer)
    {
        super.OnConsume(amount, consumer);

        if (!GetGame().IsServer() || !consumer)
            return;

        float mult = 1.0;
        if (SkillManager.HasPerk(consumer, "alchemy_potent"))
            mult = 1.5;

        consumer.GetStatEnergy().Add(150.0 * mult);
        consumer.GetStatWater().Add(150.0 * mult);
        consumer.GetStaminaHandler().SetStamina(consumer.GetStaminaHandler().GetStaminaMax());
        SkillManager.AwardXP(consumer, "Alchemy", 5);
    }
};

// NOTE: vanilla bandaging (ActionBandageBase.ApplyBandage) never calls ItemBase.OnApply(),
// so the old OnApply() override here never ran. The salve bonus is applied from the
// modded bandage actions below instead.
class Salve_Infection extends BandageDressing
{
    void ApplySalveBonus(PlayerBase target, PlayerBase medic)
    {
        if (!GetGame().IsServer() || !target)
            return;

        float healBonus = 8.0;
        if (SkillManager.HasPerk(medic, "alchemy_potent"))
            healBonus = 15.0;

        target.AddHealth("", "Health", healBonus);
        target.RemoveAgent(eAgents.WOUND_AGENT);
        SkillManager.AwardXP(medic, "Alchemy", 8);
    }
};

modded class ActionBandageBase
{
    override void ApplyBandage(ItemBase item, PlayerBase player)
    {
        // Read before super: the last use of the stack deletes the item
        Salve_Infection salve = Salve_Infection.Cast(item);
        PlayerBase medic = null;
        if (salve)
            medic = PlayerBase.Cast(salve.GetHierarchyRootPlayer());

        super.ApplyBandage(item, player);

        if (salve)
        {
            if (!medic)
                medic = player;
            salve.ApplySalveBonus(player, medic);
        }
    }
};

// Epinephrine injectors DO call OnApply(), so this override works as written
class Injector_Adrenaline extends Epinephrine
{
    override void OnApply(PlayerBase player)
    {
        super.OnApply(player);

        if (!GetGame().IsServer() || !player)
            return;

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

// Brewing starts from these vanilla ingredients held in hands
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
// 3. Brew action at the Apothecary Table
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

    static ItemBase FindDisinfectant(PlayerBase player)
    {
        ItemBase d = MOM_Util.FindItem(player, "DisinfectantAlcohol");
        if (d)
            return d;
        return MOM_Util.FindItem(player, "DisinfectantSpray");
    }

    // heldCost / secondCost: units removed from each stack (-1 = the whole item).
    // Lard and disinfectant are measured in grams / ml, so they cost more than "1".
    static bool GetAlchemyRecipe(PlayerBase player, ItemBase held, out string resultClass, out ItemBase secondItem, out float heldCost, out float secondCost, out int xpReward, out string requiredBlueprint)
    {
        resultClass = "";
        secondItem = null;
        heldCost = 1;
        secondCost = 1;
        xpReward = 0;
        requiredBlueprint = "";

        if (!player || !held)
            return false;

        if (held.IsKindOf("PlantMaterial"))
        {
            secondItem = MOM_Util.FindItem(player, "CharcoalTablets");
            resultClass = "FieldTonic_Stamina";
            xpReward = 20;
        }
        else if (held.IsKindOf("Rag"))
        {
            secondItem = FindDisinfectant(player);
            secondCost = 10;
            resultClass = "Salve_Infection";
            xpReward = 25;
        }
        else if (held.IsKindOf("Lard"))
        {
            secondItem = MOM_Util.FindItem(player, "CharcoalTablets");
            heldCost = -1;
            resultClass = "Injector_Adrenaline";
            xpReward = 35;
            requiredBlueprint = "bp_adrenaline";
        }
        else
        {
            return false;
        }

        return secondItem != null;
    }

    override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
    {
        string resultClass;
        ItemBase secondItem;
        float heldCost, secondCost;
        int xpReward;
        string bp;
        if (GetAlchemyRecipe(player, item, resultClass, secondItem, heldCost, secondCost, xpReward, bp))
            m_Text = "Brew " + MiscGameplayFunctions.GetItemDisplayName(resultClass) + SkillManager.GetRequirementText(player, "Alchemy", resultClass);
        else
            m_Text = "Brew Medicine";
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!Apothecary_Station.Cast(target.GetObject()))
            return false;

        string resultClass;
        ItemBase secondItem;
        float heldCost, secondCost;
        int xpReward;
        string bp;
        return GetAlchemyRecipe(player, item, resultClass, secondItem, heldCost, secondCost, xpReward, bp);
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        ItemBase held = action_data.m_MainItem;
        Apothecary_Station table = Apothecary_Station.Cast(action_data.m_Target.GetObject());
        if (!table)
            return;

        string resultClass;
        ItemBase secondItem;
        float heldCost, secondCost;
        int xpReward;
        string bp;
        if (!GetAlchemyRecipe(player, held, resultClass, secondItem, heldCost, secondCost, xpReward, bp))
            return;

        if (!SkillManager.RequireLevel(player, "Alchemy", resultClass))
            return;

        if (!BlueprintManager.RequireBlueprint(player, bp))
            return;

        MOM_Util.Consume(held, heldCost);
        MOM_Util.Consume(secondItem, secondCost);

        // Perk: alchemy_steady -> 25% chance to brew a bonus item
        int brewCount = 1;
        if (SkillManager.HasPerk(player, "alchemy_steady") && Math.RandomFloat01() < 0.25)
            brewCount = 2;

        for (int i = 0; i < brewCount; i++)
            MOM_Util.SpawnNear(table, resultClass, 0.35);

        SkillManager.AwardXP(player, "Alchemy", xpReward);
    }
};
