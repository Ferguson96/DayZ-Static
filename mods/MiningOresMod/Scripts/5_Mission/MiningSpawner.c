// P:\MiningOresMod\Scripts\5_Mission\MiningSpawner.c
//
// Spawns every mineable rock node (iron, copper, bronze, steel, sulfur, saltpeter)
// when the server starts. Rocks are not saved to persistence, so they are simply
// re-created on each restart.
//
// !! The coordinates below are UNTESTED PLACEHOLDERS from the original draft. Stand where
// !! you want a deposit in-game (admin tool / DayZ Editor), copy X and Z, and replace them.
// !! Y is ignored - the rock is snapped to the ground.
//
// (Merged with the old MunitionsSpawner.c. The "loose ore" ground spawns were removed:
//  ground items ARE saved by persistence, so spawning them on every restart would pile
//  up a new stack at each spot after every reboot.)

class MiningSpawnEntry
{
    string ClassName;
    vector Position;
    float Yaw;

    void MiningSpawnEntry(string className, vector position, float yaw = 0.0)
    {
        ClassName = className;
        Position = position;
        Yaw = yaw;
    }
};

class MiningSpawner
{
    protected static ref array<Object> m_SpawnedNodes = new array<Object>;

    static void GetSpawnList(array<ref MiningSpawnEntry> list)
    {
        // ---- Iron ----
        list.Insert(new MiningSpawnEntry("MiningRock_Iron",      "8220.0 0 9110.0",   25.0));
        list.Insert(new MiningSpawnEntry("MiningRock_Iron",      "8232.5 0 9118.2",  140.0));
        // ---- Copper ----
        list.Insert(new MiningSpawnEntry("MiningRock_Copper",    "8245.0 0 9102.0",   80.0));
        list.Insert(new MiningSpawnEntry("MiningRock_Copper",    "8251.4 0 9095.6",  210.0));
        // ---- Bronze ----
        list.Insert(new MiningSpawnEntry("MiningRock_Bronze",    "3715.0 0 13040.0",  15.0));
        list.Insert(new MiningSpawnEntry("MiningRock_Bronze",    "3724.2 0 13048.8", 300.0));
        // ---- Steel ----
        list.Insert(new MiningSpawnEntry("MiningRock_Steel",     "11880.0 0 14210.0", 60.0));
        list.Insert(new MiningSpawnEntry("MiningRock_Steel",     "11892.0 0 14219.5", 195.0));
        // ---- Sulfur (black powder) ----
        list.Insert(new MiningSpawnEntry("MiningRock_Sulfur",    "8260.0 0 9115.0",   30.0));
        list.Insert(new MiningSpawnEntry("MiningRock_Sulfur",    "8268.5 0 9122.0",  175.0));
        // ---- Saltpeter (black powder) ----
        list.Insert(new MiningSpawnEntry("MiningRock_Saltpeter", "3735.0 0 13055.0",  45.0));
        list.Insert(new MiningSpawnEntry("MiningRock_Saltpeter", "3744.0 0 13061.5", 220.0));
    }

    static void SpawnAll()
    {
        if (!GetGame().IsServer())
            return;

        foreach (Object old : m_SpawnedNodes)
        {
            if (old)
                GetGame().ObjectDelete(old);
        }
        m_SpawnedNodes.Clear();

        array<ref MiningSpawnEntry> list = new array<ref MiningSpawnEntry>;
        GetSpawnList(list);

        int count = 0;
        foreach (MiningSpawnEntry entry : list)
        {
            vector pos = entry.Position;
            pos[1] = GetGame().SurfaceY(pos[0], pos[2]);

            Object obj = GetGame().CreateObjectEx(entry.ClassName, pos, ECE_PLACE_ON_SURFACE | ECE_NOLIFETIME);
            if (!obj)
            {
                Print("[MiningOresMod] ERROR: failed to spawn " + entry.ClassName + " at " + pos.ToString());
                continue;
            }

            obj.SetOrientation(Vector(entry.Yaw, 0, 0));
            obj.Update();
            m_SpawnedNodes.Insert(obj);
            count++;
        }

        Print("[MiningOresMod] Spawned " + count.ToString() + "/" + list.Count().ToString() + " mining rock nodes.");
    }
};
