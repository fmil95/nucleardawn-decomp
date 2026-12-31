#ifndef GL_07_SYSTEM_SCREEN_H
#define GL_07_SYSTEM_SCREEN_H

#include "main/event_screen.h"
#include "prim.h"
#include "poly.h"
#include "main/sound_player.h"

/* Main system of the train: a menu with pages */
class SystemScreen : public EventScreen
{
public:
    enum Polys { CURSOR, SELECTED, FADE };

    GradPoly polys[3][2];
    ModePrim modes[2];
    s16 unk250;
    s16 unk252;
    s8 selected; /* 2: nothing */
    s8 lastSelected;
    s8 cursor;
    Vec3 pagePos;
    Vec3 cursorPos;
    s32 result;

    SystemScreen(s32 type, s32* result);
    virtual ~SystemScreen();
    virtual void Step();
    void DrawCursor(s32 visible);
    void DrawSelected(s32 visible);
    void DrawFade(s16 brightness);
    void DrawPage(Vec3* pos, u32 id);
    s16 FadeIn();
};

#endif /* GL_07_SYSTEM_SCREEN_H */
