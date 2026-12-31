#ifndef FLAT_POLY_H
#define FLAT_POLY_H

/* Included by game.h */

struct PrimColor
{
    u8 r, g, b;
    s8 code;

    void SetSemiTrans() { code |= 2; }
    void ClearSemiTrans() { code &= ~2; }
    void SetPlain() { code |= 1; } /* texture without the color */
    void Copy(const PrimColor& c) { *(u32*)this = *(u32*)&c; }
    void SetWord(u32 c) { *(u32*)this = c; }
    void Set(s32 nr, s32 ng, s32 nb)
    {
        r = nr;
        g = ng;
        b = nb;
    }
    void SetKeepCode(u32 c) { *(u32*)this = (c & 0xFFFFFF) | (code << 24); }
};

struct RGB8
{
    u8 r, g, b;

    void Set(s32 nr, s32 ng, s32 nb)
    {
        r = nr;
        g = ng;
        b = nb;
    }
};

struct PrimXY
{
    s16 x, y;

    void Set(s32 nx, s32 ny)
    {
        x = nx;
        y = ny;
    }
    void Copy(const void* p)
    {
        *(u32*)this = *(const u32*)p;
        KEEP_XY(*this, *(const u32*)p);
    }
};

/* Quad of one color */
class FlatPoly
{
public:
    u32 tag;
    PrimColor color;
    PrimXY xy0;
    PrimXY xy1;
    PrimXY xy2;
    PrimXY xy3;

    void Init(u8 newCode, u32 len)
    {
        tag = (len << 24) | 0xFFFFFF;
        color.code = newCode;
    }
    FlatPoly() { Init(0x28, 5); }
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
    /* Everything but the tag */
    void operator=(const FlatPoly& p)
    {
        color.Copy(p.color);
        xy0 = p.xy0;
        KEEP_XY(xy0, p.xy0);
        xy1 = p.xy1;
        KEEP_XY(xy1, p.xy1);
        xy2 = p.xy2;
        KEEP_XY(xy2, p.xy2);
        xy3 = p.xy3;
        KEEP_XY(xy3, p.xy3);
    }
    void SetRGB(s32 r, s32 g, s32 b)
    {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    void Add(u32* ot) { addPrim(ot, this); }
    void SetSemiTrans() { color.SetSemiTrans(); }
    void SetColor(s32 r, s32 g, s32 b)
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
        *(u32*)&xy3 = *(u32*)&xy[3];
        KEEP_XY(xy3, xy[3]);
    }
};

/* Blending mode of the polygons behind it */
class ModePrim : public DR_TPAGE
{
public:
    void Add(u32* ot) { addPrim(ot, this); }
};

#endif /* FLAT_POLY_H */
