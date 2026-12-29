#ifndef GTE_MATRIX_H
#define GTE_MATRIX_H

/* Products with the matrix of the GTE */

#include "game.h"
#include "gte_ext.h"
#include <inline_c.h>

/* The rotation of the GTE is multiplied by the rotation of a matrix */
inline void MultRotation(const MATRIX* m) {
    const u32* w = (const u32*)m;
    u32 a = w[0];
    u32 b = w[1];
    u32 d = w[3];
    u32 c;
    s32 e;
    u32 r0, r1, r2, r3;
    s32 r4;
    u32 x, z;
    u32 x2, y2;

    gte_ldV0((a & 0xFFFF) | (b & 0xFFFF0000), d);
    u32 d2 = d >> 16;
    u32 a2 = a >> 16;
    gte_rtv0_now();
    c = w[2];
    a2 |= c << 16;
    gte_ldV1(a2, d2);
    gte_getIR(r0, r1, r3);
    r0 &= 0xFFFF;
    r1 <<= 16;
    gte_rtv1_now();
    r3 &= 0xFFFF;
    b &= 0xFFFF;
    b |= c & 0xFFFF0000;
    e = m->m[2][2];
    gte_ldV2(b, e);
    gte_getIR(x, r2, z);
    r0 |= x << 16;
    gte_rtv2_now();
    r3 |= z << 16;
    r2 &= 0xFFFF;
    gte_getIR12(x2, y2);
    r1 |= x2 & 0xFFFF;
    r2 |= y2 << 16;
    gte_getIR3(r4);
    gte_ldRot(r0, r1, r2, r3, r4);
}

/* The translation of the GTE is moved by a vector in the space of its matrix */
inline void MultTranslation(const void* v) {
    gte_ldlvl(v);
    gte_rtirtr();
    gte_SetGteTrans();
}

#endif /* GTE_MATRIX_H */
