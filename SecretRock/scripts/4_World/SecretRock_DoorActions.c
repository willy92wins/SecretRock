// Players open and close door1 on our rocks and, from inside the attic, the RocaHeli windows; the RocaHeli lid,
// landing doors and cabin door move by script.
modded class ActionOpenDoors
{
    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (target)
        {
            Land_LF_RocaHeli roca;
            int window;
            if (Class.CastTo(roca, target.GetObject()))
            {
                window = SecretRock_RH.TargetWindow(target);
                if (window > 0)
                {
                    if (!SecretRock_RH.InsideOfWindow(player, roca, window))
                    {
                        return false;
                    }

                    return super.ActionCondition(player, target, item);
                }
            }

            SecretRock_PlacedRock rock;
            if (Class.CastTo(rock, target.GetObject()))
            {
                if (!SecretRock_PlacedRock.SecretRock_IsOpenTarget(target))
                {
                    return false;
                }
            }

            LF_RocaHeli_Cabin cabin;
            if (Class.CastTo(cabin, target.GetObject()))
            {
                return false;
            }
        }

        return super.ActionCondition(player, target, item);
    }
};

modded class ActionCloseDoors
{
    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (target)
        {
            Land_LF_RocaHeli roca;
            int window;
            if (Class.CastTo(roca, target.GetObject()))
            {
                window = SecretRock_RH.TargetWindow(target);
                if (window > 0)
                {
                    if (!SecretRock_RH.InsideOfWindow(player, roca, window))
                    {
                        return false;
                    }

                    return super.ActionCondition(player, target, item);
                }
            }

            SecretRock_PlacedRock rock;
            if (Class.CastTo(rock, target.GetObject()))
            {
                if (!SecretRock_PlacedRock.SecretRock_IsCloseTarget(target))
                {
                    return false;
                }
            }

            LF_RocaHeli_Cabin cabin;
            if (Class.CastTo(cabin, target.GetObject()))
            {
                return false;
            }
        }

        return super.ActionCondition(player, target, item);
    }
};
