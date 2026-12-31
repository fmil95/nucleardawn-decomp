#ifndef GL_24_FIRE_H
#define GL_24_FIRE_H

#include "gl_24/flame.h"
#include "prim.h"

/* Size and brightness of the fire in one frame */
struct FireStep
{
    s16 width;
    s16 height;
    s16 color;
};

extern FireStep D_800E9508[];

/* Animated picture of a fire */
class Fire
{
public:
    SVec shape[4];
    QuadPoly polys[2];
    s32 size; /* negative: smoke */
    s32 scale;
    s8 changed;
    s8 left;
    s8 top;
    s8 right;
    s8 bottom;
    s8 color;
    s32 tpage;
    s32 clut;
    s16 frame;
    s8 time;
    u8 flags; /* 1: the animation is over */
    AnimFrame* anim;
    FireStep* step;

    Fire(s8 type, s32 scale);
    ~Fire();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }

    void Draw(Vec3* pos, s32 pri, s32 area);
    void Animate();
    void Update(Vec3* pos, s32 pri, s32 area, s32);
};

#endif /* GL_24_FIRE_H */
