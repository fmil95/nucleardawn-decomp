#ifndef POLY_H
#define POLY_H

/* The primitives of libgpu with constructors and setters */

#include "game.h"
#include <strings.h>

struct ScreenXY
{
    s16 x;
    s16 y;

    void Set(s32 newX, s32 newY)
    {
        x = newX;
        y = newY;
    }
};

/* Gouraud shaded polygon */
class PolyG4 : public POLY_G4
{
public:
    void Init(u8 newCode, u32 len)
    {
        *(u32*)&tag = (len << 24) | 0xFFFFFF;
        code = newCode;
    }
    PolyG4() { Init(0x38, 8); }

    P_CODE* GetCode() { return (P_CODE*)&r0; }
    void SetSemiTrans() { GetCode()->code |= 2; }
    void SetColor0(s32 r, s32 g, s32 b) { r0 = r; g0 = g; b0 = b; }
    void SetColor1(s32 r, s32 g, s32 b) { r1 = r; g1 = g; b1 = b; }
    void SetColor2(s32 r, s32 g, s32 b) { r2 = r; g2 = g; b2 = b; }
    void SetColor3(s32 r, s32 g, s32 b) { r3 = r; g3 = g; b3 = b; }
    void SetXY0(s32 x, s32 y) { x0 = x; y0 = y; }
    void SetXY1(s32 x, s32 y) { x1 = x; y1 = y; }
    void SetXY2(s32 x, s32 y) { x2 = x; y2 = y; }
    void SetXY3(s32 x, s32 y) { x3 = x; y3 = y; }
    void SetXY(const ScreenXY& v0, const ScreenXY& v1, const ScreenXY& v2, const ScreenXY& v3)
    {
        *(s32*)&x0 = *(s32*)&v0;
        KEEP_XY(x0, v0);
        *(s32*)&x1 = *(s32*)&v1;
        KEEP_XY(x1, v1);
        *(s32*)&x2 = *(s32*)&v2;
        KEEP_XY(x2, v2);
        *(s32*)&x3 = *(s32*)&v3;
        KEEP_XY(x3, v3);
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Gouraud shaded polygon with a texture */
class PolyGT4 : public POLY_GT4
{
public:
    void Init(u8 newCode, u32 len)
    {
        *(u32*)&tag = (len << 24) | 0xFFFFFF;
        code = newCode;
    }
    PolyGT4() { Init(0x3C, 12); }

    P_CODE* GetCode() { return (P_CODE*)&r0; }
    void SetSemiTrans() { GetCode()->code |= 2; }
    void ClearSemiTrans() { GetCode()->code &= ~2; }
    void SetColor0(s32 r, s32 g, s32 b) { r0 = r; g0 = g; b0 = b; }
    void SetColor1(s32 r, s32 g, s32 b) { r1 = r; g1 = g; b1 = b; }
    void SetColor2(s32 r, s32 g, s32 b) { r2 = r; g2 = g; b2 = b; }
    void SetColor3(s32 r, s32 g, s32 b) { r3 = r; g3 = g; b3 = b; }
    void SetXY0(s32 x, s32 y) { x0 = x; y0 = y; }
    void SetXY1(s32 x, s32 y) { x1 = x; y1 = y; }
    void SetXY2(s32 x, s32 y) { x2 = x; y2 = y; }
    void SetXY3(s32 x, s32 y) { x3 = x; y3 = y; }
    void SetUV0(s32 u, s32 v) { u0 = u; v0 = v; }
    void SetUV1(s32 u, s32 v) { u1 = u; v1 = v; }
    void SetUV2(s32 u, s32 v) { u2 = u; v2 = v; }
    void SetUV3(s32 u, s32 v) { u3 = u; v3 = v; }
    void SetClut(s32 n) { clut = n; }
    void SetTPage(s32 n) { tpage = n; }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Polygon of one color */
class PolyF4 : public POLY_F4
{
public:
    void Init(u8 newCode, u32 len)
    {
        *(u32*)&tag = (len << 24) | 0xFFFFFF;
        code = newCode;
    }
    PolyF4() { Init(0x28, 5); }

    P_CODE* GetCode() { return (P_CODE*)&r0; }
    void SetSemiTrans() { GetCode()->code |= 2; }
    void SetColor(s32 r, s32 g, s32 b) { r0 = r; g0 = g; b0 = b; }
    void SetXY(const ScreenXY& v0, const ScreenXY& v1, const ScreenXY& v2, const ScreenXY& v3)
    {
        *(s32*)&x0 = *(s32*)&v0;
        KEEP_XY(x0, v0);
        *(s32*)&x1 = *(s32*)&v1;
        KEEP_XY(x1, v1);
        *(s32*)&x2 = *(s32*)&v2;
        KEEP_XY(x2, v2);
        *(s32*)&x3 = *(s32*)&v3;
        KEEP_XY(x3, v3);
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

#endif /* POLY_H */
