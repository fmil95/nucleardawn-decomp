#ifndef GL_11_KEY_SCREEN_H
#define GL_11_KEY_SCREEN_H

#include "main/event_screen.h"
#include "prim.h"

extern const char* D_800E4E5C[];
extern const char* D_800E4EA4[];
extern const char* D_800E4ED8[];

/* Control device of the missiles, with a key that can be turned */
class KeyScreen : public EventScreen
{
public:
    QuadPoly polys[2];
    u8 unk1B8[0x14];
    const char** text;
    s32 unk1D0;
    Vec3 pos;
    s16 lampFrame;
    s8 lampWait;
    s32 result;
    Voice voice;
    s8 u0, v0, u1, v1;
    Texture texture;
    s32 tpage;
    s32 clut;

    KeyScreen(s32 type, s32* result);
    virtual ~KeyScreen();
    virtual void Step();
    void DrawLamp(s8 visible);
    void DrawKey(Vec3* pos, s32 model);
};

#endif /* GL_11_KEY_SCREEN_H */
