/* Compiled as a part of the enemy source of each overlay */

Ezako_07::Ezako_07(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    wait = 0;
    unk2BC = 0;
    shots = 0;
    moved = 0;
    state = 0;
    checkTime = unk1E1;
    homeArea = collider.GetOwner();
    homeAngle = param->stat.unk00[1];
    homePos.Set(&pos);
    unk2A0 = GetWeaponRange(GetWeapon1());
    unk2A4 = GetWeaponRange(GetWeapon0()) * 3 / 4;
    unk2A8 = GetWeaponRange(GetWeapon0());
    FastParam* fast = func_800A8470(1, 0);
    if (fast != NULL)
    {
        hideTime = fast->time;
    }
    else
    {
        hideTime = 60;
    }
    fast = func_800A8470(1, 1);
    if (fast != NULL)
    {
        flag = fast->time;
    }
    else
    {
        flag = -1;
    }
    switch (GetLevel())
    {
    case 0:
        unk2AC = 24;
        unk2AE = 10;
        chance = 0x6000;
        hideTime = 0;
        break;
    case 1:
        unk2AC = 20;
        unk2AE = 8;
        chance = 0x4000;
        hideTime = 0;
        break;
    case 2:
    case 3:
        unk2AC = 18;
        unk2AE = 6;
        chance = 0x2000;
        break;
    }
}
