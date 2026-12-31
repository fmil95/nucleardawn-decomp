/* Compiled as a part of the enemy source of each overlay */

Ezako_M::Ezako_M(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    unk2A2 = param->stat.unk00[1];
    unk2A4 = 0x7FFF;
    unk2A6 = 0x7FFF;
    wait = 10;
    homePos = pos;
    if (GetFastParam() != NULL)
    {
        lostLimit = GetFastParam()->time;
    }
    else
    {
        lostLimit = 300;
    }
    lostLimit *= 3;
    homeSector = param->stat.unk00[1];
    range = 350;
    shots = 0;
    mode = eModeDefault;
    attack = 0;
    switch (GetLevel())
    {
    case 0:
        volley1 = 5;
        volley0 = 3;
        shotWait = 10;
        break;
    case 1:
        volley1 = 4;
        volley0 = 2;
        shotWait = 8;
        break;
    case 2:
    case 3:
        volley1 = 3;
        volley0 = 1;
        shotWait = 6;
        break;
    }
}
