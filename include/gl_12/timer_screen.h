#ifndef GL_12_TIMER_SCREEN_H
#define GL_12_TIMER_SCREEN_H

#include "main/event_screen.h"
#include "prim.h"
#include "gl_12/timer_text.h"

/* Timer for the self destruction of the missile */
class TimerScreen : public EventScreen
{
public:
    const char** text;
    QuadPoly polys[2];
    u8 unk1BC[0x10];
    s16 lampFrame;
    s8 lampWait;
    s32 result;
    Voice voice;
    s8 u0, v0, u1, v1;
    s32 tpage;
    s32 clut;
    Texture texture;

    TimerScreen(s32 type, s32* result);
    virtual ~TimerScreen();
    virtual void Step();
    void DrawLamp(s8 visible);
};

#endif /* GL_12_TIMER_SCREEN_H */
