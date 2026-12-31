#include "gl_13/enemy.h"

s16 D_800E4140[] = { 0x7FFF, 18, 5, 15, 0x7FFF, 18, 2, 5, 2, 15, 99, 0x7FFF, 0x7FFF };

s16 D_800E415C[] = { 18, 0x7FFF, 0x7FFF };

s16 D_800E4164[] = { 56, 0x7FFF, 0x7FFF };

s16 D_800E416C[] = { 0x7FFF, 99, -1, 0x7FFF };

s16 D_800E4174[] = { 56, 0x7FFF, 0x7FFF };

s16 D_800E417C[] = { 0x7FFF, 0x7FFF };

s16 D_800E4180[] = { 67, 0x7FFF, 0x7FFF };

s16 D_800E4188[] = { 0x7FFF, 0x7FFF };

s16 D_800E418C[] = { 0x7FFF, 18, 10, 0x7FFF, 18, 2, 10, 2, 0x7FFF, 0x7FFF };

s16 D_800E41A0[] = { 0x7FFF, 105, 0x7FFF, 0 };

s16 D_800E41A8[] = { 0x7FFF, 99, 0x7FFF, 0 };

s16 D_800E41B0[] = { 0x7FFF, 9, 16, 0x7FFF, 9, 2, 16, 2, 0x7FFF, 0x7FFF };

s16 D_800E41C4[] = { 16, 0x7FFF, 0x7FFF };

s16 D_800E41CC[] = { 0x7FFF, 800, 0x7FFF, 0x7FFF };

s16 D_800E41D4[] = { 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E41DC[] = { 0x7FFF, 0x7FFF };

s16 D_800E41E0[] = { 0x7FFF, 6, 13, 0x7FFF, 6, 2, 13, 2, 0x7FFF, 0x7FFF };

s16 D_800E41F4[] = { 0x7FFF, 0x7FFF };

s16 D_800E41F8[] = { 16, 0x7FFF, 0x7FFF };

s16 D_800E4200[] = { 0x7FFF, 800, 0x7FFF, 0x7FFF };

s16 D_800E4208[] = { 0x7FFF, 3, 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E4214[] = { 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E421C[] = { 0x7FFF, 30, 2, 0x7FFF, 0x7FFF };

s16 D_800E4228[] = { 0x7FFF, 0x7FFF };

s16 D_800E422C[] = { 56, 0x7FFF, 0x7FFF };

s16 D_800E4234[] = { 56, 0x7FFF, 0x7FFF };

s16 D_800E423C[] = { 0x7FFF, 9, 16, 0x7FFF, 9, 2, 16, 99, 0x7FFF, 0x7FFF };

s16 D_800E4250[] = { 0x7FFF, 9, 13, 0x7FFF, 9, 2, 13, 99, 0x7FFF, 0x7FFF };

s16 D_800E4264[] = { 0x7FFF, 19, 15, 0x7FFF, 19, 2, 15, 99, 0x7FFF, 0x7FFF };

EnemyInfo D_800E4278[] = {
    {
        0x64, 0x0, { { 0, 16, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4140,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 1, 3072, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E415C,
        { 910, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 7, 2048, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4164,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 93, 0, 1, 2 }, 3 },
        0x0, 0x0, 0, D_800E416C,
        { 682, 1000, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 40, 3072, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4174,
        { 341, 1600, 8000, 56, 48, 1339, 1, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 76, 3072, 1, 2 }, 1 },
        0x0, 0x0, 0, D_800E417C,
        { 682, 1600, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 45, 0, 1, 2 }, 1 },
        0x0, 0x0, 0, D_800E4180,
        { 682, 1600, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 7, 3072, 1, 2 }, 3 },
        0x0, 0x0, 0, D_800E4188,
        { 682, 1600, 8000, 113, 48, 3131, 12, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 15, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E418C,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 30, 3072, 1, 2 }, 26 },
        0x5, 0x690000, 0, D_800E41A0,
        { 341, 1600, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 30, 3072, 1, 2 }, 3 },
        0x0, 0x0, 0, D_800E41A8,
        { 341, 1600, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 13, 0, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E41B0,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 40, 2048, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E41C4,
        { 341, 1600, 8000, 56, 48, 3899, 15, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 35, 3072, 0, 2 }, 0 },
        0x0, 0x0, 0, D_800E41CC,
        { 682, 1600, 2000, 56, 96, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 4, 3072, 1, 2 }, 6 },
        0x0, 0x0, 0, D_800E41D4,
        { 341, 1600, 8000, 56, 48, 3899, 15, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 30, 3072, 1, 2 }, 3 },
        0x0, 0x0, 0, D_800E41DC,
        { 341, 1600, 8000, 113, 48, 256, 3, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 11, 0, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E41E0,
        { 170, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 76, 3072, 1, 2 }, 1 },
        0x0, 0x0, 0, D_800E41F4,
        { 682, 1600, 8000, 56, 48, 3899, 3, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 21, 3072, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E41F8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 43, 1024, 0, 2 }, 0 },
        0x0, 0x0, 0, D_800E4200,
        { 682, 1600, 2000, 56, 96, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 65, 2048, 1, 2 }, 4 },
        0x0, 0x0, 0, D_800E4208,
        { 512, 1600, 8000, 56, 48, 256, 4, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 93, 3072, 1, 2 }, 6 },
        0x0, 0x0, 0, D_800E4214,
        { 341, 1600, 8000, 56, 48, 256, 3, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 12, 2048, 1, 2 }, 3 },
        0x5, 0x30000, 0, D_800E421C,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 21, 3072, 1, 2 }, 3 },
        0x0, 0x0, 0, D_800E4228,
        { 341, 1600, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 2, 2048, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E422C,
        { 341, 1600, 8000, 56, 48, 4411, 3, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 45, 0, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4234,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 11, 0, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E423C,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 11, 0, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4250,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 17, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4264,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E4278[param->no];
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
    case 4:
        new Ezako_C(&info->unk10, work, param, a, b);
        break;
    case 5:
        new Ezako_D(&info->unk10, work, param, a, b);
        break;
    case 6:
        new Ezako_Dead(&info->unk10, work, param, a, b);
        break;
    case 26:
        new Ezako_13(&info->unk10, work, param, a, b);
        break;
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

#include "../enemy/ezako_a_ctor.inc.cpp"
#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_c_ctor.inc.cpp"
#include "../enemy/ezako_d_ctor.inc.cpp"
#include "../enemy/ezako_dead_ctor.inc.cpp"
#include "../enemy/ezako_13_ctor.inc.cpp"
#include "../enemy/ezako_13.inc.cpp"
#include "../enemy/ezako_dead.inc.cpp"
#include "../enemy/ezako_d.inc.cpp"
#include "../enemy/ezako_c.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"
#include "../enemy/ezako_m_ctor.inc.cpp"
#include "../enemy/ezako_m.inc.cpp"
