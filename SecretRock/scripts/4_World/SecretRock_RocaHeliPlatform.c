// RocaHeli lift platform: a separate House moved with SetPosition by the server and by every client from one
// synchronized clock, once per frame and only while it moves (in-game spike 2). Characters ride through the
// engine link enabled by animPhysDetachSpeed; vehicles ride with their velocity set from the platform every
// frame (spike 2 mode B). States: 0 up, 1 going down, 2 down, 3 going up. A run lasts as long as the lid (30 s):
// the platform waits while the lid clears the hole, travels, and stays at its end while the lid closes behind it.

class SecretRock_RH_Carried
{
    Transport m_Vehicle;
    vector m_Offset;
}

class LF_RocaHeli_Platform : House
{
    protected bool m_RHReady;
    protected int m_RHRun;
    protected int m_RHState;
    protected float m_RHTime;
    protected float m_RHTopX;
    protected float m_RHTopY;
    protected float m_RHTopZ;
    protected float m_RHBotX;
    protected float m_RHBotY;
    protected float m_RHBotZ;

    protected Land_LF_RocaHeli m_RHRock;
    protected vector m_RHAttic;
    protected float m_RHLocalTime;
    protected int m_RHReceivedAt;
    protected float m_RHSyncAcc;
    protected float m_RHTraceAcc;
    protected bool m_RHQueued;
    protected bool m_RHVehiclesTaken;
    protected bool m_RHArrived;
    protected vector m_RHLastPos;
    protected ref array<ref SecretRock_RH_Carried> m_RHCarried;
    protected ref array<Object> m_RHObjects;
    protected ref array<Man> m_RHPlayers;
    protected ref set<Object> m_RHHits;

    void LF_RocaHeli_Platform()
    {
        m_RHCarried = new array<ref SecretRock_RH_Carried>;
        m_RHObjects = new array<Object>;
        m_RHPlayers = new array<Man>;
        m_RHHits = new set<Object>;
        RegisterNetSyncVariableBool("m_RHReady");
        RegisterNetSyncVariableInt("m_RHRun");
        RegisterNetSyncVariableInt("m_RHState", 0, 3);
        RegisterNetSyncVariableFloat("m_RHTime", 0, 30, 3);
        RegisterNetSyncVariableFloat("m_RHTopX");
        RegisterNetSyncVariableFloat("m_RHTopY");
        RegisterNetSyncVariableFloat("m_RHTopZ");
        RegisterNetSyncVariableFloat("m_RHBotX");
        RegisterNetSyncVariableFloat("m_RHBotY");
        RegisterNetSyncVariableFloat("m_RHBotZ");
    }

    override void EEInit()
    {
        super.EEInit();
        m_RHLastPos = GetPosition();
    }

    override void EEDelete(EntityAI parent)
    {
        SR_RH_Dequeue();
        #ifdef SERVER
        SR_RH_ReleaseVehicles();
        if (GetGame())
            GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(SR_RH_ReleaseButton);
        #endif
        super.EEDelete(parent);
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionSecretRockPlatformDown);
        AddAction(ActionSecretRockPlatformUp);
    }

    override void OnVariablesSynchronized()
    {
        super.OnVariablesSynchronized();
        m_RHLocalTime = m_RHTime;
        m_RHReceivedAt = GetGame().GetTime();
        if (!m_RHReady)
            return;
        if (SR_RH_IsMoving())
        {
            SR_RH_Enqueue();
            return;
        }
        SR_RH_Dequeue();
        SetPosition(SR_RH_PositionAt(m_RHState, 0));
    }

    // Server: called by the rock that created this platform.
    void SR_RH_Setup(Land_LF_RocaHeli rock, vector top, vector bottom, vector attic, bool down)
    {
        m_RHRock = rock;
        m_RHAttic = attic;
        m_RHTopX = top[0];
        m_RHTopY = top[1];
        m_RHTopZ = top[2];
        m_RHBotX = bottom[0];
        m_RHBotY = bottom[1];
        m_RHBotZ = bottom[2];
        m_RHState = 0;
        if (down)
            m_RHState = 2;
        m_RHTime = 0;
        m_RHReady = true;
        SetPosition(SR_RH_PositionAt(m_RHState, 0));
        m_RHLastPos = GetPosition();
        SetSynchDirty();
    }

    bool SR_RH_IsReady()
    {
        return m_RHReady;
    }

    bool SR_RH_IsMoving()
    {
        return m_RHState == 1 || m_RHState == 3;
    }

    bool SR_RH_IsDown()
    {
        return m_RHState == 2;
    }

    // Client and server: the platform button can be offered.
    bool SR_RH_CanOperate()
    {
        return m_RHReady && !SR_RH_IsMoving();
    }

    // Server: platform button.
    string SR_RH_RequestCycle(bool wantDown)
    {
        if (!m_RHRock)
            return "La plataforma no esta lista.";
        return m_RHRock.SecretRock_RH_RequestCycle(wantDown);
    }

    // Server: the button sinks at once and comes back out after PLATFORM_BUTTON_PRESS_MS, also when the cycle is
    // refused. A pending release is removed first, so a second press restarts the timer instead of cutting it short.
    void SR_RH_PressButton()
    {
        SetAnimationPhase("button_press", 1);
        GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(SR_RH_ReleaseButton);
        GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(SR_RH_ReleaseButton, SecretRock_RH.PLATFORM_BUTTON_PRESS_MS, false);
    }

    protected void SR_RH_ReleaseButton()
    {
        SetAnimationPhase("button_press", 0);
    }

    // Server: called by the rock once the lid has started.
    void SR_RH_Start(bool down)
    {
        if (!m_RHReady || SR_RH_IsMoving())
            return;
        m_RHRun++;
        m_RHTime = 0;
        m_RHSyncAcc = 0;
        m_RHTraceAcc = 0;
        m_RHVehiclesTaken = false;
        m_RHArrived = false;
        m_RHState = 3;
        if (down)
            m_RHState = 1;
        m_RHLastPos = GetPosition();
        SR_RH_Enqueue();
        SetSynchDirty();
        SecretRock_RH.Trace("platform start run=" + m_RHRun.ToString() + " state=" + m_RHState.ToString() + " pos=" + GetPosition().ToString());
    }

    float SR_RH_Travel()
    {
        return vector.Distance(Vector(m_RHTopX, m_RHTopY, m_RHTopZ), Vector(m_RHBotX, m_RHBotY, m_RHBotZ));
    }

    float SR_RH_Wait(int state)
    {
        if (state == 1)
            return SecretRock_RH.PLATFORM_DOWN_WAIT_S;
        return SecretRock_RH.PLATFORM_UP_WAIT_S;
    }

    // The run lasts as long as the lid animation, so the button comes back only once the lid has settled.
    float SR_RH_Duration(int state)
    {
        return SecretRock_RH.LID_PERIOD_S;
    }

    vector SR_RH_PositionAt(int state, float t)
    {
        vector top = Vector(m_RHTopX, m_RHTopY, m_RHTopZ);
        vector bottom = Vector(m_RHBotX, m_RHBotY, m_RHBotZ);
        if (state == 0)
            return top;
        if (state == 2)
            return bottom;
        float f = SecretRock_RH.Ease((t - SR_RH_Wait(state)) / SecretRock_RH.PLATFORM_TRAVEL_S);
        if (state == 1)
            return top + (bottom - top) * f;
        return bottom + (top - bottom) * f;
    }

    protected void SR_RH_Enqueue()
    {
        if (m_RHQueued)
            return;
        m_RHQueued = true;
        GetGame().GetUpdateQueue(CALL_CATEGORY_GAMEPLAY).Insert(this.SR_RH_Update);
    }

    protected void SR_RH_Dequeue()
    {
        if (!m_RHQueued)
            return;
        m_RHQueued = false;
        if (GetGame())
            GetGame().GetUpdateQueue(CALL_CATEGORY_GAMEPLAY).Remove(this.SR_RH_Update);
    }

    void SR_RH_Update(float dt)
    {
        #ifdef SERVER
        SR_RH_ServerStep(dt);
        #else
        SR_RH_ClientStep();
        #endif
    }

    protected void SR_RH_ServerStep(float dt)
    {
        if (!SR_RH_IsMoving())
        {
            SR_RH_Dequeue();
            return;
        }
        float waitS = SR_RH_Wait(m_RHState);
        float duration = SR_RH_Duration(m_RHState);
        m_RHTime = Math.Min(m_RHTime + dt, duration);
        if (!m_RHVehiclesTaken && m_RHTime >= waitS)
        {
            // The pit is checked again when the platform is about to leave the top: the lid wait gives 6 s to step in.
            if (m_RHState == 1 && SR_RH_PitOccupied())
            {
                SR_RH_Abort();
                return;
            }
            m_RHVehiclesTaken = true;
            m_RHLastPos = GetPosition();
            SR_RH_TakeVehicles();
        }
        SetPosition(SR_RH_PositionAt(m_RHState, m_RHTime));
        if (m_RHVehiclesTaken && !m_RHArrived)
            SR_RH_CarryVehicles(dt);
        m_RHLastPos = GetPosition();
        SR_RH_Trace(dt);
        if (!m_RHArrived && m_RHTime >= waitS + SecretRock_RH.PLATFORM_TRAVEL_S)
        {
            m_RHArrived = true;
            SR_RH_ReleaseVehicles();
            SecretRock_RH.Trace("platform arrived run=" + m_RHRun.ToString() + " pos=" + GetPosition().ToString());
        }

        if (m_RHTime >= duration)
        {
            if (m_RHState == 1)
                m_RHState = 2;
            else
                m_RHState = 0;
            SR_RH_ReleaseVehicles();
            SR_RH_Dequeue();
            SetSynchDirty();
            SecretRock_RH.Trace("platform done run=" + m_RHRun.ToString() + " state=" + m_RHState.ToString() + " pos=" + GetPosition().ToString());
            if (m_RHRock)
                m_RHRock.SecretRock_RH_OnPlatformDone(m_RHState == 2);
            return;
        }
        m_RHSyncAcc += dt;
        if (m_RHSyncAcc >= SecretRock_RH.SYNC_PERIOD_S)
        {
            m_RHSyncAcc = 0;
            SetSynchDirty();
        }
    }

    protected void SR_RH_ClientStep()
    {
        if (!m_RHReady || !SR_RH_IsMoving())
        {
            SR_RH_Dequeue();
            return;
        }
        float since = (GetGame().GetTime() - m_RHReceivedAt) * 0.001;
        float clientTime = Math.Clamp(m_RHLocalTime + Math.Clamp(since, 0, 0.75), 0, SR_RH_Duration(m_RHState));
        SetPosition(SR_RH_PositionAt(m_RHState, clientTime));
    }

    // Server: the platform stays where it was and the lid goes back. Only a run going down is aborted (see above).
    protected void SR_RH_Abort()
    {
        SecretRock_RH.Trace("platform abort run=" + m_RHRun.ToString() + " pit occupied when leaving the top");
        m_RHState = 0;
        m_RHTime = 0;
        SR_RH_Dequeue();
        SetPosition(SR_RH_PositionAt(m_RHState, 0));
        SetSynchDirty();
        if (m_RHRock)
            m_RHRock.SecretRock_RH_OnCycleAborted(false);
    }

    // The platform is the first surface under the object, so a vehicle parked on the floor beside the hole is not taken.
    protected bool SR_RH_Supports(Object obj)
    {
        vector fromPos = obj.GetPosition() + Vector(0, 1.5, 0);
        vector toPos = obj.GetPosition() - Vector(0, 2.0, 0);
        vector hitPos;
        vector hitDir;
        int hitComponent;
        m_RHHits.Clear();
        DayZPhysics.RaycastRV(fromPos, toPos, hitPos, hitDir, hitComponent, m_RHHits, null, obj, true, false, ObjIntersectGeom);
        if (m_RHHits.Count() == 0)
            return false;
        return m_RHHits.Get(0) == this;
    }

    // The object's origin or any corner of its collision box lies in the hole column between yMin and yMax.
    protected bool SR_RH_TouchesColumn(Object obj, float yMin, float yMax)
    {
        vector modelPos = WorldToModel(obj.GetPosition());
        if (SecretRock_RH.InFootprint(modelPos) && modelPos[1] >= yMin && modelPos[1] <= yMax)
            return true;
        vector box[2];
        if (!obj.GetCollisionBox(box))
            return false;
        int k;
        vector corner;
        for (k = 0; k < 8; k++)
        {
            corner = Vector(box[k & 1][0], box[(k >> 1) & 1][1], box[(k >> 2) & 1][2]);
            modelPos = WorldToModel(obj.ModelToWorld(corner));
            if (SecretRock_RH.InFootprint(modelPos) && modelPos[1] >= yMin && modelPos[1] <= yMax)
                return true;
        }
        return false;
    }

    // Vehicles standing on the platform when it leaves (spike 2 mode B: physics awake, velocity from the platform).
    protected void SR_RH_TakeVehicles()
    {
        m_RHCarried.Clear();
        m_RHObjects.Clear();
        GetGame().GetObjectsAtPosition3D(GetPosition(), 12.0, m_RHObjects, null);
        foreach (Object candidate : m_RHObjects)
        {
            Transport vehicle = Transport.Cast(candidate);
            if (!vehicle)
                continue;
            vector modelPos = WorldToModel(vehicle.GetPosition());
            if (!SecretRock_RH.InFootprint(modelPos) || modelPos[1] < -1.0 || modelPos[1] > 5.0)
                continue;
            if (!SR_RH_Supports(vehicle))
                continue;
            SecretRock_RH_Carried carried = new SecretRock_RH_Carried();
            carried.m_Vehicle = vehicle;
            carried.m_Offset = vehicle.GetPosition() - GetPosition();
            m_RHCarried.Insert(carried);
            dBodyActive(vehicle, ActiveState.ALWAYS_ACTIVE);
            SecretRock_RH.Trace("platform vehicle board type=" + vehicle.GetType() + " offset=" + carried.m_Offset.ToString());
        }
    }

    protected void SR_RH_CarryVehicles(float dt)
    {
        vector platformPos = GetPosition();
        vector platformVel = vector.Zero;
        if (dt > 0)
            platformVel = (platformPos - m_RHLastPos) * (1.0 / dt);
        foreach (SecretRock_RH_Carried carried : m_RHCarried)
        {
            Transport vehicle = carried.m_Vehicle;
            if (!vehicle)
                continue;
            vector target = platformPos + carried.m_Offset;
            vector correction = (target - vehicle.GetPosition()) * SecretRock_RH.VEHICLE_GAIN;
            SetVelocity(vehicle, platformVel + correction);
        }
    }

    protected void SR_RH_ReleaseVehicles()
    {
        foreach (SecretRock_RH_Carried carried : m_RHCarried)
        {
            Transport vehicle = carried.m_Vehicle;
            if (!vehicle)
                continue;
            dBodyActive(vehicle, ActiveState.ACTIVE);
            SetVelocity(vehicle, vector.Zero);
            vehicle.Synchronize();
            SecretRock_RH.Trace("platform vehicle release type=" + vehicle.GetType() + " pos=" + vehicle.GetPosition().ToString());
        }
        m_RHCarried.Clear();
    }

    // Anything in the hole column between yMin and yMax (platform model space).
    protected bool SR_RH_ColumnOccupied(float yMin, float yMax)
    {
        m_RHObjects.Clear();
        float halfH = (yMax - yMin) * 0.5;
        vector center = ModelToWorld(Vector(0, yMin + halfH, 0));
        float radius = Math.Sqrt(SecretRock_RH.HOLE_HALF_X * SecretRock_RH.HOLE_HALF_X + SecretRock_RH.HOLE_HALF_Z * SecretRock_RH.HOLE_HALF_Z + halfH * halfH);
        GetGame().GetObjectsAtPosition3D(center, radius, m_RHObjects, null);
        foreach (Object obj : m_RHObjects)
        {
            if (!SecretRock_RH.IsLooseEntity(obj))
                continue;
            if (!SR_RH_TouchesColumn(obj, yMin, yMax))
                continue;
            SecretRock_RH.Trace("platform blocked by " + obj.GetType() + " pos=" + obj.GetPosition().ToString());
            return true;
        }
        return false;
    }

    // Server, platform up: anything in the hole below it would be crushed on the way down.
    bool SR_RH_PitOccupied()
    {
        float travel = SR_RH_Travel();
        return SR_RH_ColumnOccupied(-(travel + SecretRock_RH.PIT_DEPTH + 0.6), -0.37);
    }

    // Server, platform down: anything on the sealed lid would be left floating when the lid folds away.
    bool SR_RH_LidOccupied()
    {
        float travel = SR_RH_Travel();
        return SR_RH_ColumnOccupied(travel - 0.3, travel + 4.0);
    }

    // Server, after a restart: a character or vehicle saved while riding mid-run is restored inside the hole,
    // under the platform or floating above it. Put it on the platform at the same X/Z. Floor levels (pit and
    // hangar floor, platform top) are left alone. With the platform down the attic floor only exists at the edge of
    // the footprint box, so its height exempts someone there but not deep inside the hole; with the platform up the
    // lid rests across the hole at that height and exempts a character standing on it.
    bool SR_RH_PlaceStranded(EntityAI ent, bool isVehicle)
    {
        if (!ent || !m_RHReady || SR_RH_IsMoving())
            return false;
        vector modelPos = WorldToModel(ent.GetPosition());
        if (!SecretRock_RH.InFootprint(modelPos))
            return false;

        float travel = SR_RH_Travel();
        float y = modelPos[1];
        vector atticLocal = WorldToModel(m_RHAttic);
        float attic = atticLocal[1];
        float clearance = 0.8;
        if (isVehicle)
            clearance = 3.0;
        bool onAttic = !isVehicle && !SecretRock_RH.DeepInHole(modelPos) && y >= attic - 0.3 && y <= attic + clearance;
        // The lid at rest has its top at the attic floor and is 0.15 m thick: feet more than 0.1 m under its top
        // would come back deep inside it or under it.
        bool onLid = !isVehicle && y >= attic - 0.1 && y <= attic + clearance;
        bool stranded = false;
        if (m_RHState == 2)
        {
            if (y >= -1.0 && y < -0.10)
                stranded = true;
            if (y > clearance && y < travel - 0.3 && !onAttic)
                stranded = true;
        }
        else
        {
            float pit = -(travel + SecretRock_RH.PIT_DEPTH);
            if (y >= pit - 1.0 && y < pit - 0.3)
                stranded = true;
            if (y > pit + clearance && y < -0.10 && !onAttic && !onLid)
                stranded = true;
        }
        if (!stranded)
            return false;

        float lift = 0.05;
        if (isVehicle)
        {
            vector box[2];
            if (ent.GetCollisionBox(box))
                lift = 0.1 - box[0][1];
            else
                lift = 1.0;
        }
        vector spot = ModelToWorld(Vector(modelPos[0], lift, modelPos[2]));
        SecretRock_RH.Trace("stranded " + ent.GetType() + " from=" + ent.GetPosition().ToString() + " modelPos=" + modelPos.ToString() + " to=" + spot.ToString());
        ent.SetPosition(spot);
        Transport vehicle = Transport.Cast(ent);
        if (vehicle)
        {
            SetVelocity(vehicle, vector.Zero);
            vehicle.Synchronize();
        }
        return true;
    }

    // Server, after a restart: vehicles stranded in the hole (see SR_RH_PlaceStranded).
    void SR_RH_FixupVehicles()
    {
        if (!m_RHReady || SR_RH_IsMoving())
            return;
        m_RHObjects.Clear();
        float travel = SR_RH_Travel();
        vector center = ModelToWorld(Vector(0, -travel * 0.5, 0));
        if (m_RHState == 2)
            center = ModelToWorld(Vector(0, travel * 0.5, 0));
        float halfH = travel * 0.5 + 1.5;
        float radius = Math.Sqrt(SecretRock_RH.HOLE_HALF_X * SecretRock_RH.HOLE_HALF_X + SecretRock_RH.HOLE_HALF_Z * SecretRock_RH.HOLE_HALF_Z + halfH * halfH);
        GetGame().GetObjectsAtPosition3D(center, radius, m_RHObjects, null);
        foreach (Object obj : m_RHObjects)
        {
            Transport vehicle = Transport.Cast(obj);
            if (vehicle)
                SR_RH_PlaceStranded(vehicle, true);
        }
    }

    // Debug trace while moving: platform height, players within 30 m (link, floor, falling) and vehicles.
    protected void SR_RH_Trace(float dt)
    {
        if (!SecretRock_RH.TraceOn())
            return;
        m_RHTraceAcc += dt;
        if (m_RHTraceAcc < 0.1)
            return;
        m_RHTraceAcc = 0;
        vector pos = GetPosition();
        string head = "platform run=" + m_RHRun.ToString() + " st=" + m_RHState.ToString() + " t=" + m_RHTime.ToString() + " py=" + pos[1].ToString();
        m_RHPlayers.Clear();
        GetGame().GetPlayers(m_RHPlayers);
        foreach (Man man : m_RHPlayers)
        {
            PlayerBase player = PlayerBase.Cast(man);
            if (!player)
                continue;
            vector rel = WorldToModel(player.GetPosition());
            if (rel.Length() > 30)
                continue;
            int linked = 0;
            int falling = 0;
            if (player.PhysicsGetLinkedEntity() == this)
                linked = 1;
            if (player.PhysicsIsFalling(false))
                falling = 1;
            SecretRock_RH.Trace(head + " P rel=" + rel.ToString() + " link=" + linked.ToString() + " fall=" + falling.ToString());
        }
        foreach (SecretRock_RH_Carried carried : m_RHCarried)
        {
            if (carried.m_Vehicle)
                SecretRock_RH.Trace(head + " V " + carried.m_Vehicle.GetType() + " rel=" + WorldToModel(carried.m_Vehicle.GetPosition()).ToString());
        }
    }
}
