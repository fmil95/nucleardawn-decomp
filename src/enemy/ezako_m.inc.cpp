/* Compiled as a part of the enemy source of each overlay */

/* Command to shoot, with more shots in the easier levels */
inline void SetShoot(Command* cmd, s32 no)
{
    cmd->no = no;
    switch (GetLevel())
    {
    case 0:
        cmd->unk02 = 6;
        break;
    case 1:
        cmd->unk02 = 2;
        break;
    case 2:
    case 3:
        cmd->unk02 = 1;
        break;
    }
    cmd->unk04 = 1;
    cmd->state = 0;
}

inline s32 IsAtPoint(Enemy* e)
{
    s32 point = e->unk74->unk00;

    return e->unk188 == point;
}

inline void TurnTo(SVec* rot, s32 angle)
{
    s16 diff = angle - rot->vy;

    if (diff > 0x800)
    {
        diff -= 0x1000;
    }
    if (diff < -0x800)
    {
        diff += 0x1000;
    }
    rot->vy += diff;
}

/* Walks back to its sector */
inline void GoHome(Ezako_M* e, Command* cmd)
{
    cmd->unk02 = e->homeSector;
    cmd->no = 0xFFFF;
    cmd->state = 0;
    e->unk3C = 1;
    e->func_8005423C(4, -1);
    e->func_80056A6C(e->sector, e->homeSector);
}

s32 Ezako_M::Think(s32 no, Command* cmd)
{
    s32 result = no;

    switch (mode)
    {
    case eModeDefault:
        DebugPrintColor(64, 0xFFFF, "eModeDefault \n");
        break;
    case eModeSearch:
        DebugPrintColor(64, 0xFFFF, "eModeSearch \n");
        break;
    case eModeAttack:
        DebugPrintColor(64, 0xFFFF, "eModeAttack \n");
        break;
    case eModeSetPosition:
        DebugPrintColor(64, 0xFFFF, "eModeSetPosition \n");
        break;
    case eModeReturn:
        DebugPrintColor(64, 0xFFFF, "eModeReturn \n");
        break;
    case eModeDead:
        DebugPrintColor(64, 0xFFFF, "eModeDead \n");
        break;
    case eModeDebug:
        DebugPrintColor(64, 0xFFFF, "eModeDebug \n");
        break;
    }
    DebugPrintColor(64, 0xFFFF, "Weapon Main:%d Range:%d  %d\n", range, unk230, unk1DC);

    if (no == 1 && cmd->state == 1)
    {
        result = 12;
        unk244 = 0x300;
        wait = 1;
        mode = eModeAttack;
        cmd->no = 2;
        cmd->state = 0;
        attack = 1;
        shots = 0;
    }

    switch (mode)
    {
    case eModeDefault:
        if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            result = 0;
            unk244 = 0x300;
            mode = eModeSearch;
            wait = 2;
            break;
        }
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                result = 0;
                wait = 100;
                cmd->state = 0;
            }
            break;
        case 0:
            if (wait < 0)
            {
                result = 7;
                SetCommand(0, 0, 0, NULL);
                wait = 100;
            }
            else
            {
                wait--;
            }
            break;
        case 7:
            if (wait < 0)
            {
                result = 0;
                wait = 5;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    case eModeSearch:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                result = 9;
                cmd->no = 10;
                cmd->unk02 = unk1DC;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            DebugPrintColor(64, 0xFF00, "eModeSearch %d \n", wait);
            if (cmd->state == -2)
            {
                result = 0;
                wait = 2;
                cmd->state = 0;
            }
            if (unk232 != -1 && unk232 < range && unk246 >= 2)
            {
                result = 0;
                mode = eModeAttack;
                wait = 2;
                cmd->state = 0;
                ResetMotion(64);
            }
            else if (cmd->state == 1)
            {
                result = 0;
                wait = 2;
            }
            break;
        }
        break;
    case eModeAttack:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (unk230 < range * 2)
                {
                    switch (attack)
                    {
                    case 0:
                        result = 12;
                        cmd->no = 2;
                        cmd->state = 0;
                        if (shots >= 2)
                        {
                            attack = 1;
                            shots = 0;
                        }
                        break;
                    case 1:
                        ResetMotion(12);
                        cmd->state = 0;
                        wait = 0;
                        attack = 2;
                    case 2:
                        if (IsDamageEnd())
                        {
                            wait = 6;
                            SetShoot(cmd, 0x3041);
                            if (attack == 1)
                            {
                                cmd->unk02 = volley0;
                                wait = shotWait;
                            }
                            result = 13;
                            attack = 0;
                        }
                        break;
                    }
                }
                else
                {
                    result = 9;
                    cmd->no = 10;
                    cmd->unk02 = unk1DC;
                    cmd->state = 0;
                    wait = 3;
                    attack = 0;
                    shots = 0;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                cmd->state = 0;
                wait = 6;
                switch (D_800CA2E4->unk260->motion)
                {
                case 3:
                case 50:
                case 68:
                    SetShoot(cmd, 0x3041);
                    if (attack == 1)
                    {
                        cmd->unk02 = volley0;
                        wait = shotWait;
                    }
                    result = 13;
                    break;
                default:
                    SetShoot(cmd, 0x3040);
                    if (attack == 1)
                    {
                        cmd->unk02 = volley1;
                        wait = shotWait;
                    }
                    result = 13;
                    break;
                }
            }
            break;
        case 13:
            if (wait < 0 || cmd->state == 1)
            {
                result = 0;
                wait = 0;
                shots++;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (unk232 != -1 && unk232 < 500)
            {
                result = 0;
                unk3C = 0;
                wait = 1;
            }
            else if (IsAtPoint(this))
            {
                result = 0;
                wait = 1;
            }
            else if (cmd->state < -1)
            {
                result = 0;
                wait = 1;
            }
            break;
        }
        break;
    case eModeSetPosition:
        DebugPrintColor(64, 0xFF00, "eModeSetPosition %d \n", wait);
        switch (no)
        {
        case 0:
            if (wait != 0)
            {
                if (abs(unk234) > unk1DE * 8 + 10)
                {
                    if (unk234 > 0)
                    {
                        GetRot()->vy += unk1DE * 8;
                    }
                    else
                    {
                        GetRot()->vy -= unk1DE * 8;
                    }
                    GetRot()->vy %= 4095;
                }
                if (wait == 1)
                {
                    Vec3 p = pos;
                    s32 angle = ratan2(p.x - homePos.x, p.z - homePos.z);
                    TurnTo(GetRot(), angle);
                    ResetMotion(12);
                    cmd->state = 0;
                    wait = 0;
                }
                else
                {
                    wait--;
                }
            }
            else if (IsDamageEnd())
            {
                ResetMotion(0);
                result = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            break;
        case 12:
            if (unk232 > unk1DC)
            {
                result = 9;
                GoHome(this, cmd);
                break;
            }
        case 9:
            DebugPrintColor(64, 0xFF00, "eEmMove %d \n", wait);
            if (unk232 != -1 && unk232 < range / 2)
            {
                result = 0;
                mode = eModeDefault;
                func_8005423C(0, -1);
                wait = 20;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eModeReturn:
        if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            result = 0;
            unk244 = 0x300;
            mode = eModeSearch;
            wait = 10;
            break;
        }
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                result = 9;
                GoHome(this, cmd);
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (IsAtPoint(this))
            {
                result = 0;
                mode = eModeDefault;
                wait = 20;
            }
            break;
        }
        break;
    case eModeDebug:
        DebugPrintColor(64, 255, "mWaitWork  %d\n", wait);
        if (wait != 0)
        {
            if (wait == 1)
            {
                func_8005423C(65, -1);
                wait = 0;
            }
            else
            {
                wait--;
            }
        }
        else if (IsDamageEnd())
        {
            wait = 30;
        }
        break;
    }
    return result;
}
