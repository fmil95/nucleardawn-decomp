#ifndef GL_26_GLOW_H
#define GL_26_GLOW_H

#include "prim.h"

struct GlowColor
{
    s8 r, g, b;
};

/* Turning light around the hands of the boss; two layers */
class Glow
{
public:
    s16 angle;
    QuadPoly polys[2][2];

    Glow();
    ~Glow();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }

    void Draw(Vec3* pos, s32 area, s16 scale);
};

#endif /* GL_26_GLOW_H */
