#include "gl_27/enemy_table.h"

/* Paths */
const s16 D_800E9E80[2] = { 0x7FFF, 0x7FFF };

const EnemyInfo D_800E9E84[] =
{
    {
        0xFFFF, 0xFFFF, { { 0, 0, 0, 10, 2 }, 15 },
        0, 0, 0, NULL,
        { 0, 0, 0, 0, 0, 0, 0, 0 }, 0,
    },
    {
        42, 0, { { 0, 7, 2048, 18, 3 }, 25 },
        0, 0, 0, D_800E9E80,
        { 341, 1600, 2000, 56, 96, -1, 0, 0 }, 0,
    },
};
