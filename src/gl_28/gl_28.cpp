#include "gl_28/gl_28.h"

s16 D_800E5130[2] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800E5134[] = {
    {
        0xFFFF, 0xFFFF, { { 0, 0, 0x800, 3, 2 }, 3 },
        0, 0, 0, D_800E5130,
        { 341, 400, 2000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800E1804(EnemyParam* param)
{
    EnemyInfo* info = &D_800E5134[param->no];
    EnemyHead head;

    head.stat = info->stat;
    param->stat = head.stat;
    (*func_80058D04(param))->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 0: case 1: case 3: case 4: case 5: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20:
        break;
    case 2:
    case 9:
    default:
        func_800E1914(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

void func_800E1914(s32 level, const char* format, ...)
{
}

} // extern "C"
