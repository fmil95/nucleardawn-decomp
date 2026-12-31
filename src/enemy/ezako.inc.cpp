/* Compiled as a part of the enemy source of each overlay */

/* The player went to another area */
inline s32 IsPlayerAway(Ezako* e) { return e->param->unk0A != 0 && e->homeArea != D_800CA2E4->unk260->collider.unk1A; }
inline s32 IsLucky(Ezako* e) { return (e->func_800A8500() & 1) && rand() < 0x800; }
inline s32 IsJump(Ezako* e) { return !(e->unk2B6 & 1) && D_800CA2E4->func_80063BD0(&e->collider) > 0 && rand() < 0x2000; }

s32 Ezako::Think(s32 no, Command* cmd)
{
    s32 result = no;

    s32 n = wait;
    wait = n <= 0 ? ((u32)n >> 31) + n : n - 1;
    if (result == 0x100 || result == 1)
    {
        wait = 0;
        state = 3;
    }
    else if (result == 5 && unk246 >= 2 && unk230 < unk2A4)
    {
        wait = 0;
    }
    else if (result == 9 && unk246 == 3 && unk230 < unk2A4)
    {
        wait = 0;
    }
    if (wait < 0 || (cmd->state == 0 && wait != 0))
    {
        return result;
    }

    s32 action = 0;
    s32 next = state;
    switch (next)
    {
    case 0:
        if (GetAwareness() >= 2)
        {
            next = 2;
            action = 2;
        }
        else
        {
            next = 1;
            action = 1;
            wait = 900;
        }
        break;
    case 1:
        if (GetAwareness() >= 2)
        {
            next = 2;
            action = 2;
        }
        else
        {
            next = 0;
            action = 3;
            wait = 600;
        }
        break;
    case 2:
        wait = 900;
        switch (GetAwareness())
        {
        case 0:
        case 1:
            lostTime++;
            if (lostTime > lostLimit && lostLimit >= 0)
            {
                if (IsPlayerAway(this))
                {
                    if (no != 9)
                    {
                        next = 6;
                        wait = 900;
                        lostTime = 0;
                        action = 10;
                    }
                    else
                    {
                        result = 0;
                        wait = 900;
                        action = 0;
                    }
                }
                else
                {
                    next = 5;
                    action = 9;
                    wait = 0;
                    lostTime = 0;
                }
            }
            else
            {
                wait = 900;
                action = 2;
                if (unk2B6 & 1)
                {
                    unk2B6 &= ~1;
                }
            }
            break;
        case 2:
            action = 2;
            lostTime = 0;
            wait = 0;
            break;
        case 3:
            lostTime = 0;
            if (abs(unk234) >= 35)
            {
                action = 2;
            }
            else if (unk232 < unk2A0)
            {
                next = 4;
                action = 5;
            }
            else if (IsJump(this))
            {
                next = 4;
                action = 8;
            }
            else if (unk232 < unk2A4)
            {
                next = 4;
                action = 6;
                if (IsLucky(this))
                {
                    unk2B6 |= 1;
                }
                else if ((unk2B6 & 1) && rand() < 0x800)
                {
                    unk2B6 &= ~1;
                }
            }
            else if (unk232 < unk2A8)
            {
                next = 4;
                action = 7;
                if (IsLucky(this))
                {
                    unk2B6 |= 1;
                }
                else if ((unk2B6 & 1) && rand() < 0x800)
                {
                    unk2B6 &= ~1;
                }
            }
            unk26 = 0x300;
            break;
        }
        break;
    case 3:
        next = 2;
        action = 2;
        unk26 = 0x900;
        unk2B6 |= 2;
        break;
    case 4:
        if (unk2B6 & 1)
        {
            func_8005423C(0x32, -1);
        }
        else
        {
            func_8005423C(0x30, -1);
        }
        next = 2;
        wait = -30;
        result = 0;
        action = 0;
        break;
    case 5:
        switch (cmd->state)
        {
        case 0:
            if (unk246 == 3 || unk230 < unk2A0)
            {
                next = 2;
                action = 1;
            }
            break;
        case 1:
        case 2:
            next = 2;
            action = 1;
            break;
        default:
            if (no != 9)
            {
                next = 6;
                wait = 0;
                action = 10;
            }
            else
            {
                result = 0;
                wait = 900;
                action = 0;
            }
            break;
        }
        break;
    case 6:
        switch (cmd->state)
        {
        case 0:
            if (unk246 == 3 || unk230 < unk2A0)
            {
                next = 2;
                action = 1;
            }
            break;
        case 1:
        {
            next = 0;
            s32 diff = param->stat.unk00[2] - rot.vy;
            if (diff > 0x800)
            {
                diff -= 0x800;
            }
            else if (diff < -0x800)
            {
                diff += 0x800;
            }
            result = 12;
            action = 0;
            SetCommand(1, diff, 0, NULL);
            break;
        }
        default:
            next = 2;
            action = 1;
            break;
        }
        break;
    default:
        next = 0;
        action = 0;
        break;
    }

    switch (action)
    {
    case 0:
        break;
    case 1:
        result = 7;
        SetCommand(0, 0, 0, NULL);
        unk2B6 &= ~1;
        break;
    case 2:
        if (unk2B6 & 1)
        {
            func_8005423C(0x32, -1);
        }
        else
        {
            func_8005423C(0x30, -1);
        }
        result = 12;
        SetCommand(0, 0, 0, NULL);
        break;
    case 3:
        result = 5;
        SetCommand(0, unk2BC, 0, NULL);
        break;
    case 4:
        result = 13;
        SetCommand(0xB442, unk2AC, 1, NULL);
        unk2B6 &= ~3;
        break;
    case 5:
        if (unk2B6 & 2)
        {
            SetCommand(0xB041, unk2AE / 2, 1, NULL);
        }
        else
        {
            SetCommand(0xB041, unk2AE, 1, NULL);
        }
        result = 13;
        unk2B6 &= ~3;
        break;
    case 6:
    {
        s32 count = unk2AC;
        u16 flags = unk2B6;
        if (flags & 2)
        {
            count /= 2;
        }
        if (flags & 1)
        {
            SetCommand(0xB244, count, 3, NULL);
        }
        else
        {
            SetCommand(0xB040, count, 3, NULL);
        }
        result = 13;
        unk2B6 &= ~2;
        break;
    }
    case 7:
    {
        s32 n = unk2AC;
        u16 flags = unk2B6;
        s32 count = n * 2;
        if (flags & 2)
        {
            count = n;
        }
        if (flags & 1)
        {
            SetCommand(0xB244, count, 3, NULL);
        }
        else
        {
            SetCommand(0xB040, count, 3, NULL);
        }
        result = 13;
        unk2B6 &= ~2;
        break;
    }
    case 8:
        result = 8;
        SetCommand(1, -1, 0, NULL);
        unk2B6 |= 1;
        break;
    case 9:
        result = 9;
        SetCommand(10, 0, 0, NULL);
        unk2B6 &= ~1;
        break;
    case 10:
        result = 9;
        route[1] = 0x7FFF;
        route[0] = homeAngle;
        SetCommand(0, 0, 0, route);
        unk2B6 &= ~1;
        break;
    }
    state = next;
    return result;
}
