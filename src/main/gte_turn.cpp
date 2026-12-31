#include "main/gte_turn.h"
#include "sin_cos.h"
#include "gte_matrix.h"

#define SCRATCH_MATRIX ((MATRIX*)PSX_SPAD(0x1F8003DC))
#define SCRATCH_TRANS ((s32*)PSX_SPAD(0x1F8003F0))

extern "C"
{
void func_8004616C(MATRIX* m, s32 sinX, s32 cosX, s32 sinY, s32 cosY, s32 sinZ, s32 cosZ);
void func_800462B4(MATRIX* m, s32 sinX, s32 cosX, s32 sinY, s32 cosY, s32 sinZ, s32 cosZ);
void func_80046134(MATRIX* m); /* transpose */
}

/* The GTE takes 16 bits: a number is split in two, of the same sign */
#define SPLIT(value, low, high)       \
    if (value < 0)                    \
    {                                 \
        low = -value;                 \
        high = -(low >> 15);          \
        low = -(low & 0x7FFF);        \
    }                                 \
    else                              \
    {                                 \
        high = value >> 15;           \
        low = value & 0x7FFF;         \
    }

void func_8002F5D0(s32 x, s32 y, s32 z)
{
    s32 sinX, sinY, sinZ;

    SIN_COS(x, sinX, x);
    SIN_COS(y, sinY, y);
    SIN_COS(z, sinZ, z);
    func_800462B4(SCRATCH_MATRIX, sinX, x, sinY, y, sinZ, z);
    gte_SetRotMatrix(SCRATCH_MATRIX);
}

void func_8002F8E4(s32 x, s32 y, s32 z)
{
    s32 sinX, sinY, sinZ;

    SIN_COS(x, sinX, x);
    SIN_COS(y, sinY, y);
    SIN_COS(z, sinZ, z);
    func_8004616C(SCRATCH_MATRIX, sinX, x, sinY, y, sinZ, z);
    gte_SetRotMatrix(SCRATCH_MATRIX);
}

void func_8002FBF8(MATRIX* m) { MultRotation(m); }

void func_8002FCD0(s32 x, s32 y, s32 z)
{
    s32 highX, highY, highZ;
    s32 lowX, lowY, lowZ;
    s32 r;
    s32 tx, ty, tz;

#ifdef PLATFORM_PC
    s32 byX = x, byY = y, byZ = z;
#endif
    SPLIT(x, lowX, highX);
    SPLIT(y, lowY, highY);
    SPLIT(z, lowZ, highZ);
    gte_ldIR(highX, highY, highZ);
    gte_rtir_sf0();
    gte_getMAC(highX, highY, highZ);
    gte_ldIR(lowX, lowY, lowZ);
    gte_rtir();
    x = highX << 3;
    y = highY << 3;
    z = highZ << 3;
    gte_getMAC1(r);
    x += r;
    gte_getMAC2(r);
    y += r;
    gte_getMAC3(r);
    z += r;
    gte_getTR(tx, ty, tz);
#ifdef PLATFORM_PC
    psx_exact_movetr(x + tx, y + ty, z + tz);
    nd_exact_place(byX, byY, byZ);
#else
    gte_ldtr(x + tx, y + ty, z + tz);
#endif
}
inline void TurnX(s32 sin, s32 cos, MATRIX* out)
{
    gte_ReadRotX(out);
    gte_ldIR(0, cos, sin);
    gte_rtir();
    sin = -sin;
    gte_stclmv(&out->m[0][1]);
    gte_ldIR(0, sin, cos);
    gte_rtir();
    gte_stclmv(&out->m[0][2]);
}

inline void TurnY(s32 sin, s32 cos, MATRIX* out)
{
    gte_ReadRotY(out);
    gte_ldIR(sin, 0, cos);
    gte_rtir();
    sin = -sin;
    gte_stclmv(&out->m[0][2]);
    gte_ldIR(cos, 0, sin);
    gte_rtir();
    gte_stclmv(&out->m[0][0]);
}

inline void TurnZ(s32 sin, s32 cos, MATRIX* out)
{
    gte_ReadRotZ(out);
    gte_ldIR(cos, sin, 0);
    gte_rtir();
    sin = -sin;
    gte_stclmv(&out->m[0][0]);
    gte_ldIR(sin, cos, 0);
    gte_rtir();
    gte_stclmv(&out->m[0][1]);
}

void func_8002FDD8(s32 angle, MATRIX* out)
{
    s32 sin;

    SIN_COS(angle, sin, angle);
    TurnX(sin, angle, out);
}

void func_8002FF50(s32 angle, MATRIX* out)
{
    s32 sin;

    SIN_COS(angle, sin, angle);
    TurnY(sin, angle, out);
}

void func_800300C4(s32 angle, MATRIX* out)
{
    s32 sin;

    SIN_COS(angle, sin, angle);
    TurnZ(sin, angle, out);
}

void func_80030238(s32 x, s32 y, s32 z, MATRIX* out)
{
    s32 sinX, sinY, sinZ;
    s32 xz;
    s32 a, b, c;

    SIN_COS(x, sinX, x);
    SIN_COS(y, sinY, y);
    SIN_COS(z, sinZ, z);
    gte_ldIR(x * sinY >> 12, -sinX, x * y >> 12);
    xz = sinX * z >> 12;
    gte_rtir_wait();
    c = (xz * y + sinZ * sinY) >> 12;
    a = (xz * sinY - sinZ * y) >> 12;
    xz = z * x >> 12;
    gte_stclmv(&out->m[0][2]);
    gte_ldIR(a, xz, c);
    xz = sinX * sinZ >> 12;
    gte_rtir_wait();
    c = (xz * y - z * sinY) >> 12;
    a = (xz * sinY + z * y) >> 12;
    xz = sinZ * x >> 12;
    gte_stclmv(&out->m[0][1]);
    gte_ldIR(a, xz, c);
    gte_rtir();
    gte_stclmv(&out->m[0][0]);
}

void func_80030670(s32 x, s32 y, s32 z, MATRIX* out)
{
    s32 sinX, sinY, sinZ;
    s32 xz;
    s32 a, b, c;

    SIN_COS(x, sinX, x);
    SIN_COS(y, sinY, y);
    SIN_COS(z, sinZ, z);
    gte_ldIR(y * z >> 12, sinZ, -sinY * z >> 12);
    gte_rtir();
    xz = x * sinZ >> 12;
    a = (sinX * sinY - xz * y) >> 12;
    c = (sinX * y + xz * sinY) >> 12;
    b = x * z >> 12;
    gte_stclmv(&out->m[0][0]);
    gte_ldIR(a, b, c);
    gte_rtir();
    xz = sinX * sinZ >> 12;
    a = (x * sinY + xz * y) >> 12;
    c = (x * y - xz * sinY) >> 12;
    b = -sinX * z >> 12;
    gte_stclmv(&out->m[0][1]);
    gte_ldIR(a, b, c);
    gte_rtir();
    gte_stclmv(&out->m[0][2]);
}

void func_80030AC0(s32 sin, s32 cos, MATRIX* out)
{
    gte_ReadRotY(out);
    gte_ldIR(sin, 0, cos);
    gte_rtir();
    sin = -sin;
    gte_stclmv(&out->m[0][2]);
    gte_ldIR(cos, 0, sin);
    gte_rtir();
    gte_stclmv(&out->m[0][0]);
}

void func_80030B4C(s32 x, s32 y, s32 z, s32* out)
{
    s32 highX, highY, highZ;
    s32 r;

    SPLIT(x, x, highX);
    SPLIT(y, y, highY);
    SPLIT(z, z, highZ);
    gte_ldIR(highX, highY, highZ);
    gte_rtir_sf0();
    gte_getMAC(highX, highY, highZ);
    gte_ldIR(x, y, z);
    gte_rtir();
    x = highX << 3;
    y = highY << 3;
    z = highZ << 3;
    gte_getMAC1(r);
    x += r;
    gte_getMAC2(r);
    y += r;
    gte_getMAC3(r);
    z += r;
    gte_getTRX(r);
    out[0] = x + r;
    gte_getTRY(r);
    out[1] = y + r;
    gte_getTRZ(r);
    out[2] = z + r;
}

void func_80030C58(s32 x, s32 y, s32 z, s32* out)
{
    s32 highX, highY, highZ;
    s32 r;

    SPLIT(x, x, highX);
    SPLIT(y, y, highY);
    SPLIT(z, z, highZ);
    gte_ldIR(highX, highY, highZ);
    gte_rtir_sf0();
    gte_getMAC(highX, highY, highZ);
    gte_ldIR(x, y, z);
    gte_rtir();
    out[0] = highX << 3;
    out[1] = highY << 3;
    out[2] = highZ << 3;
    gte_getMAC1_now(r);
    out[0] += r;
    gte_getMAC2_now(r);
    out[1] += r;
    gte_getMAC3_now(r);
    out[2] += r;
}

void func_80030D58(MATRIX* m)
{
    TransposeMatrix(m, SCRATCH_MATRIX);
    gte_SetRotMatrix(SCRATCH_MATRIX);
    SCRATCH_MATRIX->t[0] = -m->t[0];
    SCRATCH_MATRIX->t[1] = -m->t[1];
    SCRATCH_MATRIX->t[2] = -m->t[2];
    func_80030C58(SCRATCH_TRANS[0], SCRATCH_TRANS[1], SCRATCH_TRANS[2], SCRATCH_TRANS);
    gte_SetTransVector(SCRATCH_TRANS);
}

void func_80030E24(MATRIX* m)
{
    TransposeMatrix(m, SCRATCH_MATRIX);
    gte_SetRotMatrix(SCRATCH_MATRIX);
}

void func_80030E78()
{
    gte_ReadRot(SCRATCH_MATRIX);
    func_80046134(SCRATCH_MATRIX);
    gte_SetRotMatrix(SCRATCH_MATRIX);
}
