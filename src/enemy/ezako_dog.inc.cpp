/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_Dog::func_800A7314(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        unk26C = 0;
        cmd->state = 0;
    }
    switch (unk26C)
    {
    case 0:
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
        case 19:
        case 20:
        case 87:
            rot.vy = unk23E;
            break;
        }
        unk26C++;
        break;
    case 1:
        func_800A7EC0(1);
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
        no = 0x400;
        D_800CA2E4->func_80063500(param->unk00);
        break;
    }
    return no;
}

s32 Ezako_Dog::StartMove(Command* cmd)
{
    s32 own;
    s32 next;

    wait = 10;
    if ((own = sector) == (next = D_800CA2E4->unk260->sector))
    {
        if (own == targetSector)
        {
            if (attackCount < 2)
            {
                func_8005423C(3, -1);
                unk3C = 0;
                cmd->no = 2;
                cmd->state = 0;
                wait = (rand() & 25) + 10;
                D_800CA2E4->func_80063E08(voice);
                D_800CA2E4->func_80063FF8(550, voice);
                return 12;
            }
            attackCount = 0;
            targetSector = homeSector;
        }
        else
        {
            targetSector = homeSector;
        }
    }
    else
    {
        targetSector = next;
    }
    unk298 = cmd->no;
    cmd->no = 1;
    cmd->data = &targetSector;
    cmd->state = 0;
    return 9;
}

s32 Ezako_Dog::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZDog_Default:
        DebugPrintColor(64, 0xFFFF, "eZDog_Default \n");
        break;
    case eZDog_Away:
        DebugPrintColor(64, 0xFFFF, "eZDog_Away \n");
        break;
    case eZDog_Door:
        DebugPrintColor(64, 0xFFFF, "eZDog_Door \n");
        break;
    case eZDog_Dead:
        DebugPrintColor(64, 0xFFFF, "eZDog_Dead \n");
        break;
    }
    if (no == 1 && cmd->state == 1)
    {
        D_800CA2E4->func_80063E08(voice);
        switch (state)
        {
        case eZDog_Away:
            wait = 3;
            break;
        case eZDog_Default:
        case eZDog_Door:
            wait = 10;
            break;
        }
        no = 0;
        state = eZDog_Away;
        cmd->state = 0;
    }
    if (state != eZDog_Default)
    {
        D_800CA2E4->func_80069BB4();
    }

    switch (state)
    {
    case eZDog_Default:
        if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
        {
            no = 9;
            unk244 = 0x300;
            cmd->no = 10;
            cmd->unk02 = unk1DC;
            cmd->state = 0;
            state = eZDog_Away;
            func_800566C4(0x227, 0);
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
                wait = 100;
                cmd->state = 0;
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
        case 9:
            if (cmd->state != 0)
            {
                no = 0;
                cmd->state = 0;
                wait = 10;
            }
            break;
        }
        break;
    case eZDog_Away:
        DebugPrintColor(64, 0xFFFF, "mAttackCount %d %d \n", attackCount, wait);
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                no = StartMove(cmd);
                func_800566C4(0x227, 0);
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (attackCount < 2 && unk232 < unk2B0 && unk232 != -1)
            {
                func_8005423C(3, -1);
                no = 12;
                unk3C = 0;
                cmd->no = 2;
                cmd->state = 0;
                wait = (rand() & 25) + 10;
                if (GetLevel() == 2)
                {
                    wait >>= 2;
                }
            }
            else if (cmd->state != 0)
            {
                no = 0;
                attackCount = 0;
                wait = 1;
                cmd->state = 0;
                attackCount = 0;
            }
            break;
        case 12:
            if (wait < 0)
            {
                if (cmd->state == 1)
                {
                    no = 13;
                    D_800CA2E4->func_80063E08(voice);
                    cmd->no = 0x3040;
                    cmd->unk02 = unk2BA;
                    cmd->unk04 = unk2BC;
                    cmd->state = 0;
                    func_800566C4(0x227, 0);
                    break;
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
                attackCount++;
                no = StartMove(cmd);
            }
            break;
        }
        break;
    case eZDog_Return:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                cmd->no = 10;
                no = 9;
                cmd->unk02 = unk1DC;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (unk232 < 300)
            {
                cmd->state = 0;
            }
            break;
        }
        /* fallthrough */
    case eZDog_Dead:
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
                unk244 = 0x100;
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
