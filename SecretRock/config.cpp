class CfgPatches
{
    class SecretRock
    {
        units[] = {"SecretRock_VanillaMonolith2_Kit", "SecretRock_Monolith4Secure_Kit", "SecretRock_VanillaMonolith1_Kit", "SecretRock_RocaHeli_Kit"};
        weapons[] = {};
        requiredVersion = 0.1;
        requiredAddons[] = {"DZ_Data", "DZ_Scripts", "lf_vanilla_monolith2", "lf_monolith4secure", "lf_vanilla_monolith1", "lf_rocaheli"};
    };
};

class CfgMods
{
    class SecretRock
    {
        dir = "SecretRock";
        picture = "";
        action = "";
        hideName = 0;
        hidePicture = 0;
        name = "SecretRock";
        prefix = "SecretRock";
        author = "La Frontera";
        version = "1.0";
        type = "mod";
        dependencies[] = {"World", "Mission"};
        class defs
        {
            class worldScriptModule
            {
                value = "";
                files[] = {"SecretRock/scripts/4_World"};
            };
            class missionScriptModule
            {
                value = "";
                files[] = {"SecretRock/scripts/5_Mission"};
            };
        };
    };
};

class CfgVehicles
{
    class Inventory_Base;
    class HouseNoDestruct;
    class SecretRock_Holo_VanillaMonolith1 : HouseNoDestruct
    {
        scope = 1;
        displayName = "This is a hologram";
        model = "lf_vanilla_monolith1\data\lf_vanilla_monolith1.p3d";
        autocenter = 0;
        hologramMaterial = "wooden_case";
        hologramMaterialPath = "dz\gear\camping\data";
        hiddenSelections[] = {"placing"};
        hiddenSelectionsTextures[] = {""};
        hiddenSelectionsMaterials[] = {""};
    };
    class SecretRock_Holo_VanillaMonolith2 : HouseNoDestruct
    {
        scope = 1;
        displayName = "This is a hologram";
        model = "lf_vanilla_monolith2\data\lf_vanilla_monolith2.p3d";
        autocenter = 0;
        hologramMaterial = "wooden_case";
        hologramMaterialPath = "dz\gear\camping\data";
        hiddenSelections[] = {"placing"};
        hiddenSelectionsTextures[] = {""};
        hiddenSelectionsMaterials[] = {""};
    };
    class SecretRock_Holo_Monolith4Secure : HouseNoDestruct
    {
        scope = 1;
        displayName = "This is a hologram";
        model = "lf_monolith4secure\data\lf_monolith4secure.p3d";
        autocenter = 0;
        hologramMaterial = "wooden_case";
        hologramMaterialPath = "dz\gear\camping\data";
        hiddenSelections[] = {"placing"};
        hiddenSelectionsTextures[] = {""};
        hiddenSelectionsMaterials[] = {""};
    };
    class SecretRock_Holo_RocaHeli : HouseNoDestruct
    {
        scope = 1;
        displayName = "This is a hologram";
        model = "lf_rocaheli\data\lf_rocaheli.p3d";
        autocenter = 0;
        hologramMaterial = "wooden_case";
        hologramMaterialPath = "dz\gear\camping\data";
        hiddenSelections[] = {"placing"};
        hiddenSelectionsTextures[] = {""};
        hiddenSelectionsMaterials[] = {""};
    };
    class SecretRock_VanillaMonolith1_Kit : Inventory_Base
    {
        scope = 2;
        displayName = "Monolith 1 kit";
        descriptionShort = "Places the vanilla monolith 1 shelter. Spawn only.";
        model = "\SecretRock\data\kits\lf_kit_box.p3d";
        weight = 5000;
        itemSize[] = {5, 3};
        rotationFlags = 2;
        itemBehaviour = 2;
        canBeDigged = 0;
        carveNavmesh = 1;
        physLayer = "item_small";
        projectionTypename = "SecretRock_Holo_VanillaMonolith1";
    };
    class SecretRock_VanillaMonolith2_Kit : Inventory_Base
    {
        scope = 2;
        displayName = "Monolith 2 kit";
        descriptionShort = "Places the vanilla monolith shelter. Spawn only.";
        model = "\SecretRock\data\kits\lf_kit_box.p3d";
        weight = 5000;
        itemSize[] = {5, 3};
        rotationFlags = 2;
        itemBehaviour = 2;
        canBeDigged = 0;
        carveNavmesh = 1;
        physLayer = "item_small";
        projectionTypename = "SecretRock_Holo_VanillaMonolith2";
    };
    class SecretRock_Monolith4Secure_Kit : Inventory_Base
    {
        scope = 2;
        displayName = "Monolith 4 kit";
        descriptionShort = "Places the Monolith 4 shelter. Spawn only.";
        model = "\SecretRock\data\kits\lf_kit_box.p3d";
        weight = 5000;
        itemSize[] = {5, 3};
        rotationFlags = 2;
        itemBehaviour = 2;
        canBeDigged = 0;
        carveNavmesh = 1;
        physLayer = "item_small";
        projectionTypename = "SecretRock_Holo_Monolith4Secure";
    };
    class SecretRock_RocaHeli_Kit : Inventory_Base
    {
        scope = 2;
        displayName = "RocaHeli kit";
        descriptionShort = "Places the RocaHeli hangar rock, with its lift platform and elevator. Spawn only.";
        model = "\SecretRock\data\kits\lf_kit_box.p3d";
        weight = 5000;
        itemSize[] = {5, 3};
        rotationFlags = 2;
        itemBehaviour = 2;
        canBeDigged = 0;
        carveNavmesh = 1;
        physLayer = "item_small";
        projectionTypename = "SecretRock_Holo_RocaHeli";
    };
};
