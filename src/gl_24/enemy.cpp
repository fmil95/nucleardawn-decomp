#include "gl_24/enemy.h"

MotionSet D_800E8F38[35] = {
    { 0x8004, { -1, -1, -1 } },
    { 0x8005, { -1, -1, -1 } },
    { 0x8006, { -1, -1, -1 } },
    { 0x8007, { -1, -1, -1 } },
    { 0x8008, { -1, -1, -1 } },
    { 0x9, { 116, -1, -1 } },
    { 0x800A, { -1, -1, -1 } },
    { 0x800B, { -1, -1, -1 } },
    { 0x800C, { -1, -1, -1 } },
    { 0x800D, { -1, -1, -1 } },
    { 0x11, { 20, -1, -1 } },
    { 0x12, { 20, -1, -1 } },
    { 0x13, { 20, -1, -1 } },
    { 0x14, { 21, -1, -1 } },
    { 0x16, { 21, -1, -1 } },
    { 0x8023, { -1, -1, -1 } },
    { 0x8024, { -1, -1, -1 } },
    { 0x8025, { -1, -1, -1 } },
    { 0x8026, { -1, -1, -1 } },
    { 0x8027, { -1, -1, -1 } },
    { 0x8028, { -1, -1, -1 } },
    { 0x8033, { -1, -1, -1 } },
    { 0x8035, { -1, -1, -1 } },
    { 0x8047, { -1, -1, -1 } },
    { 0x8048, { -1, -1, -1 } },
    { 0x8049, { -1, -1, -1 } },
    { 0x50, { 20, 21, -1 } },
    { 0x51, { 21, -1, -1 } },
    { 0x52, { 21, -1, -1 } },
    { 0x53, { 21, -1, -1 } },
    { 0x54, { 21, -1, -1 } },
    { 0x55, { 21, -1, -1 } },
    { 0x56, { 21, -1, -1 } },
    { 0x62, { 608, -1, -1 } },
    { 0xFF, { -1, -1, -1 } },
};

s16 D_800E9050[] = { 0x7FFF, 0x7FFF };
s16 D_800E9054[] = { 9, 0x7FFF, 0x7FFF };
s16 D_800E905C[] = { 0x7FFF, 0x7FFF };
s16 D_800E9060[] = { 0x7FFF, 0, 0, 1, 0x7FFF, 21, 0x7FFF, 0x7FFF };
s16 D_800E9070[] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800E9074[] = {
    {
        0xFFFF, 0xFFFF, { { 18, 30, 0, 14, 3 }, 19 },
        0x500, 0x610000, 0, D_800E9050,
        { 341, 10000, 10000, 56, 48, -1, 0, 10 }, 0,
    },
    {
        0xC9, 0x0, { { 9, 27, 0, 4, 2 }, 3 },
        0x500, 0x40001, 0, D_800E9054,
        { 341, 1600, 6000, 56, 48, 7740, 7, 0 }, 0,
    },
    {
        0xC9, 0x0, { { 9, 32, 0, 4, 2 }, 2 },
        0x500, 0x30000, 0, D_800E905C,
        { 341, 3000, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xC9, 0x0, { { 9, 39, 0, 4, 2 }, 27 },
        0x0, 0x0, 0, D_800E9060,
        { 341, 1600, 6000, 56, 48, 3899, 7, 0 }, 0,
    },
    {
        0xC9, 0x0, { { 10, 13, 0, 4, 2 }, 3 },
        0x500, 0x30000, 0, D_800E9070,
        { 341, 1600, 6000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800E1804(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E9074[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 2:
        new Ezako_A_OutSit(&info->unk10, work, param, a, b);
        break;
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 19:
        new Boss(&info->unk10, work, param, a, b);
        break;
    case 0: case 1: case 4: case 5: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 20: case 27:
        break;
    case 9:
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_a_out_sit_ctor.inc.cpp"
#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a_out_sit.inc.cpp"
