/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_26::func_800A7314(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        unk26C = 0;
        cmd->state = 0;
        D_800CA2E4->func_80063500(param->unk00);
    }
    switch (unk26C)
    {
    case 0:
        func_800566C4(0x1A3, 0);
        unk3C = 0;
        if (param->unk0A != 0)
        {
            if (pos.x < 0)
            {
                rot.vy = 0x555;
            }
            else
            {
                rot.vy = 0xAAA;
            }
            cmd->unk02 = 0x57;
        }
        else
        {
            cmd->unk02 = 0x56;
        }
        func_8005423C(cmd->unk02, -1);
        if (unk1E8 != NULL)
        {
            D_800CA2E4->func_80065AD4(unk1E8, 120);
        }
        unk26C++;
        func_80056FA8(unk184, 4);
        break;
    case 1:
        func_800A7EC0(1);
        if (IsDamageEnd())
        {
            if (cmd->unk02 == 0x57)
            {
                collider.Disable();
                unk26C = -1;
            }
            else
            {
                unk26C++;
            }
        }
        break;
    case 2:
        collider.Disable();
        unk250 = 30;
        unk254 = 1;
        unk258 = 1;
        unk26C++;
        break;
    case 3:
        if (unk250 > 0)
        {
            unk254--;
            if (unk254 == 0)
            {
                unk254 = unk258;
                unk258 -= unk258 >= 2;
                unk250--;
                if (unk250 & 1)
                {
                    func_80056FA8(unk184, 1);
                }
                else
                {
                    func_80056FA8(unk184, 0);
                }
            }
        }
        else
        {
            unk26C = 4;
        }
        break;
    default:
        func_80056FA8(unk184, 1);
        cmd->state = 1;
        no = 0x400;
        break;
    }
    return no;
}
s32 Ezako_26::Think(s32 no, Command* cmd)
{
    s32 result = no;

    wait = CountDown(wait);
    if (!(unk2AE & 8))
    {
        state = 0;
    }
    else if (result == 0x100 || result == 1)
    {
        wait = 0;
        state = 2;
    }
    else if (result == 5 && unk246 == 3 && unk2A4 < unk230)
    {
        wait = 0;
    }
    else if (result == 9 && unk246 == 3 && unk2A4 < unk230)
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
        wait = 900;
        if (!(unk2AE & 4))
        {
            action = 3;
            unk274 = 0;
            unk2AE |= 4;
        }
        else
        {
            action = 0;
            if (cmd->state == 1)
            {
                next = 1;
                unk2AE |= 8;
                action = 2;
            }
        }
        break;
    case 1:
        wait = 900;
        switch (GetAwareness())
        {
        case 0:
        case 1:
        case 2:
            action = 2;
            break;
        case 3:
            if (abs(unk234) >= 35)
            {
                action = 2;
            }
            else if (unk232 < unk2A0)
            {
                next = 3;
                action = 5;
            }
            else if (unk232 < unk2A4)
            {
                next = 3;
                action = 6;
            }
            else if (unk232 < unk2A8)
            {
                next = 3;
                action = 7;
            }
            unk26 = 0x300;
            break;
        }
        break;
    case 2:
        next = 1;
        action = 2;
        unk26 = 0x900;
        unk2AE |= 2;
        break;
    case 3:
        if (unk2AE & 1)
        {
            func_8005423C(0x32, -1);
        }
        else
        {
            func_8005423C(0x30, -1);
        }
        next = 1;
        wait = -30;
        result = 0;
        action = 0;
        break;
    default:
        next = 1;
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
        unk2AE &= ~1;
        break;
    case 2:
        func_8005423C(0x30, -1);
        result = 12;
        SetCommand(0, 0, 0, NULL);
        break;
    case 3:
        result = 5;
        if (event != NULL)
        {
            SetCommand(1, 6, 0, event);
        }
        else
        {
            result = 0;
        }
        break;
    case 4:
        result = 13;
        SetCommand(0xB442, 20, 1, NULL);
        unk2AE &= ~2;
        break;
    case 5:
        if (unk2AE & 2)
        {
            SetCommand(0xB041, 8, 1, NULL);
        }
        else
        {
            SetCommand(0xB041, 16, 1, NULL);
        }
        result = 13;
        unk2AE &= ~2;
        break;
    case 6:
    {
        s32 count = 20;
        if (unk2AE & 2)
        {
            count = 10;
        }
        result = 13;
        SetCommand(0xB040, count, 3, NULL);
        unk2AE &= ~2;
        break;
    }
    case 7:
    {
        s32 count = 48;
        if (unk2AE & 2)
        {
            count = 24;
        }
        result = 13;
        SetCommand(0xB040, count, 3, NULL);
        unk2AE &= ~2;
        break;
    }
    }
    state = next;
    return result;
}
