#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "game.h"

inline void SetRGB(CVECTOR* color, s32 r, s32 g, s32 b) {
    color->r = r;
    color->g = g;
    color->b = b;
}

/* Part of the screen that a list of primitives is drawn to */
class Viewport {
public:
    u8 unk00[0xA];
    u16 flags;
    u8 unk0C[0x10];
    CVECTOR color;
    u8 unk20[5];
    u8 unk25;
    u8 unk26[0xBA];

    Viewport(s32, s32 x, s32 y, s32 x2, s32 y2, s32 w, s32 h);
    ~Viewport();
    void SetMode(s32 mode) {
        flags &= ~0x10;
        unk25 = mode;
        flags |= 4;
    }
    void SetPri(s32 n) { unk25 = n; }
    void SetColor(s32 r, s32 g, s32 b) { SetRGB(&color, r, g, b); }
};

/* Ordering table with its own buffers */
class PrimList : public OrderTable {
public:
    u8 unk28[0x18];

    PrimList(s32, s32, s32, s32, s32);
    ~PrimList();
};

#endif /* VIEWPORT_H */
