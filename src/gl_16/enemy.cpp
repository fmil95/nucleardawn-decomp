#include "gl_16/enemy.h"
#include "gl_16/guard_talk.h"

s16 D_800E4CA8[] = { 0x7FFF, 29, 22, 18, 0x7FFF, 29, 100, 22, 2, 18, 2, 0x7FFF, 0x7FFF };

s16 D_800E4CC4[] = { 0x7FFF, 56, 15, 13, 0x7FFF, 15, 100, 13, 2, 0x7FFF, 0x7FFF };

s16 D_800E4CDC[] = { 0x7FFF, 100, -1, 0x7FFF, 0x7FFF };

s16 D_800E4CE8[] = { 23, 0x7FFF, 0x7FFF };

s16 D_800E4CF0[] = { 0x7FFF, 27, 16, 0x7FFF, 27, 2, 16, 2, 0x7FFF, 0x7FFF };

s16 D_800E4D04[] = { 0x7FFF, 0x7FFF };

s16 D_800E4D08[] = { 0x7FFF, 7, 0x7FFF, 0x7FFF };

s16 D_800E4D10[] = { 0x7FFF, 6, 0x7FFF, 0x7FFF };

s16 D_800E4D18[] = { 0x7FFF, 32, 20, 0x7FFF, 32, 2, 20, 2, 0x7FFF, 0x7FFF };

s16 D_800E4D2C[] = { 0x7FFF, 32, 20, 0x7FFF, 32, 2, 20, 2, 0x7FFF, 0x7FFF };

s16 D_800E4D40[] = { 0x7FFF, 0x7FFF };

s16 D_800E4D44[] = { 0x7FFF, 32, 20, 24, 0x7FFF, 32, 2, 20, 2, 24, 99, 0x7FFF, 0x7FFF };

s16 D_800E4D60[] = { 0x7FFF, 0x7FFF };

s16 D_800E4D64[] = { 0x7FFF, 20, 12, 0x7FFF, 20, 2, 12, 2, 0x7FFF, 0x7FFF };

s16 D_800E4D78[] = { 0x7FFF, 0x7FFF };

s16 D_800E4D7C[] = { 24, 0x7FFF, 0x7FFF };

s16 D_800E4D84[] = { 24, 0x7FFF, 0x7FFF };

s16 D_800E4D8C[] = { 0x7FFF, 0x7FFF };

s16 D_800E4D90[] = { 0x7FFF, 19, 0x7FFF, 0x7FFF };

s16 D_800E4D98[] = { 0x7FFF, 18, 0x7FFF, 0x7FFF };

s16 D_800E4DA0[] = { 0x7FFF, 104, 0x7FFF, 0x7FFF };

s16 D_800E4DA8[] = { 0x7FFF, 0x7FFF };

s16 D_800E4DAC[] = { 0x7FFF, 70, 55, 2, 55, 0x7FFF, 70, 2, 2, 2, 0x7FFF, 0x7FFF };

s16 D_800E4DC4[] = { 0x7FFF, 20, 0, 0x7FFF, 0x7FFF };

s16 D_800E4DD0[] = { 20, 0x7FFF, 0x7FFF };

s16 D_800E4DD8[] = { 24, 0x7FFF, 0x7FFF };

s16 D_800E4DE0[] = { 20, 23, 27, 0x7FFF, 0x7FFF };

s16 D_800E4DEC[] = { 0x7FFF, 28, 0x7FFF, 0x7FFF };

s16 D_800E4DF4[] = { 0x7FFF, 27, 0x7FFF, 0x7FFF };

s16 D_800E4DFC[] = { 0x7FFF, 0x7FFF };

s16 D_800E4E00[] = { 0x7FFF, 24, 0x7FFF, 0x7FFF };

s16 D_800E4E08[] = { 0x7FFF, 32, 0x7FFF, 0x7FFF };

s16 D_800E4E10[] = { 0x7FFF, 31, 0x7FFF, 0x7FFF };

/* What the surprised guards say when they see the player, let the player go and die */
const char* D_800E4E18[] = {
    D_800E4160, D_800E4178, NULL,
    D_800E4130, D_800E4148, NULL,
    D_800E41A4, NULL, NULL,
};
const char* D_800E4E3C[] = {
    D_800E4264, D_800E4278, NULL,
    D_800E423C, D_800E424C, NULL,
    D_800E41A4, NULL, NULL,
};
const char* D_800E4E60[] = {
    D_800E41E8, D_800E41FC, NULL,
    D_800E41B8, D_800E41D0, NULL,
    D_800E41A4, NULL, NULL,
};
const char* D_800E4E84[] = {
    D_800E42E0, D_800E42F8, NULL,
    D_800E42B8, D_800E42C8, NULL,
    D_800E41A4, NULL, NULL,
};
const char* D_800E4EA8[] = {
    D_800E4368, D_800E4380, NULL,
    D_800E4338, D_800E434C, NULL,
    D_800E41A4, NULL, NULL,
};

EnemyInfo D_800E4ECC[] = {
    {
        0x64, 0x0, { { 0, 20, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4CA8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 12, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4CC4,
        { 341, 800, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 44, 1024, 1, 2 }, 3 },
        0x0, 0x0, 0, D_800E4CDC,
        { 341, 2000, 6000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 20, 3072, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4CE8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 25, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4CF0,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 46, 1024, 1, 2 }, 8 },
        0x5, 0x20000, 0, D_800E4D04,
        { 341, 786, 8000, 56, 48, -1, 0, 0 }, (s32)D_800E4E18,
    },
    {
        0x66, 0x0, { { 0, 60, 1536, 1, 2 }, 9 },
        0x0, 0x0, 0, D_800E4D08,
        { 1024, 800, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 59, 512, 1, 2 }, 9 },
        0x0, 0x0, 0, D_800E4D10,
        { 1024, 533, 8000, 113, 48, 3899, 1, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 22, 3072, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4D18,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 25, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4D2C,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 44, 1024, 1, 2 }, 8 },
        0x5, 0x20000, 0, D_800E4D40,
        { 341, 700, 2000, 56, 48, -1, 0, 0 }, (s32)D_800E4E3C,
    },
    {
        0x64, 0x0, { { 0, 24, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4D44,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 17, 1024, 1, 2 }, 8 },
        0x5, 0x20000, 0, D_800E4D60,
        { 341, 800, 2000, 56, 48, 256, 15, 0 }, (s32)D_800E4E60,
    },
    {
        0x66, 0x0, { { 0, 57, 2048, 1, 2 }, 5 },
        0x0, 0x0, 0, D_800E4D64,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 70, 2048, 7, 2 }, 3 },
        0x0, 0x0, 0, D_800E4D78,
        { 341, 1600, 8000, 56, 48, 4411, 15, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 58, 3072, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4D7C,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 42, 3072, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4D84,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 44, 1024, 1, 2 }, 8 },
        0x5, 0x20000, 0, D_800E4D8C,
        { 341, 700, 2000, 56, 48, 3387, 15, 0 }, (s32)D_800E4E84,
    },
    {
        0x64, 0x0, { { 0, 24, 2048, 3, 2 }, 9 },
        0x0, 0x0, 0, D_800E4D90,
        { 341, 1600, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 25, 0, 3, 2 }, 9 },
        0x0, 0x0, 0, D_800E4D98,
        { 341, 1600, 8000, 113, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 40, 3072, 3, 2 }, 3 },
        0x5, 0x680000, 0, D_800E4DA0,
        { 682, 1600, 4000, 56, 48, 256, 3, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 45, 1024, 1, 2 }, 8 },
        0x5, 0x20000, 0, D_800E4DA8,
        { 341, 800, 2000, 56, 48, -1, 0, 0 }, (s32)D_800E4EA8,
    },
    {
        0x66, 0x0, { { 0, 55, 2048, 7, 2 }, 5 },
        0x0, 0x0, 0, D_800E4DAC,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 17, 2048, 1, 2 }, 7 },
        0x500, 0xB0000, 0, D_800E4DC4,
        { 512, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 53, 3072, 3, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4DD0,
        { 341, 1600, 8000, 56, 48, 7740, 1, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 48, 3072, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4DD8,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 58, 3072, 1, 2 }, 1 },
        0x5, 0x60001, 0, D_800E4DE0,
        { 341, 1600, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 7, 0, 7, 2 }, 9 },
        0x0, 0x0, 0, D_800E4DEC,
        { 682, 800, 8000, 56, 96, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 1, 2048, 1, 2 }, 9 },
        0x0, 0x0, 0, D_800E4DF4,
        { 682, 800, 8000, 56, 96, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 45, 3072, 1, 2 }, 3 },
        0x0, 0x0, 0, D_800E4DFC,
        { 341, 2000, 6000, 56, 24, -1, 0, 0 }, 0,
    },
    {
        0x64, 0x0, { { 0, 20, 2048, 1, 2 }, 26 },
        0x0, 0x0, 0, D_800E4E00,
        { 341, 800, 8000, 56, 48, -1, 0, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 4, 3754, 1, 2 }, 9 },
        0x0, 0x0, 0, D_800E4E08,
        { 796, 1200, 8000, 56, 48, 3387, 15, 0 }, 0,
    },
    {
        0x66, 0x0, { { 0, 1, 341, 1, 2 }, 9 },
        0x0, 0x0, 0, D_800E4E10,
        { 796, 1200, 8000, 56, 48, -1, 0, 0 }, 0,
    },
};

extern "C"
{

s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = &D_800E4ECC[param->no];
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
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 5:
        new Ezako_D(&info->unk10, work, param, a, b);
        break;
    case 7:
        new Ezako_SS(&info->unk10, work, param, a, b);
        break;
    case 8:
        new Ezako_SUR(&info->unk10, work, param, a, b);
        break;
    case 9:
        new Ezako_Nt(&info->unk10, work, param, a, b);
        break;
    case 26:
        new Ezako_Run(&info->unk10, work, param, a, b);
        break;
    case 0:
    case 4:
    case 6:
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
#include "../enemy/ezako_d_ctor.inc.cpp"
#include "../enemy/ezako_ss_ctor.inc.cpp"
#include "../enemy/ezako_sur_ctor.inc.cpp"
#include "../enemy/ezako_nt_ctor.inc.cpp"
#include "../enemy/ezako_nt.inc.cpp"
#include "../enemy/ezako_sur.inc.cpp"
#include "../enemy/ezako_ss.inc.cpp"
#include "../enemy/ezako_d.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a.inc.cpp"
#include "../enemy/ezako_run.inc.cpp"
