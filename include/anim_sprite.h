#ifndef ANIM_SPRITE_H
#define ANIM_SPRITE_H

#include "prim.h"

/* Animated sprite, in the main executable */
class AnimSprite : public Task {
public:
    void* anim;
    s16 frame;
    s8 wait;
    s8 u0, v0, u1, v1;
    u8 stop;
    s8 changed; /* number of buffers that still show the last picture */
    s8 buffer;
    s32 tpage;
    s32 clut;
    PrimXY corners[4];

    AnimSprite(Task* parent, s32 id);
    virtual s32 Update();
    void func_800BFB04(); /* next frame */
    void func_800BFD60(s32 id); /* start an animation */
    void func_800BFD90(s32 id); /* set the animation */
};

#endif /* ANIM_SPRITE_H */
