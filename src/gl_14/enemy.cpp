#include "gl_14/enemy.h"

s16 D_800E86F0[] = { 0x7FFF, 13, 22, 0x7FFF, 13, 2, 22, 2, 0x7FFF, 0x7FFF };

s16 D_800E8704[] = { 0x7FFF, 15, 45, 0x7FFF, 15, 2, 45, 2, 0x7FFF, 0x7FFF };

s16 D_800E8718[] = { 0x7FFF, 0x7FFF };

s16 D_800E871C[] = { 2, 0x7FFF, 0x7FFF };

s16 D_800E8724[] = { 35, 0x7FFF, 0x7FFF };

s16 D_800E872C[] = { 0x7FFF, 0x7FFF };

s16 D_800E8730[] = { 0x7FFF, 45, 0x7FFF, 0x7FFF };

s16 D_800E8738[] = { 0x7FFF, 14, 41, 32, 0x7FFF, 14, 2, 41, 2, 32, 99, 0x7FFF, 0x7FFF };

s16 D_800E8754[] = { 0x7FFF, 60, 0x7FFF, 0x7FFF };

s16 D_800E875C[] = { 0x7FFF, 14, 41, 0x7FFF, 14, 2, 41, 2, 0x7FFF, 0x7FFF };

s16 D_800E8770[] = { 0x7FFF, 600, 0x7FFF, 0x7FFF };

s16 D_800E8778[] = { 16, 0x7FFF, 0x7FFF };

s16 D_800E8780[] = { 27, 0x7FFF, 600, 0x7FFF, 0x7FFF };

s16 D_800E878C[] = { 0x7FFF, 8, 32, 16, 0x7FFF, 8, 2, 32, 2, 16, 101, 0x7FFF, 0x7FFF };

s16 D_800E87A8[] = { 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E87B0[] = { 0x7FFF, 0x7FFF };

s16 D_800E87B4[] = { 18, 0x7FFF, 0x7FFF };

s16 D_800E87BC[] = { 17, 0x7FFF, 0x7FFF };

s16 D_800E87C4[] = { 0x7FFF, 19, 0x7FFF, 0x7FFF };

s16 D_800E87CC[] = { 0x7FFF, 18, 0x7FFF, 0x7FFF };

s16 D_800E87D4[] = { 0x7FFF, 8, 33, 0x7FFF, 8, 2, 33, 2, 0x7FFF, 0x7FFF };

s16 D_800E87E8[] = { 35, 0x7FFF, 0x7FFF };

s16 D_800E87F0[] = { 0x7FFF, 0x7FFF };

s16 D_800E87F4[] = { 0x7FFF, 7, 0x7FFF, 900, 0x7FFF, 0 };

s16 D_800E8800[] = { 0x7FFF, 60, 0x7FFF, 0x7FFF };

s16 D_800E8808[] = { 20, 0x7FFF, 0x7FFF };

s16 D_800E8810[] = { 2, 0x7FFF, 0x7FFF };

s16 D_800E8818[] = { 12, 0x7FFF, 0x7FFF };

s16 D_800E8820[] = { 32, 0x7FFF, 0x7FFF };

EnemyInfo D_800E8828[] = {
    {
        0x65, 0x0, { { 0, 19, 0, 3, 2 }, 5 },
        0x500, 0x20000, 0xA, D_800E86F0,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 35, 0, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E8704,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 64, 0, 3, 2 }, 2 },
        0xD00, 0x13040, 0xFFFB, D_800E8718,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 12, 0, 3, 2 }, 26 },
        0x500, 0x60001, 0, D_800E871C,
        { 341, 1600, 8000, 56, 48, 2619, 1, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 41, 0, 1, 2 }, 1 },
        0x500, 0x60001, 0, D_800E8724,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 67, 2048, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E872C,
        { 682, 200, 8000, 56, 48, -1, 3, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 68, 2560, 3, 2 }, 7 },
        0x5, 0x30000, 0, D_800E8730,
        { 682, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 32, 0, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E8738,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 7, 2275, 3, 2 }, 7 },
        0x5, 0x30000, 0, D_800E8754,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 32, 0, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E875C,
        { 341, 1600, 8000, 56, 48, 256, 3, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 20, 2048, 3, 2 }, 6 },
        0x0, 0x0, 0, D_800E8770,
        { 341, 1600, 8000, 56, 48, 5436, 3, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 43, 3072, 3, 2 }, 1 },
        0x500, 0x60001, 0, D_800E8778,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 32, 1024, 0, 2 }, 0 },
        0x5, 0x60001, 0, D_800E8780,
        { 682, 1600, 2000, 56, 96, 256, 15, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 15, 2048, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E878C,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 63, 512, 3, 2 }, 6 },
        0x0, 0x0, 0, D_800E87A8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 29, 2048, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E87B0,
        { 682, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 23, 3072, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E87B4,
        { 341, 1600, 8000, 56, 48, 256, 15, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 6, 2048, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E87BC,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 49, 512, 3, 2 }, 9 },
        0x0, 0x0, 0, D_800E87C4,
        { 682, 1600, 8000, 56, 24, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 64, 3584, 3, 2 }, 9 },
        0x0, 0x0, 0, D_800E87CC,
        { 682, 1600, 8000, 56, 24, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 32, 0, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E87D4,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 25, 2048, 3, 2 }, 1 },
        0x0, 0x0, 0, D_800E87E8,
        { 341, 1600, 8000, 56, 48, 256, 7, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 51, 3072, 3, 2 }, 3 },
        0x5, 0x690000, 0, D_800E87F0,
        { 682, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 63, 2048, 3, 2 }, 4 },
        0x0, 0x0, 0, D_800E87F4,
        { 682, 1600, 8000, 56, 48, 10301, 3, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 11, 2560, 3, 2 }, 7 },
        0x5, 0x30000, 0, D_800E8800,
        { 512, 8000, 8000, 56, 48, 7741, 12, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 27, 0, 0, 2 }, 0 },
        0x5, 0x60001, 0, D_800E8808,
        { 682, 1600, 2000, 56, 96, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 12, 0, 3, 2 }, 3 },
        0x500, 0x60001, 0, D_800E8810,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 16, 0, 3, 2 }, 3 },
        0x500, 0x60001, 0, D_800E8818,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 25, 3072, 1, 2 }, 1 },
        0x500, 0x60001, 0, D_800E8820,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E8828[param->no];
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
    case 2:
        new Ezako_E(&info->unk10, work, param, a, b);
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
    case 7:
        new Ezako_07(&info->unk10, work, param, a, b);
        break;
    case 9:
        new Ezako_Nt(&info->unk10, work, param, a, b);
        break;
    case 26:
        new Ezako_28(&info->unk10, work, param, a, b);
        break;
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 27:
        break;
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_a_ctor.inc.cpp"
#include "../enemy/ezako_e_ctor.inc.cpp"
#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_c_ctor.inc.cpp"
#include "../enemy/ezako_d_ctor.inc.cpp"
#include "../enemy/ezako_dead_ctor.inc.cpp"
#include "../enemy/ezako_07_ctor.inc.cpp"
#include "../enemy/ezako_nt_ctor.inc.cpp"
#include "../enemy/ezako_28_ctor.inc.cpp"
#include "../enemy/ezako_28.inc.cpp"
#include "../enemy/ezako_nt.inc.cpp"
#include "../enemy/ezako_07.inc.cpp"
#include "../enemy/ezako_dead.inc.cpp"
#include "../enemy/ezako_d.inc.cpp"
#include "../enemy/ezako_c.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_e.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"
#include "../enemy/ezako_m_ctor.inc.cpp"
#include "../enemy/ezako_m.inc.cpp"
