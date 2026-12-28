#ifndef GL_09_SHADE_H
#define GL_09_SHADE_H

#include "../gl_29/screen_flash.h"

/* Darkens the whole screen; the light flickers when it starts */
class Shade : public Task {
public:
    enum { SHADE = 1, STOP = 2 };

    s32 flag; /* 0: none */
    s32 flags; /* used without a flag id */
    s32 count;
    s32 state;
    RGB8 color;
    FlatPoly polys[2];
    DrawMode modes[2];

    Shade(Task* parent, s32 id, s32 flag, s32 unused);
    virtual s32 Update();
    s32 IsSet(s32 mask);
    s32 IsShaded();
    s32 IsStopped();
    virtual ~Shade();
};

extern "C" Shade* func_800E4D88(Task* parent, s32 id, s32 flag, s32 unused);

#endif /* GL_09_SHADE_H */
