#include "gl_25/enemy.h"

s16 D_800E54E8[] = { 0x7FFF, 30, 2, 0x7FFF, 0x7FFF };
s16 D_800E54F4[] = { 0x7FFF, 40, 2, 0x7FFF, 0x7FFF };
s16 D_800E5500[] = { 0x7FFF, 14, 2, 0x7FFF, 0x7FFF };
s16 D_800E550C[] = { 5, 0x7FFF, 0x7FFF };
s16 D_800E5514[] = { 0, 0x7FFF, 0x7FFF };

EnemyInfo D_800E551C[] = {
    {
        0xC8, 0, { { 9, 32, 0, 4, 2 }, 7 },
        0x500, 0x30000, 0, D_800E54E8,
        { 341, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xC8, 0, { { 9, 30, 0, 4, 2 }, 7 },
        0x500, 0x30000, 0, D_800E54F4,
        { 341, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xC8, 0, { { 10, 13, 0, 4, 2 }, 7 },
        0x500, 0x30000, 0, D_800E5500,
        { 341, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xC8, 0, { { 10, 27, 0, 4, 2 }, 3 },
        0x500, 0x40001, 0, D_800E550C,
        { 341, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xC8, 0, { { 10, 15, 0, 4, 2 }, 1 },
        0x500, 0x40001, 0, D_800E5514,
        { 341, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800E1804(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E551C[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 1:
        new Ezako_A_Out(&info->unk10, work, param, a, b);
        break;
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 7:
        new Ezako_SS(&info->unk10, work, param, a, b);
        break;
    case 0: case 4: case 5: case 6: case 8: case 10:
    case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19:
        break;
    case 2:
    case 9:
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_a_out_ctor.inc.cpp"
#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_ss_ctor.inc.cpp"
#include "../enemy/ezako_ss.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a_out.inc.cpp"
