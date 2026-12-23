modded class BuildingBase
{
    override void OnDoorOpenFinish(DoorFinishParams params)
    {
        super.OnDoorOpenFinish(params);
        #ifdef SERVER
        SecretRock_Persistence.OnDoorChanged(this, params.param1);
        #endif
    }

    override void OnDoorCloseFinish(DoorFinishParams params)
    {
        super.OnDoorCloseFinish(params);
        #ifdef SERVER
        SecretRock_Persistence.OnDoorChanged(this, params.param1);
        #endif
    }
};
