#ifndef GL_28_ROLL_H
#define GL_28_ROLL_H

#include "game.h"
#include <strings.h>

/* Gouraud shaded polygon */
class PolyG4 : public POLY_G4 {
public:
    void Init(u8 newCode, u32 len) {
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
    void SetXY(const SVec2& v0, const SVec2& v1, const SVec2& v2, const SVec2& v3) {
        *(s32*)&x0 = *(s32*)&v0;
        *(s32*)&x1 = *(s32*)&v1;
        *(s32*)&x2 = *(s32*)&v2;
        *(s32*)&x3 = *(s32*)&v3;
    }
};

/* One line of text */
class TextLine {
public:
    u8 unk00[0x10];
    SVec2 pos;
    SVec2 drawPos;
    u8 unk18[6];
    s16 brightness;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23[5];

    TextLine(s32 x, s32 y, s32 color);
    virtual ~TextLine();
    void func_8003F898(OrderTable* ot, s32 pri); /* draw */
    void func_8003FDDC(); /* clear */
    void func_8003FDFC(const char* text, s32 len); /* set text */
    void func_8003FF90(SVec2 size, SVec2 pos);
    void* operator new(size_t size) { return malloc3(size); }

    void SetPos(s16 x, s16 y) {
        pos.x = x;
        pos.y = y;
        drawPos = pos;
        unk22 = 2;
    }
    void SetColor(s32 color) {
        unk20 = color;
        unk22 = 2;
    }
    void Draw(OrderTable* ot) { func_8003F898(ot, 1); }
};

inline void SetRGB(CVECTOR* color, s32 r, s32 g, s32 b) {
    color->r = r;
    color->g = g;
    color->b = b;
}

/* Drawing environment of a screen area */
class Viewport {
public:
    u8 unk00[0xA];
    u16 flags;
    u8 unk0C[0x10];
    CVECTOR color;
    u8 unk20[5];
    u8 unk25;
    u8 unk26[0xBA];

    Viewport(s32, s32 x, s32 y, s32 x2, s32 y2, s32 w, s32 h);
    ~Viewport();
    void SetMode(s32 mode) {
        flags &= ~0x10;
        unk25 = mode;
        flags |= 4;
    }
    void SetPri(s32 n) { unk25 = n; }
    void SetColor(s32 r, s32 g, s32 b) {
        SetRGB(&color, r, g, b);
    }
};

/* Ordering table with its own buffers */
class PrimList : public OrderTable {
public:
    PrimList(s32, s32, s32, s32, s32);
    ~PrimList();
    void Add(s32 pri, void* prim) {
        u32* tag = GetTag(pri);
        addPrim(tag, prim);
    }
};

inline void SetRect(SVec2& v0, SVec2& v1, SVec2& v2, SVec2& v3, s32 left, s32 top, s32 right, s32 bottom) {
    v0.x = left;
    v0.y = top;
    v1.x = left;
    v1.y = bottom;
    v2.x = right;
    v2.y = top;
    v3.x = right;
    v3.y = bottom;
}

/* Text that scrolls up over a faded picture */
class TextRoll : public Task {
public:
    s32 unk1C[2];
    const char** lines; /* ends with NULL */
    s32 unk28;
    s32 colorNo;
    s32 frame;
    s32 duration;
    s16 state;
    s16 timer;
    s16 lineCount;
    s32 scroll; /* 20.12 fixed point */
    s32 speed;
    TextLine** texts;
    PolyG4 shade[2];
    PolyG4 fade[2];
    DR_TPAGE fadeMode[2];
    PolyG4 edges[2][2];
    DR_TPAGE edgeMode[2][2];
    Viewport viewport;
    PrimList ot;

    TextRoll(s32 a, s32 colorNo, const char** lines, s32 duration, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~TextRoll();
    void Init(s32 a, s32 colorNo, const char** lines, s32 duration);
    void Scroll();
    void DrawFade(s16 shadeLevel, s16 fadeLevel);
    void Fade(s32 out);
};

#endif /* GL_28_ROLL_H */
