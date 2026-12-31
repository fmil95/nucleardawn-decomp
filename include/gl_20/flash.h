#ifndef GL_20_FLASH_H
#define GL_20_FLASH_H

#include "main/anim_sprite.h"

/* Flash that follows a position */
class Flash : public AnimSprite
{
public:
    Vec3* pos;
    s16 scale;
    s16 time;
    s32 area;
    QuadPoly polys[2];

    Flash(Task* parent, s32 id, Vec3* pos, s32 area);
    virtual s32 Update();

    void Draw3D();
};

#endif /* GL_20_FLASH_H */
