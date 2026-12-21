// P:\MiningOresMod\Scripts\4_World\ActionRegistry.c
//
// Every custom action must be registered here, otherwise AddAction() logs
// "Action X dosn't exist!" and the action never appears. Kept in one place so
// new systems only have to add a line here.

modded class ActionConstructor
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);

        // Mining / Forge & Anvil
        actions.Insert(ActionMineOreRock);
        actions.Insert(ActionSmeltOre);
        actions.Insert(ActionSmithItem);

        // System 1: Munitions
        actions.Insert(ActionMakeBlackPowder);
        actions.Insert(ActionCraftMunitions);

        // System 2: Alchemy
        actions.Insert(ActionBrewAlchemy);

        // System 3: Engineering
        actions.Insert(ActionCraftEngineering);
        actions.Insert(ActionReinforceBase);

        // Expansion Pack 2: Trophies & Blueprints
        actions.Insert(ActionMountTrophy);
        actions.Insert(ActionInspectTrophyStand);
        actions.Insert(ActionStudyBlueprint);
        actions.Insert(ActionListBlueprints);
    }
};
