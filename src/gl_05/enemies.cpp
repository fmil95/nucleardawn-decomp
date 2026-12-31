#include "gl_05/enemies.h"

s16 D_800E3C30[4] = { 0x7FFF, 0, 0, 0x7FFF };
s8 D_800E3C38[4] = { 1, 3, 4, 1 };

StageEnemy D_800E3C3C[] =
{
    {
        { { 0, 1, 2048, 1, 1 }, 0 },
        { 0, 0, 0, 0, 0, 0, D_800E3C30, 0, 0, 0, 34, 10, 0, 0xFFFF, 0, 10, NULL },
        { NULL, 0, 55, &D_800CEDB0, D_800E3C38, D_800CDC28, NULL, 0, 0, 102 },
    },
};
