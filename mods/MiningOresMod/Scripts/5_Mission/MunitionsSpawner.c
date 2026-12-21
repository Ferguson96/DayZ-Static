// Place this file in: P:\MiningOresMod\Scripts\5_Mission\MunitionsSpawner.c
//
// Automatically spawns Sulfur and Saltpeter mining rock nodes and loose
// pickups on server startup. Replace example coordinates with positions
// from your map.

class MunitionsSpawner
{
    protected static ref array&lt;Object&gt; m_SpawnedMunitionsNodes = new array&lt;Object&gt;;

    static void SpawnAll()
    {
        if (!GetGame().IsServer()) return;

        foreach (Object oldObj : m_SpawnedMunitionsNodes)
        {
            if (oldObj) GetGame().ObjectDelete(oldObj);
        }
        m_SpawnedMunitionsNodes.Clear();

        ref array<ref MiningSpawnEntry> rockSpawns = new array<ref MiningSpawnEntry>;

        // --- Example Chernarus coordinates (replace with your map locations) ---
        // Sulfur Deposits
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Sulfur",    "8260.0 0.0 9115.0", 30.0));
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Sulfur",    "8268.5 0.0 9122.0", 175.0));

        // Saltpeter Deposits
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Saltpeter", "3735.0 0.0 13055.0", 45.0));
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Saltpeter", "3744.0 0.0 13061.5", 220.0));

        int rockCount = 0;
        foreach (MiningSpawnEntry entry : rockSpawns)
        {
            vector pos = entry.Position;
            pos[1] = GetGame().SurfaceY(pos[0], pos[2]);

            Object obj = GetGame().CreateObjectEx(entry.ClassName, pos, ECE_PLACE_ON_SURFACE | ECE_NOLIFETIME);
            if (obj)
            {
                obj.SetOrientation(Vector(entry.Yaw, 0, 0));
                obj.Update();
                m_SpawnedMunitionsNodes.Insert(obj);
                rockCount++;
            }
        }

        // Optional loose ground pickups near deposits
        ref array<ref MiningSpawnEntry> looseSpawns = new array<ref MiningSpawnEntry>;
        looseSpawns.Insert(new MiningSpawnEntry("Ore_Sulfur",    "8263.0 0.0 9117.5", 0.0, 2));
        looseSpawns.Insert(new MiningSpawnEntry("Ore_Saltpeter", "3738.5 0.0 13058.0", 0.0, 2));

        int oreCount = 0;
        foreach (MiningSpawnEntry oreEntry : looseSpawns)
        {
            vector oPos = oreEntry.Position;
            oPos[1] = GetGame().SurfaceY(oPos[0], oPos[2]);

            Object oObj = GetGame().CreateObjectEx(oreEntry.ClassName, oPos, ECE_PLACE_ON_SURFACE);
            ItemBase oreItem = ItemBase.Cast(oObj);
            if (oreItem)
            {
                oreItem.SetQuantity(oreEntry.Quantity);
                oreCount++;
            }
        }

        Print("[MiningOresMod] MunitionsSpawner spawned " + rockCount.ToString() + " sulfur/saltpeter rocks and " + oreCount.ToString() + " loose pickups.");
    }
};

modded class MissionServer
{
    override void OnInit()
    {
        super.OnInit();
        MunitionsSpawner.SpawnAll();
    }
};
