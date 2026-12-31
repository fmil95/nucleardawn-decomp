#ifndef PRIM_H
#define PRIM_H

/* Drawing primitives as classes */

#include "game.h"

struct PrimUV
{
    s8 u, v;

    void Set(s32 nu, s32 nv)
    {
        u = nu;
        v = nv;
    }
};

/* Sets the blending mode of the primitives that follow */
class TPagePrim
{
public:
    u32 tag;
    u32 code;

    TPagePrim(u32 mode)
    {
        tag = 0x1FFFFFF;
        code = 0xE1000000 | mode;
    }
    void* operator new[](size_t size, OrderTable* table)
    {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    /* Takes the memory of the frame's primitives */
    void* operator new(size_t size, OrderTable* table)
    {
        u8* prim = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(prim + size);
        return prim;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Textured quad */
class QuadPoly
{
public:
    u32 tag;
    PrimColor color;
    PrimXY xy0;
    PrimUV uv0;
    u16 clut;
    PrimXY xy1;
    PrimUV uv1;
    u16 tpage;
    PrimXY xy2;
    PrimUV uv2;
    u16 pad2;
    PrimXY xy3;
    PrimUV uv3;
    u16 pad3;

    void Init(u8 newCode, u32 len)
    {
        tag = (len << 24) | 0xFFFFFF;
        color.code = newCode;
    }
    QuadPoly() { Init(0x2C, 9); }
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr) { free3(ptr); }
    void* operator new[](size_t size, void* memory) { return memory; }
    void* operator new[](size_t size, OrderTable* table)
    {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    /* Takes the memory of the frame's primitives */
    void* operator new(size_t size, OrderTable* table)
    {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    /* Everything but the tag */
    void operator=(const QuadPoly& p)
    {
        color.Copy(p.color);
        xy0 = p.xy0;
        KEEP_XY(xy0, p.xy0);
        uv0 = p.uv0;
        clut = p.clut;
        xy1 = p.xy1;
        KEEP_XY(xy1, p.xy1);
        uv1 = p.uv1;
        tpage = p.tpage;
        xy2 = p.xy2;
        KEEP_XY(xy2, p.xy2);
        uv2 = p.uv2;
        pad2 = p.pad2;
        xy3 = p.xy3;
        KEEP_XY(xy3, p.xy3);
        uv3 = p.uv3;
        pad3 = p.pad3;
    }
    void SetRGB(s32 r, s32 g, s32 b)
    {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    void Add(u32* ot) { addPrim(ot, this); }
    void SetSemiTrans() { color.SetSemiTrans(); }
    void ClearSemiTrans() { color.ClearSemiTrans(); }
    void SetTPage(s32 n) { tpage = n; }
    void SetClut(s32 n) { clut = n; }
    void SetXY(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3)
    {
        xy0.x = x0;
        xy0.y = y0;
        xy1.x = x1;
        xy1.y = y1;
        xy2.x = x2;
        xy2.y = y2;
        xy3.x = x3;
        xy3.y = y3;
    }
    void SetUV(s32 u0, s32 v0, s32 u1, s32 v1, s32 u2, s32 v2, s32 u3, s32 v3)
    {
        uv0.u = u0;
        uv0.v = v0;
        uv1.u = u1;
        uv1.v = v1;
        uv2.u = u2;
        uv2.v = v2;
        uv3.u = u3;
        uv3.v = v3;
    }
    void SetUV0(s32 u, s32 v) { uv0.u = u; uv0.v = v; }
    void SetUV1(s32 u, s32 v) { uv1.u = u; uv1.v = v; }
    void SetUV2(s32 u, s32 v) { uv2.u = u; uv2.v = v; }
    void SetUV3(s32 u, s32 v) { uv3.u = u; uv3.v = v; }
    void SetXY(const PrimXY& a, const PrimXY& b, const PrimXY& c, const PrimXY& d)
    {
        *(u32*)&xy0 = *(u32*)&a;
        KEEP_XY(xy0, a);
        *(u32*)&xy1 = *(u32*)&b;
        KEEP_XY(xy1, b);
        *(u32*)&xy2 = *(u32*)&c;
        KEEP_XY(xy2, c);
        *(u32*)&xy3 = *(u32*)&d;
        KEEP_XY(xy3, d);
    }
    void SetColor(s32 r, s32 g, s32 b)
    {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    /* Corners and palette */
    void SetPicture(PrimXY* xy, s32 newClut)
    {
        *(u32*)&xy0 = *(u32*)&xy[0];
        KEEP_XY(xy0, xy[0]);
        *(s16*)&clut = newClut;
        *(u32*)&xy1 = *(u32*)&xy[1];
        KEEP_XY(xy1, xy[1]);
        *(u32*)&xy2 = *(u32*)&xy[2];
        KEEP_XY(xy2, xy[2]);
        *(u32*)&xy3 = *(u32*)&xy[3];
        KEEP_XY(xy3, xy[3]);
    }
    void SetXY(PrimXY* xy)
    {
        *(u32*)&xy0 = *(u32*)&xy[0];
        KEEP_XY(xy0, xy[0]);
        *(u32*)&xy1 = *(u32*)&xy[1];
        KEEP_XY(xy1, xy[1]);
        *(u32*)&xy2 = *(u32*)&xy[2];
        KEEP_XY(xy2, xy[2]);
        *(u32*)&xy3 = *(u32*)&xy[3];
        KEEP_XY(xy3, xy[3]);
    }
};

/* Triangle of one color */
class TrianglePrim
{
public:
    u32 tag;
    PrimColor color;
    PrimXY xy0;
    PrimXY xy1;
    PrimXY xy2;

    void Init(u8 newCode, u32 len)
    {
        tag = (len << 24) | 0xFFFFFF;
        color.code = newCode;
    }
    TrianglePrim() { Init(0x20, 4); }
    void* operator new(size_t size, OrderTable* table)
    {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    /* Everything but the tag */
    void operator=(const TrianglePrim& p)
    {
        color.Copy(p.color);
        xy0 = p.xy0;
        KEEP_XY(xy0, p.xy0);
        xy1 = p.xy1;
        KEEP_XY(xy1, p.xy1);
        xy2 = p.xy2;
        KEEP_XY(xy2, p.xy2);
    }
    void SetRGB(s32 r, s32 g, s32 b)
    {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    void SetXY(PrimXY* xy)
    {
        *(u32*)&xy0 = *(u32*)&xy[0];
        KEEP_XY(xy0, xy[0]);
        *(u32*)&xy1 = *(u32*)&xy[1];
        KEEP_XY(xy1, xy[1]);
        *(u32*)&xy2 = *(u32*)&xy[2];
        KEEP_XY(xy2, xy[2]);
    }
    void SetSemiTrans() { color.SetSemiTrans(); }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Line of one color */
class LinePrim
{
public:
    u32 tag;
    PrimColor color;
    PrimXY xy0;
    PrimXY xy1;

    void Init(u8 newCode, u32 len)
    {
        tag = (len << 24) | 0xFFFFFF;
        color.code = newCode;
    }
    LinePrim() { Init(0x40, 3); }
    void* operator new(size_t size, OrderTable* table)
    {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    void* operator new[](size_t size, OrderTable* table)
    {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    /* Everything but the tag */
    void operator=(const LinePrim& p)
    {
        color.Copy(p.color);
        xy0 = p.xy0;
        KEEP_XY(xy0, p.xy0);
        xy1 = p.xy1;
        KEEP_XY(xy1, p.xy1);
    }
    void SetRGB(s32 r, s32 g, s32 b)
    {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    void SetXY(s32 x0, s32 y0, s32 x1, s32 y1)
    {
        xy0.Set(x0, y0);
        xy1.Set(x1, y1);
    }
    void SetXY(const PrimXY& a, const PrimXY& b)
    {
        *(u32*)&xy0 = *(u32*)&a;
        KEEP_XY(xy0, a);
        *(u32*)&xy1 = *(u32*)&b;
        KEEP_XY(xy1, b);
    }
    void SetXY(PrimXY* xy)
    {
        *(u32*)&xy0 = *(u32*)&xy[0];
        KEEP_XY(xy0, xy[0]);
        *(u32*)&xy1 = *(u32*)&xy[1];
        KEEP_XY(xy1, xy[1]);
    }
    void SetSemiTrans() { color.SetSemiTrans(); }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Three connected lines */
class FrameLine
{
public:
    u32 tag;
    PrimColor color;
    PrimXY xy0;
    PrimXY xy1;
    PrimXY xy2;
    PrimXY xy3;
    u32 end;

    void Init(u8 newCode, u32 len)
    {
        tag = (len << 24) | 0xFFFFFF;
        color.code = newCode;
    }
    FrameLine()
    {
        Init(0x4C, 6);
        end = 0x55555555;
    }
    void SetRGB(s32 r, s32 g, s32 b)
    {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    void SetXY(const PrimXY& a, const PrimXY& b, const PrimXY& c, const PrimXY& d)
    {
        *(u32*)&xy0 = *(u32*)&a;
        KEEP_XY(xy0, a);
        *(u32*)&xy1 = *(u32*)&b;
        KEEP_XY(xy1, b);
        *(u32*)&xy2 = *(u32*)&c;
        KEEP_XY(xy2, c);
        *(u32*)&xy3 = *(u32*)&d;
        KEEP_XY(xy3, d);
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Quad with a color at each corner */
class GradPoly
{
public:
    u32 tag;
    PrimColor color0;
    PrimXY xy0;
    PrimColor color1;
    PrimXY xy1;
    PrimColor color2;
    PrimXY xy2;
    PrimColor color3;
    PrimXY xy3;

    void Init(u8 newCode, u32 len)
    {
        tag = (len << 24) | 0xFFFFFF;
        color0.code = newCode;
    }
    GradPoly() { Init(0x38, 8); }
    /* Everything but the tag */
    void operator=(const GradPoly& p)
    {
        color0.Copy(p.color0);
        xy0 = p.xy0;
        KEEP_XY(xy0, p.xy0);
        color1.Copy(p.color1);
        xy1 = p.xy1;
        KEEP_XY(xy1, p.xy1);
        color2.Copy(p.color2);
        xy2 = p.xy2;
        KEEP_XY(xy2, p.xy2);
        color3.Copy(p.color3);
        xy3 = p.xy3;
        KEEP_XY(xy3, p.xy3);
    }
    void SetXY(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3)
    {
        xy0.x = x0;
        xy0.y = y0;
        xy1.x = x1;
        xy1.y = y1;
        xy2.x = x2;
        xy2.y = y2;
        xy3.x = x3;
        xy3.y = y3;
    }
    void SetXY(const PrimXY& a, const PrimXY& b, const PrimXY& c, const PrimXY& d)
    {
        *(u32*)&xy0 = *(u32*)&a;
        KEEP_XY(xy0, a);
        *(u32*)&xy1 = *(u32*)&b;
        KEEP_XY(xy1, b);
        *(u32*)&xy2 = *(u32*)&c;
        KEEP_XY(xy2, c);
        *(u32*)&xy3 = *(u32*)&d;
        KEEP_XY(xy3, d);
    }
    void SetXY(PrimXY* xy)
    {
        *(u32*)&xy0 = *(u32*)&xy[0];
        KEEP_XY(xy0, xy[0]);
        *(u32*)&xy1 = *(u32*)&xy[1];
        KEEP_XY(xy1, xy[1]);
        *(u32*)&xy2 = *(u32*)&xy[2];
        KEEP_XY(xy2, xy[2]);
        *(u32*)&xy3 = *(u32*)&xy[3];
        KEEP_XY(xy3, xy[3]);
    }
    void SetXY0(s32 x, s32 y) { xy0.Set(x, y); }
    void SetXY1(s32 x, s32 y) { xy1.Set(x, y); }
    void SetXY2(s32 x, s32 y) { xy2.Set(x, y); }
    void SetXY3(s32 x, s32 y) { xy3.Set(x, y); }
    void SetColor0(s32 r, s32 g, s32 b)
    {
        color0.r = r;
        color0.g = g;
        color0.b = b;
    }
    void SetColor1(s32 r, s32 g, s32 b)
    {
        color1.r = r;
        color1.g = g;
        color1.b = b;
    }
    void SetColor2(s32 r, s32 g, s32 b)
    {
        color2.r = r;
        color2.g = g;
        color2.b = b;
    }
    void SetColor3(s32 r, s32 g, s32 b)
    {
        color3.r = r;
        color3.g = g;
        color3.b = b;
    }
    void SetSemiTrans() { color0.SetSemiTrans(); }
    void ClearSemiTrans() { color0.ClearSemiTrans(); }
    void* operator new[](size_t size, OrderTable* table)
    {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    /* Takes the memory of the frame's primitives */
    void* operator new(size_t size, OrderTable* table)
    {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

inline OrderTable* GetPrimTable() { return (OrderTable*)&D_800C8004->objects; }

inline QuadPoly* NewQuad(OrderTable* table, u8 code, u32 len)
{
    QuadPoly* poly = (QuadPoly*)table->unk10[0];
    table->unk10[0] += sizeof(QuadPoly);
    poly->Init(code, len);
    return poly;
}
/* Adds a quad at depth z */
inline void AddQuad(OrderTable* table, QuadPoly* poly, s32 z, s32 offset)
{
    s32 pri = table->func_80046ACC(z);

    if (pri >= 0)
    {
        pri += offset;
        if (pri >= 0 && pri < table->unk24)
        {
            poly->Add(table->GetTag(pri));
        }
    }
}

#endif /* PRIM_H */
