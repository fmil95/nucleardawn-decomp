/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_E14::Think(s32 no, Command* cmd)
{
#ifndef EZAKO_E14_NO_TRACE
    switch (state)
    {
    case eZE14_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZE14_Default \n");
        break;
    case eZE14_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZE14_Search \n");
        break;
    case eZE14_Return:
        DebugPrintColor(0x40, 0xFFFF, "eZE14_Return \n");
        break;
    case eZE14_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZE14_Dead \n");
        break;
    case eZE14_NearCheck:
        DebugPrintColor(0x40, 0xFFFF, "eZE14_NearCheck \n");
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "Main:%d Sub:%d Range:%d \n", unk2B4, unk2B6, unk230);
#endif
    if (no == 1 && cmd->state == 1)
    {
        unk2B8 = 1;
        state = eZE14_Search;
        no = 0;
        cmd->state = 0;
    }

    switch (state)
    {
    case eZE14_Default:
        if (unk230 < unk1DC)
        {
            no = 9;
            cmd->no = 9;
            cmd->unk02 = unk1DC;
            cmd->state = 0;
            state = eZE14_Search;
            unk244 = 0x300;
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
                cmd->state = 0;
                wait = 200;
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
                wait = 200;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            DebugPrintColor(0x40, 0xFF00, "eEmMove %d \n", cmd->unk02);
            break;
        }
        break;
    case eZE14_Search:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (unk230 < unk2B4)
                {
                    unk2AC = 0;
                }
                ResetMotion(0x30);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
                wait = 20;
            }
            else
            {
                wait--;
            }
            break;
        case 12:
            if (wait < 5)
            {
                if (cmd->state == 1)
                {
                    no = 13;
                    wait = 0;
                    if (unk246 == 3)
                    {
                        if (unk232 != -1 && unk232 < 300)
                        {
                            ResetMotion(0x30);
                            cmd->no = 0x3041;
                            if (unk2B8 == 1)
                            {
                                cmd->unk02 = unk2BC;
                            }
                            else
                            {
                                cmd->unk02 = 7;
                            }
                            cmd->unk04 = 1;
                            break;
                        }
                        if (func_800A510C(0) == 3)
                        {
                            cmd->no = 0x3040;
                            if (unk2B8 == 1)
                            {
                                cmd->unk02 = unk2BA;
                            }
                            else
                            {
                                cmd->unk02 = unk2B0;
                            }
                            cmd->unk04 = unk2B2;
                            break;
                        }
                    }
                    if (unk230 < 400)
                    {
                        ResetMotion(0x30);
                        no = 12;
                        SetCommand(2, 0, 0, NULL);
                        wait = 20;
                    }
                    else
                    {
                        no = 9;
                        SetCommand(9, unk1DC, 0, NULL);
                        unk2B8 = 0;
                        wait = 20;
                    }
                }
            }
            else
            {
                wait--;
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                if (unk230 < unk1DA)
                {
                    wait = 5;
                    no = 0;
                }
                else
                {
                    no = 9;
                    SetCommand(9, unk1DC, 0, NULL);
                    unk2B8 = 0;
                }
            }
            break;
        case 9:
            if (cmd->state != 0)
            {
                no = 0;
                wait = 1;
                cmd->state = 0;
            }
            else if (unk230 < 400)
            {
                wait = 5;
                no = 0;
                ResetMotion(0x30);
            }
            else if (unk230 < unk1DC - unk2AC * 100)
            {
                wait = 5;
                cmd->state = 0;
                no = 0;
                unk2AC++;
            }
            break;
        }
        break;
    case eZE14_Dead:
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
