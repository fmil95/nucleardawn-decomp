#ifndef DRAW_SCREEN_H
#define DRAW_SCREEN_H

#include "prim.h"

/* Color behind everything */
struct BackColor {
    u8 r;
    u8 g;
    u8 b;

    void Set(s32 nr, s32 ng, s32 nb) {
        r = nr;
        g = ng;
        b = nb;
    }
};

/* Settings of the picture that is drawn; "changed" counts the buffers that
 * still have to take them over */
class DrawScreen {
public:
    u8 unk00[8];
    u16 unk08;
    u16 flags; /* bit 0: buffer that is drawn */
    u8 unk0C[4];
    PrimXY offset[2];
    s16 width;
    s16 height;
    BackColor back;
    u8 unk1F[6];
    s8 changed;

    void SetBack(s32 r, s32 g, s32 b) {
        back.Set(r, g, b);
        changed = 2;
    }
    void Hide() { changed = 2; flags &= ~0x10; }
    void Show() { changed = 2; flags |= 0x10; }
    s32 GetOffsetX(s32 n) { return offset[n].x; }
    s32 GetOffsetY(s32 n) { return offset[n].y; }
    void SetOffset(s32 n, s32 x, s32 y) {
        offset[n].Set(x, y);
        changed = 2;
    }
    void SetSize(const PrimXY& size) {
        *(u32*)&width = *(u32*)&size;
        changed = 2;
    }
    void SetSize(s32 w, s32 h) {
        *(u32*)&width = (w & 0xFFFF) | h << 16;
        changed = 2;
    }
    void SetFlag10() {
        flags |= 0x10;
        changed = 2;
    }
    void ClearFlag10() {
        flags &= ~0x10;
        changed = 2;
    }
    void Enable() {
        changed = 2;
        flags |= 4;
    }
};

extern DrawScreen* D_800C7654;

#endif /* DRAW_SCREEN_H */
