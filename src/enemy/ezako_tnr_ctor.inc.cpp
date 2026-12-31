/* Compiled as a part of the enemy source of each overlay */

Ezako_Tnr::Ezako_Tnr(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = eZTnr_Default;
    wait = 10;
    unk2AC = GetWeaponRange(GetWeapon0() / 3) * 2;
    unk2AE = GetWeaponRange(GetWeapon1());
    unk2B0 = param->stat.unk00[1];
    unk2B2 = 0;
    unk2B6 = 3;
    unk2B8 = 0;
    switch (GetLevel())
    {
    case 0:
        unk2BA = 18;
        unk2BC = 5;
        unk2B4 = 15;
        break;
    case 1:
        unk2BA = 16;
        unk2BC = 4;
        unk2B4 = 13;
        break;
    case 2:
    case 3:
        unk2BA = 14;
        unk2BC = 4;
        unk2B4 = 12;
        break;
    }
}
