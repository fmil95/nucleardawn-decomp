/* Compiled as a part of the enemy source of each overlay */

Ezako_E26::Ezako_E26(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = 0;
    wait = 10;
    unk2B4 = GetWeaponRange(GetWeapon0()) / 2;
    unk2B6 = GetWeaponRange(GetWeapon1());
    unk2AC = 0;
    unk2AE = 0;
    isQuick = 0;
    unk2BA = 0;
    unk2B2 = 3;
    switch (GetLevel())
    {
    case 0:
        unk2BC = 10;
        unk2BE = 8;
        unk2B0 = 14;
        break;
    case 1:
        unk2BC = 8;
        unk2BE = 7;
        unk2B0 = 12;
        break;
    case 2:
    case 3:
        unk2BC = 6;
        unk2BE = 5;
        unk2B0 = 10;
        break;
    }
}
