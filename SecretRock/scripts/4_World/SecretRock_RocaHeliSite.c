// ============================================================================
// RocaHeli site fit: how high the rock stands on a site, or why the site is refused.
//
// The model carries the data as memory points (rh_gen_blender.py, plan R7.3 O):
//   place_floor_NNN  ground-floor points at the height of the floor above them (slab top, or the inner ramp)
//   place_rim_NN     the bottom edge of the skin, one per 15 degree sector
// The rock goes up the least that keeps the terrain FLOOR_CLEARANCE under every floor point, and no further than
// the terrain over every rim point, else the room would show under the edge. A site where both cannot hold, with
// water under the floor, or with trees, bushes, rocks or buildings of the map in the room is refused.
// Used by the hologram (client and server) and by the kit when the rock is created (server).
// ============================================================================
class SecretRock_RHSite
{
    static const float FLOOR_CLEARANCE = 0.02;
    static const float OBJECT_NEAR_SQ = 0.5625;         // a map object within 0.75 m of a floor point is in the room
    static const float OBJECT_RADIUS = 14.0;
    static const int FLOOR_MAX = 999;
    static const int RIM_MAX = 99;

    protected static ref array<Object> s_SRObjects;
    protected static ref array<vector> s_SRFloor;

    // rock stands at its final x, z and yaw (its height does not matter). baseY: world height for its origin.
    static bool Fit(Object rock, out float baseY, out string reason)
    {
        baseY = 0;
        reason = "";
        if (!rock)
        {
            reason = "no rock";
            return false;
        }
        if (!s_SRFloor)
            s_SRFloor = new array<vector>;
        s_SRFloor.Clear();

        vector origin = rock.GetPosition();
        float lo = -100000.0;
        float hi = 100000.0;
        int i;
        int rimCount = 0;
        string name;
        vector wp;
        float surf;
        float need;

        for (i = 0; i <= FLOOR_MAX; i++)
        {
            name = "place_floor_" + i.ToStringLen(3);
            if (!rock.MemoryPointExists(name))
                break;
            wp = rock.ModelToWorld(rock.GetMemoryPointPos(name));
            if (GetGame().SurfaceIsSea(wp[0], wp[2]) || GetGame().SurfaceIsPond(wp[0], wp[2]))
            {
                reason = "water under the floor";
                return false;
            }
            surf = GetGame().SurfaceY(wp[0], wp[2]);
            need = surf + FLOOR_CLEARANCE - (wp[1] - origin[1]);
            if (need > lo)
                lo = need;
            s_SRFloor.Insert(wp);
        }
        if (s_SRFloor.Count() == 0)
        {
            reason = "the model has no floor points";
            return false;
        }

        for (i = 0; i <= RIM_MAX; i++)
        {
            name = "place_rim_" + i.ToStringLen(2);
            if (!rock.MemoryPointExists(name))
                break;
            wp = rock.ModelToWorld(rock.GetMemoryPointPos(name));
            surf = GetGame().SurfaceY(wp[0], wp[2]);
            need = surf - (wp[1] - origin[1]);
            if (need < hi)
                hi = need;
            rimCount++;
        }
        if (rimCount == 0)
        {
            reason = "the model has no rim points";
            return false;
        }

        if (lo > hi)
        {
            reason = "the ground is too uneven here";
            return false;
        }
        if (MapObjectInRoom(rock))
        {
            reason = "trees, bushes, rocks or buildings in the way";
            return false;
        }
        baseY = lo;
        return true;
    }

    // Map objects (IsTree / IsBush / IsRock / IsBuilding, P:\scripts\3_game\entities\object.c:601-648) whose position
    // is within 0.75 m of a floor point. The rock itself, its parts, holograms and clutter cutters are not counted.
    protected static bool MapObjectInRoom(Object rock)
    {
        if (!s_SRObjects)
            s_SRObjects = new array<Object>;
        s_SRObjects.Clear();

        vector centre = "0 0 0";
        int n = s_SRFloor.Count();
        int k;
        for (k = 0; k < n; k++)
        {
            centre = centre + s_SRFloor.Get(k);
        }
        centre = centre * (1.0 / n);
        GetGame().GetObjectsAtPosition3D(centre, OBJECT_RADIUS, s_SRObjects, null);

        string t;
        vector op;
        vector fp;
        float dx;
        float dz;
        foreach (Object obj : s_SRObjects)
        {
            if (!obj || obj == rock)
                continue;
            if (!obj.IsTree() && !obj.IsBush() && !obj.IsRock() && !obj.IsBuilding())
                continue;
            t = obj.GetType();
            if (t.IndexOf("LF_RocaHeli") == 0 || t.IndexOf("SecretRock_Holo") == 0 || t.IndexOf("ClutterCutter") == 0)
                continue;
            op = obj.GetPosition();
            for (k = 0; k < n; k++)
            {
                fp = s_SRFloor.Get(k);
                dx = op[0] - fp[0];
                dz = op[2] - fp[2];
                if (dx * dx + dz * dz < OBJECT_NEAR_SQ)
                    return true;
            }
        }
        return false;
    }
}
