#ifndef GL_29_MUZZLE_FLASH_H
#define GL_29_MUZZLE_FLASH_H

#include "main/anim_sprite.h"

/* Flash at the end of a gun of the player */
class MuzzleFlare : public AnimSprite
{
public:
    s16 x, y;
    s8 side; /* 1: right gun */
    s16 time;
    QuadPoly polys[2];

    MuzzleFlare(Task* parent, s32 id, s8 side);
    virtual s32 Update();

    void Draw2D();
};

#endif /* GL_29_MUZZLE_FLASH_H */
