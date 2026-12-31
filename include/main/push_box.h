#ifndef MAIN_PUSH_BOX_H
#define MAIN_PUSH_BOX_H

#include "game.h"

#pragma interface

/* Platform with four sides */
class BoxPlatform : public BoxShape
{
public:
    s32 pushState; /* 1: it moved, 2: it can not move */
    s16 radius;
    s32 pushes;
    s32 unk68;

    BoxPlatform();
    virtual ~BoxPlatform();
    virtual s32 GetType();
    virtual s32 Push(Vec3* from, s16 angle, s16 unused, s16 distance); /* func_800C3274: move if there is room */
    virtual s32 func_80077B14();                                       /* func_800C3850 */
};

/* One that the player can push */
class PushBox : public BoxPlatform
{
public:
    PushBox();
    virtual ~PushBox();
};

#endif /* MAIN_PUSH_BOX_H */
