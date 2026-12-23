modded class ActionConstructor
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);
        actions.Insert(SecretRock_ActionPlaceGeneric);
        actions.Insert(ActionSecretRockPlatformDown);
        actions.Insert(ActionSecretRockPlatformUp);
        actions.Insert(ActionSecretRockCallLift);
        actions.Insert(ActionSecretRockCabinGo0);
        actions.Insert(ActionSecretRockCabinGo1);
        actions.Insert(ActionSecretRockCabinGo2);
    }
};
