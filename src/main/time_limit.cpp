#pragma implementation "time_limit.h"

#include "main/time_limit.h"
#include "main/sound_player.h"
#include "main/sound_driver.h"

TimeLimit* D_800C7628 = NULL;

extern "C"
{
extern s32 D_800C5638; /* the limit is used */
void func_8001C91C(s32);
void func_80044978(s32, s32, s32, s32, s32);
}

s32 TimeLimit::Update()
{
    PadManager* manager = D_800C7634;

    if (state == eRunning)
    {
        if (D_800C5638 != 0 && maxIdleTime != -1)
        {
            if (manager->pads->held == 0)
            {
                idleTime++;
            }
            else
            {
                idleTime = 0;
            }
            if (idleTime >= maxIdleTime)
            {
                isExpired = 1;
                state = eExpired;
            }
        }
        if (maxPressTime != -1)
        {
            if (manager->pads->IsAnyTriggered(0x100, 0x800))
            {
                pressTime = 0;
            }
            if (manager->pads->AreBothHeld(0x100, 0x800))
            {
                pressTime++;
            }
            if (pressTime >= maxPressTime)
            {
                isExpired = 1;
                state = eExpired;
            }
        }
    }
    return 0;
}

extern "C" void func_8002D7E8(TimeLimit* limit)
{
    if (limit->isExpired)
    {
        func_80044978(0, 0x10, 0, 60, 0);

        s32 volume = 127 * 100;
        s32 step = volume / 60;

        for (s32 i = 0; i < 60; i++)
        {
            D_800C8000->func_80036C9C((s16)(volume / 100));
            volume -= step;
            if (volume < 0)
            {
                volume = 0;
            }
            VSync(0);
        }
        D_800C8000->func_80036BFC();
        VSync(2);
        D_800C8000->func_800361F8();
        VSync(2);
        func_80027A40();
        VSync(4);
        func_8001C91C(-1);
    }
}

s32 TimeLimit::func_8002D8F0()
{
    return state != eStopped;
}

void TimeLimit::func_8002D8FC()
{
    state = eStopped;
    isExpired = 0;
}

void TimeLimit::func_8002D908(s32 press, s32 idle)
{
    state = eRunning;
    idleTime = 0;
    pressTime = 0;
    maxIdleTime = idle;
    maxPressTime = press;
    isExpired = 0;
}

TimeLimit::~TimeLimit()
{
    D_800C7628 = NULL;
}

TimeLimit::TimeLimit(Task* parent, s32 id) : Task(parent, id, eEnabled)
{
    func_8002D8FC();
    D_800C7628 = this;
}
