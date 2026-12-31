#include "gl_07/enemy.h"

s16 D_800E44E0[] = { 0x7FFF, 36, 34, 33, 30, 29, 0x7FFF, 34, 2, 33, 2, 30, 2, 29, 96, 0x7FFF, 0x7FFF };

s16 D_800E4504[] = { 0x7FFF, 0x7FFF };

s16 D_800E4508[] = { 0x7FFF, 2000, 0x7FFF, 0 };

s16 D_800E4510[] = { 0x7FFF, 20, 24, 0x7FFF, 20, 100, 24, 2, 0x7FFF, 0 };

s16 D_800E4524[] = { 0x7FFF, 29, 34, 33, 30, 0x7FFF, 29, 2, 34, 96, 33, 2, 30, 2, 0x7FFF, 0 };

s16 D_800E4544[] = { 0x7FFF, 24, 20, 0x7FFF, 24, 2, 20, 100, 0x7FFF, 0 };

s16 D_800E4558[] = { 14, 8, 0x7FFF, 0x7FFF };

s16 D_800E4560[] = { 33, 0x7FFF, 0x7FFF };

s16 D_800E4568[] = { 37, 0x7FFF, 2, -1, 0x7FFF, 0x7FFF };

s16 D_800E4574[] = { 0x7FFF, 100, 900, 0x7FFF };

s16 D_800E457C[] = { 0x7FFF, 11, 0x7FFF, 0x7FFF };

s16 D_800E4584[] = { 0x7FFF, 10, 0x7FFF, 0x7FFF };

EnemyInfo D_800E458C[] = {
    {
        0x66, 0x0, { { 0, 28, 2048, 3, 2 }, 5 },
        0x500, 0x600000, 0, D_800E44E0,
        { 341, 1600, 10000, 56, 24, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 38, 0, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E4504,
        { 341, 1600, 10000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 42, 1536, 0, 2 }, 0 },
        0x0, 0x0, 0, D_800E4508,
        { 341, 3200, 10000, 56, 96, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 25, 0, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E4510,
        { 341, 1600, 10000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 28, 3072, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E4524,
        { 341, 1600, 10000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 25, 2048, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E4544,
        { 341, 1600, 10000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 17, 2048, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4558,
        { 341, 8000, 10000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 40, 0, 3, 2 }, 1 },
        0x500, 0x60001, 0, D_800E4560,
        { 341, 8000, 10000, 56, 48, 9276, 1, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 44, 1024, 3, 2 }, 3 },
        0x500, 0x60002, 0, D_800E4568,
        { 341, 8000, 10000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 20, 2048, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E4574,
        { 341, 1600, 8000, 56, 48, 4155, 15, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 32, 512, 3, 2 }, 9 },
        0x0, 0x0, 0, D_800E457C,
        { 512, 1600, 10000, 56, 16, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 30, 1536, 3, 2 }, 9 },
        0x0, 0x0, 0, D_800E4584,
        { 512, 1600, 10000, 56, 16, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E458C[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 0:
        new Ezako_M(&info->unk10, work, param, a, b);
        break;
    case 1:
        new Ezako_A(&info->unk10, work, param, a, b);
        break;
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 5:
        new Ezako_D(&info->unk10, work, param, a, b);
        break;
    case 9:
        new Ezako_Nt(&info->unk10, work, param, a, b);
        break;
    case 4:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_a_ctor.inc.cpp"
#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_d_ctor.inc.cpp"
#include "../enemy/ezako_nt_ctor.inc.cpp"
#include "../enemy/ezako_nt.inc.cpp"
#include "../enemy/ezako_d.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"
#include "../enemy/ezako_m_ctor.inc.cpp"
#include "../enemy/ezako_m.inc.cpp"
