#ifndef DRAW_MODE_H
#define DRAW_MODE_H

#include "game.h"

struct DrawMode
{
    u32 tag;
    u32 code;

    void Set(u32 n)
    {
        ((u8*)&tag)[3] = 1;
        code = n;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

#endif /* DRAW_MODE_H */
