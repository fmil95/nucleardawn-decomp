#ifndef MAIN_DRAW_SCREEN_H
#define MAIN_DRAW_SCREEN_H

#pragma interface

#include "viewport.h"

/* The whole screen: it also swaps the buffers */
class DrawScreen : public Viewport
{
public:
    enum { e24Bit = 0x20, eInterlaced = 0x40 };

    DISPENV disp[2];
    RECT area; /* visible part of the television */

    DrawScreen(s32 x0, s32 y0, s32 x1, s32 y1, u32 size);
    virtual ~DrawScreen();
    virtual u32* GetOrderTable();
    s32 NeedsBothFields();
    void SetDisplay(s32 no); /* set the environment of a buffer */
    s32 IsInterlaced()
    {
        s32 f = flags;
        return (f >> 6) & 1;
    }
    void* operator new(size_t size) { return malloc3(size); }
    void SetBack(s32 r, s32 g, s32 b)
    {
        back.Set(r, g, b);
        changed = 2;
    }
    void SetBackColor(u32 color)
    {
        *(u32*)&back = color;
        changed = 2;
    }
    void Hide() { changed = 2; flags &= ~0x10; }
    void Show() { changed = 2; flags |= 0x10; }
    void SetOffset(s32 n, s32 x, s32 y)
    {
        offset[n].Set(x, y);
        changed = 2;
    }
    void SetSize(const PrimXY& size)
    {
        *(u32*)&width = *(u32*)&size;
        changed = 2;
    }
    void SetSize(s32 w, s32 h)
    {
        *(u32*)&width = (w & 0xFFFF) | h << 16;
        changed = 2;
    }
    void SetFlag10()
    {
        flags |= 0x10;
        changed = 2;
    }
    void ClearFlag10()
    {
        flags &= ~0x10;
        changed = 2;
    }
    s32 Is24Bit()
    {
        s32 f = flags;
        return (f >> 5) & 1;
    }
    void ShowBuffer(s32 no)
    {
        PutDispEnv(&disp[no]);
        PutDrawEnv(&draw[no]);
    }
    void Set24Bit()
    {
        changed = 2;
        flags |= 0x20;
    }
    void Clear24Bit()
    {
        changed = 2;
        flags &= ~0x20;
    }
    void Enable()
    {
        changed = 2;
        flags |= 4;
    }
};

extern DrawScreen* D_800C7654;

#endif /* MAIN_DRAW_SCREEN_H */
