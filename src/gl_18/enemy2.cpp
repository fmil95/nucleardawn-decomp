#include "gl_18/enemy2.h"

s16 D_800E6BC8[] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800E6BCC[] = {
    {
        0xFFFF, 0xFFFF, { { 0, 39, 2048, 11, 3 }, 16 },
        0x500, 0x610000, 0, D_800E6BC8,
        { 682, 2000, 4000, 170, 48, -1, 0, 10 }, 0,
    },
};

extern "C"
{

s32 func_800D8CF0(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E6BCC[param->no];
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
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
    case 18:
    case 19:
    case 20:
        break;
    case 16:
        new Boss(&info->unk10, work, param, a, b);
        break;
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"
