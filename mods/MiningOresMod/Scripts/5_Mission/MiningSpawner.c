// Place this file in: P:\MiningOresMod\Scripts\5_Mission\MiningSpawner.c
//
// Automatically spawns mineable rock nodes and loose ore pickups when the
// server starts. Replace the example coordinates below with locations from
// your map (e.g., grabbed via VPP Admin Tools / DayZ Editor / Offline Editor).

class MiningSpawnEntry
{
    string ClassName;
    vector Position;
    float Yaw;
    int Quantity; // Used only for loose ore items

    void MiningSpawnEntry(string className, vector position, float yaw = 0.0, int quantity = 1)
    {
        ClassName = className;
        Position = position;
        Yaw = yaw;
        Quantity = quantity;
    }
};

class MiningSpawner
{
    protected static ref array&lt;Object&gt; m_SpawnedNodes = new array&lt;Object&gt;;

    static void SpawnAll()
    {
        if (!GetGame().IsServer())
        {
            return;
        }

        CleanupPrevious();

        int rocksSpawned = SpawnMiningRocks();
        int oresSpawned = SpawnLooseOres();

        Print("[MiningOresMod] Spawned " + rocksSpawned.ToString() + " mining rocks and " + oresSpawned.ToString() + " loose ore stacks.");
    }

    static int SpawnMiningRocks()
    {
        ref array<ref MiningSpawnEntry> rockSpawns = new array<ref MiningSpawnEntry>;

        // --- Example Chernarus quarry / hilltop coordinates ---
        // Iron Deposits
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Iron",   "8220.0 0.0 9110.0", 25.0));
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Iron",   "8232.5 0.0 9118.2", 140.0));

        // Copper Deposits
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Copper", "8245.0 0.0 9102.0", 80.0));
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Copper", "8251.4 0.0 9095.6", 210.0));

        // Bronze Deposits
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Bronze", "3715.0 0.0 13040.0", 15.0));
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Bronze", "3724.2 0.0 13048.8", 300.0));

        // Steel Deposits
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Steel",  "11880.0 0.0 14210.0", 60.0));
        rockSpawns.Insert(new MiningSpawnEntry("MiningRock_Steel",  "11892.0 0.0 14219.5", 195.0));

        int count = 0;
        foreach (MiningSpawnEntry entry : rockSpawns)
        {
            vector pos = entry.Position;
            pos[1] = GetGame().SurfaceY(pos[0], pos[2]);

            Object obj = GetGame().CreateObjectEx(entry.ClassName, pos, ECE_PLACE_ON_SURFACE | ECE_NOLIFETIME);
            if (obj)
            {
                obj.SetOrientation(Vector(entry.Yaw, 0, 0));
                obj.Update();
                m_SpawnedNodes.Insert(obj);
                count++;
            }
            else
            {
                Print("[MiningOresMod] ERROR: Failed to spawn rock " + entry.ClassName + " at " + pos.ToString());
            }
        }

        return count;
    }

    static int SpawnLooseOres()
    {
        ref array<ref MiningSpawnEntry> oreSpawns = new array<ref MiningSpawnEntry>;

        // --- Example loose ground ore pickups near rock clusters ---
        oreSpawns.Insert(new MiningSpawnEntry("Ore_Iron",   "8223.2 0.0 9112.5", 0.0, 2));
        oreSpawns.Insert(new MiningSpawnEntry("Ore_Copper", "8248.0 0.0 9100.1", 0.0, 2));
        oreSpawns.Insert(new MiningSpawnEntry("Ore_Bronze", "3718.5 0.0 13043.0", 0.0, 1));
        oreSpawns.Insert(new MiningSpawnEntry("Ore_Steel",  "11883.4 0.0 14212.2", 0.0, 1));

        int count = 0;
        foreach (MiningSpawnEntry entry : oreSpawns)
        {
            vector pos = entry.Position;
            pos[1] = GetGame().SurfaceY(pos[0], pos[2]);

            Object obj = GetGame().CreateObjectEx(entry.ClassName, pos, ECE_PLACE_ON_SURFACE);
            ItemBase oreItem = ItemBase.Cast(obj);
            if (oreItem)
            {
                oreItem.SetQuantity(entry.Quantity);
                oreItem.SetOrientation(Vector(entry.Yaw, 0, 0));
                count++;
            }
            else
            {
                Print("[MiningOresMod] ERROR: Failed to spawn ore " + entry.ClassName + " at " + pos.ToString());
            }
        }

        return count;
    }

    static void CleanupPrevious()
    {
        foreach (Object obj : m_SpawnedNodes)
        {
            if (obj)
            {
                GetGame().ObjectDelete(obj);
            }
        }
        m_SpawnedNodes.Clear();
    }
};

// Hook into server startup automatically
modded class MissionServer
{
    override void OnInit()
    {
        super.OnInit();
        MiningSpawner.SpawnAll();
    }
};
