/* Compiled as a part of the enemy source of each overlay */

Ezako_SS::Ezako_SS(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    if (GetFastParam() != NULL)
    {
        if (GetFastParam()->dir == eEsdSit)
        {
            state = eZSS_Default;
        }
        else
        {
            state = eZSS_Rolling;
            dir = GetFastParam()->dir;
        }
    }
    else
    {
        DebugPrint(0x40, "Ezako_SS FastParam_Error\n");
    }
    wait = 10;
    unk2AC = GetWeaponRange(GetWeapon0() / 3) * 2;
    unk2AE = GetWeaponRange(GetWeapon1());
    unk2B2 = 0;
    step = 0;
    unk2B6 = 0;
    angle = param->stat.unk00[2];
    unk2BC = 3;
    unk2BE = 3;
    checkBox = 0;
    checkBoxTime = 0;
    unk2C8 = 0;
    unk2C2 = 0;
    switch (GetLevel())
    {
    case 0:
        unk2CA = 5;
        unk2CC = 3;
        unk2BC = 10;
        break;
    case 1:
        unk2CA = 4;
        unk2CC = 2;
        unk2BC = 8;
        break;
    case 2:
    case 3:
        unk2CA = 3;
        unk2CC = 1;
        unk2BC = 6;
        break;
    }
}
