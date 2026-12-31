/* Compiled as a part of the enemy source of each overlay */

Ezako_D::Ezako_D(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = 0;
    wait = 10;
    unk2AC = GetWeaponRange(GetWeapon0()) / 3 * 2;
    unk2AE = GetWeaponRange(GetWeapon1());
    unk2B0 = 0;
    unk2B6 = 0;
    unk2B8 = 0;
    unk2BC = 3;
    switch (GetLevel())
    {
    case 0:
        unk2B2 = 15;
        unk2B4 = 11;
        unk2BA = 13;
        unk2BE = 16;
        break;
    case 1:
        unk2B2 = 14;
        unk2B4 = 10;
        unk2BA = 12;
        unk2BE = 8;
        break;
    case 2:
    case 3:
        unk2B2 = 12;
        unk2B4 = 8;
        unk2BA = 8;
        unk2BE = 4;
        break;
    }
    unk2C0 = 0;
}
