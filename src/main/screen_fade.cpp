#pragma implementation "screen_fade.h"

#include "main/screen_fade.h"

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

inline ScreenFade::~ScreenFade() {}

inline void Center(ScreenFade* fade)
{
    fade->x = 160;
    fade->top = 120;
    fade->bottom = 120;
}

ScreenFade::ScreenFade()
{
    time = 0;
    wait = 0;
    from = 0;
    to = 0;
    table = NULL;
    isVisible = -1;
    state = eOff;
    frames = 0;
    allFrames = 0;
    func_8004EC7C();
}

inline s16 Level(ScreenFade* fade)
{
    s16 level = fade->from;
    level += (fade->to - fade->from) * fade->frames / fade->time;
    return level;
}

s32 ScreenFade::func_8004E360()
{
    s32 oldState = state;

    switch (oldState)
    {
    case eOff:
        isVisible = -1;
        break;
    case eFrameFades:
    {
        s16 level = Level(this);
        func_8004E74C(level, level);
        if (frames >= time)
        {
            if (wait != 0)
            {
                state = eFrameStays;
            }
            else
            {
                Center(this);
                state = eOff;
            }
        }
        break;
    }
    case eFrameStays:
        if (wait != -1 && frames >= wait)
        {
            Center(this);
            state = eOff;
        }
        func_8004E74C(to, to);
        break;
    case eOuterFades:
        func_8004E74C(0, Level(this));
        if (frames >= time)
        {
            if (wait == 0)
            {
                Center(this);
                state = eOff;
            }
            else
            {
                state = eOuterStays;
            }
        }
        break;
    case eOuterStays:
        if (wait != -1 && frames >= wait)
        {
            Center(this);
            state = eOff;
        }
        func_8004E74C(0, to);
        break;
    }
    if (state != oldState)
    {
        frames = 0;
    }
    else
    {
        frames++;
    }
    allFrames++;
    return 0;
}

void ScreenFade::func_8004E5A0(s16 inner, s16 outer, s32 x, s32 top, s32 bottom)
{
    PolyG4* poly;
    s16 x0 = x - 160;
    s16 y0 = top - 120;
    s16 x1 = 160 - x;
    s16 y1 = 120 - bottom;
#ifdef PLATFORM_PC
    x0 = x0 * WIDE_W(320) / 320;
    x1 = x1 * WIDE_W(320) / 320;
#endif

    for (s32 i = 0; i < 4; i++)
    {
        switch (i)
        {
        case 0:
            poly = polys[0];
            break;
        case 1:
            poly = polys[1];
            break;
        case 2:
            poly = polys2[0];
            break;
        case 3:
            poly = polys2[1];
            break;
        }
        poly[0].SetXY0(WIDE_X(-160), -120);
        poly[0].SetXY1(WIDE_X(160), -120);
        poly[0].SetXY2(x0, y0);
        poly[0].SetXY3(x1, y0);
        poly[0].SetSemiTrans();
        poly[1].SetXY0(WIDE_X(160), 120);
        poly[1].SetXY1(WIDE_X(-160), 120);
        poly[1].SetXY2(x1, y1);
        poly[1].SetXY3(x0, y1);
        poly[1].SetSemiTrans();
        poly[2].SetXY0(WIDE_X(-160), 120);
        poly[2].SetXY1(WIDE_X(-160), -120);
        poly[2].SetXY2(x0, y1);
        poly[2].SetXY3(x0, y0);
        poly[2].SetSemiTrans();
        poly[3].SetXY0(WIDE_X(160), -120);
        poly[3].SetXY1(WIDE_X(160), 120);
        poly[3].SetXY2(x1, y0);
        poly[3].SetXY3(x1, y1);
        poly[3].SetSemiTrans();
    }
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/screen_fade", func_8004E5A0__10ScreenFadessiii);
}

inline void AddMode(u32* ot, DR_TPAGE* mode) { addPrim(ot, mode); }

void ScreenFade::func_8004E74C(s16 inner, s16 outer)
{
    if (isVisible == 0)
    {
        return;
    }
    s32 buffer = allFrames & 1;
    for (s32 i = 0; i < 4; i++)
    {
        if (isVisible & 1)
        {
            polys[buffer][i].SetColor0(outer, outer, outer);
            polys[buffer][i].SetColor1(outer, outer, outer);
            polys[buffer][i].SetColor2(inner, inner, inner);
            polys[buffer][i].SetColor3(inner, inner, inner);
            polys[buffer][i].Add(table->GetTag(priority));
        }
    }
    SetDrawTPage(&modes[buffer], 0, 1, getTPage(0, blending, 0, 0));
    AddMode(table->GetTag(priority), &modes[buffer]);
    for (s32 i = 0; i < 4; i++)
    {
        if (isVisible & 1)
        {
            polys2[buffer][i].SetColor0(outer, outer, outer);
            polys2[buffer][i].SetColor1(outer, outer, outer);
            polys2[buffer][i].SetColor2(inner, inner, inner);
            polys2[buffer][i].SetColor3(inner, inner, inner);
            polys2[buffer][i].Add(table->GetTag(priority));
        }
    }
    SetDrawTPage(&modes2[buffer], 0, 1, getTPage(0, blending, 0, 0));
    AddMode(table->GetTag(priority), &modes2[buffer]);
}

void ScreenFade::func_8004EAB4()
{
    state = eOff;
    frames = 0;
}

/* The outer side of the frame changes */
void ScreenFade::func_8004EAC4(s32 newFrom, s32 newTo, s32 newTime, s32 newWait, OrderTable* newTable, s32 newPriority, s32 mode)
{
    time = newTime;
    table = newTable;
    priority = newPriority;
    if (newTime < 0)
    {
        time = 0;
    }
    wait = newWait;
    from = newFrom;
    to = newTo;
    if (mode == 2)
    {
        blending = mode;
    }
    else
    {
        blending = 1;
    }
    if (time != 0)
    {
        state = eOuterFades;
    }
    else
    {
        state = eOuterStays;
    }
    frames = 0;
    func_8004E5A0(from, to, x, top, bottom);
}

void ScreenFade::func_8004EB64(s32 newFrom, s32 newTo, s32 newTime, s32 newWait, OrderTable* newTable, s32 newPriority, s32 mode)
{
    time = newTime;
    table = newTable;
    priority = newPriority;
    if (newTime < 0)
    {
        time = 0;
    }
    wait = newWait;
    from = newFrom;
    to = newTo;
    if (mode == 2)
    {
        blending = mode;
    }
    else
    {
        blending = 1;
    }
    if (time != 0)
    {
        state = eOuterFades;
    }
    else
    {
        state = eOuterStays;
    }
    frames = 0;
}

/* The whole screen changes */
void ScreenFade::func_8004EBD0(s32 newFrom, s32 newTo, s32 newTime, s32 newWait, OrderTable* newTable, s32 newPriority, s32 mode)
{
    time = newTime;
    table = newTable;
    priority = newPriority;
    if (newTime < 0)
    {
        time = 0;
    }
    wait = newWait;
    from = newFrom;
    to = newTo;
    if (mode == 2)
    {
        blending = mode;
    }
    else
    {
        blending = 1;
    }
    func_8004E5A0(from, to, 160, 120, 120);
    if (time != 0)
    {
        state = eFrameFades;
    }
    else
    {
        state = eFrameStays;
    }
    frames = 0;
}

void ScreenFade::func_8004EC7C() { Center(this); }
