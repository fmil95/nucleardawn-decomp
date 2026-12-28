#include "enemies.h"

s16 D_800E4DC8[] = { 0x7FFF, 45, 0x7FFF, 0x7FFF };

s16 D_800E4DD0[] = { 0x7FFF, 60, 0x7FFF, 0x7FFF };

s16 D_800E4DD8[] = { 0x7FFF, 27, 23, 0x7FFF, 27, 2, 23, 2, 0x7FFF, 0x7FFF };

s16 D_800E4DEC[] = { 0x7FFF, 15, 1, 0x7FFF, 0x7FFF };

s16 D_800E4DF8[] = { 0x7FFF, 0x7FFF };

s16 D_800E4DFC[] = { 0x7FFF, 30, 1, 0x7FFF, 0x7FFF };

s16 D_800E4E08[] = { 0x7FFF, 30, 1, 0x7FFF, 0x7FFF };

s16 D_800E4E14[] = { 23, 0x7FFF, 0x7FFF };

s16 D_800E4E1C[] = { 0x7FFF, 13, 0x7FFF, 0x7FFF };

s16 D_800E4E24[] = { 9, 0x7FFF, 0x7FFF };

s16 D_800E4E2C[] = { 3, 0x7FFF, 0x7FFF };

s16 D_800E4E34[] = { 14, 0x7FFF, 0x7FFF };

s16 D_800E4E3C[] = { 14, 0x7FFF, 0x7FFF };

s16 D_800E4E44[] = { 0x7FFF, 30, 0, 0x7FFF, 0x7FFF };

s16 D_800E4E50[] = { 0x7FFF, 30, 1, 0x7FFF, 0x7FFF };

s16 D_800E4E5C[] = { 0x7FFF, 0x7FFF };

s16 D_800E4E60[] = { 0x7FFF, 60, 0x7FFF, 0x7FFF };

s16 D_800E4E68[] = { 0x7FFF, 80, 0x7FFF, 0x7FFF };

s16 D_800E4E70[] = { 0x7FFF, 16, 26, 27, 18, 0x7FFF, 26, 96, 18, 2, 0x7FFF, 0x7FFF };

s16 D_800E4E88[] = { 0x7FFF, 11, 49, 39, 6, 0x7FFF, 49, 100, 6, 2, 0x7FFF, 0x7FFF };

EnemyInfo D_800E4EA0[] = {
    {
        0x65, 0x0, { { 0, 65, 2048, 3, 2 }, 26 },
        0x5, 0xA0000, 0, D_800E4DC8,
        { 341, 1600, 8000, 56, 48, 3899, 15, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 66, 2048, 3, 2 }, 26 },
        0x5, 0x30000, 0, D_800E4DD0,
        { 341, 1600, 8000, 56, 48, 3643, 15, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 24, 3072, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E4DD8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 58, 2048, 3, 2 }, 26 },
        0x5, 0xA0000, 0, D_800E4DEC,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 45, 2048, 3, 2 }, 3 },
        0x5, 0x680000, 0, D_800E4DF8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 21, 2048, 3, 2 }, 26 },
        0x5, 0xB0000, 0, D_800E4DFC,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 19, 2048, 3, 2 }, 26 },
        0x5, 0xA0000, 0, D_800E4E08,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 30, 2048, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4E14,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xCE, 0x0, { { 0, 11, 1024, 1, 2 }, 13 },
        0x500, 0x6A0000, 0, D_800E4E1C,
        { 341, 3200, 8000, 56, 48, 1027, 15, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 12, 1024, 15, 3 }, 12 },
        0x0, 0x0, 0, D_800E4E24,
        { 682, 3200, 8000, 170, 96, -1, 0, 10 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 5, 1024, 15, 3 }, 12 },
        0x0, 0x0, 0, D_800E4E2C,
        { 682, 3200, 8000, 170, 96, -1, 0, 10 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 19, 0, 15, 3 }, 12 },
        0x0, 0x0, 0, D_800E4E34,
        { 682, 3200, 8000, 170, 96, -1, 0, 10 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 20, 0, 15, 3 }, 12 },
        0x0, 0x0, 0, D_800E4E3C,
        { 682, 3200, 8000, 170, 96, -1, 0, 10 }, 0,
    },
    {
        0x65, 0x0, { { 0, 39, 1024, 3, 2 }, 7 },
        0x500, 0xB0000, 0, D_800E4E44,
        { 341, 8000, 8000, 56, 48, -1, 0, 10 }, 0,
    },
    {
        0x65, 0x0, { { 0, 40, 3072, 3, 2 }, 7 },
        0x500, 0xA0000, 0, D_800E4E50,
        { 341, 8000, 8000, 56, 48, -1, 0, 10 }, 0,
    },
    {
        0x65, 0x0, { { 0, 46, 0, 3, 2 }, 3 },
        0x5, 0x30000, 0, D_800E4E5C,
        { 341, 1600, 8000, 56, 48, -1, 0, 10 }, 0,
    },
    {
        0x65, 0x0, { { 0, 31, 3072, 3, 2 }, 26 },
        0x5, 0x30000, 0, D_800E4E60,
        { 341, 1600, 8000, 56, 48, -1, 0, 10 }, 0,
    },
    {
        0x65, 0x0, { { 0, 42, 3072, 3, 2 }, 26 },
        0x5, 0x30000, 0, D_800E4E68,
        { 341, 1600, 8000, 56, 48, -1, 0, 10 }, 0,
    },
    {
        0x65, 0x0, { { 0, 18, 3072, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E4E70,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x65, 0x0, { { 0, 10, 3072, 3, 2 }, 5 },
        0x0, 0x0, 0, D_800E4E88,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C" {

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b) {
    EnemyInfo* info = &D_800E4EA0[param->no];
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
    case 12:
        new Ezako_Dog(&info->unk10, work, param, a, b);
        break;
    case 13:
        new Ezako_Tnr(&info->unk10, work, param, a, b);
        break;
    case 26:
        new Ezako_07(&info->unk10, work, param, a, b);
        break;
    case 0:
    case 4:
    case 6:
    case 8:
    case 10:
    case 11:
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
#include "../enemy/ezako_d_ctor.inc.cpp"
#include "../enemy/ezako_ss_ctor.inc.cpp"
#include "../enemy/ezako_dog_ctor.inc.cpp"
#include "../enemy/ezako_tnr_ctor.inc.cpp"
#include "../enemy/ezako_07_ctor.inc.cpp"
#include "../enemy/ezako_07.inc.cpp"
#include "../enemy/ezako_tnr.inc.cpp"
#include "../enemy/ezako_dog.inc.cpp"
#include "../enemy/ezako_ss.inc.cpp"
#include "../enemy/ezako_d.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/gl_19/nonmatchings/gl_19/enemy", CheckSight__8Ezako_07);
INCLUDE_ASM("../asm/gl_19/nonmatchings/gl_19/enemy", Think__8Ezako_07iP7Command);
