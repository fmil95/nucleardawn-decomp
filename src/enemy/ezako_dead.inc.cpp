/* Compiled as a part of the enemy source of each overlay */

inline s32 GetTime(Ezako_Dead* e, s32 kind)
{
    if (e->func_800A8470(kind, 0) == NULL)
    {
        return 300;
    }
    return e->func_800A8470(kind, 0)->time;
}

s32 Ezako_Dead::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZDead_Start:
        DebugPrintColor(64, 0xFFFF, "eZDead_Start ");
        break;
    case eZDead_Default:
        DebugPrintColor(64, 0xFFFF, "eZDead_Default ");
        break;
    case eZDead_Fake:
        DebugPrintColor(64, 0xFFFF, "eZDead_Fake ");
        break;
    case eZDead_Door:
        DebugPrintColor(64, 0xFFFF, "eZDead_Door ");
        break;
    case eZDead_Attack:
        DebugPrintColor(64, 0xFFFF, "eZDead_Attack ");
        break;
    case eZDead_Dead:
        DebugPrintColor(64, 0xFFFF, "eZDead_Dead ");
        break;
    }
    DebugPrintColor(64, 0xFFFF, "Weapon Main:%d Sub:%d Range:%d\n", unk2B2, unk2B4, unk230);
    if (no == 1)
    {
        no = 0;
        if (state != eZDead_Fake && fake == 0)
        {
            no = 5;
            state = eZDead_Fake;
            unk3C = 0;
            cmd->no = 0;
            cmd->unk02 = 80;
            cmd->state = 0;
            wait = GetTime(this, 1);
            unk200 = -1;
            rot.vy = unk23E;
            collider.DisableBody();
            fake = 1;
        }
        else
        {
            state = eZDead_Attack;
            wait = 5;
            cmd->state = 0;
        }
        DebugPrintColor(64, 0xFFFF, "eEmDamage!!\n");
    }

    switch (state)
    {
    case eZDead_Default:
        if (unk230 < unk1DC && unk232 != -1 && unk246 >= 2)
        {
            state = eZDead_Attack;
            ResetMotion(0);
            no = 12;
            cmd->no = 2;
            cmd->state = 0;
        }
        break;
    case eZDead_Attack:
        switch (no)
        {
        case 0:
            if (unk230 < unk2B2 && func_800A510C(0) == 3)
            {
                ResetMotion(0);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            else if (wait < 0)
            {
                unk244 = 0x300;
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
        case 12:
            if (cmd->state == 1)
            {
                if (unk230 < unk2B2 && unk246 == 3)
                {
                    no = 13;
                    if (func_800A510C(1) == 3)
                    {
                        cmd->no = 0xB041;
                        cmd->unk02 = unk2B6;
                        cmd->unk04 = 1;
                    }
                    else if (func_800A510C(0) == 3)
                    {
                        cmd->no = 0xB040;
                        cmd->unk02 = unk2B8;
                        cmd->unk04 = unk2BA;
                    }
                    else
                    {
                        wait = 0;
                    }
                }
                else
                {
                    wait = 5;
                    no = 0;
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
        case 9:
            if (unk230 < unk2B2 && func_800A510C(0) == 3)
            {
                ResetMotion(0);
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
        }
        break;
    case eZDead_Fake:
        switch (no)
        {
        case 5:
            if (cmd->state != 0)
            {
                unk200 = 0;
            }
            if (fake == 1)
            {
                if (wait < 0 || unk230 < unk2B4)
                {
                    unk3C = 0;
                    cmd->no = 0;
                    cmd->unk02 = 3;
                    cmd->state = 0;
                    fake = 2;
                    unk274 = 0;
                    wait = unk2B6 + 5;
                }
                else
                {
                    wait--;
                }
            }
            else if (cmd->state == 1 && wait < 0)
            {
                state = eZDead_Attack;
                ResetMotion(68);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
                collider.DisableBody();
                fake = 0;
            }
            else
            {
                collider.bottom = -5;
                wait--;
            }
            break;
        }
        break;
    case eZDead_Dead:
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
