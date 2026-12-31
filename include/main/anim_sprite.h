#ifndef MAIN_ANIM_SPRITE_H
#define MAIN_ANIM_SPRITE_H

#include "prim.h"

/* Picture of an animation */
struct AnimFrame
{
    s32 texture;
    u8 width; /* half of the size */
    u8 height;
    s8 time;  /* 0: the last one, it stays; -1: go to the first one */
};

/* Animated sprite, in the main executable */
class AnimSprite : public Task
{
public:
    AnimFrame* anim;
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
    virtual s32 Update() = 0;
    void func_800BFB04(); /* next frame */
    void func_800BFD60(s32 id); /* start an animation */
    void func_800BFD90(s32 id); /* set the animation */
};

extern AnimFrame* D_800D07E4[]; /* animations */

#endif /* MAIN_ANIM_SPRITE_H */
