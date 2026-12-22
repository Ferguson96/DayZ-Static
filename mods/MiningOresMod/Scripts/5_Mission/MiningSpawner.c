// P:\MiningOresMod\Scripts\5_Mission\MiningSpawner.c
//
// Spawns every mineable rock 2 minutes after the server starts. Rocks are not saved to
// persistence, so they are simply re-created on each restart.
//
// Rocks are grouped into mining sites. Each site has a center and a number of rocks per ore;
// the script then finds a clear spot for each rock near the center (not in water, on a road,
// on a steep slope, or inside a tree, building or player base). The search always runs in the
// same order, so rocks stay in the same places between restarts unless something is built there.
//
// Site centers were picked from the vanilla Chernarus 1.30 map data (mapgrouppos.xml /
// mapgroupcluster*.xml): on land, 65 m+ from any vanilla building, outside the static toxic
// zones. They have NOT been walked in-game. Every rock position is written to the server .RPT.

class MiningSite
{
    string Name;
    float X;
    float Z;
    int Copper;
    int Bronze;
    int Iron;
    int Sulfur;
    int Saltpeter;
    int Steel;

    void MiningSite(string name, float x, float z, int copper, int bronze = 0, int iron = 0, int sulfur = 0, int saltpeter = 0, int steel = 0)
    {
        Name = name;
        X = x;
        Z = z;
        Copper = copper;
        Bronze = bronze;
        Iron = iron;
        Sulfur = sulfur;
        Saltpeter = saltpeter;
        Steel = steel;
    }
};

class MiningSpawner
{
    static const float SITE_RADIUS = 40.0;      // rocks spread up to this far from the center (m)
    static const float ROCK_SPACING = 6.0;      // minimum distance between two rocks (m)
    static const float MIN_FLATNESS = 0.87;     // 1.0 = flat, 0.87 = about a 30 degree slope
    static const int SPOTS_PER_SITE = 120;      // spots tried before giving up on a site

    protected static ref array<Object> m_SpawnedNodes = new array<Object>;

    // Add, move or remove sites here (X and Z are the map coordinates admin tools show)
    static void GetSites(notnull array<ref MiningSite> sites)
    {
        //                               name                     X      Z     Cu Br Fe Su Sa St
        // ---- Coast: beginner copper near the spawns ----
        sites.Insert(new MiningSite("Balota",                  4340,  3023,  4));
        sites.Insert(new MiningSite("Chernogorsk",             7064,  3813,  5));
        sites.Insert(new MiningSite("Prigorodki",              7918,  3631,  4));
        sites.Insert(new MiningSite("Elektrozavodsk",          9746,  2746,  5));
        sites.Insert(new MiningSite("Kamyshovo",               11894, 3927,  4));
        sites.Insert(new MiningSite("Solnichniy Quarry",       12810, 6279,  4, 1, 1));
        sites.Insert(new MiningSite("Nizhnoye",                12577, 7925,  4));
        sites.Insert(new MiningSite("Berezino South",          12374, 8686,  4));
        sites.Insert(new MiningSite("Berezino North",          12469, 10927, 4));
        sites.Insert(new MiningSite("Svetlojarsk",             13519, 12829, 4));
        // ---- Inland: copper, bronze and iron ----
        sites.Insert(new MiningSite("Zelenogorsk",             3090,  5914,  3, 1, 2));
        sites.Insert(new MiningSite("Mogilevka",               7565,  5612,  3, 1, 2));
        sites.Insert(new MiningSite("Staroye",                 10107, 5699,  3, 1, 2));
        sites.Insert(new MiningSite("Guglovo",                 8966,  6881,  2, 1, 2));
        sites.Insert(new MiningSite("Stary Sobor",             6154,  8179,  2, 1, 2, 1));
        sites.Insert(new MiningSite("Gorka",                   9577,  9194,  2, 1, 2, 1));
        sites.Insert(new MiningSite("Polana",                  10898, 8770,  2, 1, 2));
        sites.Insert(new MiningSite("Vybor",                   3704,  9411,  2, 1, 2, 0, 1));
        sites.Insert(new MiningSite("Western Mine",            971,   7487,  1, 2, 2, 1));
        // ---- North: the high level ores ----
        sites.Insert(new MiningSite("Coal Plant",              4769,  10953, 0, 0, 2, 2, 2));
        sites.Insert(new MiningSite("Severograd",              7994,  12364, 2, 1, 2));
        sites.Insert(new MiningSite("Severograd Mine",         8623,  13217, 0, 1, 2, 1, 1));
        sites.Insert(new MiningSite("Northwest Quarry",        3690,  12904, 0, 2, 1, 0, 2, 1));
        sites.Insert(new MiningSite("Novodmitrovsk",           11499, 13564, 0, 1, 1, 1, 0, 2));
        sites.Insert(new MiningSite("Northern Quarry",         10450, 14333, 0, 0, 1, 1, 1, 2));
        sites.Insert(new MiningSite("Northern Mine",           7090,  14656, 0, 0, 1, 0, 1, 3));
    }

    protected static void AddRocks(notnull array<string> rocks, string className, int count)
    {
        for (int i = 0; i < count; i++)
            rocks.Insert(className);
    }

    // Is there room for a rock at this spot?
    protected static bool IsClearSpot(vector pos, notnull array<vector> usedSpots)
    {
        float x = pos[0];
        float z = pos[2];

        if (GetGame().SurfaceIsSea(x, z) || GetGame().SurfaceIsPond(x, z))
            return false;

        vector normal = GetGame().SurfaceGetNormal(x, z);
        if (normal[1] < MIN_FLATNESS)
            return false;

        // Roads and other walkable objects sit slightly above the bare terrain
        if (Math.AbsFloat(GetGame().SurfaceRoadY(x, z) - pos[1]) > 0.05)
            return false;

        foreach (vector used : usedSpots)
        {
            if (vector.Distance(used, pos) < ROCK_SPACING)
                return false;
        }

        // Box floats a little above ground so grass and uneven terrain don't count
        array<Object> excluded = new array<Object>;
        array<Object> hits = new array<Object>;
        return !GetGame().IsBoxColliding(pos + "0 1.8 0", "0 0 0", "3 2.5 3", excluded, hits);
    }

    protected static bool SpawnRock(string className, vector pos, float yaw)
    {
        Object rock = GetGame().CreateObjectEx(className, pos, ECE_PLACE_ON_SURFACE | ECE_NOLIFETIME);
        if (!rock)
        {
            Print("[MiningOresMod] ERROR: failed to spawn " + className + " at " + pos.ToString());
            return false;
        }

        rock.SetOrientation(Vector(yaw, 0, 0));
        rock.Update();
        m_SpawnedNodes.Insert(rock);
        Print("[MiningOresMod]   " + className + " at " + pos.ToString());
        return true;
    }

    // Returns how many rocks were placed
    protected static int SpawnSite(notnull MiningSite site, out int wanted)
    {
        array<string> rocks = new array<string>;
        AddRocks(rocks, "MiningRock_Copper", site.Copper);
        AddRocks(rocks, "MiningRock_Bronze", site.Bronze);
        AddRocks(rocks, "MiningRock_Iron", site.Iron);
        AddRocks(rocks, "MiningRock_Sulfur", site.Sulfur);
        AddRocks(rocks, "MiningRock_Saltpeter", site.Saltpeter);
        AddRocks(rocks, "MiningRock_Steel", site.Steel);
        wanted = rocks.Count();

        array<vector> usedSpots = new array<vector>;
        int next = 0;
        int placed = 0;

        // Try spots in an outward spiral (137.5 degrees per step spreads them evenly)
        for (int i = 0; i < SPOTS_PER_SITE && next < wanted; i++)
        {
            float angle = i * 137.5;
            float distance = SITE_RADIUS * Math.Sqrt((i + 1.0) / SPOTS_PER_SITE);

            vector pos = "0 0 0";
            pos[0] = site.X + distance * Math.Sin(angle * Math.DEG2RAD);
            pos[2] = site.Z + distance * Math.Cos(angle * Math.DEG2RAD);
            pos[1] = GetGame().SurfaceY(pos[0], pos[2]);

            if (!IsClearSpot(pos, usedSpots))
                continue;

            if (SpawnRock(rocks.Get(next), pos, Math.ModFloat(angle, 360.0)))
                placed++;

            usedSpots.Insert(pos);
            next++;
        }

        return placed;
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

        array<ref MiningSite> sites = new array<ref MiningSite>;
        GetSites(sites);

        int totalPlaced = 0;
        int totalWanted = 0;
        foreach (MiningSite site : sites)
        {
            int wanted;
            int placed = SpawnSite(site, wanted);
            totalPlaced += placed;
            totalWanted += wanted;

            string line = "[MiningOresMod] " + site.Name + ": " + placed.ToString() + "/" + wanted.ToString() + " rocks";
            if (placed < wanted)
                line += " - WARNING: not enough clear ground, move this site";
            Print(line);
        }

        Print("[MiningOresMod] Spawned " + totalPlaced.ToString() + "/" + totalWanted.ToString() + " mining rocks at " + sites.Count().ToString() + " sites.");
    }
};
