#include "main/frame_timer.h"
#include "main/system.h"
#include <kernel.h>

ToT* D_800C7640 = (ToT*)256; /* the table of tables of the kernel */
u32* D_800C7644 = NULL; /* processes */
u32* D_800C7648 = NULL; /* threads */
u32* D_800C764C = NULL; /* events */
FrameTimer* D_800C7650 = NULL;

/* Callback of the vertical blank */
extern "C" void func_8002E538()
{
    Screen* screen = D_800C6904;

    if (screen != NULL)
    {
        if (!screen->isDrawing || screen->delayTime < screen->delay)
        {
            screen->delayTime++;
        }
        else
        {
            screen->isDrawing = 0;
            screen->delayTime = 0;
        }
    }
    if (D_800C7650 != NULL)
    {
        if (D_800C7650->oldCallback != NULL)
        {
            D_800C7650->oldCallback();
        }
        if (D_800C7650->IsEnabled())
        {
            D_800C7650->UpdateChildren();
        }
    }
}

extern "C" void func_8002E60C()
{
    D_800C7644 = (u32*)D_800C7640[1].head;
    D_800C7648 = (u32*)D_800C7640[2].head;
    D_800C764C = (u32*)D_800C7640[4].head;
}

s32 FrameTimer::Update()
{
    UpdateChildren();
    return 0;
}

FrameTimer::~FrameTimer()
{
    D_800C7650 = NULL;
    VSyncCallback(oldCallback);
}

FrameTimer::FrameTimer()
{
    D_800C7650 = this;
    flags &= ~eEnabled;
    oldCallback = (void (*)())VSyncCallback(func_8002E538);
}

s32 EventTimer::Update()
{
    UpdateChildren();
    return 0;
}

EventTimer::~EventTimer()
{
    ExitCriticalSection();
    CloseEvent(event);
    event = -1;
    EnterCriticalSection();
}
