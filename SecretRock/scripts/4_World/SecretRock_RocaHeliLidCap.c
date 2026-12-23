// RocaHeli lid collision (LF_RocaHeli_LidCap). The animated lid leaves have no collision: the engine does not move
// a leaf's collision while it folds and swings, so the leaves blocked the hole mid-cycle (in-game smoke test 2).
// This invisible part carries the leaves' collision in the two lid rests: across the hole at the attic floor
// (platform up) or 3.09 m higher, sealing the top (platform down). While the lift runs it waits far below.
// The server sets the state; every client places the part from the same synchronized state.

class LF_RocaHeli_LidCap : House
{
    protected bool m_RHReady;
    protected int m_RHCapState;
    protected float m_RHRestX;
    protected float m_RHRestY;
    protected float m_RHRestZ;
    protected float m_RHSealedX;
    protected float m_RHSealedY;
    protected float m_RHSealedZ;

    void LF_RocaHeli_LidCap()
    {
        RegisterNetSyncVariableBool("m_RHReady");
        RegisterNetSyncVariableInt("m_RHCapState", 0, 2);
        RegisterNetSyncVariableFloat("m_RHRestX");
        RegisterNetSyncVariableFloat("m_RHRestY");
        RegisterNetSyncVariableFloat("m_RHRestZ");
        RegisterNetSyncVariableFloat("m_RHSealedX");
        RegisterNetSyncVariableFloat("m_RHSealedY");
        RegisterNetSyncVariableFloat("m_RHSealedZ");
    }

    override void OnVariablesSynchronized()
    {
        super.OnVariablesSynchronized();
        if (!m_RHReady)
            return;
        SetPosition(SR_RH_PositionFor(m_RHCapState));
    }

    // Server: called by the rock that created this part. The part shares the rock origin and orientation.
    void SR_RH_Setup(vector restPos, vector sealedPos, int state)
    {
        m_RHRestX = restPos[0];
        m_RHRestY = restPos[1];
        m_RHRestZ = restPos[2];
        m_RHSealedX = sealedPos[0];
        m_RHSealedY = sealedPos[1];
        m_RHSealedZ = sealedPos[2];
        m_RHReady = true;
        SR_RH_SetState(state);
    }

    // Server: SecretRock_RH.CAP_REST, CAP_SEALED or CAP_AWAY.
    void SR_RH_SetState(int state)
    {
        m_RHCapState = state;
        SetPosition(SR_RH_PositionFor(state));
        SetSynchDirty();
        SecretRock_RH.Trace("lid cap state=" + state.ToString() + " pos=" + GetPosition().ToString());
    }

    int SR_RH_GetState()
    {
        return m_RHCapState;
    }

    vector SR_RH_PositionFor(int state)
    {
        vector rest = Vector(m_RHRestX, m_RHRestY, m_RHRestZ);
        if (state == SecretRock_RH.CAP_SEALED)
            return Vector(m_RHSealedX, m_RHSealedY, m_RHSealedZ);
        if (state == SecretRock_RH.CAP_AWAY)
            return rest - Vector(0, SecretRock_RH.CAP_AWAY_DROP_M, 0);
        return rest;
    }
}
