#include "gl_18/enemy3.h"

s16 D_800E6C00[] = { 0x7FFF, 0x7FFF };

s16 D_800E6C04[] = { 0x7FFF, 0x7FFF };

s16 D_800E6C08[] = { 0x7FFF, 30, 1, 0x7FFF, 0x7FFF };

s16 D_800E6C14[] = { 0x7FFF, 30, 0, 0x7FFF, 0x7FFF };

s16 D_800E6C20[] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800E6C24[] = {
    {
        0x65, 0x0, { { 0, 13, 2048, 1, 2 }, 26 },
        0x500, 0xA0000, 0, D_800E6C00,
        { 682, 1600, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 10, 2048, 1, 2 }, 26 },
        0x500, 0xB0000, 0, D_800E6C04,
        { 682, 1600, 8000, 113, 48, 3899, 3, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 13, 2048, 1, 2 }, 7 },
        0x500, 0xA0000, 0, D_800E6C08,
        { 682, 1600, 4000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 10, 2048, 1, 2 }, 7 },
        0x500, 0xB0000, 0, D_800E6C14,
        { 682, 1600, 4000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 18, 2048, 1, 2 }, 1 },
        0x500, 0x30000, 0, D_800E6C20,
        { 1024, 4000, 6000, 170, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800D8E60(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E6C24[param->no];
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
    case 4:
    case 5:
    case 6:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    case 7:
        new Ezako_SS(&info->unk10, work, param, a, b);
        break;
    case 26:
        new Ezako_28(&info->unk10, work, param, a, b);
        break;
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_ss_ctor.inc.cpp"
#include "../enemy/ezako_28_ctor.inc.cpp"
#include "../enemy/ezako_28.inc.cpp"
#include "../enemy/ezako_ss.inc.cpp"
