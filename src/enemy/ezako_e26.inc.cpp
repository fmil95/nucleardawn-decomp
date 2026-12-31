/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_E26::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZE_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZE_Default \n");
        break;
    case eZE_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZE_Search \n");
        break;
    case eZE_Return:
        DebugPrintColor(0x40, 0xFFFF, "eZE_Return \n");
        break;
    case eZE_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZE_Dead \n");
        break;
    case eZE_NearCheck:
        DebugPrintColor(0x40, 0xFFFF, "eZE_NearCheck \n");
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "Main:%d Sub:%d Range:%d \n", unk2B4, unk2B6, unk230);
    if (no == 1 && cmd->state == 1)
    {
        unk2BA = 1;
        state = eZE_Search;
        no = 0;
        cmd->state = 0;
    }

    switch (state)
    {
    case eZE_Default:
        if (unk232 != -1 && unk232 < unk1DC)
        {
            no = 9;
            cmd->no = 9;
            cmd->unk02 = unk1DC;
            cmd->state = 0;
            state = eZE_Search;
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
    case eZE_Search:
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
                wait = 0;
                if (unk246 == 3)
                {
                    if (func_800A510C(1) == 3)
                    {
                        cmd->no = 0x3041;
                        if (unk2BA == 1)
                        {
                            cmd->unk02 = unk2BE;
                        }
                        else
                        {
                            cmd->unk02 = 30;
                        }
                        cmd->unk04 = 1;
                        break;
                    }
                    if (func_800A510C(0) == 3)
                    {
                        if (isQuick == 0)
                        {
                            cmd->no = 0x3040;
                            isQuick = 1;
                        }
                        else
                        {
                            cmd->no = 0x3244;
                            isQuick = 0;
                        }
                        if (unk2BA == 1)
                        {
                            cmd->unk02 = unk2BC;
                        }
                        else
                        {
                            cmd->unk02 = unk2B0;
                        }
                        cmd->unk04 = unk2B2;
                        break;
                    }
                }
                cmd->no = 0x3040;
                cmd->unk02 = unk2B0;
                cmd->unk04 = unk2B2;
                cmd->state = 0;
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                if (unk230 < unk1DA)
                {
                    no = 0;
                    wait = 25;
                    cmd->state = 0;
                }
                else
                {
                    no = 9;
                    cmd->no = 9;
                    cmd->unk02 = unk1DC;
                    cmd->state = 0;
                    unk2BA = 0;
                }
            }
            break;
        case 9:
            if (cmd->state != 0)
            {
                no = 0;
                wait = 25;
                cmd->state = 0;
            }
            else if (unk230 < unk1DC - unk2AC * 100)
            {
                no = 0;
                wait = (rand() & 15) + 15;
                cmd->state = 0;
                unk2AC++;
            }
            break;
        }
        break;
    case eZE_Dead:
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
