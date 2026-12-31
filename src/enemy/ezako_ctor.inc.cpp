/* Compiled as a part of the enemy source of each overlay */

Ezako::Ezako(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    wait = 0;
    lostTime = 0;
    unk2B6 = 0;
    state = 0;
    homeArea = collider.GetOwner();
    homeAngle = param->stat.unk00[1];
    homePos.Set(&pos);
    unk2A0 = GetWeaponRange(GetWeapon1());
    unk2A4 = GetWeaponRange(GetWeapon0()) * 2 / 3;
    unk2A8 = GetWeaponRange(GetWeapon0());
    lostLimit = 900;
    FastParam* fast = GetFastParam();
    if (fast != NULL)
    {
        unk2BC = fast->time;
        if (fast->dir != 0x7FFF)
        {
            lostLimit = fast->dir;
        }
    }
    else
    {
        unk2BC = 2;
    }
    switch (GetLevel())
    {
    case 0:
        unk2AC = 24;
        unk2AE = 10;
        break;
    case 1:
        unk2AC = 20;
        unk2AE = 8;
        break;
    case 2:
    case 3:
        unk2AC = 18;
        unk2AE = 6;
        break;
    }
}
