// RocaHeli elevator cabin: a separate House moved like the lift platform (one synchronized clock, SetPosition
// every frame while it moves) between three stops. A trip closes the cabin door and the landing door, waits for
// them, travels with a cosine profile and opens both doors at the destination. Doors stay open while it rests.

class LF_RocaHeli_Cabin : House
{
    protected bool m_RHReady;
    protected bool m_RHMoving;
    protected int m_RHRun;
    protected int m_RHFrom;
    protected int m_RHTo;
    protected float m_RHTime;
    protected float m_RHStop0X;
    protected float m_RHStop0Y;
    protected float m_RHStop0Z;
    protected float m_RHStop1X;
    protected float m_RHStop1Y;
    protected float m_RHStop1Z;
    protected float m_RHStop2X;
    protected float m_RHStop2Y;
    protected float m_RHStop2Z;

    protected Land_LF_RocaHeli m_RHRock;
    protected float m_RHLocalTime;
    protected int m_RHReceivedAt;
    protected float m_RHSyncAcc;
    protected bool m_RHQueued;

    // Client only: panel button lamps and the landing arrows on the rock. The button members hold the last material
    // applied to each button ("" until then), m_RHArrowState is the last arrow state shown (-1 until then).
    protected string m_RHButtonMat0;
    protected string m_RHButtonMat1;
    protected string m_RHButtonMat2;
    protected bool m_RHBlinkOn;
    protected Land_LF_RocaHeli m_RHClientRock;
    protected int m_RHArrowState;
    protected ref array<Object> m_RHNearby;

    void LF_RocaHeli_Cabin()
    {
        m_RHArrowState = -1;
        RegisterNetSyncVariableBool("m_RHReady");
        RegisterNetSyncVariableBool("m_RHMoving");
        RegisterNetSyncVariableInt("m_RHRun");
        RegisterNetSyncVariableInt("m_RHFrom", 0, 2);
        RegisterNetSyncVariableInt("m_RHTo", 0, 2);
        RegisterNetSyncVariableFloat("m_RHTime", 0, 40, 3);
        RegisterNetSyncVariableFloat("m_RHStop0X");
        RegisterNetSyncVariableFloat("m_RHStop0Y");
        RegisterNetSyncVariableFloat("m_RHStop0Z");
        RegisterNetSyncVariableFloat("m_RHStop1X");
        RegisterNetSyncVariableFloat("m_RHStop1Y");
        RegisterNetSyncVariableFloat("m_RHStop1Z");
        RegisterNetSyncVariableFloat("m_RHStop2X");
        RegisterNetSyncVariableFloat("m_RHStop2Y");
        RegisterNetSyncVariableFloat("m_RHStop2Z");
    }

    override void EEDelete(EntityAI parent)
    {
        SR_RH_Dequeue();
        super.EEDelete(parent);
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionSecretRockCabinGo0);
        AddAction(ActionSecretRockCabinGo1);
        AddAction(ActionSecretRockCabinGo2);
    }

    // The cabin door only moves by script.
    override int GetLockCompatibilityType(int doorIdx)
    {
        return 0;
    }

    override void OnVariablesSynchronized()
    {
        super.OnVariablesSynchronized();
        m_RHLocalTime = m_RHTime;
        m_RHReceivedAt = GetGame().GetTime();
        if (!m_RHReady)
            return;
        if (m_RHMoving)
        {
            SR_RH_Enqueue();
        }
        else
        {
            SR_RH_Dequeue();
            SetPosition(SR_RH_StopPos(m_RHFrom));
        }
        if (!GetGame().IsDedicatedServer())
        {
            SR_RH_UpdateLights();
            SR_RH_UpdateArrows();
        }
    }

    // Server: called by the rock that created this cabin.
    void SR_RH_Setup(Land_LF_RocaHeli rock, vector stop0, vector stop1, vector stop2, int stop)
    {
        m_RHRock = rock;
        m_RHStop0X = stop0[0];
        m_RHStop0Y = stop0[1];
        m_RHStop0Z = stop0[2];
        m_RHStop1X = stop1[0];
        m_RHStop1Y = stop1[1];
        m_RHStop1Z = stop1[2];
        m_RHStop2X = stop2[0];
        m_RHStop2Y = stop2[1];
        m_RHStop2Z = stop2[2];
        m_RHFrom = stop;
        m_RHTo = stop;
        m_RHMoving = false;
        m_RHTime = 0;
        m_RHReady = true;
        SetPosition(SR_RH_StopPos(stop));
        SetSynchDirty();
        SR_RH_OpenDoors(stop);
    }

    vector SR_RH_StopPos(int stop)
    {
        if (stop == 1)
            return Vector(m_RHStop1X, m_RHStop1Y, m_RHStop1Z);
        if (stop == 2)
            return Vector(m_RHStop2X, m_RHStop2Y, m_RHStop2Z);
        return Vector(m_RHStop0X, m_RHStop0Y, m_RHStop0Z);
    }

    float SR_RH_TravelTime()
    {
        float distance = vector.Distance(SR_RH_StopPos(m_RHFrom), SR_RH_StopPos(m_RHTo));
        return Math.Max(SecretRock_RH.CABIN_MIN_TRAVEL_S, distance / SecretRock_RH.CABIN_SPEED_MPS);
    }

    float SR_RH_Duration()
    {
        return SecretRock_RH.CABIN_DOOR_WAIT_S + SR_RH_TravelTime();
    }

    vector SR_RH_PositionAt(float t)
    {
        vector fromPos = SR_RH_StopPos(m_RHFrom);
        if (!m_RHMoving)
            return fromPos;
        vector toPos = SR_RH_StopPos(m_RHTo);
        float f = SecretRock_RH.Ease((t - SecretRock_RH.CABIN_DOOR_WAIT_S) / SR_RH_TravelTime());
        return fromPos + (toPos - fromPos) * f;
    }

    // Client and server: the panel can offer a trip to this stop.
    bool SR_RH_CanGoTo(int stop)
    {
        return m_RHReady && !m_RHMoving && stop != m_RHFrom && stop >= 0 && stop < SecretRock_RH.STOP_COUNT;
    }

    // Client and server: the cabin rests at this stop.
    bool SR_RH_RestsAt(int stop)
    {
        return m_RHReady && !m_RHMoving && stop == m_RHFrom;
    }

    // Client and server: the player stands inside the cabin (its floor box, doorway included). Offering a trip also
    // needs the cursor on the destination button (SR_RH_ButtonUnderCursor), not just on any part of the cabin.
    bool SR_RH_HasInside(PlayerBase player)
    {
        if (!player)
            return false;
        vector rel = WorldToModel(player.GetPosition());
        if (Math.AbsFloat(rel[0]) > 0.82 || Math.AbsFloat(rel[2]) > 0.80)
            return false;
        return rel[1] > -0.30 && rel[1] < 1.50;
    }

    // Client and server: the panel button whose face the cursor hit lies on (within BUTTON_CURSOR_M of the memory
    // point), or -1 when the cursor rests on no button. Missing memory points are skipped.
    int SR_RH_ButtonUnderCursor(vector cursorPos)
    {
        int best = -1;
        float bestDist = SecretRock_RH.BUTTON_CURSOR_M;
        int k;
        string point;
        float dist;
        for (k = 0; k < SecretRock_RH.STOP_COUNT; k++)
        {
            point = "button_" + k.ToString() + "_pos";
            if (!MemoryPointExists(point))
                continue;
            dist = vector.Distance(cursorPos, ModelToWorld(GetMemoryPointPos(point)));
            if (dist <= bestDist)
            {
                bestDist = dist;
                best = k;
            }
        }
        return best;
    }

    // Server: panel and landing call buttons. Returns "" when the trip starts, or the reason shown to the player.
    // A call to the stop where the cabin rests opens its doors again. The destination is saved before leaving.
    string SR_RH_GoTo(int stop)
    {
        if (!m_RHReady || stop < 0 || stop >= SecretRock_RH.STOP_COUNT)
            return "El ascensor no esta listo.";
        if (m_RHMoving)
            return "El ascensor esta en marcha.";
        if (stop == m_RHFrom)
        {
            SR_RH_OpenDoors(stop);
            return "";
        }
        if (m_RHRock && !m_RHRock.SecretRock_RH_SaveCabinDestination(stop))
            return "No se pudo guardar el estado: el ascensor no arranca.";
        m_RHRun++;
        m_RHTo = stop;
        m_RHMoving = true;
        m_RHTime = 0;
        m_RHSyncAcc = 0;
        CloseDoor(0);
        if (m_RHRock)
            m_RHRock.CloseDoor(SecretRock_RH.DOOR_LIFT_FIRST + m_RHFrom);
        SR_RH_Enqueue();
        SetSynchDirty();
        SecretRock_RH.Trace("cabin start run=" + m_RHRun.ToString() + " from=" + m_RHFrom.ToString() + " to=" + m_RHTo.ToString());
        return "";
    }

    protected void SR_RH_OpenDoors(int stop)
    {
        if (!IsDoorOpen(0))
            OpenDoor(0);
        if (m_RHRock && !m_RHRock.IsDoorOpen(SecretRock_RH.DOOR_LIFT_FIRST + stop))
            m_RHRock.OpenDoor(SecretRock_RH.DOOR_LIFT_FIRST + stop);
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
        if (!m_RHMoving)
        {
            SR_RH_Dequeue();
            return;
        }
        float duration = SR_RH_Duration();
        m_RHTime = Math.Min(m_RHTime + dt, duration);
        SetPosition(SR_RH_PositionAt(m_RHTime));
        if (m_RHTime >= duration)
        {
            m_RHFrom = m_RHTo;
            m_RHMoving = false;
            m_RHTime = 0;
            SetPosition(SR_RH_StopPos(m_RHFrom));
            SR_RH_Dequeue();
            SetSynchDirty();
            SR_RH_OpenDoors(m_RHFrom);
            SecretRock_RH.Trace("cabin done run=" + m_RHRun.ToString() + " stop=" + m_RHFrom.ToString() + " pos=" + GetPosition().ToString());
            return;
        }
        m_RHSyncAcc += dt;
        if (m_RHSyncAcc >= SecretRock_RH.SYNC_PERIOD_S)
        {
            m_RHSyncAcc = 0;
            SetSynchDirty();
        }
    }

    // Server, after a restart: a character saved inside the cabin mid-trip comes back in the shaft. Put it in the
    // cabin, which rests at the trip's destination. The landings lie outside the shaft footprint, so inside it the
    // cabin floor is the only floor.
    bool SR_RH_PlaceStranded(EntityAI ent)
    {
        if (!ent || !m_RHReady || m_RHMoving)
            return false;
        vector modelPos = WorldToModel(ent.GetPosition());
        if (Math.AbsFloat(modelPos[0]) > 0.7 || Math.AbsFloat(modelPos[2]) > 0.7)
            return false;
        vector here = SR_RH_StopPos(m_RHFrom);
        vector stopPos = SR_RH_StopPos(0);
        float lowest = stopPos[1] - here[1];
        stopPos = SR_RH_StopPos(2);
        float highest = stopPos[1] - here[1];
        if (modelPos[1] < lowest - 0.5 || modelPos[1] > highest + 2.6)
            return false;
        if (modelPos[1] >= -0.3 && modelPos[1] <= 0.8)
            return false;
        vector spot = ModelToWorld(Vector(modelPos[0], 0.05, modelPos[2]));
        SecretRock_RH.Trace("stranded in shaft " + ent.GetType() + " from=" + ent.GetPosition().ToString() + " to=" + spot.ToString());
        ent.SetPosition(spot);
        return true;
    }

    protected void SR_RH_ClientStep()
    {
        if (!m_RHReady || !m_RHMoving)
        {
            SR_RH_Dequeue();
            return;
        }
        int now = GetGame().GetTime();
        float since = (now - m_RHReceivedAt) * 0.001;
        float clientTime = Math.Clamp(m_RHLocalTime + Math.Clamp(since, 0, 0.75), 0, SR_RH_Duration());
        SetPosition(SR_RH_PositionAt(clientTime));
        bool on = ((now / SecretRock_RH.BUTTON_BLINK_MS) % 2) == 0;
        if (on != m_RHBlinkOn)
        {
            m_RHBlinkOn = on;
            SR_RH_UpdateLights();
        }
    }

    // Client: paint the panel buttons. Green at the stop the cabin rests at, amber blinking at the destination while
    // it moves, dark otherwise. A material is applied only when it differs from the last one applied to that button,
    // and only when the model has the selection.
    protected void SR_RH_UpdateLights()
    {
        int k;
        int idx;
        string mat;
        string last;
        for (k = 0; k < SecretRock_RH.STOP_COUNT; k++)
        {
            mat = SecretRock_RH.LIGHT_OFF_RVMAT;
            if (!m_RHMoving && k == m_RHFrom)
                mat = SecretRock_RH.LIGHT_GREEN_RVMAT;
            if (m_RHMoving && k == m_RHTo && m_RHBlinkOn)
                mat = SecretRock_RH.LIGHT_AMBER_RVMAT;
            last = m_RHButtonMat0;
            if (k == 1)
                last = m_RHButtonMat1;
            if (k == 2)
                last = m_RHButtonMat2;
            if (last == mat)
                continue;
            idx = GetHiddenSelectionIndex("button_" + k.ToString());
            if (idx < 0)
                continue;
            SetObjectMaterial(idx, mat);
            if (k == 0)
                m_RHButtonMat0 = mat;
            if (k == 1)
                m_RHButtonMat1 = mat;
            if (k == 2)
                m_RHButtonMat2 = mat;
        }
    }

    // Client: the arrows on the rock show where the cabin is heading. The server-side m_RHRock is not set on the
    // client, so the rock is searched once around the cabin and cached; a failed search is retried on the next sync.
    protected void SR_RH_UpdateArrows()
    {
        if (!m_RHClientRock)
        {
            if (!m_RHNearby)
                m_RHNearby = new array<Object>;
            m_RHNearby.Clear();
            GetGame().GetObjectsAtPosition(GetPosition(), 20.0, m_RHNearby, null);
            Land_LF_RocaHeli found = null;
            Land_LF_RocaHeli rock;
            float bestDist = -1.0;
            float dist;
            int i;
            for (i = 0; i < m_RHNearby.Count(); i++)
            {
                rock = Land_LF_RocaHeli.Cast(m_RHNearby.Get(i));
                if (!rock)
                    continue;
                dist = vector.Distance(GetPosition(), rock.GetPosition());
                if (bestDist < 0 || dist < bestDist)
                {
                    bestDist = dist;
                    found = rock;
                }
            }
            m_RHClientRock = found;
            if (!m_RHClientRock)
                return;
            // A rock streamed in again is a new object with the default materials: paint it whatever the last state.
            m_RHArrowState = -1;
        }
        int state = 0;
        if (m_RHMoving)
        {
            if (SR_RH_StopPos(m_RHTo)[1] > SR_RH_StopPos(m_RHFrom)[1])
                state = 1;
            else
                state = 2;
        }
        if (state == m_RHArrowState)
            return;
        string upMat = SecretRock_RH.LIGHT_OFF_RVMAT;
        if (state == 1)
            upMat = SecretRock_RH.LIGHT_AMBER_RVMAT;
        string downMat = SecretRock_RH.LIGHT_OFF_RVMAT;
        if (state == 2)
            downMat = SecretRock_RH.LIGHT_AMBER_RVMAT;
        int idxUp = m_RHClientRock.GetHiddenSelectionIndex("lift_arrow_up");
        if (idxUp >= 0)
            m_RHClientRock.SetObjectMaterial(idxUp, upMat);
        int idxDown = m_RHClientRock.GetHiddenSelectionIndex("lift_arrow_down");
        if (idxDown >= 0)
            m_RHClientRock.SetObjectMaterial(idxDown, downMat);
        m_RHArrowState = state;
    }
}
