modded class MissionServer
{
    // Placed rocks come back at once: a RocaHeli's hangar floor and platform must exist before the saved vehicles
    // parked on them take their first physics step (prueba 3, RH-01). The pass at 2 s is the one the v1 always had;
    // it only binds rocks that already exist.
    override void OnMissionStart()
    {
        super.OnMissionStart();
        SecretRock_RestorePlaced();
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(SecretRock_RestorePlaced, 2000, false);
    }

    // A restore pass still queued would clear the shutdown flag (RestoreAll), and the rocks deleted with the world
    // would then lose their entries.
    override void OnMissionFinish()
    {
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(SecretRock_RestorePlaced);
        SecretRock_Persistence.SetShutdown();
        super.OnMissionFinish();
    }

    // A character saved while riding a RocaHeli platform mid-run comes back inside the hole; put it on the platform.
    override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
    {
        super.InvokeOnConnect(player, identity);
        SecretRock_RH.FixupPlayer(player);
    }

    void SecretRock_RestorePlaced()
    {
        SecretRock_Persistence.RestoreAll();
        if (SecretRock_Persistence.ConsumeRestoreRetry())
        {
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(SecretRock_RestorePlaced, 4000, false);
        }
    }
};
