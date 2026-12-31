/* Compiled as a part of the enemy source of each overlay */

Ezako_C::Ezako_C(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = eZC_Default;
    wait = 10;
    unk2B0 = GetWeaponRange(GetWeapon0() * 2) / 3;
    unk2B2 = GetWeaponRange(GetWeapon1());
    unk2B6 = 3;
    unk2BC = 0;
    switch (GetLevel())
    {
    case 0:
        unk2BE = 10;
        unk2C0 = 8;
        unk2B4 = 10;
        break;
    case 1:
        unk2BE = 8;
        unk2C0 = 6;
        unk2B4 = 8;
        break;
    case 2:
    case 3:
        unk2BE = 6;
        unk2C0 = 4;
        unk2B4 = 6;
        break;
    }
    target[1] = 0x7FFF;
}
