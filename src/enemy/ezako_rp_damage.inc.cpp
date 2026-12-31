/* Compiled as a part of the enemy source of each overlay */

/* Blood */
s32 Ezako_RP::func_800A7EC0(s32 count)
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
            new Effect(D_800CA374, 0x33, unk40, 0x91, 0, 0x27, p);
        } while (i < count);
    }
}

s32 Ezako_RP::func_800A4F30(s32 no)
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
