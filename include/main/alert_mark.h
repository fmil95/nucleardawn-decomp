#ifndef MAIN_ALERT_MARK_H
#define MAIN_ALERT_MARK_H

#pragma interface

#include "game.h"
#include "prim.h"
#include "main/texture_poly.h"

/* Mark at the top of the screen that blinks twice */
class AlertMark : public Task
{
public:
    Texture texture;
    s32 clut;
    s8 time;
    s8 frame;
    s8 loops;
    QuadPoly polys[2];

    AlertMark(Task* parent, u32 id); /* func_8009024C */
    virtual s32 Update();            /* func_8009011C */
    void func_8009003C();            /* draw */
};

#endif /* MAIN_ALERT_MARK_H */
