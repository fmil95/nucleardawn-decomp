#pragma implementation "pads.h"

#include "game.h"
#include "main/pads.h"
#include "main/system.h"
#include <libpad.h>
#include <libmcrd.h>

PadManager* D_800C7634 = NULL;
u8 D_800C7638[6] = { 0, 1, 255, 255, 255, 255 }; /* order of the motors */

inline void Pad::func_8002E514()
{
    type = 0;
    held = 0;
    released = 0;
    trigger = 0;
    nextHeld = 0;
    nextReleased = 0;
    nextTrigger = 0;
    last = 0;
}

inline void Pad::func_8002E460(u32 newType)
{
    switch (newType)
    {
        case eMouse:
            axisCount = 2;
            func_8002E42C();
            break;
        case eNegcon:
        case eStick:
            axisCount = 3;
            func_8002E42C();
            break;
        case eAnalog:
            axisCount = 4;
            func_8002E42C();
            break;
        case eKonamiGun:
        case eDigital:
        case eGun:
            axisCount = 0;
            break;
        case eTap:
        default:
            newType = 0;
            axisCount = 0;
            func_8002E514();
            break;
    }
    type = newType;
}

inline void Pad::func_8002E42C()
{
    s16* p = axes + axisCount;

    while (p > axes)
    {
        *--p = 0;
    }
}

void Pad::func_8002DCBC(const u8* data)
{
    u32 newType = data[0] >> 4;
    u16 buttons;
    s32 count;
    s32 i;

    if (newType != type)
    {
        func_8002E460(newType);
    }
    if (HasMotors())
    {
        s32 state = PadGetState(port);
        s32 now = state;

        if (state == 1)
        {
            flags |= eSetMotors;
        }
        if (flags & eSetMotors)
        {
            PadSetAct(port, motors, 6);
            if (state == 2)
            {
                flags &= ~eSetMotors;
            }
            else if (now == 6 && PadSetActAlign(port, D_800C7638))
            {
                flags &= ~eSetMotors;
            }
        }
    }
    switch (newType)
    {
        case eMouse:
            i = 2;
            buttons = data[1] | 0xFF00;
            do
            {
                i--;
                axes[i] += data[i + 3];
            } while (i != 0);
            break;
        case eNegcon:
        case eStick:
            count = 3;
            goto sticks;
        case eAnalog:
            count = 4;
        sticks:
            i = count;
            buttons = data[2] | data[1] << 8;
            while (i != 0)
            {
                i--;
                axes[i] = data[i + 3] - 0x80;
            }
            break;
        case eDigital:
            buttons = data[2] | data[1] << 8;
            break;
        case eKonamiGun:
        case eGun:
            buttons = data[1] | 0xFF00;
            break;
        case eTap:
        default:
            buttons = 0xFFFF;
            break;
    }

    u32 pressed = ~buttons;

    nextReleased |= buttons & last;
    nextTrigger |= ~buttons & ~last;
    nextHeld |= pressed;
    last = pressed;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/pads", func_8002DCBC__3PadPCUc);
}

PadManager::PadManager(s32 newCount) : Task(D_800C7650, 0x7FFF, eEnabled)
{
    count = newCount;
    pads = new Pad[newCount];
    for (s32 i = newCount; i > 0;)
    {
        i--;
        pads[i].port = i >> 1 | (i & 1) << 4;
    }
    buffers[0] = (u8*)malloc3(0x44);
    buffers[1] = (u8*)malloc3(0x44);
    MemCardInit(0);
    MemCardStart();
    PadInitDirect(buffers[0], buffers[1]);
    PadStartCom();
    callback = NULL;
    D_800C7634 = this;
}

inline void Pad::Next()
{
    trigger = nextTrigger;
    released = nextReleased;
    held = nextHeld & ~nextReleased;
    nextReleased = 0;
    nextHeld = 0;
    nextTrigger = 0;
}

s32 PadManager::Update()
{
    for (s32 i = 0; i < 2; i++)
    {
        u8* data = buffers[i];

        if (data[0] != 0)
        {
            if (pads[i].type != 0)
            {
                pads[i].func_8002E514();
                pads[i].func_8002E42C();
            }
        }
        else if (data[1] == 0x80)
        {
            pads[i].func_8002E514();
            pads[i].func_8002E42C();
        }
        else
        {
            pads[i].func_8002DCBC(data + 1);
        }
    }
    if (D_800C6904 != NULL && D_800C6904->delayTime == 0)
    {
        Pad* pad = pads + count;

        while (pad > pads)
        {
            pad--;
            pad->Next();
        }
        if (callback != NULL)
        {
            callback();
        }
    }
    return 0;
}

void PadManager::func_8002E2C4()
{
    Pad* pad = pads + count;

    while (pad > pads)
    {
        pad--;
        pad->func_8002E514();
    }
}

PadManager::~PadManager()
{
    D_800C7634 = NULL;
    PadStopCom();
    MemCardStop();
    delete[] pads;
    if (buffers[0] != NULL)
    {
        free3(buffers[0]);
    }
    if (buffers[1] != NULL)
    {
        free3(buffers[1]);
    }
}
