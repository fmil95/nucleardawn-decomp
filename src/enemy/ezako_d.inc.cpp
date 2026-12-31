/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_D::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZD_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZD_Default \n");
        break;
    case eZD_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZD_Search \n");
        break;
    case eZD_StepBack:
        DebugPrintColor(0x40, 0xFFFF, "eZD_StepBack \n");
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "mWeaponNearRange %d %d\n", unk232, unk2AE);
    if (no == 1 && cmd->state == 1)
    {
        do
        {
            unk2B0 = 1;
        } while (0);
        func_800A8500();
        state = eZD_Search;
        func_8005423C(0x30, -1);
        no = 12;
        unk3C = 0;
        cmd->no = 2;
        cmd->state = 0;
    }

    switch (state)
    {
    case eZD_Default:
        if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            no = 0;
            state = eZD_Search;
            cmd->state = 0;
            unk244 = 0x300;
            wait = 6;
            break;
        }
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                no = 9;
                cmd->no = 6;
                cmd->data = GetFastParam();
                cmd->state = 0;
            }
            break;
        case 0:
            if (wait < 0)
            {
                no = 9;
                cmd->no = 6;
                cmd->data = GetFastParam();
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (IsParam() && unk74->unk18 == 1)
            {
                s32 n = unk74->unk00 - 1;
                if (n > 0)
                {
                    s32 point = unk18C[n];
                    FastParam* stop = func_800A8470(2, 0);
                    if (stop != NULL && stop[unk2B6].time == point)
                    {
                        cmd->no = 0;
                        cmd->unk02 = stop[unk2B6].dir;
                        unk2B6++;
                        if (stop[unk2B6].time == 0x7FFF)
                        {
                            unk2B6 = 0;
                        }
                        no = 5;
                    }
                }
            }
            break;
        }
        break;
    case eZD_Search:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (unk230 < unk2AC && unk246 >= 2)
                {
                    func_8005423C(0x30, -1);
                    no = 12;
                    unk3C = 0;
                    cmd->no = 2;
                    cmd->state = 0;
                }
                else
                {
                    cmd->no = 10;
                    cmd->unk02 = unk1DC;
                    no = 9;
                    cmd->state = 0;
                    unk2B8 = 0;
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
                    cmd->no = 0x3041;
                    cmd->unk02 = 5;
                    cmd->unk04 = 1;
                    cmd->state = 0;
                    if (unk2B0 == 1)
                    {
                        cmd->unk02 = unk2B4;
                    }
                    no = 13;
                }
                else
                {
                    cmd->no = 0x3040;
                    cmd->unk02 = unk2BA;
                    cmd->unk04 = unk2BC;
                    cmd->state = 0;
                    if (unk2B0 == 1)
                    {
                        cmd->unk02 = unk2B2;
                    }
                    no = 13;
                }
            }
            break;
        case 9:
            if (unk2B8 > 300)
            {
                no = 0;
                state = eZD_Default;
                cmd->state = 0;
                unk244 = 0x100;
                wait = 150;
            }
            else
            {
                unk2B8++;
                if (unk232 < unk2AC && unk232 != -1 && unk246 >= 2)
                {
                    func_8005423C(0x30, -1);
                    no = 12;
                    unk3C = 0;
                    cmd->no = 2;
                    cmd->state = 0;
                }
                else if (cmd->state != 0)
                {
                    no = 0;
                    cmd->state = 0;
                    wait = 1;
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                cmd->state = 0;
                wait = 10;
            }
            break;
        }
        break;
    case eZD_Dead:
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
        state = eZD_Default;
        break;
    case eZD_StepBack:
        break;
    default:
        state = eZD_Default;
        break;
    }
    return no;
}
