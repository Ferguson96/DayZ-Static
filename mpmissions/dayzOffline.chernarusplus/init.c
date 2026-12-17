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
        EntityAI itemClothing = player.FindAttachmentBySlotName("Body");
        if (itemClothing)
        {
            itemClothing.GetInventory().CreateInInventory("Rag");
            itemClothing.GetInventory().CreateInInventory("StoneKnife");
            itemClothing.GetInventory().CreateInInventory("Apple");
            itemClothing.GetInventory().CreateInInventory("SodaCan_Cola");
        }
    }
};

Mission CreateCustomMission(string path)
{
    return new CustomMission();
}