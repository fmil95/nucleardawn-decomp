/* Compiled as a part of the enemy source of each overlay */

Ezako_Nt::Ezako_Nt(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = eZNt_Default;
    wait = 10;
    unk2B0 = GetWeaponRange(GetWeapon0() / 3) * 2;
    unk2B2 = GetWeaponRange(GetWeapon1());
    unk2B4 = param->stat.unk00[1];
    unk2B6 = 0;
    unk2B8 = 15;
    unk2BA = 3;
    alarmed = 0;
    unk2AC = 0;
    unk2BC = 0;
    switch (GetLevel())
    {
    case 0:
        unk2BE = 5;
        unk2C0 = 3;
        unk2B8 = 15;
        break;
    case 1:
        unk2BE = 4;
        unk2C0 = 2;
        unk2B8 = 13;
        break;
    case 2:
    case 3:
        unk2BE = 3;
        unk2C0 = 1;
        unk2B8 = 11;
        break;
    }
    words = unk1E8;
    func_80056BE8(this->param->unk00, 12, 0);
}
