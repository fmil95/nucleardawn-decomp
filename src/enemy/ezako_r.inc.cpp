/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_R::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZR_Geki:
        DebugPrintColor(0x40, 0xFFFF, "eZR_Geki \n");
        break;
    case eZR_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZR_Default \n");
        break;
    case eZR_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZR_Dead \n");
        break;
    }
    if (no == 1 && cmd->state == 1)
    {
        func_8005423C(0x30, -1);
        state = eZR_Default;
        unk2B0 = 1;
        no = 0;
        wait = 10;
        cmd->state = 0;
    }

    switch (state)
    {
    case eZR_Geki:
        DebugPrintColor(0x40, 0xFF00, "eZR_Geki %d \n", gekiNo);
        if (no == 5)
        {
            if (cmd->state == 1)
            {
                s32 count;
                if (func_800A8470(1, 0) != NULL)
                {
                    count = func_800A8470(1, 0)->dir;
                }
                else
                {
                    count = 1;
                }
                if (gekiNo < count)
                {
                    unk274 = 0;
                    cmd->no = 0;
                    if (func_800A8470(1, 0) != NULL)
                    {
                        cmd->unk02 = func_800A8470(1, 0)->time;
                    }
                    else
                    {
                        DebugPrint(0x40, "Ezako_R SetGeki_Number\n");
                    }
                    no = 5;
                    wait = 0;
                    cmd->state = 0;
                    gekiNo++;
                }
                else
                {
                    wait = 5;
                    cmd->state = 0;
                    state = eZR_Default;
                    no = 0;
                    func_8005423C(0x30, -1);
                }
            }
        }
        else
        {
            unk274 = 0;
            cmd->no = 0;
            if (func_800A8470(1, 0) != NULL)
            {
                cmd->unk02 = func_800A8470(1, 0)->time;
            }
            else
            {
                DebugPrint(0x40, "Ezako_R SetGeki_Number\n");
            }
            no = 5;
            wait = 0;
            cmd->state = 0;
        }
        break;
    case eZR_Default:
        if (flag != -1 && D_800C5640->func_8001CB64(D_800CA2E4->func_800647E4(flag), 4) == 1)
        {
            no = 9;
            cmd->no = 1;
            if (func_800A8470(2, 0) != NULL)
            {
                cmd->data = func_800A8470(2, 0);
            }
            else
            {
                DebugPrint(0x40, "Ezako_R GetNavi_IndexError\n");
            }
            cmd->state = 0;
            flag = -1;
            return no;
        }
        if (unk2BA == 1 && unk232 != -1 && unk232 < range)
        {
            no = 12;
            unk3C = 0;
            cmd->no = 2;
            cmd->state = 0;
            unk2BA = 2;
        }
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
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
                    no = 13;
                    cmd->no = 0xB041;
                    cmd->unk02 = 5;
                    cmd->unk04 = 1;
                    cmd->state = 0;
                    if (unk2B0 == 1)
                    {
                        cmd->unk02 = unk2B4;
                    }
                }
                else if (func_800A510C(0) == 3)
                {
                    no = 13;
                    cmd->no = 0xB040;
                    cmd->unk02 = unk2AC;
                    cmd->unk04 = unk2AE;
                    cmd->state = 0;
                    if (unk2B0 == 1)
                    {
                        cmd->unk02 = unk2B2;
                    }
                }
                else
                {
                    no = 0;
                    wait = 10;
                    cmd->state = 0;
                }
            }
            break;
        case 7:
            if (wait == 0)
            {
                no = 0;
                wait = 100;
                cmd->state = 0;
            }
        case 9:
            if (cmd->state != 0)
            {
                no = 0;
                wait = 2;
                cmd->state = 0;
                unk2BA = 1;
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                func_8005423C(0x30, -1);
                no = 0;
                wait = 2;
                cmd->state = 0;
                unk2B0 = 1;
            }
            break;
        }
        break;
    case eZR_Dead:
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
