#include "enemy.h"

s16 D_800E7900[] = { 0x7FFF, 0x7FFF };

s16 D_800E7904[] = { 0x7FFF, 0x7FFF };

s16 D_800E7908[] = { 0x7FFF, 2, 300, 0x7FFF, 0x7FFF };

s16 D_800E7914[] = { 0x7FFF, 19, 21, 0x7FFF, 0x7FFF };

s16 D_800E7920[] = { 0x7FFF, 30, 2, 0x7FFF, 0x7FFF };

s16 D_800E792C[] = { 0x7FFF, 40, 2, 0x7FFF, 0x7FFF };

s16 D_800E7938[] = { 0x7FFF, 0x7FFF };

s16 D_800E793C[] = { 0x7FFF, 28, 30, 0x7FFF, 0x7FFF };

s16 D_800E7948[] = { 0x7FFF, 21, 23, 0x7FFF, 0x7FFF };

s16 D_800E7954[] = { 56, 0x7FFF, 0x7FFF };

/* Paths of the enemy that runs away */
extern "C" {
extern const s16 D_800E72E8[];
extern const s16 D_800E7300[];
extern const s16 D_800E7318[];
extern const s16 D_800E7330[];
extern const s16 D_800E735C[];
}

const s16* D_800E795C[] = {
    D_800E7318, D_800E7330, NULL, D_800E72E8, D_800E7300, NULL, D_800E735C, NULL, NULL,
};

EnemyInfo D_800E7980[] = {
    {
        0x66, 0x0, { { 0, 3, 2048, 1, 2 }, 26 },
        0x5, 0x30000, 0, D_800E7900,
        { 341, 2400, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 5, 2048, 1, 2 }, 26 },
        0x5, 0x30000, 0, D_800E7904,
        { 341, 2400, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 0, 2048, 1, 2 }, 26 },
        0x5, 0x30000, 0, D_800E7908,
        { 341, 2400, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 18, 1024, 17, 3 }, 11 },
        0x0, 0x0, 0, D_800E7914,
        { 341, 1600, 6000, 11, 48, 9020, 15, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 18, 1024, 17, 3 }, 11 },
        0x0, 0x0, 0, D_800E7914,
        { 341, 1600, 6000, 11, 48, 7741, 15, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 3, 2048, 1, 2 }, 24 },
        0x5, 0x30000, 0, D_800E7920,
        { 341, 1600, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 5, 2048, 1, 2 }, 24 },
        0x5, 0x30000, 0, D_800E792C,
        { 341, 1600, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 0, 2048, 1, 2 }, 22 },
        0x5, 0x30000, 0, D_800E7938,
        { 341, 1600, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 29, 2048, 17, 3 }, 11 },
        0x0, 0x0, 0, D_800E793C,
        { 341, 1600, 6000, 11, 48, 5180, 15, 0 }, 0,
    },
    {
        0xFFFF, 0xFFFF, { { 0, 22, 0, 17, 3 }, 11 },
        0x0, 0x0, 0, D_800E7948,
        { 341, 1600, 6000, 11, 48, 5180, 15, 0 }, 0,
    },
    {
        0xCD, 0x0, { { 0, 58, 0, 1, 2 }, 8 },
        0x500, 0x40001, 0, D_800E7954,
        { 341, 1600, 8000, 56, 96, -1, 0, 0 }, (s32)D_800E795C,
    },
};

BoneBox D_800E7BBC[2] = {
    { 0x200, 12, -56, 72 },
    { 0x201, -12, -56, 72 },
};

extern "C" {

s32 func_800D8E10(EnemyParam* param, s32 a, s32 b) {
    EnemyInfo* info = &D_800E7980[param->no];
    EnemyHead head;
    EnemyWork** work;
    Enemy* enemy;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type) {
    case 22:
        enemy = new Ezako(&info->unk10, work, param, a, b);
        enemy->func_80058AF4(&D_800E7BBC[0]);
        enemy->func_80058AF4(&D_800E7BBC[1]);
        break;
    case 24:
        enemy = new Ezako_07(&info->unk10, work, param, a, b);
        enemy->func_80058AF4(&D_800E7BBC[0]);
        enemy->func_80058AF4(&D_800E7BBC[1]);
        break;
    case 8:
        new Ezako_SUR(&info->unk10, work, param, a, b);
        break;
    case 11:
        new Ezako_RP(&info->unk10, work, param, a, b);
        break;
    case 26:
        enemy = new Ezako_Eb(&info->unk10, work, param, a, b);
        enemy->func_80058AF4(&D_800E7BBC[0]);
        enemy->func_80058AF4(&D_800E7BBC[1]);
        break;
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 10:
    case 12:
    case 13:
    case 14:
        break;
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_07_ctor.inc.cpp"
#include "../enemy/ezako_sur_ctor.inc.cpp"
#include "../enemy/ezako_rp_ctor.inc.cpp"
#include "../enemy/ezako_eb_ctor.inc.cpp"
#include "../enemy/ezako_eb.inc.cpp"
#include "../enemy/ezako_rp.inc.cpp"
#include "../enemy/ezako_rp_think.inc.cpp"
#include "../enemy/ezako_rp_damage.inc.cpp"
#include "../enemy/ezako_sur.inc.cpp"
#include "../enemy/ezako_07.inc.cpp"
#include "../enemy/ezako.inc.cpp"

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/gl_08/nonmatchings/gl_08/enemy", CheckSight__8Ezako_07);
INCLUDE_ASM("../asm/gl_08/nonmatchings/gl_08/enemy", Think__8Ezako_07iP7Command);
