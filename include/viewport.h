#ifndef VIEWPORT_H
#define VIEWPORT_H

#pragma interface

#include "prim.h"
#include "main/draw_node.h"

/* Color behind everything */
struct BackColor
{
    u8 r;
    u8 g;
    u8 b;

    void Set(s32 nr, s32 ng, s32 nb)
    {
        r = nr;
        g = ng;
        b = nb;
    }
};

#define SCREEN_SIZE(w, h) ((w) | (h) << 16)

/* Part of the screen that the next lists are drawn to; "changed" counts the buffers that still have to
 * take over the settings */
class Viewport : public DrawNode
{
public:
    enum { eDither = 4, eDrawOnScreen = 8, eClear = 0x10 };

    PrimXY offset[2];
    s16 width;
    s16 height;
    BackColor back;
    u8 unk1F;
    u8 window[4]; /* of the texture */
    u8 tpage;
    u8 changed;
    DRAWENV draw[2];

    Viewport(u32 newPriority, s32 x0, s32 y0, s32 x1, s32 y1, s32 w, s32 h);
    virtual u32* GetOrderTable();
    void func_8002E7F4(s32 no); /* set the environment of a buffer */
    s32 GetBuffer() { return flags & eBuffer; }
    void SetMode(s32 mode)
    {
        flags &= ~0x10;
        changed = mode;
        flags |= 4;
    }
    void SetPri(s32 n) { changed = n; }
    void SetColor(s32 r, s32 g, s32 b) { back.Set(r, g, b); }
    s32 GetOffsetX(s32 n) { return offset[n].x; }
    s32 GetOffsetY(s32 n) { return offset[n].y; }
    s32 GetWidth() { return width; }
    s32 GetHeight() { return height; }
    s32 IsDithered()
    {
        s32 f = flags;
        return (f >> 2) & 1;
    }
    s32 IsDrawnOnScreen()
    {
        s32 f = flags;
        return (f >> 3) & 1;
    }
    s32 IsCleared()
    {
        s32 f = flags;
        return (f >> 4) & 1;
    }
};

#endif /* VIEWPORT_H */
