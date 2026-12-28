#include "enemies.h"

s16 D_800E0218[] = { 0x7FFF, 30, 0x7FFF, 1, 0x7FFF, 0x7FFF };
s16 D_800E0224[] = { 0x7FFF, 40, 0, 0x7FFF, 0x7FFF };
s16 D_800E0230[] = { 34, 0x7FFF, 0x7FFF, 0x7FFF };
s16 D_800E0238[] = { 0x7FFF, 19, 15, 10, 15, 0x7FFF, 19, 101, 10, 2, 0x7FFF, 0x7FFF };
s16 D_800E0250[] = { 0x7FFF, 0x7FFF };
s16 D_800E0254[] = { 0x7FFF, 12, 0x7FFF, 0, 0x7FFF, 0x7FFF };
s16 D_800E0260[] = { 0x7FFF, 30, 0x7FFF, 2, 0x7FFF, 0x7FFF };
s16 D_800E026C[] = { 0x7FFF, 40, 0x7FFF, 0, 0x7FFF, 0x7FFF };
s16 D_800E0278[] = { 0x7FFF, 30, 0x7FFF, 2, 0x7FFF, 0x7FFF };
s16 D_800E0284[] = { 0x7FFF, 30, 0x7FFF, 2, 0x7FFF, 0x7FFF };

EnemyInfo D_800E0290[] = {
    {
        0xCC, 0x0, { { 0, 12, 2048, 3, 2 }, 7 },
        0x500, 0xA0000, 0, D_800E0218,
        { 341, 1600, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 32, 2048, 3, 2 }, 7 },
        0x500, 0xB0000, 0, D_800E0224,
        { 341, 1600, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 28, 2048, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E0230,
        { 341, 1600, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 14, 2048, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E0238,
        { 341, 1600, 4000, 170, 48, 3899, 15, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 32, 3072, 3, 2 }, 3 },
        0x0, 0x0, 0, D_800E0250,
        { 682, 1600, 4000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 12, 2048, 3, 2 }, 7 },
        0x500, 0xA0000, 0, D_800E0254,
        { 341, 1600, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 40, 0, 5, 2 }, 26 },
        0x0, 0x0, 0, D_800E0260,
        { 341, 1600, 4000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 42, 0, 3, 2 }, 7 },
        0x500, 0xB0000, 0, D_800E026C,
        { 341, 1600, 4000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 11, 2048, 5, 2 }, 26 },
        0x0, 0x0, 0, D_800E0278,
        { 341, 1600, 4000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCC, 0x0, { { 0, 13, 2048, 5, 2 }, 26 },
        0x0, 0x0, 0, D_800E0284,
        { 341, 1600, 4000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C" {

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b) {
    EnemyInfo* info = &D_800E0290[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type) {
    case 1:
        new Ezako_A(&info->unk10, work, param, a, b);
        break;
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 5:
        new Ezako_D(&info->unk10, work, param, a, b);
        break;
    case 7:
        new Ezako_SS(&info->unk10, work, param, a, b);
        break;
    case 26:
        new Ezako_07(&info->unk10, work, param, a, b);
        break;
    case 0: case 4: case 6: case 8: case 10:
    case 11: case 12: case 13:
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

#include "../enemy/ezako_a_ctor.inc.cpp"
#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_d_ctor.inc.cpp"
#include "../enemy/ezako_ss_ctor.inc.cpp"
#include "../enemy/ezako_07_ctor.inc.cpp"
#include "../enemy/ezako_07.inc.cpp"
#include "../enemy/ezako_ss.inc.cpp"
#include "../enemy/ezako_d.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/gl_06/nonmatchings/gl_06/enemy", CheckSight__8Ezako_07);
INCLUDE_ASM("../asm/gl_06/nonmatchings/gl_06/enemy", Think__8Ezako_07iP7Command);
