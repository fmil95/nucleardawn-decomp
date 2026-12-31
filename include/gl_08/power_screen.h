#ifndef GL_08_POWER_SCREEN_H
#define GL_08_POWER_SCREEN_H

#include "main/event_screen.h"
#include "prim.h"
#include "gl_08/message.h"

/* Switch with a lamp that can be turned off */
class PowerScreen : public EventScreen
{
public:
    QuadPoly polys[2];
    u8 unk1B8[0x14];
    const char** text;
    s16 lampFrame;
    s8 lampWait;
    s32 result;
    s8 u0, v0, u1, v1;
    Texture texture;
    s32 tpage;
    s32 clut;

    PowerScreen(s32 type, s32* result);
    virtual ~PowerScreen();
    virtual void Step();
    void DrawLamp(s8 visible);
};

#endif /* GL_08_POWER_SCREEN_H */
