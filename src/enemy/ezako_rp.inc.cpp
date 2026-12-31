/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_RP::func_800A6B14(s32 no, Command* cmd)
{
    DebugPrintColor(0x40, 0xFFFF, "EbDamage \n");
    s32 result = no;
    if (result != unk1EC)
    {
        unk264 = 0;
        cmd->unk02 = 16;
        cmd->state = 0;
        basePos.Set(&pos);
        pos.AddY(-25);
    }
    switch (unk264)
    {
    case 0:
        unk3C = 0;
        if (cmd->unk02 > 0)
        {
            func_8005423C(cmd->unk02, -1);
            cmd->state = 0;
            cmd->unk04 = 1;
        }
        else
        {
            cmd->state = 1;
            result = 1;
        }
        unk264++;
        break;
    case 1:
        switch (unk23C)
        {
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        default:
            if (cmd->unk04 > 0)
            {
                Vec3 p = pos;
                p.y -= 50;
                p.z -= 120;
                new Effect(this, 0x33, unk40, 0x11, 0, 0x27, p);
                cmd->unk04--;
            }
            break;
        }
        pos = basePos;
        if (IsDamageEnd())
        {
            cmd->state = 1;
            result = 1;
        }
        break;
    default:
        cmd->state = 1;
        result = 1;
        break;
    }
    return result;
}

void Ezako_RP::AimAtPlayer()
{
    CalcHeadAngle(this);
    if (unk2D8 != 2)
    {
        D_800CA2E4->func_80063E08(voice);
    }
    unk2DA = 0;
    unk2D8 = 0;
}

s32 Ezako_RP::func_800A6F30(s32 no, Command* cmd)
{
    if (no != unk1EC || unk29C != cmd->no)
    {
        cmd->state = 0;
        unk294 = 0;
        if (unk2CC == 1)
        {
            cmd->unk02 = 15;
            unk2CC = 0;
        }
        else
        {
            cmd->unk02 = 20;
        }
    }
    switch (unk294)
    {
    case 0:
        cmd->unk02--;
        if (cmd->unk02 <= 0)
        {
            AimAtPlayer();
        }
        unk294 = 1;
        break;
    case 1:
        if (cmd->unk04 != 0)
        {
            unk294 = 2;
        }
        else
        {
            unk294 = 3;
            cmd->state = 1;
        }
    case 2:
    {
        MATRIX m = unk48->GetBone(0)->model->local;
        func_8004607C(&m, 0x400);
        func_800566C4(0x232, 0);
        new Effect(0x21, unk40, collider.GetOwner(), &m);
        if (unk238 == 0)
        {
            CalcHeadAngle(this);
            if (abs(headAngle) < 255)
            {
                s32 weapon = GetWeapon0();
                HitInfo* target = unk204.GetHit();
                if (IsInSight(this, weapon))
                {
                    Vec3 p = pos;
                    FireAt(target, weapon, p, collider.GetOwner(), unk24, 0);
                }
                else
                {
                    Vec3 p = pos;
                    FireAt(target, weapon, p, collider.GetOwner(), unk24, 1);
                }
            }
        }
        if (cmd->unk04 > 0)
        {
            unk294 = 0;
            cmd->unk02 = unk2CE;
            cmd->unk04--;
        }
        else
        {
            unk294 = 3;
            cmd->state = 1;
        }
        break;
    }
    default:
        cmd->state = 1;
        break;
    }
    unk29C = cmd->no;
    if (cmd->state == 1)
    {
        return 13;
    }
    return no;
}

s32 Ezako_RP::func_800A7314(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        unk26C = 0;
        cmd->state = 0;
    }
    switch (unk26C)
    {
    case 0:
        D_800CC5FC->func_8007AED4(2, 3, 0x1000, 0x40);
        unk3C = 0;
        unk2BE = 0;
        unk26C++;
        break;
    case 1:
        if (unk2BE > 20)
        {
            if (cmd->unk02 == 0x57)
            {
                collider.Disable();
                unk26C = -1;
            }
            else
            {
                unk26C = 2;
                func_800566C4(0x234, 0);
            }
        }
        else
        {
            unk2BE++;
        }
        break;
    case 2:
    {
        Vec3 p = pos;
        new Effect(D_800CA374, 0x10, unk40, 0, 0, 1, p);
        collider.Disable();
        unk250 = 30;
        unk254 = 1;
        unk258 = 1;
        unk26C++;
        break;
    }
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
    {
        new Corpse(unk44->GetMatrix(0), 0x670000);
        func_80056FA8(unk184, 1);
        cmd->state = 1;
        D_800CA2E4->func_80063500(param->unk00);
        no = 0x400;
        break;
    }
    }
    return no;
}
