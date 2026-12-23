class SecretRock_VanillaMonolith1_Kit : SecretRock_KitBaseDeployable
{
    override string SecretRock_GetSpawnClassname()
    {
        return "Land_LF_VanillaMonolith1";
    }

    override string SecretRock_GetHologramClassname()
    {
        return "SecretRock_Holo_VanillaMonolith1";
    }

    override float SecretRock_GetHologramLookPushMeters()
    {
        return 1.0;
    }
};

class SecretRock_VanillaMonolith2_Kit : SecretRock_KitBaseDeployable
{
    override string SecretRock_GetSpawnClassname()
    {
        return "Land_LF_VanillaMonolith2";
    }

    override string SecretRock_GetHologramClassname()
    {
        return "SecretRock_Holo_VanillaMonolith2";
    }
};

class SecretRock_Monolith4Secure_Kit : SecretRock_KitBaseDeployable
{
    override string SecretRock_GetSpawnClassname()
    {
        return "Land_LF_Monolith4Secure";
    }

    override string SecretRock_GetHologramClassname()
    {
        return "SecretRock_Holo_Monolith4Secure";
    }

    override float SecretRock_GetHologramLookPushMeters()
    {
        return 1.0;
    }
};

// RocaHeli: the lift shaft must stay vertical, so the rock is placed upright (yaw only).
class SecretRock_RocaHeli_Kit : SecretRock_KitBaseDeployable
{
    override string SecretRock_GetSpawnClassname()
    {
        return "Land_LF_RocaHeli";
    }

    override string SecretRock_GetHologramClassname()
    {
        return "SecretRock_Holo_RocaHeli";
    }

    override float SecretRock_GetHologramLookPushMeters()
    {
        return 1.0;
    }

    override bool SecretRock_PlaceUpright()
    {
        return true;
    }

    override bool SecretRock_HasSiteFit()
    {
        return true;
    }

    // Height from the site (SecretRock_RHSite): the terrain stays under the ground floor and over the skin's edge.
    override bool SecretRock_FitPlaced(EntityAI placed, out string reason)
    {
        float baseY;
        if (!SecretRock_RHSite.Fit(placed, baseY, reason))
            return false;
        vector p = placed.GetPosition();
        p[1] = baseY;
        placed.SetPosition(p);
        placed.Update();
        return true;
    }
};
