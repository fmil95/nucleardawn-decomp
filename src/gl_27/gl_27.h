#ifndef GL_27_H
#define GL_27_H

#include "event_screen.h"
#include "menu.h"
#include <strings.h>

struct ScreenXY {
    s16 x;
    s16 y;

    void Set(s32 newX, s32 newY) {
        x = newX;
        y = newY;
    }
};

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
    void SetXY(const ScreenXY& v0, const ScreenXY& v1, const ScreenXY& v2, const ScreenXY& v3) {
        *(s32*)&x0 = *(s32*)&v0;
        *(s32*)&x1 = *(s32*)&v1;
        *(s32*)&x2 = *(s32*)&v2;
        *(s32*)&x3 = *(s32*)&v3;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Gouraud shaded polygon with a texture */
class PolyGT4 : public POLY_GT4 {
public:
    void Init(u8 newCode, u32 len) {
        *(u32*)&tag = (len << 24) | 0xFFFFFF;
        code = newCode;
    }
    PolyGT4() { Init(0x3C, 12); }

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
    void SetUV0(s32 u, s32 v) { u0 = u; v0 = v; }
    void SetUV1(s32 u, s32 v) { u1 = u; v1 = v; }
    void SetUV2(s32 u, s32 v) { u2 = u; v2 = v; }
    void SetUV3(s32 u, s32 v) { u3 = u; v3 = v; }
    void SetClut(s32 n) { clut = n; }
    void SetTPage(s32 n) { tpage = n; }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Blending mode of the polygons behind it */
class ModePrim : public DR_TPAGE {
public:
    void Add(u32* ot) { addPrim(ot, this); }
};

/* The wires of the bomb: cut three of them in 30 seconds while a reel shows which one is live */
class WireScreen : public EventScreen {
public:
    const char* const* text;
    Vec3 positions[18];
    Vec3 angles[18];
    s8 visible[18]; /* 2, 4, 6: whole wires */
    s32 result;
    s32 timeLeft; /* frames */
    PolyGT4 reelPoly[2];
    ModePrim reelMode[2];
    PolyG4 fadePoly[2];
    ModePrim fadeMode[2];
    Texture reel;
    s32 reelTPage;
    s32 reelClut;
    s32 reelU;
    s32 reelV;
    s32 reelStart;
    s32 reelSpeed;
    u16 reelTime;
    s32 stopped;
    s32 next[4]; /* row of the reel for the next stops */
    u8 chances[3];
    s32 selected; /* wire */
    s32 lastSelected;

    WireScreen(s32 type, s32* result);
    virtual ~WireScreen();
    virtual void Step();
    void DrawPart(u32 id, Vec3* pos, Vec3* angle, s8 visible, s8 red);
    void DrawReel(s16 brightness);
    void DrawFade(s16 brightness);
};

extern "C" {
extern s16 D_800E9F38[18][3]; /* positions */
extern s16 D_800E9FA4[2][3];  /* angles */
extern u16 D_800E9FD8;        /* frames until the reel starts again */
extern u32 D_800E9EF0[18];    /* models */
extern s16 D_800E9FB0[3][2];  /* x of the digits of the clock */
extern s16 D_800E9FBC[3][2];  /* x of the cutter at each wire */
extern const char* const* D_800E9FC8[3]; /* questions of the wires */
extern s32 D_800E9FD4;        /* added to the time every frame */
extern const char* const D_800E9448[]; /* explanation */
extern const char* const D_800E94BC[]; /* question of the middle wire */
extern const char* const D_800E9510[]; /* explain again? */
}

#endif /* GL_27_H */
