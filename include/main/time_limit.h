#ifndef MAIN_TIME_LIMIT_H
#define MAIN_TIME_LIMIT_H

#pragma interface

#include "game.h"

/* Restarts the game when nobody plays, for the version that is shown to the public */
class TimeLimit : public Task
{
public:
    enum { eStopped = 0, eRunning = 10, eExpired = 20 };

    s32 state;
    s32 idleTime;
    s32 pressTime;    /* SELECT and START together */
    s32 maxIdleTime;  /* -1: no limit */
    s32 maxPressTime;
    s32 isExpired;

    TimeLimit(Task* parent, s32 id);
    virtual s32 Update();
    virtual ~TimeLimit();
    s32 func_8002D8F0();                        /* it runs */
    void func_8002D8FC();                       /* stop */
    void func_8002D908(s32 press, s32 idle);    /* start */
};

extern TimeLimit* D_800C7628;

#endif /* MAIN_TIME_LIMIT_H */
