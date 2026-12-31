/* Compiled as a part of the enemy source of each overlay */

Ezako_E_Out::Ezako_E_Out(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = 0;
    wait = 10;
    unk2B8 = 2;
    unk2B6 = 5;
    unk2BE = 0;
    unk2AC = GetWeaponRange(GetWeapon0()) / 2;
    unk2AE = GetWeaponRange(GetWeapon1());
    unk2B0 = 0;
    unk2BC = 0;
    unk2C0 = 0;
    unk2C2 = 0;
    unk2B2 = unk2AC / 5;
    switch (GetLevel())
    {
    case 0:
        unk2C4 = 16;
        unk2C6 = 10;
        unk2B4 = 10;
        break;
    case 1:
        unk2C4 = 14;
        unk2C6 = 9;
        unk2B4 = 8;
        break;
    case 2:
    case 3:
        unk2C4 = 14;
        unk2C6 = 9;
        unk2B4 = 8;
        break;
    }
}
