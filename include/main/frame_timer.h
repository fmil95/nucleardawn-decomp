#ifndef MAIN_FRAME_TIMER_H
#define MAIN_FRAME_TIMER_H

#include "game.h"

/* The children of these run outside of the main loop */
class TimerTask : public Task
{
public:
    void UpdateChildren()
    {
        if (flags & eOddFrame)
        {
            flags &= ~eOddFrame;
        }
        else
        {
            flags |= eOddFrame;
        }
        func_8002D470();
    }
};

/* Runs when an event of the kernel happens; the game has none */
class EventTimer : public TimerTask
{
public:
    s32 event;

    virtual s32 Update();
    virtual ~EventTimer();
};

/* Runs at every vertical blank */
class FrameTimer : public TimerTask
{
public:
    void (*oldCallback)();

    FrameTimer();
    virtual s32 Update();
    virtual ~FrameTimer();
};

extern FrameTimer* D_800C7650;

#endif /* MAIN_FRAME_TIMER_H */
