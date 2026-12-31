/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_SS::CheckBox()
{
    s32 result = 0;
    Cylinder area;
    s32 mask;
    s16 height;
    s16 range;

    area.pos = pos;
    area.pos.x = (Sin(angle) * 25 >> 8) + area.pos.x;
    area.pos.z = (Cos(angle) * 25 >> 8) + area.pos.z;
    mask = 0;
    height = -1;
    range = 10;
    if (D_800CB61C->func_80076704(mask, &area, height, range, &collider)->kind == 9)
    {
        result = 1;
    }
    checkBoxTime = 0;
    return result;
}

s32 Ezako_SS::Think(s32 no, Command* cmd)
{
    if (no == 1 && cmd->state == 1)
    {
        wait = 1;
        unk2C8 = 1;
        if (state != eZSS_Rolling)
        {
            state = eZSS_Search;
        }
        no = 0;
        cmd->state = 0;
        unk2B6 = 1;
        unk200 = 0;
    }

    if (GetFastParam() != NULL)
    {
        switch (GetFastParam()->dir)
        {
        case eEsdSit:
            DebugPrintColor(0x40, 0xFFFF, "eEsdSit %d \n", GetFastParam()->dir);
            break;
        case eEsdLeft:
            DebugPrintColor(0x40, 0xFFFF, "eEsdLeft %d \n", GetFastParam()->dir);
            break;
        case eEsdRight:
            DebugPrintColor(0x40, 0xFFFF, "eEsdRight %d \n", GetFastParam()->dir);
            break;
        }
    }
    else
    {
        DebugPrint(0x40, "Ezako_SS FastParam_Error\n");
    }
    switch (state)
    {
    case eZSS_Start:
        DebugPrintColor(0x40, 0xFFFF, "eZSS_Start ");
        break;
    case eZSS_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZSS_Default ");
        break;
    case eZSS_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZSS_Search ");
        break;
    case eZSS_Rolling:
        DebugPrintColor(0x40, 0xFFFF, "eZSS_Rolling ");
        break;
    case eZSS_Door:
        DebugPrintColor(0x40, 0xFFFF, "eZSS_Door ");
        break;
    case eZSS_Attack:
        DebugPrintColor(0x40, 0xFFFF, "eZSS_Attack ");
        break;
    case eZSS_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZSS_Dead ");
        break;
    }

    DebugPrintColor(0x40, 0xFF, "mWaitWork %d \n", wait);
    DebugPrintColor(0x40, 0xFF, "mWaitWork %d \n", wait);
    if (dir == eEsdLeft)
    {
        DebugPrintColor(0x40, 0xFF, "eEsdLeft ");
    }
    else
    {
        DebugPrintColor(0x40, 0xFF, "eEsdRight ");
    }
    DebugPrintColor(0x40, 0xFF, " %d \n", dir);
    DebugPrintColor(0x40, 0xFF, "mPlSDist %d %d[%d]\n", unk232, unk1DC, GetAwareness());
    DebugPrintColor(0x40, 0xFF, "mCheckBoxTime %d %d \n", checkBox, checkBoxTime);

    if (checkBox == 1)
    {
        if (checkBoxTime > 1000)
        {
            checkBoxTime = 0;
            if (CheckBox() == 1)
            {
                checkBox = 2;
                state = eZSS_Box;
                wait = 40;
            }
        }
        else
        {
            checkBoxTime++;
        }
    }
    if (state != eZSS_Default)
    {
        D_800CA2E4->func_80069BB4();
    }

    switch (state)
    {
    case eZSS_Default:
        if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            if (CheckBox() == 1)
            {
                checkBox = 1;
            }
            unk244 = 0x300;
            DebugPrintColor(0x40, 0xFF, "PlayerCheck %d %d[%d]\n", unk232, unk1DC, GetAwareness());
            no = 0;
            unk2B6 = 0;
            cmd->state = 0;
            state = eZSS_Search;
            wait = (rand() & 0x1F) + 10;
        }
        else
        {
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
                    if (GetFastParam() != NULL)
                    {
                        wait = 200;
                    }
                    else
                    {
                        wait = GetFastParam()->time;
                    }
                    no = 0;
                    cmd->state = 0;
                }
                break;
            case 0:
                if (wait < 0)
                {
                    unk244 = 0x100;
                    if (rand() & 1)
                    {
                        no = 7;
                        cmd->no = 0;
                        cmd->state = 0;
                    }
                    else
                    {
                        no = 5;
                        cmd->no = 0;
                        cmd->unk02 = 3;
                        cmd->unk04 = 1;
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
                    no = 0;
                    wait = 20;
                    cmd->state = 0;
                }
                break;
            }
        }
        break;
    case eZSS_Search:
        if (no == 0)
        {
            DebugPrintColor(0x40, 0xFF, "mWaitWork %d \n", wait);
            DebugPrintColor(0x40, 0xFF, "PlayerCheck %d %d[%d]\n", unk232, unk1DC, GetAwareness());
            if (abs(unk234) > unk1DE + 5)
            {
                if (unk234 > 0)
                {
                    rot.AddY(unk1DE);
                }
                else
                {
                    rot.SubY(unk1DE);
                }
                rot.WrapY();
            }
            if (wait > 1)
            {
                wait--;
            }
            else
            {
                no = 0;
                wait = 1;
                cmd->state = 0;
                state = eZSS_Shoot;
            }
        }
        break;
    case eZSS_Shoot:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                no = 8;
                if (GetFastParam() != NULL)
                {
                    wait = GetFastParam()->time;
                }
                else
                {
                    wait = 300;
                }
                cmd->unk04 = 0x44;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 8:
            if (wait < 0)
            {
                func_8005423C(0x30, -1);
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
                if (func_800A510C(1) == 3)
                {
                    cmd->no = 0xB041;
                    cmd->unk02 = 5;
                    cmd->unk04 = 1;
                    cmd->state = 0;
                    if (unk2C8 == 1)
                    {
                        cmd->unk02 = unk2CC;
                    }
                    no = 13;
                }
                else if (func_800A510C(0) == 3)
                {
                    cmd->no = 0xB040;
                    cmd->unk02 = unk2BC;
                    cmd->unk04 = unk2BE;
                    cmd->state = 0;
                    if (unk2C8 == 1)
                    {
                        cmd->unk02 = unk2CA;
                    }
                    no = 13;
                }
                else
                {
                    no = 0;
                    wait = (rand() & 0xF) + 10;
                    cmd->state = 0;
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                wait = (rand() & 0xF) + 10;
                cmd->state = 0;
                state = eZSS_Search;
                unk2C8 = 1;
            }
            break;
        }
        break;
    case eZSS_3:
    case eZSS_Rolling:
        switch (step)
        {
        case 0:
            DebugPrintColor(0x40, 0xFF00, "STEP_START  \n");
            break;
        case 1:
            DebugPrintColor(0x40, 0xFF00, "STEP_CHECK1  \n");
            break;
        case 3:
            DebugPrintColor(0x40, 0xFF00, "STEP_WAIT1  \n");
            break;
        case 4:
            DebugPrintColor(0x40, 0xFF00, "STEP_SELECT  \n");
            break;
        case 5:
            DebugPrintColor(0x40, 0xFF00, "STEP_TURN  \n");
            break;
        case 6:
            DebugPrintColor(0x40, 0xFF00, "STEP_ATTACK  \n");
            break;
        case 7:
            DebugPrintColor(0x40, 0xFF00, "STEP_CHECK2  \n");
            break;
        case 8:
            DebugPrintColor(0x40, 0xFF00, "STEP_WAIT2 \n");
            break;
        case 10:
            DebugPrintColor(0x40, 0xFF00, "STEP_OUTLOOK \n");
            break;
        }
        if (unk230 < 600 && unk2C2 == 0)
        {
            func_8005423C(0, -1);
            no = 12;
            cmd->no = 2;
            cmd->state = 0;
            step = 10;
            wait = 5;
            unk200 = 0;
            unk2C2 = 1;
            break;
        }
        switch (step)
        {
        case 0:
            cmd->state = 0;
            no = 0;
            unk2C0 = unk234;
            rot.AddY(unk234);
            wait = 1;
            if (rand() & 1)
            {
                step = 1;
            }
            else
            {
                step = 2;
            }
            break;
        case 2:
            if (wait < 0)
            {
                func_8005423C(3, -1);
                step = 1;
                wait = (rand() & 0x3F) + 40;
            }
            else
            {
                wait--;
            }
            break;
        case 1:
            if (wait < 0)
            {
                if (func_800A510C(1) >= 2)
                {
                    cmd->no = 0xB040;
                    cmd->unk02 = unk2BC;
                    cmd->unk04 = unk2BE;
                    cmd->state = 0;
                    if (unk2C8 == 1)
                    {
                        cmd->unk02 = unk2CA;
                    }
                    no = 13;
                    step = 3;
                }
                else
                {
                    unk200 = 0;
                    func_8005423C(0x30, -1);
                    step = 2;
                    wait = (rand() & 0x1E) + 50;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 3:
            if (cmd->state == 1)
            {
                step = 4;
                wait = (rand() & 3) + 5;
            }
            break;
        case 4:
            if (wait < 0)
            {
                if (D_800CA2E4->func_80063BD0(&collider) != 1)
                {
                    step = 0;
                }
                else
                {
                    rot.SubY(unk234);
                    no = 0;
                    if (dir == eEsdLeft)
                    {
                        func_8005423C(10, -1);
                    }
                    else
                    {
                        func_8005423C(11, -1);
                    }
                    cmd->state = 0;
                    unk200 = -1;
                    step = 5;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 5:
            if (IsMotionEnd())
            {
                s32 time;

                func_8005423C(3, -1);
                step = 6;
                if (GetFastParam() != NULL)
                {
                    time = GetFastParam()->time;
                }
                else
                {
                    time = 100;
                }
                wait = rand() % time + time;
                unk200 = 0;
            }
            break;
        case 6:
            if (wait < 0)
            {
                func_8005423C(3, -1);
                step = 7;
                wait = 30;
            }
            else
            {
                wait--;
            }
            break;
        case 7:
            if (dir == eEsdLeft)
            {
                func_8005423C(11, -1);
            }
            else
            {
                func_8005423C(10, -1);
            }
            unk200 = -1;
            step = 8;
            break;
        case 8:
            if (IsMotionEnd())
            {
                unk200 = 0;
                func_8005423C(0x40, -1);
                step = 0;
                wait = 2;
            }
            break;
        case 10:
            DebugPrintColor(0x40, 0xFF00, "eEmTurn Debug1 %d\n", unk234);
            switch (no)
            {
            case 0:
                if (wait < 0)
                {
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
                DebugPrintColor(0x40, 0xFF00, "eEmTurn Debug2 %d\n", unk234);
                if (cmd->state == 1)
                {
                    if (func_800A510C(1) == 3)
                    {
                        cmd->no = 0xB041;
                        cmd->unk02 = 5;
                        cmd->unk04 = 1;
                        cmd->state = 0;
                        if (unk2C8 == 1)
                        {
                            cmd->unk02 = unk2CC;
                        }
                        no = 13;
                    }
                    else if (func_800A510C(0) == 3)
                    {
                        cmd->no = 0xB040;
                        cmd->unk02 = unk2BC;
                        cmd->unk04 = unk2BE;
                        cmd->state = 0;
                        if (unk2C8 == 1)
                        {
                            cmd->unk02 = unk2CA;
                        }
                        no = 13;
                    }
                    else
                    {
                        no = 0;
                        wait = 10;
                        cmd->state = 0;
                    }
                }
                break;
            case 13:
                if (cmd->state == 1)
                {
                    no = 0;
                    wait = 10;
                    cmd->state = 0;
                }
                break;
            }
            break;
        }
        break;
    case eZSS_Attack:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                ResetMotion(0);
                wait = 10;
                cmd->state = 0;
                state = eZSS_Search;
            }
            else
            {
                wait--;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                if (unk232 < unk2AC && unk232 != -1 && unk246 >= 2)
                {
                    no = 13;
                    if (func_800A510C(1) == 3)
                    {
                        cmd->no = 0xB041;
                        cmd->unk02 = 5;
                        cmd->unk04 = 1;
                        cmd->state = 0;
                        if (unk2C8 == 1)
                        {
                            cmd->unk02 = unk2CC;
                        }
                    }
                    else if (func_800A510C(0) == 3)
                    {
                        cmd->no = 0xB040;
                        cmd->unk02 = unk2BC;
                        cmd->unk04 = unk2BE;
                        cmd->state = 0;
                        if (unk2C8 == 1)
                        {
                            cmd->unk02 = unk2CA;
                        }
                    }
                    else
                    {
                        wait = 1;
                    }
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
    case eZSS_Box:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                no = 9;
                cmd->no = 10;
                cmd->unk02 = unk1DC;
                cmd->state = 0;
            }
            else
            {
                wait--;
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
            break;
        case 12:
            if (cmd->state == 1)
            {
                if (unk232 < unk2AC && unk232 != -1 && unk246 >= 2)
                {
                    no = 13;
                    if (func_800A510C(1) == 3)
                    {
                        cmd->no = 0xB041;
                        cmd->unk02 = 5;
                        cmd->unk04 = 1;
                        cmd->state = 0;
                        if (unk2C8 == 1)
                        {
                            cmd->unk02 = unk2CC;
                        }
                    }
                    else if (func_800A510C(0) == 3)
                    {
                        cmd->no = 0xB040;
                        cmd->unk02 = unk2BC;
                        cmd->unk04 = unk2BE;
                        cmd->state = 0;
                        if (unk2C8 == 1)
                        {
                            cmd->unk02 = unk2CA;
                        }
                    }
                    else
                    {
                        no = 0;
                        wait = 20;
                        cmd->state = 0;
                    }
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
    case eZSS_Dead:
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
    case eZSS_Door:
    case eZSS_10:
        break;
    }
    return no;
}
