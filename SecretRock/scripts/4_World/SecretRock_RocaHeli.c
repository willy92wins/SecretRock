// RocaHeli hangar rock (Land_LF_RocaHeli). The rock creates four separate entities and deletes them with it:
// the interior (hangar and attic), the lid collision, the lift platform and the elevator cabin. The moving parts are separate
// entities because characters and vehicles ride a moving entity, never animated geometry (in-game spikes 1, 2).
// The lid is one door of the rock whose 30 s animation runs the lift cycle: opening it lowers the platform and
// closing it raises the platform again. Lid phase 0 = platform up and lid stowed; phase 1 = platform down and
// lid sealed at the top. Positions come from memory points (GetMemoryPointPos), never from constants: the
// engine returns X and Z negated with respect to the MLOD file.

class SecretRock_RH
{
    // Door indices: order of class Doors in lf_rocaheli/config.cpp.
    static const int DOOR_ENTRANCE = 0;
    static const int DOOR_LID = 1;
    static const int DOOR_LIFT_FIRST = 2;
    static const int STOP_COUNT = 3;
    // Windows window_1..6 follow the landing doors (indices 5..10). Players open them from inside the attic only;
    // they start closed at every server start and are not saved.
    static const int DOOR_WINDOW_FIRST = 5;
    static const int WINDOW_COUNT = 6;

    // Lift cycle, windows as lf_rocaheli/data/model.cfg: the platform waits while the lid clears the hole, then
    // travels with a cosine profile. Down: 6 s wait, arrives at 21 s, lid sealed at 30 s. Up: 9 s wait.
    static const float LID_PERIOD_S = 30.0;
    static const float PLATFORM_TRAVEL_S = 15.0;
    static const float PLATFORM_DOWN_WAIT_S = 6.0;
    static const float PLATFORM_UP_WAIT_S = 9.0;
    static const float SYNC_PERIOD_S = 0.25;
    static const float VEHICLE_GAIN = 4.0;

    // Lid collision part (LF_RocaHeli_LidCap): its states, and the lid rise of lf_rocaheli/data/model.cfg
    // (rise_px and rise_nx). While the lift runs the part waits CAP_AWAY_DROP_M under its rest.
    static const int CAP_REST = 0;
    static const int CAP_SEALED = 1;
    static const int CAP_AWAY = 2;
    static const float LID_RISE_M = 3.09;
    static const float CAP_AWAY_DROP_M = 60.0;

    // Hole column in platform model space: box around the hole outline (stadium of 9.85 x 15.25 m with three
    // corner chamfers, centred on the platform origin, so the box does not depend on the sign of X and Z).
    static const float HOLE_HALF_X = 4.95;
    static const float HOLE_HALF_Z = 7.65;
    static const float PIT_DEPTH = 0.40;
    // Box that lies inside the hole outline whatever the sign of X and Z (chamfers and caps included).
    static const float HOLE_INNER_X = 4.0;
    static const float HOLE_INNER_Z = 5.0;

    // Buttons are pressed within this distance of their memory point, checked on the server as well.
    static const float BUTTON_REACH_M = 2.5;

    // Creating the parts is retried a few times if any of them fails.
    static const int SPAWN_ATTEMPTS = 3;

    // Elevator: the doors close before the cabin leaves and open when it arrives (door animPeriod 1.5 s).
    static const float CABIN_DOOR_WAIT_S = 1.6;
    static const float CABIN_SPEED_MPS = 1.0;
    static const float CABIN_MIN_TRAVEL_S = 3.0;

    // Cursor-only controls: a call box or a cabin button is offered only with the cursor hit within this distance
    // of its memory point. The client sends the cursor hit with the action and the server repeats the check.
    static const float CALL_CURSOR_M = 0.25;
    static const float BUTTON_CURSOR_M = 0.10;
    // Same rule for the platform button: it covers the top of its rock pedestal (about 0.63 x 0.65 m).
    static const float PLATFORM_CURSOR_M = 0.35;
    // Amber destination button on the cabin panel: 400 ms on, 400 ms off.
    static const int BUTTON_BLINK_MS = 400;
    // Platform button stays pressed for this long before it comes back out.
    static const int PLATFORM_BUTTON_PRESS_MS = 2000;
    // Panel and arrow lamp materials; the path form follows the vanilla rvmat paths (land_warheadstorage_main.c:31).
    static const string LIGHT_OFF_RVMAT = "lf_rocaheli\\data\\lift_light_off.rvmat";
    static const string LIGHT_GREEN_RVMAT = "lf_rocaheli\\data\\lift_light_green.rvmat";
    static const string LIGHT_AMBER_RVMAT = "lf_rocaheli\\data\\lift_light_amber.rvmat";

    // Debug trace: on when $profile:SecretRock/rocaheli_trace.on exists at the first trace call.
    static const string TRACE_FLAG = "$profile:SecretRock/rocaheli_trace.on";
    protected static bool s_TraceChecked;
    protected static bool s_TraceOn;
    protected static ref array<Land_LF_RocaHeli> s_Rocks;

    static bool TraceOn()
    {
        if (!s_TraceChecked)
        {
            s_TraceChecked = true;
            s_TraceOn = FileExist(TRACE_FLAG);
        }
        return s_TraceOn;
    }

    static void Trace(string line)
    {
        if (TraceOn())
            Print("[SR_RH] " + line);
    }

    // Cosine ease over 0..1, flat at both ends.
    static float Ease(float u)
    {
        float c = Math.Clamp(u, 0, 1);
        return (1 - Math.Cos(Math.PI * c)) * 0.5;
    }

    static bool InFootprint(vector modelPos)
    {
        return Math.AbsFloat(modelPos[0]) <= HOLE_HALF_X && Math.AbsFloat(modelPos[2]) <= HOLE_HALF_Z;
    }

    static bool DeepInHole(vector modelPos)
    {
        return Math.AbsFloat(modelPos[0]) <= HOLE_INNER_X && Math.AbsFloat(modelPos[2]) <= HOLE_INNER_Z;
    }

    // The player is within reach of a button's memory point; the cursor position comes from the client.
    static bool NearMemoryPoint(PlayerBase player, Object obj, string memoryPoint)
    {
        if (!player || !obj || !obj.MemoryPointExists(memoryPoint))
            return false;
        vector buttonPos = obj.ModelToWorld(obj.GetMemoryPointPos(memoryPoint));
        return vector.Distance(player.GetPosition(), buttonPos) <= BUTTON_REACH_M;
    }

    // The cursor hit lies within maxDist of the object's memory point. False when the target, the object or the
    // memory point is missing. The cursor hit travels with the action to the server (actionbase.c:463).
    static bool CursorNearMemoryPoint(ActionTarget target, Object obj, string memoryPoint, float maxDist)
    {
        if (!target || !obj || !obj.MemoryPointExists(memoryPoint))
            return false;
        vector cursorHit = target.GetCursorHitPos();
        vector pointWorld = obj.ModelToWorld(obj.GetMemoryPointPos(memoryPoint));
        return vector.Distance(cursorHit, pointWorld) <= maxDist;
    }

    // Window number 1..6 of the door component under the cursor, 0 for anything else (names come lower-cased).
    static int TargetWindow(ActionTarget target)
    {
        if (!target || !target.GetObject())
            return 0;
        TStringArray names = new TStringArray;
        target.GetObject().GetActionComponentNameList(target.GetComponentIndex(), names);
        int i;
        int k;
        for (i = 0; i < names.Count(); i++)
        {
            for (k = 1; k <= WINDOW_COUNT; k++)
            {
                if (names.Get(i) == "window_" + k.ToString())
                    return k;
            }
        }
        return 0;
    }

    // The player stands on the attic side of window k: nearer its inside memory point than its outside one.
    static bool InsideOfWindow(PlayerBase player, Object obj, int k)
    {
        string inside = "window_" + k.ToString() + "_action";
        string outside = "window_" + k.ToString() + "_out";
        if (!player || !obj || !obj.MemoryPointExists(inside) || !obj.MemoryPointExists(outside))
            return false;
        vector pos = player.GetPosition();
        vector posIn = obj.ModelToWorld(obj.GetMemoryPointPos(inside));
        vector posOut = obj.ModelToWorld(obj.GetMemoryPointPos(outside));
        return vector.DistanceSq(pos, posIn) < vector.DistanceSq(pos, posOut);
    }

    // Players, infected, animals, vehicles and loose items. Buildings (the rock and its parts) and anything carried
    // or attached do not count.
    static bool IsLooseEntity(Object obj)
    {
        EntityAI ent = EntityAI.Cast(obj);
        if (!ent || ent.IsBuilding())
            return false;
        if (ent.GetHierarchyParent())
            return false;
        return true;
    }

    static void Register(Land_LF_RocaHeli rock)
    {
        if (!s_Rocks)
            s_Rocks = new array<Land_LF_RocaHeli>;
        if (s_Rocks.Find(rock) < 0)
            s_Rocks.Insert(rock);
    }

    static void Unregister(Land_LF_RocaHeli rock)
    {
        if (!s_Rocks)
            return;
        int idx = s_Rocks.Find(rock);
        if (idx >= 0)
            s_Rocks.Remove(idx);
    }

    // A character saved while riding the platform mid-run is restored inside the hole; put it on the platform.
    static void FixupPlayer(PlayerBase player)
    {
        if (!s_Rocks || !player)
            return;
        foreach (Land_LF_RocaHeli rock : s_Rocks)
        {
            if (rock && rock.SecretRock_RH_PlaceStranded(player, false))
                return;
        }
    }

    // Landing call button within reach of the player: its stop, or -1. The nearest of the three by the player's
    // position, so the action does not depend on the piece under the cursor.
    static int NearestCallStop(PlayerBase player, Object rock)
    {
        if (!player || !rock)
            return -1;
        int best = -1;
        float bestDist = BUTTON_REACH_M;
        int k;
        string point;
        float dist;
        for (k = 0; k < STOP_COUNT; k++)
        {
            point = "lift_call_" + k.ToString() + "_action";
            if (!rock.MemoryPointExists(point))
                continue;
            dist = vector.Distance(player.GetPosition(), rock.ModelToWorld(rock.GetMemoryPointPos(point)));
            if (dist <= bestDist)
            {
                bestDist = dist;
                best = k;
            }
        }
        return best;
    }
}

class Land_LF_RocaHeli : SecretRock_PlacedRock
{
    protected LF_RocaHeli_Interior m_RHInterior;
    protected LF_RocaHeli_Shell m_RHShell;
    protected LF_RocaHeli_LidCap m_RHCap;
    protected LF_RocaHeli_Platform m_RHPlatform;
    protected LF_RocaHeli_Cabin m_RHCabin;
    protected bool m_RHPlatformDown;
    protected int m_RHCabinStop;
    protected int m_RHSpawnAttempts;
    protected ref array<Object> m_RHCutters;

    override void EEInit()
    {
        super.EEInit();
        #ifdef SERVER
        m_RHPlatformDown = SecretRock_RH_StartsDown();
        SecretRock_RH.Register(this);
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(SecretRock_RH_SpawnParts, 500, false);
        #endif
    }

    override void EEDelete(EntityAI parent)
    {
        #ifdef SERVER
        SecretRock_RH.Unregister(this);
        if (GetGame())
        {
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(SecretRock_RH_SpawnParts);
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(SecretRock_RH_FixupVehicles);
            SecretRock_RH_DeleteParts();
        }
        #endif
        super.EEDelete(parent);
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionSecretRockCallLift);
    }

    // The lid and the landing doors only move by script; a lock on them would stop the lift or the elevator.
    override int GetLockCompatibilityType(int doorIdx)
    {
        if (doorIdx == SecretRock_RH.DOOR_ENTRANCE)
            return super.GetLockCompatibilityType(doorIdx);
        return 0;
    }

    // The restore variant (Land_LF_RocaHeli_Down) starts with the lid open and the platform down.
    bool SecretRock_RH_StartsDown()
    {
        return false;
    }

    // Persistence sets the saved state right after creating the rock, before its parts exist.
    void SecretRock_RH_SetRestoreState(bool platformDown, int cabinStop)
    {
        if (m_RHPlatform || m_RHCabin)
        {
            SecretRock_RH.Trace("restore state ignored, parts exist rock=" + GetPosition().ToString());
            return;
        }
        int stop = cabinStop;
        if (stop < 0 || stop >= SecretRock_RH.STOP_COUNT)
            stop = 0;
        m_RHPlatformDown = platformDown;
        m_RHCabinStop = stop;
    }

    // Restore path: the parts are created at once instead of 500 ms after EEInit (RH-01).
    void SecretRock_RH_SpawnPartsNow()
    {
        #ifdef SERVER
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(SecretRock_RH_SpawnParts);
        SecretRock_RH_SpawnParts();
        #endif
    }

    void SecretRock_RH_SpawnParts()
    {
        if (m_RHInterior && m_RHShell && m_RHCap && m_RHPlatform && m_RHCabin)
            return;
        SecretRock_RH_DeleteParts();
        m_RHSpawnAttempts++;
        if (!MemoryPointExists("platform_top") || !MemoryPointExists("platform_bottom") || !MemoryPointExists("cabin_stop_2"))
        {
            Print("[SecretRock] RocaHeli model has no lift memory points; parts not created.");
            return;
        }

        vector ori = GetOrientation();
        vector top = ModelToWorld(GetMemoryPointPos("platform_top"));
        vector bottom = ModelToWorld(GetMemoryPointPos("platform_bottom"));
        vector stop0 = ModelToWorld(GetMemoryPointPos("cabin_stop_0"));
        vector stop1 = ModelToWorld(GetMemoryPointPos("cabin_stop_1"));
        vector stop2 = ModelToWorld(GetMemoryPointPos("cabin_stop_2"));

        m_RHInterior = LF_RocaHeli_Interior.Cast(SecretRock_RH_CreatePart("LF_RocaHeli_Interior", GetPosition(), ori));
        m_RHShell = LF_RocaHeli_Shell.Cast(SecretRock_RH_CreatePart("LF_RocaHeli_Shell", GetPosition(), ori));
        m_RHCap = LF_RocaHeli_LidCap.Cast(SecretRock_RH_CreatePart("LF_RocaHeli_LidCap", GetPosition(), ori));
        if (m_RHCap)
            m_RHCap.SR_RH_Setup(GetPosition(), ModelToWorld(Vector(0, SecretRock_RH.LID_RISE_M, 0)), SecretRock_RH_CapStateFor(m_RHPlatformDown));

        vector platformPos = top;
        if (m_RHPlatformDown)
            platformPos = bottom;
        m_RHPlatform = LF_RocaHeli_Platform.Cast(SecretRock_RH_CreatePart("LF_RocaHeli_Platform", platformPos, ori));
        if (m_RHPlatform)
            m_RHPlatform.SR_RH_Setup(this, top, bottom, stop2, m_RHPlatformDown);

        vector cabinPos = stop0;
        if (m_RHCabinStop == 1)
            cabinPos = stop1;
        if (m_RHCabinStop == 2)
            cabinPos = stop2;
        m_RHCabin = LF_RocaHeli_Cabin.Cast(SecretRock_RH_CreatePart("LF_RocaHeli_Cabin", cabinPos, ori));
        if (m_RHCabin)
            m_RHCabin.SR_RH_Setup(this, stop0, stop1, stop2, m_RHCabinStop);

        if (!m_RHInterior || !m_RHShell || !m_RHCap || !m_RHPlatform || !m_RHCabin)
        {
            SecretRock_RH_DeleteParts();
            if (m_RHSpawnAttempts < SecretRock_RH.SPAWN_ATTEMPTS)
            {
                Print("[SecretRock] RocaHeli parts incomplete, retrying attempt=" + m_RHSpawnAttempts.ToString());
                GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(SecretRock_RH_SpawnParts, 5000, false);
            }
            else
            {
                Print("[SecretRock] RocaHeli parts incomplete after " + m_RHSpawnAttempts.ToString() + " attempts; lift and elevator disabled.");
            }
            return;
        }

        SecretRock_RH_SpawnCutters();
        // Infected path through the new collision shell until the pathgraph region is refreshed. Vanilla schedules
        // the refresh 100 ms after the part exists (basebuildingbase.c:905-909, fireplacebase.c:1767).
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(GetGame().UpdatePathgraphRegionByObject, 100, false, this);
        SecretRock_RH.Trace("pathgraph refresh scheduled rock=" + GetPosition().ToString());
        SecretRock_RH_SyncLid();
        SecretRock_RH_FixupVehicles();
        SecretRock_RH_FixupPlayers();
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(SecretRock_RH_FixupVehicles, 10000, false);
        SecretRock_RH.Trace("parts rock=" + GetPosition().ToString() + " ori=" + ori.ToString() + " down=" + m_RHPlatformDown.ToString() + " stop=" + m_RHCabinStop.ToString());
        SecretRock_RH.Trace("parts top=" + top.ToString() + " bottom=" + bottom.ToString() + " stop0=" + stop0.ToString() + " stop2=" + stop2.ToString());
    }

    protected Object SecretRock_RH_CreatePart(string type, vector pos, vector ori)
    {
        int flags = ECE_CREATEPHYSICS | ECE_KEEPHEIGHT | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD;
        Object part = GetGame().CreateObjectEx(type, pos, flags);
        if (!part)
        {
            Print("[SecretRock] RocaHeli could not create " + type);
            return null;
        }
        part.SetOrientation(ori);
        part.SetPosition(pos);
        part.Update();
        return part;
    }

    // Vanilla clutter cutters over the ground floor (memory points cutter6_NN / cutter2_NN, rh_gen_blender.py), set on
    // the terrain under the slab so no grass grows through it. They come and go with the parts, as the garden plot
    // keeps its cutter (P:\scripts\4_world\entities\gardenbase\gardenplot.c:17-21, 26-35).
    protected void SecretRock_RH_SpawnCutters()
    {
        SecretRock_RH_DeleteCutters();
        if (!m_RHCutters)
            m_RHCutters = new array<Object>;
        vector ori = GetOrientation();
        int flags = ECE_KEEPHEIGHT | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD;
        int i;
        int kind;
        string prefix;
        string cutterType;
        string name;
        vector wp;
        Object cutter;
        for (kind = 0; kind < 2; kind++)
        {
            prefix = "cutter6_";
            cutterType = "ClutterCutter6x6";
            if (kind == 1)
            {
                prefix = "cutter2_";
                cutterType = "ClutterCutter2x2";
            }
            for (i = 0; i < 100; i++)
            {
                name = prefix + i.ToStringLen(2);
                if (!MemoryPointExists(name))
                    break;
                wp = ModelToWorld(GetMemoryPointPos(name));
                wp[1] = GetGame().SurfaceY(wp[0], wp[2]);
                cutter = GetGame().CreateObjectEx(cutterType, wp, flags);
                if (!cutter)
                    continue;
                cutter.SetOrientation(ori);
                cutter.SetPosition(wp);
                m_RHCutters.Insert(cutter);
            }
        }
        SecretRock_RH.Trace("cutters " + m_RHCutters.Count().ToString() + " rock=" + GetPosition().ToString());
    }

    protected void SecretRock_RH_DeleteCutters()
    {
        if (!m_RHCutters)
            return;
        foreach (Object oldCutter : m_RHCutters)
        {
            if (oldCutter)
                GetGame().ObjectDelete(oldCutter);
        }
        m_RHCutters.Clear();
    }

    protected void SecretRock_RH_DeleteParts()
    {
        SecretRock_RH_DeleteCutters();
        if (m_RHPlatform)
            GetGame().ObjectDelete(m_RHPlatform);
        if (m_RHCabin)
            GetGame().ObjectDelete(m_RHCabin);
        if (m_RHInterior)
            GetGame().ObjectDelete(m_RHInterior);
        if (m_RHShell)
            GetGame().ObjectDelete(m_RHShell);
        if (m_RHCap)
            GetGame().ObjectDelete(m_RHCap);
        m_RHCap = null;
        m_RHPlatform = null;
        m_RHCabin = null;
        m_RHInterior = null;
        m_RHShell = null;
    }

    // The lid must agree with where the platform is. The restore variant starts open; if the engine did not honour
    // initOpened, the lid makes its 30 s run now and the cycle stays blocked until it settles.
    protected void SecretRock_RH_SyncLid()
    {
        bool lidOpen = IsDoorOpen(SecretRock_RH.DOOR_LID);
        if (m_RHPlatformDown && !lidOpen)
            OpenDoor(SecretRock_RH.DOOR_LID);
        if (!m_RHPlatformDown && lidOpen)
            CloseDoor(SecretRock_RH.DOOR_LID);
        SecretRock_RH.Trace("lid at spawn open=" + lidOpen.ToString() + " opened=" + IsDoorOpened(SecretRock_RH.DOOR_LID).ToString() + " closed=" + IsDoorClosed(SecretRock_RH.DOOR_LID).ToString());
    }

    // Lid collision for a lift at rest: sealed at the top with the platform down, across the hole at the attic floor
    // with the platform up.
    int SecretRock_RH_CapStateFor(bool platformDown)
    {
        if (platformDown)
            return SecretRock_RH.CAP_SEALED;
        return SecretRock_RH.CAP_REST;
    }

    // Server: the platform finished a run and the lid has settled.
    void SecretRock_RH_OnPlatformDone(bool platformDown)
    {
        if (m_RHCap)
            m_RHCap.SR_RH_SetState(SecretRock_RH_CapStateFor(platformDown));
    }

    bool SecretRock_RH_LidBusy()
    {
        return !IsDoorOpened(SecretRock_RH.DOOR_LID) && !IsDoorClosed(SecretRock_RH.DOOR_LID);
    }

    // Platform button (server). Returns "" when the cycle starts, or the reason shown to the player.
    string SecretRock_RH_RequestCycle(bool wantDown)
    {
        if (!m_RHPlatform || !m_RHPlatform.SR_RH_IsReady())
            return "La plataforma no esta lista.";
        if (m_RHPlatform.SR_RH_IsMoving() || SecretRock_RH_LidBusy())
            return "La plataforma ya se esta moviendo.";
        bool goingDown = !m_RHPlatform.SR_RH_IsDown();
        if (goingDown != wantDown)
            return "La plataforma ya esta ahi.";
        if (goingDown && m_RHPlatform.SR_RH_PitOccupied())
            return "La plataforma no baja: hay algo o alguien en el foso.";
        if (!goingDown && m_RHPlatform.SR_RH_LidOccupied())
            return "La plataforma no sube: hay algo o alguien sobre la tapa.";

        // The destination is saved before anything moves: a restart mid-run restores the platform where it was going.
        if (SecretRock_Persistence.OnRocaHeliState(this, goingDown, m_RHCabinStop) == SecretRock_Persistence.SAVE_FAILED)
            return "No se pudo guardar el estado: la plataforma no arranca.";
        m_RHPlatformDown = goingDown;
        if (goingDown)
            OpenDoor(SecretRock_RH.DOOR_LID);
        else
            CloseDoor(SecretRock_RH.DOOR_LID);
        m_RHPlatform.SR_RH_Start(goingDown);
        // The lid starts folding at once: its collision part leaves the hole until the run ends.
        if (m_RHCap)
            m_RHCap.SR_RH_SetState(SecretRock_RH.CAP_AWAY);
        return "";
    }

    // The platform did not leave: the lid goes back and the saved state returns to where the platform is.
    void SecretRock_RH_OnCycleAborted(bool platformDown)
    {
        if (platformDown)
            OpenDoor(SecretRock_RH.DOOR_LID);
        else
            CloseDoor(SecretRock_RH.DOOR_LID);
        m_RHPlatformDown = platformDown;
        if (m_RHCap)
            m_RHCap.SR_RH_SetState(SecretRock_RH_CapStateFor(platformDown));
        if (SecretRock_Persistence.OnRocaHeliState(this, m_RHPlatformDown, m_RHCabinStop) == SecretRock_Persistence.SAVE_FAILED)
            Print("[SecretRock] RocaHeli aborted run could not be saved; placed.json keeps the destination.");
    }

    // Landing call button (server). Returns "" when the cabin comes, or what the player is told: a call at the stop
    // where the cabin already rests opens its doors again and says so.
    string SecretRock_RH_CallCabin(int stop)
    {
        if (!m_RHCabin)
            return "El ascensor no esta listo.";
        if (m_RHCabin.SR_RH_RestsAt(stop))
        {
            m_RHCabin.SR_RH_GoTo(stop);
            return "El ascensor ya esta aqui.";
        }
        return m_RHCabin.SR_RH_GoTo(stop);
    }

    // The cabin saves the destination of each trip before it leaves; false means the save failed.
    bool SecretRock_RH_SaveCabinDestination(int stop)
    {
        if (SecretRock_Persistence.OnRocaHeliState(this, m_RHPlatformDown, stop) == SecretRock_Persistence.SAVE_FAILED)
            return false;
        m_RHCabinStop = stop;
        return true;
    }

    void SecretRock_RH_FixupVehicles()
    {
        if (m_RHPlatform)
            m_RHPlatform.SR_RH_FixupVehicles();
    }

    protected void SecretRock_RH_FixupPlayers()
    {
        array<Man> players = new array<Man>;
        GetGame().GetPlayers(players);
        foreach (Man man : players)
        {
            PlayerBase player = PlayerBase.Cast(man);
            if (player)
                SecretRock_RH_PlaceStranded(player, false);
        }
    }

    bool SecretRock_RH_PlaceStranded(EntityAI ent, bool isVehicle)
    {
        if (m_RHPlatform && m_RHPlatform.SR_RH_PlaceStranded(ent, isVehicle))
            return true;
        if (!isVehicle && m_RHCabin && m_RHCabin.SR_RH_PlaceStranded(ent))
            return true;
        return false;
    }
}

class Land_LF_RocaHeli_Down : Land_LF_RocaHeli
{
    override bool SecretRock_RH_StartsDown()
    {
        return true;
    }
}

class LF_RocaHeli_Interior : House
{
}

// Collision only: the pieces that close the seams of the rock's skin and those behind the ground room's walls. One
// model cannot hold all of the rock's collision pieces (binarize), so they come as a part, with the rock's transform.
class LF_RocaHeli_Shell : House
{
}
