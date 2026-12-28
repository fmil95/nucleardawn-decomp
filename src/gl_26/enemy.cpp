#include "enemies.h"

s16 D_800E9718[] = { 0x7FFF, 0x7FFF };
s16 D_800E971C[] = { 0x7FFF, 0x7FFF };
s16 D_800E9720[] = { 0x7FFF, 60, 1, 0x7FFF, 14, 0x7FFF, 0x7FFF, 0 };
s16 D_800E9730[] = { 0x7FFF, 0x7FFF };
s16 D_800E9734[] = { 0x7FFF, 60, 0x7FFF, 0x7FFF };
s16 D_800E973C[] = { 0x7FFF, 90, 4, 0x7FFF, 33, 0x7FFF, 0x7FFF, 0 };
s16 D_800E974C[] = { 0x7FFF, 40, 1, 0x7FFF, 0x7FFF, 0 };
s16 D_800E9758[] = { 0x7FFF, 0x7FFF };
s16 D_800E975C[] = { 0x7FFF, 0x7FFF };
s16 D_800E9760[] = { 0x7FFF, 15, 0, 0x7FFF, 0x7FFF, 0 };
s16 D_800E976C[] = { 0x7FFF, 20, 1, 0x7FFF, 0x7FFF, 0 };

EnemyInfo D_800E9778[] = {
    {
        0xFFFF, 0xFFFF, { { 9, 13, 2048, 13, 3 }, 18 },
        0x500, 0x610000, 0, D_800E9718,
        { 341, 4000, 4000, 113, 48, -1, 8, 10 }, 0,
    },
    {
        0xCF, 0x0, { { 9, 12, 0, 6, 2 }, 7 },
        0x0, 0x0, 0, D_800E971C,
        { 341, 1600, 5000, 56, 48, 7741, 3, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 9, 32, 0, 6, 2 }, 7 },
        0x5, 0x30000, 0, D_800E9720,
        { 341, 1600, 5000, 56, 48, 256, 15, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 9, 36, 0, 6, 2 }, 7 },
        0x0, 0x0, 0, D_800E9730,
        { 341, 1600, 5000, 56, 48, 6460, 3, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 10, 13, 0, 6, 2 }, 7 },
        0x5, 0x30000, 0, D_800E9734,
        { 341, 1600, 5000, 56, 48, 3899, 15, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 10, 39, 0, 6, 2 }, 7 },
        0x5, 0x30000, 0, D_800E973C,
        { 341, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 13, 28, 0, 6, 2 }, 7 },
        0x500, 0xA0000, 0, D_800E974C,
        { 682, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 13, 38, 0, 6, 2 }, 7 },
        0x0, 0xB0000, 0, D_800E9758,
        { 682, 1600, 5000, 56, 48, 7741, 15, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 13, 36, 0, 6, 2 }, 2 },
        0x0, 0xA0000, 0, D_800E975C,
        { 682, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 13, 37, 0, 6, 2 }, 7 },
        0x500, 0xB0000, 0, D_800E9760,
        { 682, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCF, 0x0, { { 13, 40, 0, 6, 2 }, 7 },
        0x500, 0xA0000, 0, D_800E976C,
        { 682, 1600, 5000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C" {

s32 func_800E1804(EnemyParam* param, s32 a, s32 b) {
    EnemyInfo* info = &D_800E9778[param->no];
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
    case 7:
        new Ezako_07(&info->unk10, work, param, a, b);
        break;
    case 18:
        new Boss(&info->unk10, work, param, a, b);
        break;
    case 0: case 1: case 3: case 4: case 5: case 6: case 8: case 26:
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_e14_ctor.inc.cpp"
#include "../enemy/ezako_07_ctor.inc.cpp"
#include "../enemy/ezako_07.inc.cpp"
#define EZAKO_E14_NO_TRACE
#include "../enemy/ezako_e14.inc.cpp"

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/gl_26/nonmatchings/gl_26/enemy", CheckSight__8Ezako_07);
INCLUDE_ASM("../asm/gl_26/nonmatchings/gl_26/enemy", Think__8Ezako_07iP7Command);
