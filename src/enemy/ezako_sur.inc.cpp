/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_SUR::func_800A7314(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        deadStep = 0;
    }
    switch (deadStep)
    {
    case 0:
        func_800566C4(158, 0);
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
            break;
        }
        }
        if (lastWords != NULL && isHappy == 0)
        {
            D_800CA2E4->func_80065AD4(lastWords, 90);
        }
        deadStep++;
        break;
    case 1:
        func_800A7EC0(1);
        if (IsDamageEnd())
        {
            deadStep++;
        }
        break;
    case 2:
        collider.Disable();
        blinkCount = 30;
        blinkWait = 1;
        blinkTime = 1;
        deadStep++;
        break;
    case 3:
        if (blinkCount > 0)
        {
            blinkWait--;
            if (blinkWait == 0)
            {
                blinkWait = blinkTime;
                blinkTime -= blinkTime >= 2;
                blinkCount--;
                if (blinkCount & 1)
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
            deadStep++;
        }
        break;
    default:
        func_80056FA8(unk184, 1);
        cmd->state = 1;
        no = 0x400;
        D_800CA2E4->func_80063500(param->unk00);
        break;
    }
    return no;
}

s32 Ezako_SUR::Think(s32 no, Command* cmd)
{
    if (no == 1 && cmd->state == 1)
    {
        if (state == eZSUR_Attack)
        {
            no = 0;
            wait = 5;
            cmd->state = 0;
        }
        else
        {
            state = eZSUR_Default;
            D_800CA2E4->func_80065AD4(surpriseWords, 45);
            if (shouted == 0)
            {
                func_800566C4(0x25E, 0);
                shouted = 1;
            }
            surprise = 1;
            no = 5;
            wait = 100;
            cmd->no = 0;
            cmd->unk02 = 102;
            cmd->state = 0;
        }
    }

    switch (state)
    {
    case eZSUR_Start:
        DebugPrintColor(64, 0xFFFF, "eZSUR_Start ");
        break;
    case eZSUR_Default:
        DebugPrintColor(64, 0xFFFF, "eZSUR_Default ");
        break;
    case eZSUR_Happy:
        DebugPrintColor(64, 0xFFFF, "eZSUR_Happy ");
        break;
    case eZSUR_Door:
        DebugPrintColor(64, 0xFFFF, "eZSUR_Door ");
        break;
    case eZSUR_Runaway:
        DebugPrintColor(64, 0xFFFF, "eZSUR_Runaway ");
        break;
    case eZSUR_Attack:
        DebugPrintColor(64, 0xFFFF, "eZSUR_Attack ");
        break;
    case eZSUR_Dead:
        DebugPrintColor(64, 0xFFFF, "eZSUR_Dead ");
        break;
    }
    DebugPrintColor(64, 0xFF, "%d (Time %d)\n", sector, wait);
    DebugPrintColor(64, 0xFF, "PlayerCar %d : EnemyCar  %d\n", D_800CA2E4->unk260->collider.unk1A, collider.unk1A);

    switch (state)
    {
    case eZSUR_Default:
        switch (surprise)
        {
        case 0:
            if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
            {
                if (shouted == 0)
                {
                    func_800566C4(0x25E, 0);
                    shouted = 1;
                }
                D_800CA2E4->func_80065AD4(surpriseWords, 90);
                unk244 = 0x300;
                unk3C = 0;
                func_8005423C(102, -1);
                no = 5;
                wait = 120;
                surprise = 1;
                cmd->state = 0;
            }
            switch (no)
            {
            case 0:
                if (wait < 0)
                {
                    no = 5;
                    cmd->no = 0;
                    cmd->unk02 = 2;
                }
                else
                {
                    wait--;
                }
                break;
            case 5:
                if (cmd->state == 1)
                {
                    cmd->no = 0;
                    cmd->unk02 = 2;
                    cmd->state = 0;
                }
                break;
            }
            break;
        case 1:
            DebugPrintColor(64, 0xFFFF, "eEmGeki_1 %d ", wait);
            if (abs(unk234) > unk1DE * 2 + 10)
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
            if (wait < 0)
            {
                if (unk232 != -1 && unk232 < unk2B4)
                {
                    D_800CA2E4->func_80065AD4(happyWords, 90);
                    no = 5;
                    wait = 120;
                    cmd->state = 0;
                    isHappy = 1;
                    state = eZSUR_Happy;
                }
                else
                {
                    no = 0;
                    state = eZSUR_Attack;
                    wait = 60;
                    cmd->state = 0;
                }
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    case eZSUR_Happy:
        if (abs(unk234) > unk1DE + 10)
        {
            if (unk234 > 0)
            {
                GetRot()->vy += unk1DE;
            }
            else
            {
                GetRot()->vy -= unk1DE;
            }
            GetRot()->vy %= 4095;
        }
        switch (no)
        {
        case 5:
            DebugPrintColor(64, 0xFFFF, "eEmGeki_2 %d ", wait);
            if (wait < 0)
            {
                state = eZSUR_Attack;
                no = 0;
                wait = 10;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    case eZSUR_Attack:
        switch (no)
        {
        case 0:
            if (abs(unk234) > unk1DE + 10)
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
            if (unk232 < unk2B0 && unk232 != -1 && unk246 >= 2)
            {
                no = 12;
                unk3C = 0;
                cmd->no = 2;
                cmd->state = 0;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                no = 13;
                if (func_800A510C(1) == 3)
                {
                    cmd->no = 0xB041;
                    cmd->unk02 = 10;
                    cmd->unk04 = 1;
                    cmd->state = 0;
                }
                else if (func_800A510C(0) == 3)
                {
                    cmd->no = 0xB040;
                    cmd->unk02 = unk2BC;
                    cmd->unk04 = unk2BE;
                    cmd->state = 0;
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 5;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZSUR_Runaway:
        DebugPrintColor(64, 0xFF, "mPlSDist %d mEnPram.lookdist %d \n", unk232, unk1DC);
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (unk232 > unk1DC || unk232 == -1)
                {
                    no = 9;
                    cmd->no = 0;
                    if (GetFastParam() != NULL)
                    {
                        cmd->data = GetFastParam();
                    }
                    else
                    {
                        DebugPrint(64, "Ezako_SUR GetNavi_IndexError\n");
                    }
                    cmd->state = 0;
                    state = eZSUR_Default;
                }
                else
                {
                    no = 9;
                    cmd->no = 10;
                    cmd->state = 0;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (cmd->state != 0)
            {
                no = 0;
                ResetMotion(0);
                cmd->state = 0;
                wait = 10;
            }
            else if (unk232 > unk1DC || unk232 == -1)
            {
                no = 0;
                wait = 10;
                ResetMotion(0);
            }
            else if (func_800A510C(0) >= 3)
            {
                no = 0;
                ResetMotion(0);
                cmd->state = 0;
                wait = 15;
                state = eZSUR_Attack;
            }
            else
            {
                if (unk230 <= unk1DC / 2)
                {
                    func_8005423C(4, -1);
                }
                else
                {
                    func_8005423C(6, -1);
                }
            }
            break;
        }
        break;
    case eZSUR_Dead:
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
    case eZSUR_Arrive:
        switch (no)
        {
        case 0:
            if (wait >= 0)
            {
                wait--;
            }
            break;
        case 9:
            s32 point = unk74->unk00;
            if (unk188 == point)
            {
                no = 0;
                wait = 50;
                func_8005423C(0, -1);
                unk3C = 0;
            }
            break;
        }
        break;
    }
    return no;
}
