#ifndef MAIN_SCREEN_FADE_H
#define MAIN_SCREEN_FADE_H

#include "game.h"
#include "poly.h"

#pragma interface

/* Darkens or lightens the screen: a frame of four polygons around a point */
class ScreenFade
{
public:
    enum State
    {
        eOff = -1,
        eFrameFades = 0,  /* the inner color follows the outer one */
        eFrameStays = 1,
        eOuterFades = 10, /* the inner side stays black */
        eOuterStays = 11
    };

    OrderTable* table;
    PolyG4 polys[2][4];     /* for each buffer */
    DR_TPAGE modes[2];
    PolyG4 polys2[2][4];    /* the effect is drawn twice */
    DR_TPAGE modes2[2];
    s32 priority;
    s32 blending;
    s32 from;
    s32 to;
    s32 time;
    s32 wait;               /* frames that it stays; -1: for ever */
    s32 state;
    s32 frames;
    s32 allFrames;
    s32 isVisible;
    s16 x;
    s16 top;
    s16 bottom;

    ScreenFade();                                                       /* func_8004E28C */
    s32 func_8004E360();                                                /* called for each frame */
    void func_8004E5A0(s16 inner, s16 outer, s32 x, s32 top, s32 bottom); /* shape */
    void func_8004E74C(s16 inner, s16 outer);                           /* draw */
    void func_8004EAB4();                                               /* stop */
    void func_8004EAC4(s32 from, s32 to, s32 time, s32 wait, OrderTable* table, s32 priority, s32 blending);
    void func_8004EB64(s32 from, s32 to, s32 time, s32 wait, OrderTable* table, s32 priority, s32 blending);
    void func_8004EBD0(s32 from, s32 to, s32 time, s32 wait, OrderTable* table, s32 priority, s32 blending);
    void func_8004EC7C();                                               /* the hole goes to the middle */
    ~ScreenFade();                                                      /* func_8004EC94 */
};

#endif /* MAIN_SCREEN_FADE_H */
