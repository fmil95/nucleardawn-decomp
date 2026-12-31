#include "gl_18/enemy1.h"

s16 D_800E6B90[] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800E6B94[] = {
    {
        0xFFFF, 0xFFFF, { { 0, 0, 2048, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E6B90,
        { 341, 400, 2000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E6B94[param->no];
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
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        break;
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"
