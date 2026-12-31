#include "gl_18/enemy4.h"

s16 D_800E6D28[] = { 6, 0x7FFF, 0x7FFF, 0x7FFF };

s16 D_800E6D30[] = { 0, 0x7FFF, 24, 0x7FFF, 0x7FFF, 0x7FFF };

s16 D_800E6D3C[] = { 15, 0x7FFF, 0x7FFF, 0x7FFF };

s16 D_800E6D44[] = { 19, 0x7FFF, 0x7FFF, 0x7FFF };

EnemyInfo D_800E6D4C[] = {
    {
        0xFFFF, 0xFFFF, { { 0, 13, 0, 15, 3 }, 12 },
        0x5, 0x60001, 0, D_800E6D28,
        { 682, 2000, 8000, 113, 96, -1, 0, 0 }, 0,
    },
    {
        0xCE, 0x0, { { 0, 20, 0, 1, 2 }, 13 },
        0x500, 0x6A0000, 0, D_800E6D30,
        { 682, 2000, 4000, 113, 48, 1342, 15, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 10, 0, 15, 3 }, 12 },
        0x5, 0x60001, 0, D_800E6D3C,
        { 682, 2000, 8000, 113, 96, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 25, 0, 15, 3 }, 12 },
        0x5, 0x60001, 0, D_800E6D44,
        { 682, 2000, 8000, 113, 96, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800DAE6C(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E6D4C[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 10:
    case 11:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        break;
    case 12:
        new Ezako_Dog(&info->unk10, work, param, a, b);
        break;
    case 13:
        new Ezako_Tnr(&info->unk10, work, param, a, b);
        break;
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_dog_ctor.inc.cpp"
#include "../enemy/ezako_tnr_ctor.inc.cpp"
#include "../enemy/ezako_tnr.inc.cpp"
#include "../enemy/ezako_dog.inc.cpp"
