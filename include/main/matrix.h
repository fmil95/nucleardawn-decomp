#ifndef MAIN_MATRIX_H
#define MAIN_MATRIX_H

#include "game.h"
#include "main/gte_turn.h"
#include "sin_cos.h"

#pragma interface

/* Angles: 0x1000 is a whole turn. Sines and numbers of a matrix: 0x1000 is 1. */
extern "C"
{
void func_800452A4(MATRIX* m, s32 x, s32 y, s32 z); /* rotation, x is the last one */
s32 func_80045A88(MATRIX* m, SVec* axis, s32 angle); /* looks along the axis */
void func_80045DBC(MATRIX* m, s32 sin, s32 cos);    /* turn around y */
void func_80045F20(MATRIX* m);
void func_8004616C(MATRIX* m, s32 sinX, s32 cosX, s32 sinY, s32 cosY, s32 sinZ, s32 cosZ);
void func_800462B4(MATRIX* m, s32 sinX, s32 cosX, s32 sinY, s32 cosY, s32 sinZ, s32 cosZ);
}

inline void func_800462B4(MATRIX* m, s32 sinX, s32 cosX, s32 sinY, s32 cosY, s32 sinZ, s32 cosZ)
{
    s32 yz;

    yz = sinY * cosZ >> 12;
    m->m[2][0] = (sinX * sinZ - cosX * yz) >> 12;
    m->m[1][0] = (cosX * sinZ + sinX * yz) >> 12;
    m->m[0][0] = cosY * cosZ >> 12;
    yz = sinY * sinZ >> 12;
    m->m[2][1] = (sinX * cosZ + cosX * yz) >> 12;
    m->m[1][1] = (cosX * cosZ - sinX * yz) >> 12;
    m->m[0][1] = -(cosY * sinZ) >> 12;
    m->m[2][2] = cosX * cosY >> 12;
    m->m[1][2] = -(sinX * cosY) >> 12;
    m->m[0][2] = sinY;
}

inline void func_8004616C(MATRIX* m, s32 sinX, s32 cosX, s32 sinY, s32 cosY, s32 sinZ, s32 cosZ)
{
    s32 xz;

    xz = sinX * sinZ >> 12;
    m->m[0][0] = (xz * sinY + cosZ * cosY) >> 12;
    m->m[1][0] = sinZ * cosX >> 12;
    m->m[2][0] = (xz * cosY - cosZ * sinY) >> 12;
    xz = sinX * cosZ >> 12;
    m->m[0][1] = (xz * sinY - sinZ * cosY) >> 12;
    m->m[1][1] = cosZ * cosX >> 12;
    m->m[2][1] = (xz * cosY + sinZ * sinY) >> 12;
    m->m[0][2] = cosX * sinY >> 12;
    m->m[1][2] = -sinX;
    m->m[2][2] = cosX * cosY >> 12;
}

#endif /* MAIN_MATRIX_H */
