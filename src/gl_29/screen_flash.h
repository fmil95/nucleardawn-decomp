#ifndef GL_29_SCREEN_FLASH_H
#define GL_29_SCREEN_FLASH_H

#include "heat.h"

struct DrawMode {
    u32 tag;
    u32 code;

    void Set(u32 n) {
        ((u8*)&tag)[3] = 1;
        code = n;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Brightens the whole screen */
class ScreenFlash : public Task {
public:
    RGB8 color;
    FlatPoly polys[2];
    DrawMode modes[2];
    s16 unk60;
    s16 time;

    ScreenFlash(Task* parent, s32 id);
    virtual s32 Update();
    virtual ~ScreenFlash();
};

extern ScreenFlash* D_800E9AB8;

#endif /* GL_29_SCREEN_FLASH_H */
