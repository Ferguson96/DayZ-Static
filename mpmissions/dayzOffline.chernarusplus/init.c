void main()
{
    //INIT ECONOMY--------------------------------------
    Hive ce = CreateHive();
    if (ce)
        ce.InitOffline();

    //DATE RESET AFTER ECONOMY INIT---------------------
    int year, month, day, hour, minute;
    int reset_month = 9, reset_day = 20;
    GetGame().GetWorld().GetDate(year, month, day, hour, minute);

    if ((month == reset_month) && (day < reset_day))
    {
        GetGame().GetWorld().SetDate(year, reset_month, reset_day, hour, minute);
    }
    else if ((month == reset_month + 1) && (day > reset_day))
    {
        GetGame().GetWorld().SetDate(year, reset_month, reset_day, hour, minute);
    }
    else if ((month < reset_month) || (month > reset_month + 1))
    {
        GetGame().GetWorld().SetDate(year, reset_month, reset_day, hour, minute);
    }
}

class CustomMission: MissionServer
{
    override void StartingEquipSetup(PlayerBase player, bool clothesChosen)
    {
        // Starter backpack (goes into the empty Back slot)
        EntityAI bag = player.GetInventory().CreateInInventory("AssaultBag_Green");

        // Survival items go into the bag if it spawned, otherwise anywhere on the player
        EntityAI container = player;
        if (bag)
            container = bag;

        EntityAI bandage = container.GetInventory().CreateInInventory("BandageDressing");
        if (bandage)
            player.SetQuickBarEntityShortcut(bandage, 1);

        container.GetInventory().CreateInInventory("WaterBottle");
        container.GetInventory().CreateInInventory("TacticalBaconCan");
        container.GetInventory().CreateInInventory("CombatKnife");

        ItemBase rags = ItemBase.Cast(container.GetInventory().CreateInInventory("Rag"));
        if (rags)
            rags.SetQuantity(4);

        // Sidearm: the IJ-70's class name is "MakarovIJ70" ("IJ70" does not exist and would silently spawn nothing).
        // Magazines must be loaded with SpawnAttachedMagazine(); CreateAttachment() on a weapon
        // leaves the weapon's state machine out of sync (mag shows as attached but the gun won't fire).
        Weapon_Base pistol = Weapon_Base.Cast(player.GetInventory().CreateInInventory("MakarovIJ70"));
        if (pistol)
        {
            pistol.SpawnAttachedMagazine("Mag_IJ70_8Rnd");
            player.SetQuickBarEntityShortcut(pistol, 0);
        }
        container.GetInventory().CreateInInventory("Mag_IJ70_8Rnd");
    }
};

Mission CreateCustomMission(string path)
{
    return new CustomMission();
}
