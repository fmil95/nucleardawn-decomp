#ifndef PRIM_H
#define PRIM_H

/* Drawing primitives as classes */

#include "game.h"

struct PrimColor {
    u8 r, g, b;
    s8 code;

    void SetSemiTrans() { code |= 2; }
    void ClearSemiTrans() { code &= ~2; }
    void SetPlain() { code |= 1; } /* texture without the color */
    void Copy(const PrimColor& c) { *(u32*)this = *(u32*)&c; }
    void SetWord(u32 c) { *(u32*)this = c; }
    void SetKeepCode(u32 c) { *(u32*)this = (c & 0xFFFFFF) | (code << 24); }
};

struct PrimXY {
    s16 x, y;

    void Set(s32 nx, s32 ny) {
        x = nx;
        y = ny;
    }
    void Copy(const void* p) { *(u32*)this = *(const u32*)p; }
};

struct PrimUV {
    s8 u, v;

    void Set(s32 nu, s32 nv) {
        u = nu;
        v = nv;
    }
};

/* Textured quad */
class QuadPoly {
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

    void Init(u8 newCode, u32 len) {
        tag = (len << 24) | 0xFFFFFF;
        color.code = newCode;
    }
    QuadPoly() { Init(0x2C, 9); }
    /* Takes the memory of the frame's primitives */
    void* operator new(size_t size, OrderTable* table) {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    /* Everything but the tag */
    void operator=(const QuadPoly& p) {
        color.Copy(p.color);
        xy0 = p.xy0;
        uv0 = p.uv0;
        clut = p.clut;
        xy1 = p.xy1;
        uv1 = p.uv1;
        tpage = p.tpage;
        xy2 = p.xy2;
        uv2 = p.uv2;
        pad2 = p.pad2;
        xy3 = p.xy3;
        uv3 = p.uv3;
        pad3 = p.pad3;
    }
    void SetRGB(s32 r, s32 g, s32 b) {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    void Add(u32* ot) { addPrim(ot, this); }
    void SetSemiTrans() { color.SetSemiTrans(); }
    void ClearSemiTrans() { color.ClearSemiTrans(); }
    void SetTPage(s32 n) { tpage = n; }
    void SetClut(s32 n) { clut = n; }
    void SetUV0(s32 u, s32 v) { uv0.Set(u, v); }
    void SetUV1(s32 u, s32 v) { uv1.Set(u, v); }
    void SetUV2(s32 u, s32 v) { uv2.Set(u, v); }
    void SetUV3(s32 u, s32 v) { uv3.Set(u, v); }
    void SetXY(const PrimXY& a, const PrimXY& b, const PrimXY& c, const PrimXY& d) {
        *(u32*)&xy0 = *(u32*)&a;
        *(u32*)&xy1 = *(u32*)&b;
        *(u32*)&xy2 = *(u32*)&c;
        *(u32*)&xy3 = *(u32*)&d;
    }
    void SetXY(PrimXY* xy) {
        *(u32*)&xy0 = *(u32*)&xy[0];
        *(u32*)&xy1 = *(u32*)&xy[1];
        *(u32*)&xy2 = *(u32*)&xy[2];
        *(u32*)&xy3 = *(u32*)&xy[3];
    }
};

/* Quad of one color */
class FlatPoly {
public:
    u32 tag;
    PrimColor color;
    PrimXY xy0;
    PrimXY xy1;
    PrimXY xy2;
    PrimXY xy3;

    void Init(u8 newCode, u32 len) {
        tag = (len << 24) | 0xFFFFFF;
        color.code = newCode;
    }
    FlatPoly() { Init(0x28, 5); }
    /* Everything but the tag */
    void operator=(const FlatPoly& p) {
        color.Copy(p.color);
        xy0 = p.xy0;
        xy1 = p.xy1;
        xy2 = p.xy2;
        xy3 = p.xy3;
    }
    void SetRGB(s32 r, s32 g, s32 b) {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    void Add(u32* ot) { addPrim(ot, this); }
    void SetSemiTrans() { color.SetSemiTrans(); }
    void SetXY(PrimXY* xy) {
        *(u32*)&xy0 = *(u32*)&xy[0];
        *(u32*)&xy1 = *(u32*)&xy[1];
        *(u32*)&xy2 = *(u32*)&xy[2];
        *(u32*)&xy3 = *(u32*)&xy[3];
    }
};

/* Quad with a color at each corner */
class GradPoly {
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

    void Init(u8 newCode, u32 len) {
        tag = (len << 24) | 0xFFFFFF;
        color0.code = newCode;
    }
    GradPoly() { Init(0x38, 8); }
    /* Takes the memory of the frame's primitives */
    void* operator new(size_t size, OrderTable* table) {
        u8* poly = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(poly + size);
        return poly;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

inline OrderTable* GetPrimTable() { return (OrderTable*)&D_800C8004->objects; }

inline QuadPoly* NewQuad(OrderTable* table, u8 code, u32 len) {
    QuadPoly* poly = (QuadPoly*)table->unk10[0];
    table->unk10[0] += sizeof(QuadPoly);
    poly->Init(code, len);
    return poly;
}
/* Adds a quad at depth z */
inline void AddQuad(OrderTable* table, QuadPoly* poly, s32 z, s32 offset) {
    s32 pri = table->func_80046ACC(z);

    if (pri >= 0) {
        pri += offset;
        if (pri >= 0 && pri < table->unk24) {
            poly->Add(table->GetTag(pri));
        }
    }
}

#endif /* PRIM_H */
