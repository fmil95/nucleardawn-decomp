#ifndef GL_27_WIRE_H
#define GL_27_WIRE_H

#include "main/event_screen.h"
#include "menu.h"
#include "poly.h"
#include <strings.h>

/* The wires of the bomb: cut three of them in 30 seconds while a reel shows which one is live */
class WireScreen : public EventScreen
{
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

extern "C"
{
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

#endif /* GL_27_WIRE_H */
