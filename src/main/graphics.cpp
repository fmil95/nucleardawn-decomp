#include "main/graphics.h"
#include "main/system.h"

/* The clearing of a tall area is split in two */

Graphics* D_800C7630 = NULL;

extern "C" void func_8002DA2C(RECT* area, u8 r, u8 g, u8 b)
{
    if (area->h < 0x200)
    {
        ClearImage2(area, r, g, b);
    }
    else
    {
        RECT half = *area;

        half.h = area->h / 2;
        ClearImage2(&half, r, g, b);
        half.y = area->y + area->h / 2;
        ClearImage2(&half, r, g, b);
    }
}

extern "C" void func_8002DB28(RECT* area, u8 r, u8 g, u8 b)
{
#ifdef PLATFORM_PC
    if (nd_wide && area->x == 0 && area->y == 0 && area->w == 320)
    {
        RECT wide;

        setRECT(&wide, 0, 0, 320, 240);
        nd_wide_area(0, &wide);
        ClearImage(&wide, r, g, b);
        setRECT(&wide, 0, 240, 320, 240);
        nd_wide_area(1, &wide);
        ClearImage(&wide, r, g, b);
    }
#endif
#ifdef PLATFORM_PC
    if (psx_tween_on() && area->x == 0 && area->y == 0 && area->w == 320)
    {
        for (int i = 0; i < 3; i++)
        {
            RECT picture;
            int x, y;

            psx_wide_buffer(i, &x, &y);
            setRECT(&picture, x, y, WIDE_W(320), 240);
            ClearImage(&picture, r, g, b);
        }
    }
#endif
    if (area->h < 0x200)
    {
        ClearImage(area, r, g, b);
    }
    else
    {
        RECT half = *area;

        half.h = area->h / 2;
        ClearImage(&half, r, g, b);
        half.y = area->y + area->h / 2;
        ClearImage(&half, r, g, b);
    }
}

inline void SetRect(RECT* area, s32 x, s32 y, s32 w, s32 h)
{
    area->x = x;
    area->y = y;
    area->w = w;
    area->h = h;
}

Graphics::~Graphics() {}

Graphics::Graphics()
{
    RECT area;

    D_800C7630 = this;
    SetRect(&area, 0, 0, 0x400, 0x200);
    func_8002DB28(&area, 0, 0, 0);
    DrawSync(0);
    VSync(4);
}
