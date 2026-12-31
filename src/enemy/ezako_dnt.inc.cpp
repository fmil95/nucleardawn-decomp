/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_DNt::func_800A7314(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        unk247 = 1;
        unk26C = 0;
        cmd->unk04 = 0;
        cmd->state = 0;
        if (GetLevel() >= 2)
        {
            D_800CA2E4->func_80063500(param->unk00);
        }
        func_80056BE8(param->unk00, 12, 1);
    }
    switch (unk26C)
    {
    case 0:
    {
        s32 sound;

        func_8005423C(cmd->unk02, -1);
        unk3C = 0;
        switch (cmd->unk02)
        {
        case 88:
        case 89:
        case 90:
        {
            Vec3* p = GetPos();

            pos.x = GetPlayerPos().x;
            p->z = GetPlayerPos().z;
            GetRot()->vy = GetPlayerRot().vy;
            sound = 158;
            break;
        }
        default:
            sound = 158;
            break;
        }
        if (func_80056C38(param->unk00, 3) == 0)
        {
            func_800566C4(sound, 0);
        }
        unk26C++;
        break;
    }
    case 1:
        if (!(cmd->unk04 & 1))
        {
            func_800A7EC0(1);
        }
        if (cmd->unk04 == 30)
        {
            collider.Disable();
        }
        if (IsDamageEnd())
        {
            if (cmd->unk02 == 87)
            {
                collider.Disable();
                unk26C = -1;
            }
            else
            {
                unk26C++;
            }
        }
        cmd->unk04++;
        break;
    case 2:
        collider.Disable();
        unk250 = 30;
        unk254 = 1;
        unk258 = 1;
        unk26C++;
        break;
    case 3:
        if (unk250 > 0)
        {
            unk254--;
            if (unk254 == 0)
            {
                unk254 = unk258;
                unk258 -= unk258 >= 2;
                unk250--;
                if (unk250 & 1)
                {
                    func_80056FA8(unk184, 1);
                }
                else
                {
                    func_80056FA8(unk184, 0);
                }
            }
        }
        else
        {
            unk26C = 4;
        }
        break;
    default:
        func_80056FA8(unk184, 1);
        cmd->state = 1;
        {
            s32 level = GetLevel();

            no = 0x400;
            if (level < 2)
            {
                D_800CA2E4->func_80063500(param->unk00);
            }
        }
        break;
    }
    return no;
}

s32 Ezako_DNt::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZDNt_Default:
        DebugPrintColor(64, 0xFFFF, "eZDNt_Default \n");
        break;
    case eZDNt_Guard:
        DebugPrintColor(64, 0xFFFF, "eZDNt_Guard \n");
        break;
    case eZDNt_Attack:
        DebugPrintColor(64, 0xFFFF, "eZDNt_Attack \n");
        break;
    case eZDNt_Dead:
        DebugPrintColor(64, 0xFFFF, "eZDNt_Dead \n");
        break;
    }
    if (no == 1 && cmd->state == 1)
    {
        no = 0;
        wait = 2;
        state = eZDNt_Attack;
        if (isAlone == 0)
        {
            func_80056BE8(param->unk00, 12, 1);
        }
        cmd->state = 0;
        alarmed = 1;
    }

    switch (state)
    {
    case eZDNt_Default:
    {
        if (alarmed == 0 && unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            no = 0;
            wait = 10;
            cmd->state = 0;
            state = eZDNt_Attack;
            if (isAlone == 0)
            {
                func_80056BE8(param->unk00, 12, 1);
            }
            alarmed = 1;
            break;
        }
        if (isAlone == 0)
        {
            FastParam* group = func_800A8470(3, 0);
            if (group != NULL)
            {
                if (D_800C5640->func_8001CB64(D_800CA2E4->func_800647E4(group->time), 12) == 1)
                {
                    alarmed = 1;
                }
                if (group->dir != 0x7FFF)
                {
                    if (D_800C5640->func_8001CB64(D_800CA2E4->func_800647E4(group->dir), 12) == 1)
                    {
                        alarmed = 1;
                    }
                }
            }
        }
        if (alarmed == 1)
        {
            no = 0;
            wait = 10;
            cmd->state = 0;
            state = eZDNt_Attack;
            func_80056BE8(param->unk00, 12, 1);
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
                no = 9;
                cmd->no = 6;
                cmd->data = func_800A8470(1, 0);
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (func_800A8470(2, 0) != NULL)
            {
                FastParam* navi = func_800A8470(2, 0);
                DebugPrintColor(64, 0xFFFF, "isUp %d %d : %d %d\n", unk74->unk00 - 1, unk18C[unk74->unk00 - 1], naviIndex,
                                navi[naviIndex].time);
            }
            if (IsParam() && unk74->unk18 == 1)
            {
                s32 n = unk74->unk00 - 1;
                if (n > 0)
                {
                    s32 point = unk18C[n];
                    if (func_800A8470(2, 0) == NULL)
                    {
                        DebugPrint(64, "Ezako_DNt GetNavi_IndexError\n");
                    }
                    FastParam* navi = func_800A8470(2, 0);
                    if (navi != NULL)
                    {
                        if (navi[naviIndex].time == point)
                        {
                            no = 5;
                            cmd->no = 0;
                            cmd->unk02 = navi[naviIndex].dir;
                            naviIndex++;
                            if (navi[naviIndex].time == 0x7FFF)
                            {
                                naviIndex = 0;
                            }
                        }
                    }
                }
            }
            break;
        }
        break;
    }
    case eZDNt_Guard:
        if (abs(unk234) > unk1DE * 2 + 5)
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
            no = 12;
            state = eZDNt_Attack;
            unk3C = 0;
            cmd->no = 2;
            cmd->state = 0;
            lostTime = 0;
        }
        else if (lostTime > 400)
        {
            no = 0;
            wait = 20;
            cmd->state = 0;
            alarmed = 0;
            lostTime = 0;
            state = eZDNt_Default;
        }
        else
        {
            lostTime++;
        }
        break;
    case eZDNt_Attack:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                cmd->state = 0;
                if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
                {
                    func_8005423C(48, -1);
                    no = 12;
                    unk3C = 0;
                    cmd->no = 2;
                }
                else
                {
                    no = 9;
                    cmd->no = 10;
                    cmd->unk02 = unk1DC;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (unk232 < range0 && unk232 != -1 && unk246 >= 2)
            {
                func_8005423C(48, -1);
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
            break;
        case 12:
            if (cmd->state == 1)
            {
                no = 13;
                if (func_800A510C(1) == 3)
                {
                    cmd->no = 0x3041;
                    cmd->unk02 = (rand() & 7) + 5;
                    cmd->unk04 = 1;
                }
                else
                {
                    cmd->no = 0x3040;
                    cmd->unk02 = unk2B8 + (rand() & 7);
                    cmd->unk04 = unk2BA;
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                wait = (rand() & 15) + 15;
            }
            break;
        }
        break;
    }
    return no;
}
