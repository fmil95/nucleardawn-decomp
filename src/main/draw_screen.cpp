#pragma implementation "draw_screen.h"
#pragma implementation "viewport.h"

#include "main/draw_screen.h"

static s32 D_800D52E4; /* half picture that is not shown, for the tall screens */

DrawScreen* D_800C7654 = NULL;

#ifdef PLATFORM_PC
/* The place of the pictures is another (port: wide.c) */
extern "C" void nd_screen_changed(void)
{
    if (D_800C7654 != NULL)
    {
        D_800C7654->changed = 2;
    }
}
#endif

inline void SetRect(RECT* area, s32 x, s32 y, s32 w, s32 h)
{
    area->x = x;
    area->y = y;
    area->w = w;
    area->h = h;
}

inline Viewport::Viewport(u32 newPriority, s32 x0, s32 y0, s32 x1, s32 y1, s32 w, s32 h) : DrawNode(newPriority)
{
    offset[0].Set(x0, y0);
    tpage = 0;
    *(u32*)window = 0;
    changed = 2;
    offset[1].Set(x1, y1);
    width = w;
    height = h;
}

void Viewport::func_8002E7F4(s32 no)
{
    DRAWENV* env = &draw[no];

    env->clip.x = offset[no].x;
    env->clip.y = offset[no].y;
    env->clip.w = width;
    env->clip.h = height;
    env->ofs[0] = offset[no].x + width / 2;
    env->ofs[1] = offset[no].y + height / 2;
    env->tw.x = window[0];
    env->tw.y = window[1];
    env->tw.w = window[2];
    env->tw.h = window[3];
    env->tpage = tpage;
    env->isbg = IsCleared();
    env->r0 = back.r;
    env->g0 = back.g;
    env->b0 = back.b;
    env->dtd = IsDithered();
    env->dfe = IsDrawnOnScreen();
#ifdef PLATFORM_PC
    if (nd_wide && width <= 320 && height <= 240)
    {
        nd_wide_area(offset[no].y >= 240, &env->clip);
        env->ofs[0] = env->clip.x + env->clip.w / 2;
        env->ofs[1] = env->clip.y + env->clip.h / 2;
    }
#endif
}

inline s32 DrawScreen::NeedsBothFields()
{
    if ((u32)GetHeight() > 256)
    {
        return 1;
    }
    return IsInterlaced();
}

inline void DrawScreen::SetDisplay(s32 no)
{
    DISPENV* env = &disp[no];

    env->disp.x = GetOffsetX(no ^ 1);
    env->disp.y = GetOffsetY(no ^ 1);
    env->disp.w = GetWidth();
    env->disp.h = GetHeight();
    env->screen.x = area.x;
    env->screen.y = area.y;
    env->screen.w = area.w;
    env->screen.h = area.h;
    env->isinter = NeedsBothFields();
    env->isrgb24 = Is24Bit();
#ifdef PLATFORM_PC
    if (nd_wide && width == 320 && height == 240)
    {
        nd_wide_area(offset[no ^ 1].y >= 240, &env->disp);
    }
#endif
}

u32* DrawScreen::GetOrderTable()
{
    s32 no = flags & eBuffer;

    if ((u32)GetHeight() <= 256)
    {
        if (changed)
        {
            func_8002E7F4(no);
            SetDisplay(no);
            D_800D52E4 = GetODE() == 0;
            changed--;
        }
        ShowBuffer(no);
    }
    else
    {
        if (changed)
        {
            func_8002E7F4(no);
            SetDisplay(no);
            D_800D52E4 = GetODE() == 0;
            changed = 0;
            draw[no].dfe = 0;
            ShowBuffer(no);
        }
        else
        {
            s32 field;

            do
            {
                field = GetODE();
            } while (D_800D52E4 == field);
            D_800D52E4 = field;
        }
    }
    flags ^= eBuffer;
    return NULL;
}

DrawScreen::~DrawScreen()
{
    D_800C7654 = NULL;
}

DrawScreen::DrawScreen(s32 x0, s32 y0, s32 x1, s32 y1, u32 size)
    : Viewport(0xFFFF, x0, y0, x1, y1, size & 0xFFFF, size >> 16)
{
    D_800C7654 = this;
    SetRect(&area, 0, 0, 256, 240);
}

u32* Viewport::GetOrderTable()
{
    s32 no = GetBuffer();

    if (changed)
    {
        func_8002E7F4(no);
        changed--;
    }
    PutDrawEnv(&draw[no]);
    flags ^= eBuffer;
    return NULL;
}
