#include "gl_23/enemies.h"

s16 D_800E9F28[2] = { 0x7FFF, 0 };
s16 D_800E9F2C[4] = { 3, 0x7FFF, 0x7FFF, 0x7FFF };

StageEnemy D_800E9F34[] =
{
    {
        { { 0, 40, 2048, 2, 1 }, 3 },
        { 5, 0, 1, 6, 0, 0, D_800E9F2C, 341, 400, 2000, 34, 10, 0, 0xFFFF, 0, 10, NULL },
        { NULL, 0, 55, NULL, NULL, NULL, NULL, 0, 0, 102 },
    },
    {
        { { 2, 37, 2048, 14, 1 }, 0 },
        { 1280, 0, 0, 96, 0, 0, D_800E9F28, 0, 0, 0, 34, 10, 0, 0xFFFF, 0, 10, NULL },
        { NULL, 0, 55, NULL, NULL, NULL, NULL, 0, 0, 0 },
    },
};
