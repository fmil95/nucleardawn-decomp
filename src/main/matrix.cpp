#pragma implementation "matrix.h"
#include "main/matrix.h"
#include <inline_c.h>
#include "gte_ext.h"

void func_800452A4(MATRIX* m, s32 x, s32 y, s32 z)
{
    s32 sinX, cosX, sinY, cosY, sinZ, cosZ;

    SIN_COS(x, sinX, cosX);
    SIN_COS(y, sinY, cosY);
    SIN_COS(z, sinZ, cosZ);
    func_800462B4(m, sinX, cosX, sinY, cosY, sinZ, cosZ);
}

void func_80045694(MATRIX* m, s32 x, s32 y, s32 z)
{
    s32 sinX, cosX, sinY, cosY, sinZ, cosZ;

    SIN_COS(x, sinX, cosX);
    SIN_COS(y, sinY, cosY);
    SIN_COS(z, sinZ, cosZ);
    func_8004616C(m, sinX, cosX, sinY, cosY, sinZ, cosZ);
}

s32 func_80045A88(MATRIX* m, SVec* axis, s32 angle)
{
    s32 x = axis->vx;
    s32 y = axis->vy;
    s32 z = axis->vz;
    s32 length = SquareRoot12((x * x + y * y + z * z) >> 12);

    if (length != 0)
    {
        do
        {
            x <<= 12;
            x /= length;
        } while (0);
        y <<= 12;
        y /= length;
        z <<= 12;
        z /= length;
        y = -y;
        s32 cosX = SquareRoot12((x * x + z * z) >> 12);
        x <<= 12;
        x /= cosX;
        z <<= 12;
        z /= cosX;
        func_8004616C(m, y, cosX, x, z, Sin(angle), Cos(angle));
    }
    return length;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/matrix", func_80045A88); }

void func_80045DBC(MATRIX* m, s32 sin, s32 cos)
{
    s16* a = &m->m[0][2];
    s16* b = &m->m[2][2];

    do
    {
        s32 n = *a;
        *a = (cos * n - sin * *b) >> 12;
        *b = (cos * *b + sin * n) >> 12;
        a--;
        b--;
    } while (a >= (s16*)m);
    s32 n = m->t[0];
    m->t[0] = (cos * n - sin * m->t[2]) >> 12;
    m->t[2] = (cos * m->t[2] + sin * n) >> 12;
}

void func_80045E88(MATRIX* m, s32 x, s32 y, s32 z)
{
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    gte_ReadRot(m);
    long* t = m->t;
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_stlvnl(t);
}

void func_80045F20(MATRIX* m)
{
    func_80030D58(m);
    gte_ReadRotMatrix(m);
}

void func_80045F84(MATRIX* m, s32 x, s32 y, s32 z)
{
    gte_SetRotMatrix(m);
    func_80030238(x, y, z, m);
}

void func_80045FDC(MATRIX* m, s32 angle)
{
    gte_SetRotMatrix(m);
    func_800300C4(angle, m);
}

void func_8004602C(MATRIX* m, s32 angle)
{
    gte_SetRotMatrix(m);
    func_8002FF50(angle, m);
}

void func_8004607C(MATRIX* m, s32 angle)
{
    gte_SetRotMatrix(m);
    func_8002FDD8(angle, m);
}

void func_800460CC(MATRIX* m, s32 x, s32 y, s32 z)
{
    s16* p = m->m[2];

    do
    {
        p[0] = p[0] * x >> 12;
        p[1] = p[1] * y >> 12;
        p[2] = p[2] * z >> 12;
        p -= 3;
    } while (p >= (s16*)m);
}

extern "C" void func_80046134(MATRIX* m) /* transpose */
{
    s32 n;

    n = m->m[0][1];
    m->m[0][1] = m->m[1][0];
    m->m[1][0] = n;
    n = m->m[0][2];
    m->m[0][2] = m->m[2][0];
    m->m[2][0] = n;
    n = m->m[1][2];
    m->m[1][2] = m->m[2][1];
    m->m[2][1] = n;
}
