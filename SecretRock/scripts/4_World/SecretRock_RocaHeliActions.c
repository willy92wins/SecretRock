// RocaHeli actions: the platform button, the elevator call buttons on the landings and the cabin panel. All of them
// need the cursor on the control: the cursor hit must lie within a short distance of the platform button, of the
// nearest landing's call box (on the rock) or of the pressed button (on the cabin panel). Otherwise the platform
// would also answer for a control of another object placed next to it. The server repeats the checks before moving
// anything.

class ActionSecretRockPlatformDown : ActionInteractBase
{
    void ActionSecretRockPlatformDown()
    {
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_OPENDOORFW;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_Text = "Bajar la plataforma";
    }

    override void CreateConditionComponents()
    {
        m_ConditionItem = new CCINone;
        m_ConditionTarget = new CCTCursor(UAMaxDistances.BASEBUILDING);
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!target)
            return false;
        LF_RocaHeli_Platform platform = LF_RocaHeli_Platform.Cast(target.GetObject());
        if (!platform || !platform.SR_RH_CanOperate())
            return false;
        if (platform.SR_RH_IsDown() == SecretRockWantsDown())
            return false;
        if (!SecretRock_RH.NearMemoryPoint(player, platform, "action"))
            return false;
        return SecretRock_RH.CursorNearMemoryPoint(target, platform, "action", SecretRock_RH.PLATFORM_CURSOR_M);
    }

    override void OnStartServer(ActionData action_data)
    {
        super.OnStartServer(action_data);
        if (!action_data.m_Target)
            return;
        LF_RocaHeli_Platform platform = LF_RocaHeli_Platform.Cast(action_data.m_Target.GetObject());
        if (!platform)
            return;
        platform.SR_RH_PressButton();
        string refusal = platform.SR_RH_RequestCycle(SecretRockWantsDown());
        if (refusal != "" && action_data.m_Player)
            action_data.m_Player.MessageStatus(refusal);
    }

    bool SecretRockWantsDown()
    {
        return true;
    }
}

class ActionSecretRockPlatformUp : ActionSecretRockPlatformDown
{
    void ActionSecretRockPlatformUp()
    {
        m_Text = "Subir la plataforma";
    }

    override bool SecretRockWantsDown()
    {
        return false;
    }
}

class ActionSecretRockCallLift : ActionInteractBase
{
    void ActionSecretRockCallLift()
    {
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_OPENDOORFW;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_Text = "Llamar al ascensor";
    }

    override void CreateConditionComponents()
    {
        m_ConditionItem = new CCINone;
        m_ConditionTarget = new CCTCursor(UAMaxDistances.BASEBUILDING);
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!target)
            return false;
        Land_LF_RocaHeli rock = Land_LF_RocaHeli.Cast(target.GetObject());
        if (!rock)
            return false;
        int stop = SecretRock_RH.NearestCallStop(player, rock);
        if (stop < 0)
            return false;
        return SecretRock_RH.CursorNearMemoryPoint(target, rock, "lift_call_" + stop.ToString() + "_action", SecretRock_RH.CALL_CURSOR_M);
    }

    override void OnStartServer(ActionData action_data)
    {
        super.OnStartServer(action_data);
        if (!action_data.m_Target)
            return;
        Land_LF_RocaHeli rock = Land_LF_RocaHeli.Cast(action_data.m_Target.GetObject());
        if (!rock)
            return;
        int stop = SecretRock_RH.NearestCallStop(action_data.m_Player, rock);
        if (stop < 0)
            return;
        string refusal = rock.SecretRock_RH_CallCabin(stop);
        if (refusal != "" && action_data.m_Player)
            action_data.m_Player.MessageStatus(refusal);
    }
}

class ActionSecretRockCabinGo0 : ActionInteractBase
{
    void ActionSecretRockCabinGo0()
    {
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_OPENDOORFW;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
        m_Text = "Ascensor: planta baja";
    }

    override void CreateConditionComponents()
    {
        m_ConditionItem = new CCINone;
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!target)
            return false;
        LF_RocaHeli_Cabin cabin = LF_RocaHeli_Cabin.Cast(target.GetObject());
        if (!cabin || !cabin.SR_RH_CanGoTo(SecretRockStop()))
            return false;
        if (!cabin.SR_RH_HasInside(player))
            return false;
        return cabin.SR_RH_ButtonUnderCursor(target.GetCursorHitPos()) == SecretRockStop();
    }

    override void OnStartServer(ActionData action_data)
    {
        super.OnStartServer(action_data);
        if (!action_data.m_Target)
            return;
        LF_RocaHeli_Cabin cabin = LF_RocaHeli_Cabin.Cast(action_data.m_Target.GetObject());
        if (!cabin)
            return;
        string refusal = cabin.SR_RH_GoTo(SecretRockStop());
        if (refusal != "" && action_data.m_Player)
            action_data.m_Player.MessageStatus(refusal);
    }

    int SecretRockStop()
    {
        return 0;
    }
}

class ActionSecretRockCabinGo1 : ActionSecretRockCabinGo0
{
    void ActionSecretRockCabinGo1()
    {
        m_Text = "Ascensor: hangar";
    }

    override int SecretRockStop()
    {
        return 1;
    }
}

class ActionSecretRockCabinGo2 : ActionSecretRockCabinGo0
{
    void ActionSecretRockCabinGo2()
    {
        m_Text = "Ascensor: buhardilla";
    }

    override int SecretRockStop()
    {
        return 2;
    }
}
