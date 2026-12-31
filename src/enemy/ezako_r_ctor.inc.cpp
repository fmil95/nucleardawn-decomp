/* Compiled as a part of the enemy source of each overlay */

Ezako_R::Ezako_R(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    wait = 10;
    state = eZR_Geki;
    range = GetWeaponRange(GetWeapon0()) / 3 * 2;
    unk2AC = 22;
    unk2AE = 3;
    unk2B2 = 8;
    unk2B4 = 6;
    unk2B0 = 0;
    gekiNo = 0;
    unk2BA = 0;
    if (func_800A8470(1, 0) != NULL)
    {
        flag = func_800A8470(1, 0)[1].time;
    }
    else
    {
        DebugPrint(0x40, "Ezako_R EnemyNumber Undefined\n");
    }
    if (flag == 0x7FFF)
    {
        flag = -1;
    }
    else if (flag < 0)
    {
        flag = -1;
    }
    else if (flag > 64)
    {
        flag = -1;
    }
    func_80056724(D_800E7E10);
}
