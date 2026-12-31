/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_RP::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZRP_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZRP_Default \n");
        break;
    case eZRP_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZRP_Search \n");
        break;
    case eZRP_Return:
        DebugPrintColor(0x40, 0xFFFF, "eZRP_Return \n");
        break;
    case eZRP_Door:
        DebugPrintColor(0x40, 0xFFFF, "eZRP_Door \n");
        break;
    case eZRP_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZRP_Dead \n");
        break;
    case eZRP_ATTACK_TIMEATTACK:
        DebugPrintColor(0x40, 0xFFFF, "eZRP_ATTACK_TIMEATTACK\n");
        break;
    case eZRP_ATTACK_SETNAVIPOINT:
        DebugPrintColor(0x40, 0xFFFF, "eZRP_ATTACK_SETNAVIPOINT\n");
        break;
    case eZRP_ATTACK_THISPOISITION:
        DebugPrintColor(0x40, 0xFFFF, "eZRP_ATTACK_THISPOISITION\n");
        break;
    }
    if (unk2DA == 0)
    {
        if (unk2D8 == 0)
        {
            D_800CA2E4->func_80063FF8(0x233, voice);
        }
        else if (unk2D8 == 1)
        {
            D_800CA2E4->func_80063FF8(0x233, voice);
        }
        unk2DA = 1;
    }
    Vec3 p;
    do
    {
        p = pos;
    } while (0);
    if (unk2D8 != 2)
    {
        s16 left, right;
        D_800CA2E4->func_8005A364(0, &p, 0x1000, &left, &right, 0, 0);
        func_80039FC0(voice->no, left, right);
    }
    if (no == 1 && cmd->state == 1)
    {
        wait = 1;
        no = 12;
        state = eZRP_ATTACK_THISPOISITION;
        AimAtPlayer();
        unk2CC = 1;
        cmd->state = 0;
        D_800CA2E4->func_80063E08(voice);
        unk2D8 = 2;
    }
    if (state != eZRP_Default)
    {
        D_800CA2E4->func_80069BB4();
    }

    switch (state)
    {
    case eZRP_Default:
        if (unk2B2 < 0)
        {
            if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
            {
                no = 0;
                wait = 5;
                cmd->state = 0;
                state = eZRP_ATTACK_THISPOISITION;
                unk2B2 = 0;
                break;
            }
        }
        else
        {
            unk2B2--;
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
                wait = 100;
                cmd->state = 0;
            }
            break;
        case 0:
            DebugPrintColor(0x40, 0xFF00, "mHeadAngle %d mAngleMode%d\n", headAngle, angleMode);
            if (wait > 30)
            {
                headAngle += angleMode;
                if (headAngle > 0x200 || headAngle < -1)
                {
                    angleMode *= -1;
                }
                angle.vy += angleMode * 30;
            }
            if (wait < 0)
            {
                no = 9;
                cmd->no = 0;
                if (func_800A8470(1, 0) != NULL)
                {
                    if (((s16*)func_800A8470(1, 0))[routePoint + 1] == 0x7FFF)
                    {
                        routePoint = 0;
                        route[0] = ((s16*)func_800A8470(1, 0))[0];
                    }
                    else
                    {
                        routePoint++;
                        route[0] = ((s16*)func_800A8470(1, 0))[routePoint];
                    }
                }
                else
                {
                    DebugPrint(0x40, "Ezako_RP GetNavi_IndexError\n");
                }
                cmd->data = route;
                cmd->state = 0;
                if (unk2D8 != 2)
                {
                    D_800CA2E4->func_80063E08(voice);
                }
                unk2DA = 0;
                unk2D8 = 1;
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
                wait = 90;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZRP_Search:
    case eZRP_Return:
    case eZRP_Door:
    case eZRP_5:
    case eZRP_ATTACK_TIMEATTACK:
    case eZRP_ATTACK_SETNAVIPOINT:
        break;
    case eZRP_ATTACK_THISPOISITION:
        DebugPrintColor(0x40, 0xFF, "mHeadAngle %d %d %d\n", headAngle, unk232, range);
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (unk238 == 0 && unk232 != -1 && unk232 < range)
                {
                    no = 12;
                    ResetMotion(0);
                    cmd->no = 0xFFFF;
                    cmd->state = 0;
                    AimAtPlayer();
                }
                else
                {
                    no = 0;
                    headAngle = 0;
                    routePoint = 0;
                    state = eZRP_Default;
                    wait = 80;
                    cmd->state = 0;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (unk232 != -1 && unk232 < range)
            {
                ResetMotion(0);
                no = 12;
                cmd->no = 0xFFFF;
                cmd->state = 0;
                AimAtPlayer();
            }
            else if (cmd->state != 0)
            {
                ResetMotion(0);
                no = 0;
                wait = 1;
                cmd->state = 0;
            }
            break;
        case 12:
            if (abs(headAngle) < 30)
            {
                D_800CA2E4->func_80063E08(voice);
                no = 13;
                unk2D8 = 2;
                angle.vy -= headAngle;
                cmd->no = 0x3040;
                cmd->unk02 = unk2CE;
                cmd->unk04 = unk2D0;
                cmd->state = 0;
                wait = 8;
            }
            else
            {
                if (headAngle < 0)
                {
                    angle.vy += 30;
                    headAngle += 30;
                }
                else
                {
                    angle.vy -= 30;
                    headAngle -= 30;
                }
                angle.vy &= 0xFFF;
            }
            break;
        case 7:
            cmd->no = 0x3040;
            cmd->unk02 = unk2CE;
            cmd->unk04 = unk2D0;
            no = 13;
            cmd->state = 0;
            wait = 20;
            break;
        case 13:
            if (cmd->state == 1)
            {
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
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    case eZRP_Dead:
        switch (no)
        {
        case 3:
            if (cmd->state == 1)
            {
                func_800566C4(0x234, 0);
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
