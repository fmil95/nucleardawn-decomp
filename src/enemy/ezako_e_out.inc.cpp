/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_E_Out::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZEoo_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZEoo_Default \n");
        break;
    case eZEoo_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZEoo_Search \n");
        break;
    case eZEoo_Return:
        DebugPrintColor(0x40, 0xFFFF, "eZEoo_Return \n");
        break;
    case eZEoo_Jump:
        DebugPrintColor(0x40, 0xFFFF, "eZEoo_Jump \n");
        break;
    case eZEoo_Door:
        DebugPrintColor(0x40, 0xFFFF, "eZEoo_Door \n");
        break;
    case eZEoo_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZEoo_Dead \n");
        break;
    case eZEo_Debug:
        DebugPrintColor(0x40, 0xFFFF, "eZEo_Debug \n");
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "AttackRange  %d %d [%d] \n", unk230, unk2AC, unk2B0);
    if (no == 1 && cmd->state == 1)
    {
        unk2C2 = 1;
        if (abs(unk234) > 120)
        {
            wait = 1;
            no = 12;
            cmd->no = 2;
            cmd->state = 0;
        }
        else
        {
            rot.AddY(unk234);
            no = 13;
            wait = 0;
            cmd->state = 0;
            if (func_800A510C(1) == 3)
            {
                cmd->no = 0x3041;
                if (unk2C2 == 1)
                {
                    cmd->unk02 = unk2C6;
                }
                else
                {
                    cmd->unk02 = 15;
                }
                cmd->unk04 = 1;
            }
            else
            {
                cmd->no = 0x3040;
                if (unk2C2 == 1)
                {
                    cmd->unk02 = unk2C4;
                }
                else
                {
                    cmd->unk02 = unk2B4;
                }
                cmd->unk04 = unk2B8;
            }
        }
    }
    s32 motion = D_800CA2E4->unk260->motion;
    if (motion < 27)
    {
        if (motion >= 25)
        {
            unk2B0 = 20;
        }
    }
    if (unk2B0 > 0)
    {
        unk2B0--;
        return no;
    }

    switch (state)
    {
    case eZEoo_Default:
        if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            state = eZEo_Debug;
            wait = 20;
            cmd->state = 0;
            no = 0;
            unk2BC = 0;
            unk2BA = unk1DC;
            break;
        }
        switch (no)
        {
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
        case 11:
            if (cmd->state != 0)
            {
                no = 9;
                wait = 2;
                cmd->no = 9;
                cmd->unk02 = 4000;
                cmd->state = 0;
            }
            break;
        case 5:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 5;
                cmd->state = 0;
            }
            break;
        case 9:
            break;
        }
        break;
    case eZEoo_Search:
    case eZEoo_Return:
        switch (no)
        {
        case 7:
            if (wait < 0)
            {
                no = 9;
                cmd->no = 0;
                if (GetFastParam() != NULL)
                {
                    cmd->data = GetFastParam();
                }
                else
                {
                    DebugPrint(0x40, "Ezako_E_Out GetNavi_IndexError\n");
                }
                cmd->state = 0;
            }
            else
            {
                wait--;
                if (unk232 != -1)
                {
                    no = 0;
                    wait = 0;
                    cmd->state = 0;
                    state = eZEoo_Search;
                }
            }
            break;
        case 0:
            ResetMotion(0);
            if (wait < 0)
            {
                ResetMotion(0x30);
                no = 7;
                wait = 100;
                cmd->no = 0;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            if (unk232 != -1)
            {
                no = 0;
                wait = 0;
                cmd->state = 0;
                state = eZEoo_Search;
            }
            break;
        case 9:
            if (unk232 != -1)
            {
                no = 12;
                cmd->no = 0;
                cmd->state = 0;
                state = eZEoo_Search;
            }
            else if (cmd->state == 1)
            {
                no = 0;
                wait = 5;
                cmd->state = 0;
                state = eZEoo_Default;
            }
            break;
        case 12:
        case 13:
            break;
        }
        break;
    case eZEo_Debug:
        DebugPrintColor(0x40, 0xFFFF, "GetCar [Pl]%d, [En]%d \n", D_800CA2E4->unk260->collider.unk1A, collider.unk1A);
        switch (no)
        {
        case 5:
            wait = 20;
            cmd->state = 0;
            no = 0;
            unk2BC = 0;
            unk2BA = unk1DC;
            break;
        case 0:
            if (wait < 0)
            {
                if (unk1DC < unk2BC * 400)
                {
                    unk2BC = 0;
                }
                if (unk230 < 800)
                {
                    rot.AddY(unk234);
                    unk3C = 0;
                    no = 12;
                    cmd->no = 2;
                    cmd->state = 0;
                    unk2BC = 0;
                }
                else
                {
                    no = 9;
                    cmd->no = 9;
                    cmd->unk02 = 0;
                    cmd->state = 0;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (unk230 < unk1DC - unk2BC * 400)
            {
                rot.AddY(unk234);
                unk3C = 0;
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
                unk2BC++;
            }
            else if (cmd->state == 3)
            {
                no = 11;
                wait = 2;
                cmd->no = 0;
                cmd->unk02 = 0;
                cmd->unk04 = 0;
                cmd->state = 0;
            }
            else if (cmd->state != 0)
            {
                no = 0;
                wait = 5;
                cmd->state = 0;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                no = 13;
                wait = 0;
                cmd->state = 0;
                if (func_800A510C(1) == 3)
                {
                    cmd->no = 0x3041;
                    if (unk2C2 == 1)
                    {
                        cmd->unk02 = unk2C6;
                    }
                    else
                    {
                        cmd->unk02 = 10;
                    }
                    cmd->unk04 = 1;
                }
                else
                {
                    cmd->no = 0x3040;
                    if (unk2C2 == 0)
                    {
                        cmd->unk02 = unk2B4;
                    }
                    else
                    {
                        cmd->unk02 = unk2C4;
                    }
                    unk2C2 = 0;
                    cmd->unk04 = unk2B8;
                }
                break;
            }
            /* fall through */
        case 13:
            if (cmd->state != 0)
            {
                no = 0;
                wait = 2;
                cmd->state = 0;
                unk2C2 = 0;
            }
            break;
        case 11:
            if (cmd->state == 2)
            {
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            else if (cmd->state != 0)
            {
                no = 0;
                wait = 15;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZEoo_Dead:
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
