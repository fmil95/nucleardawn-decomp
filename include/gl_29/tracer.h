#ifndef GL_29_TRACER_H
#define GL_29_TRACER_H

#include "gl_29/screen.h"

/* Matrix without a translation */
struct Rotation
{
    s16 m[10];
    void Copy(const Rotation& r)
    {
        ((s32*)m)[0] = ((s32*)r.m)[0];
        ((s32*)m)[1] = ((s32*)r.m)[1];
        ((s32*)m)[2] = ((s32*)r.m)[2];
        ((s32*)m)[3] = ((s32*)r.m)[3];
        ((s32*)m)[4] = ((s32*)r.m)[4];
    }

    void Copy(const Rotation* r)
    {
        s32* to = (s32*)this;
        const s32* from = (const s32*)r;

        to[0] = from[0];
        to[1] = from[1];
        to[2] = from[2];
        to[3] = from[3];
        to[4] = from[4];
    }
};

/* Bullet of the player's guns */
class Tracer : public Task
{
public:
    Vec3 pos;
    PrimXY shape[4];
    QuadPoly polys[2];
    Rotation rot;
    s16 time;
    Vec3 step;

    Tracer(Task* parent, s32 id, Rotation view, s32 side);
    virtual s32 Update();

    void Draw3D();
};

#endif /* GL_29_TRACER_H */
