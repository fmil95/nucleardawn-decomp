#ifndef MAIN_SHADOW_H
#define MAIN_SHADOW_H

#include "main/bullet.h"
#include "game.h"

/* Round shadow on the floor */
class Shadow
{
public:
    enum { eDark, eLight };

    SVec2 corners[4];
    TrailPoly polys[2];

    Shadow();  /* func_80079000 */
    ~Shadow(); /* func_800794E4 */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    /* size: 0x1000 is 1 */
    void func_800790E0(Vec3* pos, s32 pri, s32 area, s32 size, s32 color);
    void func_800794B8(Vec3* pos, s32 pri, s32 area, s32 size, s32 color); /* draw */
};

#endif /* MAIN_SHADOW_H */
