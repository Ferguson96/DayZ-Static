void main()
{
    Hive ce = CreateHive();
    if (ce)
        ce.InitOffline();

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
        // Give small starter bag
        EntityAI bag = player.GetInventory().CreateInInventory("AssaultBag_Green");

        // Survival items (placed in bag if it spawned, otherwise player inventory)
        EntityAI container = player;
        if (bag)
            container = bag;

        container.GetInventory().CreateInInventory("BandageDressing");
        container.GetInventory().CreateInInventory("WaterBottle");
        container.GetInventory().CreateInInventory("TacticalBaconCan");
        container.GetInventory().CreateInInventory("CombatKnife");

        ItemBase rags = ItemBase.Cast(container.GetInventory().CreateInInventory("Rag"));
        if (rags)
        {
            rags.SetQuantity(4);
        }

        // Pistol + loaded mag + 1 extra mag
        EntityAI pistol = player.GetInventory().CreateInInventory("IJ70");
        if (pistol)
        {
            pistol.GetInventory().CreateAttachment("Mag_IJ70_8Rnd");
        }
        container.GetInventory().CreateInInventory("Mag_IJ70_8Rnd");
    }
};

Mission CreateCustomMission(string path)
{
    return new CustomMission();
}