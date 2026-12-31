#ifndef MAIN_VECTOR_H
#define MAIN_VECTOR_H

#include "game.h"

#pragma interface

extern "C"
{
void func_8006FE68(SVec* out, const SVec* a, const SVec* b, const SVec* c); /* normal of a triangle */
void func_80070040(Vec3* out, const MATRIX* m, const Vec3* pos);            /* into the space of the matrix */
void func_800701BC(Vec3* v);                                                /* normalize */
void func_800702C4(SVec* v);
}

inline void func_800702C4(SVec* v)
{
    s32 length = SquareRoot12((v->vx * v->vx + v->vy * v->vy + v->vz * v->vz) >> 12);

    if (length != 0)
    {
        s32 x = (v->vx << 12) / length;
        s32 y = (v->vy << 12) / length;
        s32 z = (v->vz << 12) / length;

        v->vx = x;
        v->vy = y;
        v->vz = z;
    }
}

#endif /* MAIN_VECTOR_H */
