#include "enemies.h"

MotionSet D_800E12D0[35] = {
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

s16 D_800E13E8[] = { 24, 0x7FFF, 0x7FFF };

s16 D_800E13F0[] = { 17, 0x7FFF, 0x7FFF };

s16 D_800E13F8[] = { 27, 0x7FFF, 0x7FFF };

s16 D_800E1400[] = { 26, 0x7FFF, 0x7FFF };

s16 D_800E1408[] = { 0x7FFF, -1120, 0x7FFF, 0x7FFF };

s16 D_800E1410[] = { 0x7FFF, -1120, 0x7FFF, 0x7FFF };

s16 D_800E1418[] = { 5, 0x7FFF, 0x7FFF };

s16 D_800E1420[] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800E1424[] = {
    {
        0xCD, 0x0, { { 0, 22, 2048, 3, 2 }, 2 },
        0x0, 0x0, 0, D_800E13E8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCD, 0x0, { { 0, 6, 2048, 3, 2 }, 2 },
        0x500, 0x60001, 0, D_800E13F0,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCD, 0x0, { { 0, 34, 0, 5, 2 }, 1 },
        0x5, 0x60001, 0, D_800E13F8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCD, 0x0, { { 0, 36, 0, 5, 2 }, 1 },
        0x5, 0x60001, 0, D_800E1400,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 19, 2048, 16, 3 }, 10 },
        0x0, 0x0, 0, D_800E1408,
        { 341, 1600, 2000, 227, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 24, 2048, 16, 3 }, 10 },
        0x0, 0x0, 0, D_800E1408,
        { 341, 1600, 2000, 227, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 30, 2048, 16, 3 }, 10 },
        0x0, 0x0, 0, D_800E1408,
        { 341, 1600, 2000, 227, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 18, 2048, 16, 3 }, 10 },
        0x0, 0x0, 0, D_800E1410,
        { 341, 1600, 2000, 227, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 20, 2048, 16, 3 }, 10 },
        0x0, 0x0, 0, D_800E1410,
        { 341, 1600, 2000, 227, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 27, 2048, 16, 3 }, 10 },
        0x0, 0x0, 0, D_800E1410,
        { 341, 1600, 2000, 227, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 2, 2048, 3, 2 }, 2 },
        0x500, 0x60001, 0, D_800E1418,
        { 341, 1600, 8000, 56, 48, 256, 7, 0 }, 0,
    },
    {
        0xCD, 0x0, { { 0, 11, 2048, 3, 2 }, 1 },
        0x0, 0x0, 0, D_800E1420,
        { 341, 3200, 8000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C" {

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b) {
    EnemyInfo* info = &D_800E1424[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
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
    case 1:
        new Ezako_A(&info->unk10, work, param, a, b);
        break;
    case 2:
        new Ezako_E(&info->unk10, work, param, a, b);
        break;
    case 10:
        new Ezako_RA(&info->unk10, work, param, a, b);
        break;
    default:
    case 7:
    case 9:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_a_ctor.inc.cpp"
#include "../enemy/ezako_e_ctor.inc.cpp"
#include "../enemy/ezako_ra_ctor.inc.cpp"
#include "../enemy/ezako_ra.inc.cpp"
#include "../enemy/ezako_e.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"
