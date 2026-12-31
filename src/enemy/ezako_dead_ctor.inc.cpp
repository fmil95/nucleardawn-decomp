/* Compiled as a part of the enemy source of each overlay */

Ezako_Dead::Ezako_Dead(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = eZDead_Default;
    wait = 10;
    unk2B2 = GetWeaponRange(GetWeapon0() / 3) * 2;
    unk2B4 = GetWeaponRange(GetWeapon1());
    fake = 0;
    unk2BA = 3;
    switch (GetLevel())
    {
    case 0:
        unk2B6 = 13;
        unk2B8 = 18;
        break;
    case 1:
        unk2B6 = 12;
        unk2B8 = 17;
        break;
    case 2:
    case 3:
        unk2B6 = 11;
        unk2B8 = 16;
        break;
    }
}
