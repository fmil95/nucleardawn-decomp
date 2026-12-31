#include "gl_10/enemy.h"

s16 D_800DE188[] = { 0x7FFF, 23, 14, 0x7FFF, 23, 2, 14, 2, 0x7FFF, 0x7FFF };
s16 D_800DE19C[] = { 29, 28, 0x7FFF, 29, 7, 0x7FFF, 29, 2, 7, 2, 0x7FFF, 0x7FFF };
s16 D_800DE1B4[] = { 15, 0x7FFF, 0x7FFF };
s16 D_800DE1BC[] = { 20, 0x7FFF, 0x7FFF };
s16 D_800DE1C4[] = { 18, 0x7FFF, 0x7FFF };
s16 D_800DE1CC[] = { 0x7FFF, 21, 26, 0x7FFF, 0x7FFF };
s16 D_800DE1D8[] = { 0x7FFF, 12, 17, 0x7FFF, 0x7FFF };
s16 D_800DE1E4[] = { 22, 0x7FFF, 0x7FFF };

EnemyInfo D_800DE1EC[] = {
    {
        0x66, 0x0, { { 0, 18, 2048, 1, 2 }, 23 },
        0x0, 0x0, 0, D_800DE188,
        { 341, 1600, 10000, 56, 48, 256, 3, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 34, 2048, 1, 2 }, 23 },
        0x500, 0x60001, 0, D_800DE19C,
        { 341, 1600, 10000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 7, 2048, 1, 2 }, 2 },
        0x500, 0x60001, 0, D_800DE1B4,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 29, 0, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800DE1BC,
        { 341, 1600, 8000, 56, 48, 9020, 7, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 7, 1024, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800DE1C4,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 22, 0, 17, 3 }, 11 },
        0x0, 0x0, 0, D_800DE1CC,
        { 170, 1600, 8000, 56, 96, 10300, 7, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 14, 0, 17, 3 }, 11 },
        0x0, 0x0, 0, D_800DE1D8,
        { 170, 1600, 8000, 56, 96, 10300, 7, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 28, 0, 3, 2 }, 1 },
        0x500, 0x60001, 0, D_800DE1E4,
        { 341, 1600, 10000, 56, 48, -1, 0, 0 }, 0,
    },
};

BoneBox D_800DE38C[2] = {
    { 0x200, 12, -56, 72 },
    { 0x201, -12, -56, 72 },
};

extern "C"
{

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800DE1EC[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 1:
        new Ezako_A(&info->unk10, work, param, a, b);
        break;
    case 2:
        new Ezako_E(&info->unk10, work, param, a, b);
        break;
    case 5:
        new Ezako_D(&info->unk10, work, param, a, b);
        break;
    case 23:
    {
        Enemy* enemy = new Ezako_D(&info->unk10, work, param, a, b);
        enemy->func_80058AF4(&D_800DE38C[0]);
        enemy->func_80058AF4(&D_800DE38C[1]);
        break;
    }
    case 11:
        new Ezako_RP(&info->unk10, work, param, a, b);
        break;
    case 0: case 3: case 4: case 6: case 8: case 10:
    case 12: case 13: case 14: case 15: case 16:
    case 17: case 18: case 19: case 20:
        break;
    case 7:
    case 9:
    case 21:
    case 22:
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_a_ctor.inc.cpp"
#include "../enemy/ezako_e_ctor.inc.cpp"
#include "../enemy/ezako_d_ctor.inc.cpp"
#include "../enemy/ezako_rp_ctor.inc.cpp"
#include "../enemy/ezako_rp.inc.cpp"
#include "../enemy/ezako_rp_think.inc.cpp"
#include "../enemy/ezako_rp_damage.inc.cpp"
#include "../enemy/ezako_d.inc.cpp"
#include "../enemy/ezako_e.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"
