#include "enemies.h"

MotionSet D_800E7E10[35] = {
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

MotionSet D_800E7F28[35] = {
    { 0x8001, { -1, -1, -1 } },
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
    { 0xFF, { -1, -1, -1 } },
};

s16 D_800E8040[] = { 0x7FFF, 8, 29, 0x7FFF, 0x7FFF };
s16 D_800E804C[] = { 0x7FFF, 97, 4, 0, 0x7FFF, 9, 24, 0x7FFF, 0x7FFF };
s16 D_800E8060[] = { 0x7FFF, 0x7FFF };
s16 D_800E8064[] = { 0x7FFF, 0x7FFF };
s16 D_800E8068[] = { 0x7FFF, 0x7FFF };
s16 D_800E806C[] = { 26, 0x7FFF, 0x7FFF };
s16 D_800E8074[] = { 24, 0x7FFF, 0x7FFF };
s16 D_800E807C[] = { 25, 0x7FFF, 0x7FFF };
s16 D_800E8084[] = { 24, 0x7FFF, 0x7FFF };
s16 D_800E808C[] = { 28, 0x7FFF, 30, 2, 0x7FFF, 0x7FFF };

EnemyInfo D_800E8098[] = {
    {
        0xCA, 0x0, { { 10, 48, 2048, 19, 2 }, 26 },
        0x500, 0x600000, 0, D_800E8040,
        { 682, 1600, 4000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 10, 48, 2048, 19, 2 }, 27 },
        0x500, 0x600000, 0, D_800E804C,
        { 512, 1600, 4000, 56, 48, 3899, 3, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 10, 0, 2048, 19, 2 }, 26 },
        0x500, 0x600000, 0, D_800E8060,
        { 512, 1600, 4000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 13, 32, 0, 4, 2 }, 28 },
        0x0, 0x0, 0, D_800E8064,
        { 1365, 1600, 4000, 56, 32, -1, 0, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 13, 30, 0, 4, 2 }, 28 },
        0x0, 0x0, 0, D_800E8068,
        { 1365, 1600, 4000, 56, 32, 3899, 15, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 13, 38, 0, 4, 2 }, 2 },
        0x5, 0x60002, 0, D_800E806C,
        { 1365, 1600, 4000, 56, 32, -1, 0, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 13, 36, 0, 4, 2 }, 2 },
        0x500, 0x60002, 0, D_800E8074,
        { 1365, 1600, 4000, 56, 32, -1, 0, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 13, 38, 0, 4, 2 }, 2 },
        0x500, 0x60002, 0, D_800E807C,
        { 1365, 1600, 4000, 56, 32, 3899, 15, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 13, 36, 0, 4, 2 }, 2 },
        0x500, 0x60002, 0, D_800E8084,
        { 1365, 1600, 4000, 56, 32, -1, 0, 0 }, 0,
    },
    {
        0xCA, 0x0, { { 13, 37, 0, 4, 2 }, 7 },
        0x500, 0x60002, 0, D_800E808C,
        { 1365, 1600, 4000, 56, 32, -1, 0, 0 }, 0,
    },
};

extern "C" {

s32 func_800E1804(EnemyParam* param, s32 a, s32 b) {
    EnemyInfo* info = &D_800E8098[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type) {
    case 2:
        new Ezako_E14(&info->unk10, work, param, a, b);
        break;
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 7:
        new Ezako_07(&info->unk10, work, param, a, b);
        break;
    case 26:
        new Ezako_26(&info->unk10, work, param, a, b);
        break;
    case 27:
        new Ezako_R(&info->unk10, work, param, a, b);
        break;
    case 28:
        new Ezako_28(&info->unk10, work, param, a, b);
        break;
    case 0: case 1: case 4: case 5: case 6: case 8:
    case 10: case 11: case 12: case 13:
        break;
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_e14_ctor.inc.cpp"
#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_07_ctor.inc.cpp"
#include "../enemy/ezako_26_ctor.inc.cpp"
#include "../enemy/ezako_r_ctor.inc.cpp"
#include "../enemy/ezako_28_ctor.inc.cpp"
#include "../enemy/ezako_28.inc.cpp"
#include "../enemy/ezako_r.inc.cpp"
#include "../enemy/ezako_26.inc.cpp"

#include "../enemy/ezako_07.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_e14.inc.cpp"

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/gl_21/nonmatchings/gl_21/enemy", func_800A7314__8Ezako_26iP7Command);
INCLUDE_ASM("../asm/gl_21/nonmatchings/gl_21/enemy", CheckSight__8Ezako_07);
INCLUDE_ASM("../asm/gl_21/nonmatchings/gl_21/enemy", Think__8Ezako_07iP7Command);
