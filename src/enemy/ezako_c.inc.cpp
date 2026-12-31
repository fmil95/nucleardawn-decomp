/* Compiled as a part of the enemy source of each overlay */

inline s32 GetSector(Enemy* e) { return e->sector; }

inline s32 IsAtPoint(Ezako_C* e)
{
    s32 point = e->unk74->unk00;

    return e->unk188 == point;
}

s32 Ezako_C::Think(s32 no, Command* cmd)
{
    if (no == 1 && cmd->state == 1)
    {
        wait = 10;
        unk2BC = 1;
        if (state == eZC_Default)
        {
            state = eZC_Search;
        }
        no = 0;
        cmd->state = 0;
    }
    switch (state)
    {
    case eZC_Start:
        DebugPrintColor(64, 0xFFFF, "eZC_Start ");
        break;
    case eZC_Default:
        DebugPrintColor(64, 0xFFFF, "eZC_Default ");
        break;
    case eZC_Search:
        DebugPrintColor(64, 0xFFFF, "eZC_Search ");
        break;
    case eZC_Return:
        DebugPrintColor(64, 0xFFFF, "eZC_Return ");
        break;
    case eZC_Door:
        DebugPrintColor(64, 0xFFFF, "eZC_Door ");
        break;
    case eZC_Attack:
        DebugPrintColor(64, 0xFFFF, "eZC_Attack ");
        break;
    case eZC_Dead:
        DebugPrintColor(64, 0xFFFF, "eZC_Dead ");
        break;
    }
    DebugPrintColor(64, 0xFF, "%d %d %d(Wait:%d) %d \n", GetFastParam()->time, cmd->unk02, GetSector(this), wait, unk232);

    switch (state)
    {
    case eZC_Default:
        if (no != 5 && unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            cmd->no = 0xB040;
            cmd->unk02 = unk2B4;
            cmd->unk04 = unk2B6;
            cmd->state = 0;
            no = 13;
            if (unk2BC == 1)
            {
                cmd->unk02 = unk2BE;
            }
            cmd->state = 0;
            state = eZC_Search;
            break;
        }
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                no = 0;
                if (func_800A8470(3, 0) == NULL)
                {
                    wait = 200;
                }
                else
                {
                    wait = func_800A8470(3, 0)->dir;
                }
                cmd->state = 0;
            }
            break;
        case 7:
            if (wait < 0)
            {
                no = 0;
                wait = 40;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 0:
            if (wait < 0)
            {
                unk244 = 0x100;
                if (func_800A8470(3, 0) == NULL)
                {
                    no = 7;
                    cmd->no = 0;
                    cmd->state = 0;
                }
                else
                {
                    no = 5;
                    cmd->no = 0;
                    cmd->unk02 = func_800A8470(3, 0)->time;
                    cmd->state = 0;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (IsAtPoint(this))
            {
                rot.vy = param->stat.unk00[2];
                ResetMotion(0);
                no = 0;
                wait = 20;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZC_Search:
        if (no != 13 && func_800A510C(1) == 3)
        {
            unk3C = 0;
            cmd->no = 0xB041;
            cmd->unk02 = 5;
            cmd->unk04 = 1;
            cmd->state = 0;
            no = 13;
            if (unk2BC == 1)
            {
                cmd->unk02 = unk2C0;
            }
            break;
        }
        switch (no)
        {
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                wait = unk2C0;
                cmd->state = 0;
            }
            break;
        case 0:
            if (wait < 0)
            {
                no = 9;
                cmd->no = 1;
                unk298 = 1;
                cmd->data = GetFastParam();
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (cmd->state != 0)
            {
                state = eZC_Return;
                if (func_800A8470(2, 0) == NULL)
                {
                    wait = 300;
                }
                else
                {
                    wait = func_800A8470(2, 0)->time;
                }
                no = 0;
                if (wait == 0x7FFF)
                {
                    wait = 200;
                }
                unk3C = 0;
                cmd->state = 0;
                func_8005423C(48, -1);
            }
            break;
        }
        break;
    case eZC_Return:
        switch (no)
        {
        case 0:
            if (abs(unk234) > unk1DE + 10)
            {
                if (unk234 > 0)
                {
                    GetRot()->vy += unk1DE * 2;
                }
                else
                {
                    GetRot()->vy -= unk1DE * 2;
                }
                GetRot()->vy %= 4095;
            }
            if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
            {
                ResetMotion(48);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
                state = eZC_Attack;
            }
            else if (wait < 0)
            {
                unk25C = -1;
                unk284 = 0;
                unk254 = unk258;
                target[0] = param->stat.unk00[1];
                no = 9;
                unk298 = cmd->no;
                cmd->no = 1;
                cmd->data = target;
                cmd->state = 0;
                state = eZC_Default;
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    case eZC_Attack:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
                {
                    ResetMotion(48);
                    no = 12;
                    cmd->no = 2;
                    cmd->state = 0;
                }
                else
                {
                    unk3C = 0;
                    if (func_800A8470(2, 0) == NULL)
                    {
                        wait = 300;
                    }
                    else
                    {
                        wait = func_800A8470(2, 0)->time;
                    }
                    no = 0;
                    if (wait == 0x7FFF)
                    {
                        wait = 200;
                    }
                    cmd->state = 0;
                    state = eZC_Return;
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
                if (func_800A510C(1) == 3)
                {
                    unk3C = 0;
                    cmd->no = 0xB041;
                    cmd->unk02 = 5;
                    cmd->unk04 = 1;
                    cmd->state = 0;
                    no = 13;
                    if (unk2BC == 1)
                    {
                        s32 count = (u16)unk2C0;
                        cmd->unk02 = count;
                    }
                }
                else if (func_800A510C(0) == 3)
                {
                    cmd->no = 0xB040;
                    cmd->unk02 = unk2B4;
                    cmd->unk04 = unk2B6;
                    cmd->state = 0;
                    no = 13;
                    if (unk2BC == 1)
                    {
                        cmd->unk02 = unk2BE;
                    }
                }
                else
                {
                    wait = 1;
                    no = 0;
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 5;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZC_Dead:
        switch (no)
        {
        case 3:
            if (cmd->state == 1)
            {
                no = 4;
            }
            break;
        case 4:
            if (cmd->state == 1)
            {
                no = 6;
            }
            break;
        case 0:
            if (wait < 0)
            {
                no = 3;
                cmd->no = 1;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    }
    return no;
}
