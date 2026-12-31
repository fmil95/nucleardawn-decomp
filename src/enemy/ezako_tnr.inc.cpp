/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_Tnr::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZTnr_Default:
        DebugPrintColor(64, 0xFFFF, "eZTnr_Default \n");
        break;
    case eZTnr_Search:
        DebugPrintColor(64, 0xFFFF, "eZTnr_Search \n");
        break;
    case eZTnr_Return:
        DebugPrintColor(64, 0xFFFF, "eZTnr_Return \n");
        break;
    case eZTnr_Door:
        DebugPrintColor(64, 0xFFFF, "eZTnr_Door \n");
        break;
    case eZTnr_Dead:
        DebugPrintColor(64, 0xFFFF, "eZTnr_Dead \n");
        /* fallthrough */
    case eZTnr_Attack:
        DebugPrintColor(64, 0xFFFF, "eZTnr_Attack \n");
        break;
    }
    if (no == 1 && cmd->state == 1)
    {
        no = 0;
        wait = 8;
        state = eZTnr_Attack;
        cmd->state = 0;
    }

    switch (state)
    {
    case eZTnr_Default:
        if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            no = 0;
            wait = 5;
            cmd->state = 0;
            state = eZTnr_Move;
            break;
        }
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 10;
                cmd->state = 0;
            }
            break;
        case 7:
            if (wait == 0)
            {
                no = 0;
                wait = 50;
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
                unk244 = 0x100;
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
    case eZTnr_Move:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                no = 9;
                unk258 = 0;
                unk254 = 0;
                unk25C = -1;
                unk284 = 0;
                cmd->no = 1;
                unk298 = 1;
                if (GetFastParam() != NULL)
                {
                    cmd->data = GetFastParam();
                }
                else
                {
                    DebugPrint(64, "Ezako_Tnr GetNavi_IndexError\n");
                }
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (cmd->state == 1)
            {
                no = 0;
                state = eZTnr_Attack;
                wait = 1;
                cmd->state = 0;
            }
            else if (cmd->state != 0)
            {
                no = 0;
                state = eZTnr_Attack;
                wait = 1;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZTnr_Attack:
        DebugPrintColor(64, 0xFFFF, "mPlAngle %d (%d) %d\n", unk234, abs(unk234), wait);
        switch (no)
        {
        case 0:
            if (abs(unk234) > 120)
            {
                if (unk234 > 0)
                {
                    GetRot()->vy += 40;
                }
                else
                {
                    GetRot()->vy -= 40;
                }
                GetRot()->vy &= 0xFFF;
            }
            if (wait < 0)
            {
                if (unk232 != -1 && unk246 >= 2)
                {
                    ResetMotion(50);
                    no = 12;
                    cmd->no = 2;
                    cmd->state = 0;
                }
                else
                {
                    func_8005423C(50, -1);
                    no = 0;
                    wait = 30;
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
                if (func_800A510C(1) == 3)
                {
                    cmd->no = 0xB041;
                    cmd->unk02 = 5;
                    cmd->unk04 = 1;
                    cmd->state = 0;
                    no = 13;
                    if (unk2B8 == 1)
                    {
                        cmd->unk02 = unk2BC;
                    }
                }
                else if (func_800A510C(0) == 3)
                {
                    cmd->no = 0xB244;
                    cmd->unk02 = unk2B4;
                    cmd->unk04 = unk2B6;
                    cmd->state = 0;
                    no = 13;
                    if (unk2B8 == 1)
                    {
                        cmd->unk02 = unk2BA;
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
                wait = 15;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZTnr_Dead:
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
