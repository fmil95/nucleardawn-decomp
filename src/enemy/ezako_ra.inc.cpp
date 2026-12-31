/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_RA::func_800A7314(s32 no, Command* cmd)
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
        if (unk1E8 != NULL)
        {
            D_800CA2E4->func_80065AD4(unk1E8, 120);
        }
        unk26C++;
        break;
    case 1:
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
        unk250 = 8;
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
            func_800566C4(0x236, 0);
            D_800CC5FC->func_8007AED4(2, 4, 0x1000, 0x40);
            {
                Vec3 p = pos;
                D_800C8978->func_80040210(5);
                new Effect(D_800CA374, 0x10, unk40, 0, 0, 1, p);
            }
            {
                MATRIX m;

                ((Matrix*)&m)->Copy((Matrix*)&unk44->GetBone(0)->model->local);
                func_8004602C(&m, rand() & 0xFFF);
                new Corpse(m, 0x68000A);
                func_8004602C(&m, rand() & 0xFFF);
                new Corpse(m, 0x68000B);
            }
            unk26C++;
        }
        break;
    default:
        func_80056FA8(unk184, 1);
        cmd->state = 1;
        D_800CA2E4->func_80063500(param->unk00);
        no = 0x400;
        break;
    }
    return no;
}

inline s32 IsTurning(s16 angle)
{
    s32 result = 0;

    if (angle < 0xF6A)
    {
        result = angle > 150;
    }
    return result;
}

s32 Ezako_RA::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZRA_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZRA_Default \n");
        break;
    case eZRA_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZRA_Search \n");
        break;
    case eZRA_Return:
        DebugPrintColor(0x40, 0xFFFF, "eZRA_Return \n");
        break;
    case eZRA_Door:
        DebugPrintColor(0x40, 0xFFFF, "eZRA_Door \n");
        break;
    case eZRA_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZRA_Dead \n");
        break;
    case eZRA_Jump:
        DebugPrintColor(0x40, 0xFFFF, "eZRA_Jump \n");
        break;
    case eZRA_Fall:
        DebugPrintColor(0x40, 0xFFFF, "eZRA_Fall \n");
        break;
    }
    if (no == 1 && cmd->state == 1)
    {
        switch (state)
        {
        case eZRA_Default:
            wait = 10;
            break;
        case eZRA_Search:
            wait = 3;
            break;
        case eZRA_Door:
            wait = 10;
            break;
        case eZRA_Return:
            wait = 5;
            break;
        }
        no = 0;
        cmd->state = 0;
    }
    Vec3 p;
    do
    {
        p = pos;
    } while (0);
    if (no == 9)
    {
        if (moving != 0)
        {
            s16 left, right;
            D_800CA2E4->func_8005A364(0, &p, 0x1000, &left, &right, 0, 0);
            func_80039FC0(voice->no, left, right);
        }
        if (moving == 0)
        {
            D_800CA2E4->func_80063FF8(0x235, voice);
            moving = 1;
        }
    }
    else if (moving != 0)
    {
        D_800CA2E4->func_80063E08(voice);
        moving = 0;
    }
    if (state != eZRA_Default)
    {
        D_800CA2E4->func_80069BB4();
    }

    switch (state)
    {
    case eZRA_Default:
        if (unk230 < 1500 && unk230 != -1)
        {
            cmd->state = 0;
            no = 0;
            if (ceilingY == 0)
            {
                state = eZRA_Search;
            }
            else
            {
                state = eZRA_Fall;
            }
            wait = 10;
            fallSpeed = 1;
            unk200 = -1;
            break;
        }
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                wait = 100;
                cmd->state = 0;
                no = 0;
                if (looksBack != 0)
                {
                    looksBack = 0;
                }
                else
                {
                    looksBack = 1;
                }
            }
            break;
        case 7:
            if (wait == 0)
            {
                no = 0;
                wait = 100;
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
                s32 motion = 0;
                switch (looksBack)
                {
                case 0:
                    motion = 96;
                    break;
                case 1:
                    motion = 97;
                    break;
                }
                no = 5;
                SetCommand(0, motion, 1, NULL);
                func_800566C4(0x237, 0);
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    case eZRA_Jump:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                switch (aimed)
                {
                case 0:
                    no = 11;
                    aimed = 1;
                    break;
                case 1:
                    no = 12;
                    cmd->no = 2;
                    cmd->state = 0;
                    aimed = 0;
                    break;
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
                cmd->no = 0x3040;
                cmd->unk02 = shots;
                no = 13;
                cmd->unk04 = unk2BA;
            }
            break;
        case 11:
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
    case eZRA_Fall:
        switch (no)
        {
        case 0:
            {
                s32 turning = 0;

                if (rot.vx < 0xF6A)
                {
                    turning = rot.vx > 150;
                }
                if (turning)
                {
                    rot.vx -= 120;
                    rot.vx %= 4096;
                }
            }
            if (GetPos()->y < 150)
            {
                GetPos()->y += fallSpeed;
                fallSpeed += 20;
                GetPos()->y %= 4096;
            }
            else
            {
                GetPos()->y = floorY;
                rot.vx = floorAngle;
                no = 0;
                cmd->state = 0;
                state = eZRA_Search;
                wait = 20;
                func_800566C4(0x238, 0);
                unk200 = 0;
            }
            break;
        }
        break;
    case eZRA_Search:
        if (unk232 < 350 && unk232 != -1)
        {
            ResetMotion(0);
            wait = 25;
            state = eZRA_Explode;
            break;
        }
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                cmd->no = 10;
                cmd->unk02 = unk1DC;
                no = 9;
                cmd->state = 0;
                unk244 = 0x300;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (cmd->state != 0)
            {
                ResetMotion(0);
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                no = 0;
                cmd->state = 0;
                wait = 5;
            }
            break;
        }
        break;
    case eZRA_Explode:
        if (wait == 1)
        {
            D_800CC5FC->func_8007AED4(2, 4, 0x1000, 0x40);
            {
                MATRIX m;

                ((Matrix*)&m)->Copy((Matrix*)&unk44->GetBone(0)->model->local);
                func_8004602C(&m, rand() & 0xFFF);
                new Corpse(m, 0x68000A);
                func_8004602C(&m, rand() & 0xFFF);
                new Corpse(m, 0x68000B);
            }
            D_800CA2E4->func_80063500(param->unk00);
        }
        if (wait < 0)
        {
            func_800566C4(0x236, 0);
            no = 0x600;
            p = pos;
            D_800C8978->func_80040210(5);
            new Effect(D_800CA374, 0x10, unk40, 0, 0, 1, p);
            cmd->state = 1;
        }
        else
        {
            wait--;
        }
        break;
    case eZRA_Dead:
        switch (no)
        {
        case 3:
            if (cmd->state == 1)
            {
                func_800566C4(0x236, 0);
                p = pos;
                D_800C8978->func_80040210(5);
                new Effect(D_800CA374, 0x10, unk40, 0, 0, 1, p);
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

s32 Ezako_RA::func_800A7EC0(s32 count)
{
    s32 i = 0;

    if (i < count)
    {
        do
        {
            Vec3 v;
            Vec3 p;
            i++;

            v.x = ((rand() >> 11) - 8) * collider.unk30.GetRange();
            v.y = -(rand() >> 11) * collider.unk30.GetRange();
            v.z = ((rand() >> 11) - 8) * collider.unk30.GetRange();
            p.x = unk48->GetBone(0)->model->local.t[0] + Scale(v.x);
            p.y = unk48->GetBone(0)->model->local.t[1] + Scale(v.y);
            p.z = unk48->GetBone(0)->model->local.t[2] + Scale(v.z);
            new Effect(D_800CA374, 0x33, unk40, 0x91, 0, 0x25, p);
        } while (i < count);
    }
}

s32 Ezako_RA::func_800A4F30(s32 no)
{
    HitInfo* info = &collider.unk30;
    s32 result = no;

    if (info->damage != 0)
    {
        unk23A = info->damage;
        unk23C = info->weapon;
        unk23E = info->angle;
        switch (GetWeaponInfo(unk23C)->unk20)
        {
        case 9:
            unk1B4 = 0;
            break;
        case 6:
            unk200 = 0;
            break;
        case 7:
            unk200 = 0;
            break;
        }
        if (unk23A > 0)
        {
            func_800A8264(unk23C);
            unk1B4 -= unk23A;
            if (unk1B4 <= 0)
            {
                result = 0x300;
                command.unk02 = func_800A493C(info);
                unk200 = -1;
            }
            else
            {
                result = 0x100;
                unk264 = 0;
            }
        }
        func_80078C98(info);
    }
    return result;
}
