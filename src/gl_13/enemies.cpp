#include "gl_13/enemies.h"

s16 D_800E49B0[4] = { 0x7FFF, 0, 0, 0x7FFF };
s8 D_800E49B8[4] = { 1, 3, 4, 1 };
MotionStep D_800E49BC[] = { { 0, 150 }, { 96, 1 }, { MotionStep::JUMP, 0 } };
MotionStep D_800E49C4[] = { { 0, 60 }, { 96, 1 }, { MotionStep::JUMP, 0 } };
MotionStep D_800E49CC[] = { { 104, 1 }, { MotionStep::JUMP, 0 } };
MotionStep D_800E49D0[] = { { 0, 60 }, { MotionStep::JUMP, 0 } };
MotionStep D_800E49D4[] = { { 0, 60 }, { 96, 1 }, { MotionStep::JUMP, 0 } };

StageEnemy D_800E49DC[] =
{
    {
        { { 0, 32, 0, 3, 1 }, 0 },
        { 0, 0, 0, 0, 0, 0, D_800E49B0, 0, 0, 0, 34, 10, 0, 0xFFFF, 0, 10, NULL },
        { D_800E49BC, 0, 55, NULL, NULL, D_800CDBF8, NULL, 0, 0, 98 },
    },
    {
        { { 0, 74, 0, 9, 1 }, 0 },
        { 0, 0, 0, 0, 0, 0, D_800E49B0, 0, 0, 0, 34, 10, 0, 0xFFFF, 0, 10, NULL },
        { D_800E49C4, 0, 55, NULL, NULL, D_800CDC40, NULL, 0, 0, 99 },
    },
    {
        { { 0, 20, 2275, 9, 1 }, 2 },
        { 1280, 0, 0, 104, 0, 0, D_800E49B0, 0, 0, 0, 11, 10, 0, 0xFFFF, 0, 10, NULL },
        { D_800E49CC, 0, 55, NULL, NULL, NULL, NULL, 0, 0, 0 },
    },
    {
        { { 0, 74, 0, 1, 1 }, 0 },
        { 0, 0, 0, 0, 0, 0, D_800E49B0, 0, 0, 0, 34, 10, 0, 0xFFFF, 0, 10, NULL },
        { D_800E49D0, 0, 55, &D_800CEDB0, D_800E49B8, D_800CDC28, NULL, 0, 0, 102 },
    },
    {
        { { 0, 32, 0, 9, 1 }, 2 },
        { 1280, 0, 0, 97, 0, 0, D_800E49B0, 0, 0, 0, 34, 10, 0, 0xFFFF, 0, 10, NULL },
        { D_800E49D4, 0, 55, NULL, NULL, D_800CDC40, NULL, 0, 0, 98 },
    },
};
