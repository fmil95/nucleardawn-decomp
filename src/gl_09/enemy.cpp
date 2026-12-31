#include "gl_09/enemy.h"

s16 D_800E85E8[] = { 0x7FFF, 28, 15, 12, 0x7FFF, 28, 2, 12, 2, 0x7FFF, 0x7FFF };

s16 D_800E8600[] = { 0x7FFF, 0x7FFF };

s16 D_800E8604[] = { 27, 0x7FFF, 0x7FFF, 0x7FFF };

s16 D_800E860C[] = { 0x7FFF, 35, 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E8618[] = { 0x7FFF, 21, 20, 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E8628[] = { 0x7FFF, 18, 28, 59, 0x7FFF, 12, 99, 28, 2, 59, 100, 0x7FFF, 0x7FFF };

s16 D_800E8644[] = { 0x7FFF, 0x7FFF };

s16 D_800E8648[] = { 0x7FFF, 21, 22, 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E8658[] = { 0x7FFF, 0x7FFF };

s16 D_800E865C[] = { 0x7FFF, 13, 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E8668[] = { 0x7FFF, 22, 30, 34, 30, 0x7FFF, 22, 2, 34, 2, 0x7FFF, 0x7FFF };

s16 D_800E8680[] = { 59, 0x7FFF, 0x7FFF };

s16 D_800E8688[] = { 24, 0x7FFF, 0x7FFF };

s16 D_800E8690[] = { 0x7FFF, 25, 0x7FFF, 900, 0x7FFF, 0x7FFF };

s16 D_800E869C[] = { 0x7FFF, 0x7FFF };

s16 D_800E86A0[] = { 15, 0x7FFF, 0x7FFF };

s16 D_800E86A8[] = { 0x7FFF, 0x7FFF };

s16 D_800E86AC[] = { 0x7FFF, 0x7FFF };

EnemyInfo D_800E86B0[] = {
    {
        0x66, 0x0, { { 0, 18, 2048, 1, 2 }, 23 },
        0x0, 0x0, 0, D_800E85E8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 61, 3072, 1, 2 }, 22 },
        0x0, 0x0, 0, D_800E8600,
        { 682, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 35, 3072, 1, 2 }, 22 },
        0x500, 0x60001, 0, D_800E8604,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 29, 0, 1, 2 }, 4 },
        0x0, 0x0, 0, D_800E860C,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 59, 0, 1, 2 }, 4 },
        0x0, 0x0, 0, D_800E8618,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 26, 0, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E8628,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 7, 1024, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E8644,
        { 682, 1600, 8000, 56, 96, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 30, 1536, 3, 2 }, 4 },
        0x0, 0x0, 0, D_800E8648,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 21, 3072, 3, 2 }, 1 },
        0x0, 0x0, 0, D_800E8658,
        { 512, 1600, 8000, 56, 48, 6461, 3, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 22, 2048, 3, 2 }, 4 },
        0x0, 0x0, 0, D_800E865C,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 25, 0, 5, 2 }, 5 },
        0x0, 0x0, 0, D_800E8668,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 13, 3072, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E8680,
        { 512, 1600, 8000, 56, 48, 7741, 3, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 1, 3072, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E8688,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 33, 2048, 3, 2 }, 4 },
        0x0, 0x0, 0, D_800E8690,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 21, 0, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E869C,
        { 512, 1600, 8000, 56, 48, 256, 3, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 24, 0, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E86A0,
        { 682, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 38, 1024, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E86A8,
        { 341, 1600, 8000, 56, 48, 4155, 3, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 9, 2048, 3, 2 }, 26 },
        0x0, 0x0, 0, D_800E86AC,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
};

BoneBox D_800E8A58[2] = {
    { 0x200, 12, -56, 72 },
    { 0x201, -12, -56, 72 },
};

extern "C"
{

s32 func_800D8E74(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E86B0[param->no];
    EnemyHead head;
    EnemyWork** work;
    Enemy* enemy;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 1:
        new Ezako_A(&info->unk10, work, param, a, b);
        break;
    case 21:
        enemy = new Ezako_A(&info->unk10, work, param, a, b);
        enemy->func_80058AF4(&D_800E8A58[0]);
        enemy->func_80058AF4(&D_800E8A58[1]);
        break;
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 22:
        enemy = new Ezako(&info->unk10, work, param, a, b);
        enemy->func_80058AF4(&D_800E8A58[0]);
        enemy->func_80058AF4(&D_800E8A58[1]);
        break;
    case 4:
        new Ezako_C(&info->unk10, work, param, a, b);
        break;
    case 5:
        new Ezako_D(&info->unk10, work, param, a, b);
        break;
    case 23:
        enemy = new Ezako_D(&info->unk10, work, param, a, b);
        enemy->func_80058AF4(&D_800E8A58[0]);
        enemy->func_80058AF4(&D_800E8A58[1]);
        break;
    case 26:
        new Ezako_Geki6(&info->unk10, work, param, a, b);
        break;
    case 0:
    case 6:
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
#include "../enemy/ezako_c_ctor.inc.cpp"
#include "../enemy/ezako_d_ctor.inc.cpp"
#include "../enemy/ezako_geki6_ctor.inc.cpp"
#include "../enemy/ezako_geki6.inc.cpp"
#include "../enemy/ezako_d.inc.cpp"
#include "../enemy/ezako_c.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"
