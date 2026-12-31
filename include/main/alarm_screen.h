#ifndef MAIN_ALARM_SCREEN_H
#define MAIN_ALARM_SCREEN_H

#pragma interface

#include "game.h"
#include "draw_mode.h"

/* Red light that turns on and off over the whole screen */
class AlarmScreen : public Task
{
public:
    PrimColor color;
    FlatPoly polys[2];
    DrawMode modes[2];
    s32 flag; /* 0: none */
    s16 angle;

    AlarmScreen(Task* parent, u32 id, s32 newFlag); /* func_800B96AC */
    virtual s32 Update(); /* func_800B97E8 */
    virtual ~AlarmScreen(); /* func_800B99C0 */
};

extern "C" AlarmScreen* func_800B9A14(Task* parent, u32 id, s32 flag);

#endif /* MAIN_ALARM_SCREEN_H */
