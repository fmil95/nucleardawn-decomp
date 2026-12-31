#include "gl_05/enemy.h"

MotionSet D_800E3738[35] = {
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

s16 D_800E3850[] = { 0, 0x7FFF, 0x7FFF };

s16 D_800E3858[] = { 0, 0x7FFF, -1120, 0x7FFF, 0x7FFF };

s16 D_800E3864[] = { 0, 0x7FFF, 800, 0x7FFF, 0x7FFF };

s16 D_800E3870[] = { 0, 0x7FFF, 800, 0x7FFF, 0x7FFF };

EnemyInfo D_800E387C[] = {
    {
        0xCD, 0x0, { { 0, 24, 2048, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E3850,
        { 341, 1600, 8000, 56, 48, 256, 3, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 4, 2048, 16, 3 }, 10 },
        0x0, 0x0, 0, D_800E3858,
        { 341, 1600, 2000, 227, 48, -1, 0, 0 }, 0,
    },
    {
        0xCD, 0x0, { { 0, 35, 2560, 0, 2 }, 0 },
        0x0, 0x0, 0, D_800E3864,
        { 682, 2000, 4000, 56, 96, -1, 0, 0 }, 0,
    },
    {
        0xCD, 0x0, { { 0, 33, 1536, 0, 2 }, 0 },
        0x0, 0x0, 0, D_800E3870,
        { 682, 2000, 4000, 56, 96, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800D8EE8(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E387C[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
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
    case 0:
        new Ezako_M(&info->unk10, work, param, a, b);
        break;
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 10:
        new Ezako_RA(&info->unk10, work, param, a, b);
        break;
    default:
    case 2:
    case 9:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_ra_ctor.inc.cpp"
#include "../enemy/ezako_ra.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_m_ctor.inc.cpp"
#include "../enemy/ezako_m.inc.cpp"
