#ifndef GL_17_CASE_SCREEN_H
#define GL_17_CASE_SCREEN_H

#include "main/event_screen.h"
#include "prim.h"

/* Brief case with two items */
class CaseScreen : public EventScreen
{
public:
    const char* const* text;
    Vec3 discPos;
    Vec3 cardPos;
    QuadPoly polys[2];
    u8 unk1D4[0x10];
    s16 lampFrame;
    s8 lampWait;
    s32 result;
    s32 freeSlots;
    s8 u0, v0, u1, v1;
    Texture texture;
    s32 tpage;
    s32 clut;

    CaseScreen(s32 type, s32* result);
    virtual ~CaseScreen();
    virtual void Step();
    void DrawDisc(Vec3* pos, s8 visible);
    void DrawCard(Vec3* pos, s8 visible);
    void DrawLamp(s8 visible);
};

extern const char* const D_800DDE44[];
extern const char* const D_800DDE70[];

extern "C"
{
s32 func_800DBE08(TextureInfo* info);
s32 func_800DBE14(TextureInfo* info);
}

#endif /* GL_17_CASE_SCREEN_H */
