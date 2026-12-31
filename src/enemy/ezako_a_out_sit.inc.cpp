/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_A_OutSit::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZAo_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZAo_Default \n");
        break;
    case eZAo_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZAo_Search \n");
        break;
    case eZAo_Return:
        DebugPrintColor(0x40, 0xFFFF, "eZAo_Return \n");
        break;
    case eZAo_Jump:
        DebugPrintColor(0x40, 0xFFFF, "eZAo_Jump \n");
        break;
    case eZAo_Door:
        DebugPrintColor(0x40, 0xFFFF, "eZAo_Door \n");
        break;
    case eZAo_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZAo_Dead \n");
        break;
    case eZAo_Debug:
        DebugPrintColor(0x40, 0xFFFF, "eZA_Debug \n");
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "AttackRange  %d %d [%d] %d\n", unk230, unk2AC, unk2B0, wait);
    if (no == 1 && cmd->state == 1)
    {
        unk2B8 = 1;
        if (abs(unk234) > 120)
        {
            wait = 1;
            state = eZAo_Search;
            unk2AC = GetWeaponRange(GetWeapon0()) / 2;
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
                if (unk2B8 == 1)
                {
                    cmd->unk02 = unk2BC;
                }
                else
                {
                    cmd->unk02 = unk2BC;
                }
                cmd->unk04 = 1;
            }
            else
            {
                cmd->no = 0x3040;
                if (unk2B8 == 1)
                {
                    cmd->unk02 = unk2BA;
                }
                else
                {
                    cmd->unk02 = unk2B4;
                }
                cmd->unk04 = unk2B6;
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
    case eZAo_Default:
        if (unk232 < unk1DA)
        {
            no = 13;
            state = eZAo_Sit;
            wait = 0;
            cmd->state = 0;
            cmd->no = 0x3040;
            cmd->unk02 = unk2B4 + 10;
            cmd->unk04 = unk2B6;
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
        case 11:
            if (cmd->state != 0)
            {
                no = 9;
                wait = 2;
                cmd->no = 10;
                cmd->unk02 = 4000;
                cmd->state = 0;
            }
            break;
        case 5:
            if (cmd->state == 1)
            {
                wait = 5;
                func_8005423C(3, -1);
                no = 0;
                cmd->state = 0;
            }
            break;
        case 0:
        case 9:
            break;
        }
        break;
    case eZAo_Sit:
        if (no == 13)
        {
            if (cmd->state == 1)
            {
                no = 9;
                cmd->no = 10;
                cmd->unk02 = 4000;
                cmd->state = 0;
                state = eZAo_Search;
            }
        }
        break;
    case eZAo_Search:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
                {
                    ResetMotion(0);
                    no = 12;
                    cmd->no = 2;
                    cmd->state = 0;
                }
                else
                {
                    no = 9;
                    cmd->no = 10;
                    cmd->unk02 = 4000;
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
                no = 13;
                wait = 0;
                cmd->state = 0;
                if (func_800A510C(1) == 3)
                {
                    cmd->no = 0x3041;
                    if (unk2B8 == 1)
                    {
                        cmd->unk02 = unk2BC;
                    }
                    else
                    {
                        cmd->unk02 = unk2BC;
                    }
                    cmd->unk04 = 1;
                }
                else
                {
                    cmd->no = 0x3040;
                    if (unk2B8 == 1)
                    {
                        cmd->unk02 = unk2BA;
                    }
                    else
                    {
                        cmd->unk02 = unk2B4;
                    }
                    cmd->unk04 = unk2B6;
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                unk2B8 = 0;
                wait = (rand() & 0xF) + 10;
                no = 0;
                cmd->state = 0;
            }
            break;
        case 9:
            if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
            {
                ResetMotion(0);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            else if (cmd->state == 3 && collider.unk1A != D_800CA2E4->unk260->collider.unk1A)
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
                wait = 2;
                cmd->state = 0;
            }
            break;
        case 11:
            if (cmd->state != 0)
            {
                no = 0;
                wait = 2;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZAo_Return:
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
                    DebugPrint(0x40, "Ezako_A_OutSit GetNavi_IndexError\n");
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
                    state = eZAo_Search;
                }
            }
            break;
        case 0:
            ResetMotion(0);
            if (wait < 0)
            {
                ResetMotion(0);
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
                state = eZAo_Search;
            }
            break;
        case 9:
            if (unk232 != -1)
            {
                no = 12;
                cmd->no = 0;
                cmd->state = 0;
                state = eZAo_Search;
            }
            else if (cmd->state == 1)
            {
                no = 0;
                wait = 5;
                cmd->state = 0;
                state = eZAo_Default;
            }
            break;
        case 12:
        case 13:
            break;
        }
        break;
    case eZAo_Debug:
        switch (no)
        {
        case 5:
            no = 0;
            wait = 20;
            cmd->state = 0;
            break;
        case 0:
            if (wait < 0)
            {
                no = 9;
                cmd->no = 10;
                cmd->unk02 = 2000;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (cmd->state == 3)
            {
                no = 11;
                wait = 2;
                cmd->no = 0;
                cmd->unk02 = 0;
                cmd->unk04 = 0;
                cmd->state = 0;
            }
            else if (cmd->state == -2)
            {
                no = 0;
                wait = 30;
                cmd->state = 0;
            }
            break;
        case 11:
            if (cmd->state != 0)
            {
                no = 0;
                wait = 30;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZAo_Dead:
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
