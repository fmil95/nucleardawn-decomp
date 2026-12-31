/* Compiled as a part of the enemy source of each overlay */

Ezako_A_Out::Ezako_A_Out(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = eZAo_Default;
    unk2B8 = 0;
    wait = 10;
    unk2B4 = 25;
    unk2B6 = 2;
    unk2AC = GetWeaponRange(GetWeapon0()) / 3 * 2;
    unk2AE = GetWeaponRange(GetWeapon1());
    unk2B0 = 0;
    unk2BE = 0;
    unk2B2 = unk2AC / 5;
    unk2B6 = 3;
    switch (GetLevel())
    {
    case 0:
        unk2BA = 16;
        unk2BC = 10;
        unk2B4 = 12;
        break;
    case 1:
        unk2BA = 14;
        unk2BC = 9;
        unk2B4 = 10;
        break;
    case 2:
    case 3:
        unk2BA = 12;
        unk2BC = 8;
        unk2B4 = 6;
        break;
    }
}
