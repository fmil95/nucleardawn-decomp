#pragma implementation "vector.h"
#include "main/vector.h"
#include <inline_c.h>

/* The rotation of a matrix */
struct RotCopy
{
    s16 m[3][3];
    s16 unk12;
};

inline void Cross(SVec* out, const SVec* a, const SVec* b)
{
    out->vx = (a->vy * b->vz - a->vz * b->vy) >> 12;
    out->vy = (a->vz * b->vx - a->vx * b->vz) >> 12;
    out->vz = (a->vx * b->vy - a->vy * b->vx) >> 12;
}

void func_8006FE68(SVec* out, const SVec* a, const SVec* b, const SVec* c)
{
    SVec u;
    SVec v;

    u.vx = a->vx - b->vx;
    u.vy = a->vy - b->vy;
    u.vz = a->vz - b->vz;
    v.vx = b->vx - c->vx;
    v.vy = b->vy - c->vy;
    v.vz = b->vz - c->vz;
    Cross(out, &v, &u);
    func_800702C4(out);
}

void func_80070040(Vec3* out, const MATRIX* m, const Vec3* pos)
{
    Vec3 v;

    v.x = pos->x - m->t[0];
    v.y = pos->y - m->t[1];
    v.z = pos->z - m->t[2];
    RotCopy r = *(const RotCopy*)m;
    out->x = (r.m[0][0] * v.x + r.m[1][0] * v.y + r.m[2][0] * v.z) >> 12;
    out->y = (r.m[0][1] * v.x + r.m[1][1] * v.y + r.m[2][1] * v.z) >> 12;
    out->z = (r.m[0][2] * v.x + r.m[1][2] * v.y + r.m[2][2] * v.z) >> 12;
}

void func_800701BC(Vec3* v)
{
    s32 length = SquareRoot12((v->x * v->x + v->y * v->y + v->z * v->z) >> 12);

    if (length != 0)
    {
        s32 x = (v->x << 12) / length;
        s32 y = (v->y << 12) / length;
        s32 z = (v->z << 12) / length;

        v->x = x;
        v->y = y;
        v->z = z;
    }
}

VECTOR* func_80070270(VECTOR* out, MATRIX* m, VECTOR* in)
{
    gte_SetRotMatrix(m);
    gte_ldlvl(in);
    gte_rtir();
    gte_stlvnl(out);
}
