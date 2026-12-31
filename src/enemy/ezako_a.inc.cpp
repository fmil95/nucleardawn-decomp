/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_A::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZA_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZA_Default \n");
        break;
    case eZA_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZA_Search \n");
        break;
    case eZA_Return:
        DebugPrintColor(0x40, 0xFFFF, "eZA_Return \n");
        break;
    case eZA_Door:
        DebugPrintColor(0x40, 0xFFFF, "eZA_Door \n");
        break;
    case eZA_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZA_Dead \n");
        break;
    case eZA_NearCheck:
        DebugPrintColor(0x40, 0xFFFF, "eZA_NearCheck \n");
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "Main:%d Sub:%d Range:%d \n", unk2AC, unk2AE, unk230);
    if (no == 1 && cmd->state == 1)
    {
        unk2B0 = 1;
        state = eZA_Search;
        no = 0;
        wait = 5;
        cmd->state = 0;
    }
    if (no == 10)
    {
        no = 0;
        cmd->state = 0;
        wait = 1;
    }
    if (no == 9 && cmd->state == -2)
    {
        no = 0;
        cmd->state = 0;
        wait = 1;
    }

    switch (state)
    {
    case eZA_Default:
        if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            cmd->no = 10;
            cmd->unk02 = unk1DC;
            no = 9;
            cmd->state = 0;
            state = eZA_Search;
            unk244 = 0x300;
            break;
        }
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                wait = 5;
                no = 0;
                cmd->state = 0;
            }
            break;
        case 7:
            if (wait < 0)
            {
                no = 0;
                wait = 200;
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
                no = 7;
                cmd->no = 0;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    case eZA_Search:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (unk232 != -1 && unk232 < unk2AC)
                {
                    no = 12;
                    cmd->no = 2;
                    unk2B0 = 0;
                    cmd->state = 0;
                }
                else
                {
                    cmd->no = 10;
                    cmd->unk02 = unk1DC;
                    no = 9;
                    cmd->state = 0;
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
                if (unk246 == 3)
                {
                    no = 13;
                    wait = 0;
                    if (func_800A510C(1) == 3)
                    {
                        cmd->no = 0x3041;
                        if (unk2B0 == 1)
                        {
                            cmd->unk02 = 40;
                        }
                        else
                        {
                            cmd->unk02 = unk2B4;
                        }
                        cmd->unk04 = 1;
                    }
                    else if (func_800A510C(0) == 3)
                    {
                        cmd->no = 0x3040;
                        if (unk2B0 == 1)
                        {
                            cmd->unk02 = unk2B8;
                        }
                        else
                        {
                            cmd->unk02 = unk2B2;
                        }
                        cmd->unk04 = unk2BA;
                    }
                }
                else
                {
                    no = 0;
                    cmd->state = 0;
                    wait = 10;
                }
            }
            break;
        case 9:
            if (unk232 < unk2AC && unk232 != -1 && unk246 >= 2)
            {
                ResetMotion(0x30);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            else if (cmd->state != 0)
            {
                no = 0;
                ResetMotion(0);
                cmd->state = 0;
                wait = 1;
            }
            break;
        case 13:
            if (unk198 == 20 && unk154->unk18 == 4)
            {
                no = 12;
                cmd->no = 2;
                unk2B0 = 0;
                cmd->state = 0;
            }
            if (cmd->state == 1)
            {
                no = 0;
                cmd->state = 0;
                wait = 15;
            }
            break;
        }
        break;
    case eZA_Dead:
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
    case eZA_6:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                ResetMotion(0);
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
                no = 13;
                cmd->no = 0x3041;
                cmd->unk02 = 20;
                cmd->unk04 = 1;
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 40;
            }
            break;
        }
    default:
        state = eZA_Default;
        break;
    }
    return no;
}
