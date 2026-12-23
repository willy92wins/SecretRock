class CfgPatches
{
    class lf_rocaheli
    {
        units[] = {"Land_LF_RocaHeli", "Land_LF_RocaHeli_Down", "LF_RocaHeli_Interior", "LF_RocaHeli_Platform", "LF_RocaHeli_Cabin", "LF_RocaHeli_LidCap", "LF_RocaHeli_Shell"};
        weapons[] = {};
        requiredVersion = 0.1;
        requiredAddons[] = {"DZ_Data", "DZ_Rocks", "DZ_Sounds_Effects"};
    };
};

// Lift click: the landing doors and the cabin door play it on open and close (vanilla fire-mode switch click).
class CfgActionSounds
{
    class SR_RH_LiftClick
    {
        sounds[] = {"SR_RH_LiftClick_1"};
    };
};

class CfgSounds
{
    class default;
    class SR_RH_LiftClick_1: default
    {
        sound[] = {"\DZ\sounds\weapons\generic\fireModeSwitch\firemode_switch_simple_click_01", 0.5, 1, 15};
    };
};

class CfgVehicles
{
    class HouseNoDestruct;

    // RocaHeli hangar rock. The scripts create the interior, the lift platform and the elevator cabin with it.
    // Door order is the index the scripts use (SecretRock_RH): door1 0, lid 1, lift_door_0..2 2..4, window_1..6 5..10.
    // Players get door1 and, from inside the attic, the six windows; the scripts drive the lid and the landing doors.
    // Windows start closed at every server start and are not saved.
    // The lid is one door source for the whole lift cycle (30 s, windows as the in-game tested spike 1):
    // phase 0 = platform up and lid stowed, phase 1 = platform down and lid sealed at the top.
    // The up and down arrows over the three landing doors are hidden selections: the cabin lights them by script.
    class Land_LF_RocaHeli: HouseNoDestruct
    {
        scope = 2;
        displayName = "RocaHeli";
        model = "lf_rocaheli\data\lf_rocaheli.p3d";
        autocenter = 0;
        hiddenSelections[] = {"lift_arrow_up", "lift_arrow_down"};
        hiddenSelectionsMaterials[] = {"lf_rocaheli\data\lift_light_off.rvmat", "lf_rocaheli\data\lift_light_off.rvmat"};
        class Doors
        {
            class door1
            {
                displayName = "Entrada secreta";
                component = "door1";
                soundPos = "door1_action";
                animPeriod = 2.0;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class lid
            {
                displayName = "Tapa";
                component = "lid";
                soundPos = "lid_action";
                animPeriod = 30;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class lift_door_0
            {
                displayName = "Ascensor";
                component = "lift_door_0";
                soundPos = "lift_door_0_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "SR_RH_LiftClick";
                soundClose = "SR_RH_LiftClick";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "SR_RH_LiftClick";
            };
            class lift_door_1
            {
                displayName = "Ascensor";
                component = "lift_door_1";
                soundPos = "lift_door_1_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "SR_RH_LiftClick";
                soundClose = "SR_RH_LiftClick";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "SR_RH_LiftClick";
            };
            class lift_door_2
            {
                displayName = "Ascensor";
                component = "lift_door_2";
                soundPos = "lift_door_2_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "SR_RH_LiftClick";
                soundClose = "SR_RH_LiftClick";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "SR_RH_LiftClick";
            };
            class window_1
            {
                displayName = "Ventana";
                component = "window_1";
                soundPos = "window_1_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_2
            {
                displayName = "Ventana";
                component = "window_2";
                soundPos = "window_2_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_3
            {
                displayName = "Ventana";
                component = "window_3";
                soundPos = "window_3_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_4
            {
                displayName = "Ventana";
                component = "window_4";
                soundPos = "window_4_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_5
            {
                displayName = "Ventana";
                component = "window_5";
                soundPos = "window_5_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_6
            {
                displayName = "Ventana";
                component = "window_6";
                soundPos = "window_6_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
        };
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 10000; };
            };
            class GlobalArmor
            {
                class Projectile
                {
                    class Health { damage = 0; };
                    class Blood { damage = 0; };
                    class Shock { damage = 0; };
                };
                class Melee
                {
                    class Health { damage = 0; };
                    class Blood { damage = 0; };
                    class Shock { damage = 0; };
                };
            };
            class DamageZones
            {
                class door1
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"door1"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class lid
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"lid"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class lift_door_0
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"lift_door_0"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class lift_door_1
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"lift_door_1"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class lift_door_2
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"lift_door_2"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class window_1
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"window_1"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class window_2
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"window_2"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class window_3
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"window_3"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class window_4
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"window_4"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class window_5
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"window_5"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
                class window_6
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"window_6"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
            };
        };
    };

    // Restore variant with the platform down: the lid starts at phase 1 (sealed at the top) instead of animating
    // 30 s at server start. The whole Doors class is restated in the same order so the door indices do not depend
    // on how inherited entries are enumerated.
    class Land_LF_RocaHeli_Down: Land_LF_RocaHeli
    {
        displayName = "RocaHeli (plataforma abajo)";
        class Doors
        {
            class door1
            {
                displayName = "Entrada secreta";
                component = "door1";
                soundPos = "door1_action";
                animPeriod = 2.0;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class lid
            {
                displayName = "Tapa";
                component = "lid";
                soundPos = "lid_action";
                animPeriod = 30;
                initPhase = 1;
                initOpened = 1;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class lift_door_0
            {
                displayName = "Ascensor";
                component = "lift_door_0";
                soundPos = "lift_door_0_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "SR_RH_LiftClick";
                soundClose = "SR_RH_LiftClick";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "SR_RH_LiftClick";
            };
            class lift_door_1
            {
                displayName = "Ascensor";
                component = "lift_door_1";
                soundPos = "lift_door_1_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "SR_RH_LiftClick";
                soundClose = "SR_RH_LiftClick";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "SR_RH_LiftClick";
            };
            class lift_door_2
            {
                displayName = "Ascensor";
                component = "lift_door_2";
                soundPos = "lift_door_2_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "SR_RH_LiftClick";
                soundClose = "SR_RH_LiftClick";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "SR_RH_LiftClick";
            };
            class window_1
            {
                displayName = "Ventana";
                component = "window_1";
                soundPos = "window_1_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_2
            {
                displayName = "Ventana";
                component = "window_2";
                soundPos = "window_2_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_3
            {
                displayName = "Ventana";
                component = "window_3";
                soundPos = "window_3_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_4
            {
                displayName = "Ventana";
                component = "window_4";
                soundPos = "window_4_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_5
            {
                displayName = "Ventana";
                component = "window_5";
                soundPos = "window_5_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
            class window_6
            {
                displayName = "Ventana";
                component = "window_6";
                soundPos = "window_6_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "doorMetalSmallOpen";
                soundClose = "doorMetalSmallClose";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "doorMetalSmallOpenABit";
            };
        };
    };

    // Hangar and attic, created with the rock at its origin and orientation.
    class LF_RocaHeli_Interior: HouseNoDestruct
    {
        scope = 2;
        displayName = "RocaHeli interior";
        model = "lf_rocaheli\data\lf_rocaheli_interior.p3d";
        autocenter = 0;
    };

    // Collision of the lid in its two rests (across the hole at the attic floor, or sealed at the top), placed by
    // script and moved out of the way while the lift runs. Nothing visible: the animated lid has no collision.
    class LF_RocaHeli_LidCap: HouseNoDestruct
    {
        scope = 2;
        displayName = "RocaHeli tapa (colision)";
        model = "lf_rocaheli\data\lf_rocaheli_lidcap.p3d";
        autocenter = 0;
    };

    // Collision only, created with the rock at its origin and orientation: the pieces that close the seams of the
    // rock's skin and those behind the ground room's walls. One model cannot hold all of the rock's collision pieces.
    class LF_RocaHeli_Shell: HouseNoDestruct
    {
        scope = 2;
        displayName = "RocaHeli roca (colision)";
        model = "lf_rocaheli\data\lf_rocaheli_shell.p3d";
        autocenter = 0;
    };

    // Lift platform, moved by script. animPhysDetachSpeed lets the character controller link to it while it
    // moves (in-game tested spike 2).
    // button_press sinks the pedestal button while a press is shown.
    class LF_RocaHeli_Platform: HouseNoDestruct
    {
        scope = 2;
        displayName = "RocaHeli plataforma";
        model = "lf_rocaheli\data\lf_rocaheli_platform.p3d";
        autocenter = 0;
        animPhysDetachSpeed = 100;
        class AnimationSources
        {
            class button_press
            {
                source = "user";
                animPeriod = 0.2;
                initPhase = 0;
            };
        };
    };

    // Elevator cabin, moved by script between the three landings; only the scripts open its door.
    // The three panel buttons are hidden selections: the scripts light the current stop and the destination.
    class LF_RocaHeli_Cabin: HouseNoDestruct
    {
        scope = 2;
        displayName = "RocaHeli ascensor";
        model = "lf_rocaheli\data\lf_rocaheli_cabin.p3d";
        autocenter = 0;
        animPhysDetachSpeed = 100;
        hiddenSelections[] = {"button_0", "button_1", "button_2"};
        hiddenSelectionsMaterials[] = {"lf_rocaheli\data\lift_light_off.rvmat", "lf_rocaheli\data\lift_light_off.rvmat", "lf_rocaheli\data\lift_light_off.rvmat"};
        class Doors
        {
            class cabin_door
            {
                displayName = "Ascensor";
                component = "cabin_door";
                soundPos = "door_action";
                animPeriod = 1.5;
                initPhase = 0;
                initOpened = 0;
                soundOpen = "SR_RH_LiftClick";
                soundClose = "SR_RH_LiftClick";
                soundLocked = "doorMetalSmallRattle";
                soundOpenABit = "SR_RH_LiftClick";
            };
        };
        class DamageSystem
        {
            class GlobalHealth
            {
                class Health { hitpoints = 10000; };
            };
            class GlobalArmor
            {
                class Projectile
                {
                    class Health { damage = 0; };
                    class Blood { damage = 0; };
                    class Shock { damage = 0; };
                };
                class Melee
                {
                    class Health { damage = 0; };
                    class Blood { damage = 0; };
                    class Shock { damage = 0; };
                };
            };
            class DamageZones
            {
                class cabin_door
                {
                    class Health { hitpoints = 10000; transferToGlobalCoef = 0; };
                    componentNames[] = {"cabin_door"};
                    fatalInjuryCoef = -1;
                    class ArmorType
                    {
                        class Projectile { class Health { damage = 0; }; };
                        class Melee { class Health { damage = 0; }; };
                    };
                };
            };
        };
    };
};
