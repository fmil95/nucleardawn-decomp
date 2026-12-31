/* Compiled as a part of the enemy source of each overlay */

Ezako_DNt::Ezako_DNt(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = eZDNt_Default;
    wait = 10;
    range0 = GetWeaponRange(GetWeapon0() / 3) * 2;
    range1 = GetWeaponRange(GetWeapon1());
    unk2B4 = param->stat.unk00[1];
    unk2B6 = 0;
    unk2B8 = 15;
    unk2BA = 3;
    alarmed = 0;
    lostTime = 0;
    unk2C0 = 0;
    naviIndex = 0;
    switch (GetLevel())
    {
    case 0:
        unk2C2 = 5;
        unk2C4 = 3;
        unk2B8 = 15;
        break;
    case 1:
        unk2C2 = 4;
        unk2C4 = 2;
        unk2B8 = 13;
        break;
    case 2:
    case 3:
        unk2C2 = 3;
        unk2C4 = 1;
        unk2B8 = 11;
        break;
    }
    words = unk1E8;
    if (func_800A8470(3, 0) != NULL)
    {
        if (func_800A8470(3, 0)->time == 0x7FFF)
        {
            isAlone = 1;
        }
        else
        {
            isAlone = 0;
        }
        if (isAlone == 0)
        {
            func_80056BE8(this->param->unk00, 12, 0);
        }
    }
    else
    {
        isAlone = 1;
    }
}
