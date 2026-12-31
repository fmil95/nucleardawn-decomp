/* Compiled as a part of the enemy source of each overlay */

Ezako_A::Ezako_A(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = 0;
    wait = 10;
    unk2AC = GetWeaponRange(GetWeapon0()) / 2;
    unk2AE = GetWeaponRange(GetWeapon1());
    unk2B0 = 0;
    unk2BA = 3;
    switch (GetLevel())
    {
    case 0:
        unk2B2 = 8;
        unk2B4 = 5;
        unk2B8 = 20;
        break;
    case 1:
        unk2B2 = 7;
        unk2B4 = 4;
        unk2B8 = 15;
        break;
    case 2:
    case 3:
        unk2B2 = 6;
        unk2B4 = 3;
        unk2B8 = 15;
        break;
    }
}
