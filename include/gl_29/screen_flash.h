#ifndef GL_29_SCREEN_FLASH_H
#define GL_29_SCREEN_FLASH_H

#include "gl_29/heat.h"
#include "draw_mode.h"

/* Brightens the whole screen */
class ScreenFlash : public Task
{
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
