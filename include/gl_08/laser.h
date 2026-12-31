#ifndef GL_08_LASER_H
#define GL_08_LASER_H

#include "game.h"
#include "prim.h"
#include "poly.h"

/* Place of the beam */
struct LaserPoint
{
    s16 x;
    s16 y;
    s16 z;
    s8 isSide; /* 1: beam across the car, 0: from the ceiling, -1: end */
};

/* Beam that moves from point to point and looks for the player */
class Laser : public Task
{
public:
    s32 view; /* -1: not visible */
    u8* found; /* set when the beam touches the player */
    s16 index;
    s16 wait;
    Vec3 pos;
    PrimXY corners[4];
    FlatPoly polys[2];
    ModePrim modes[2];

    Laser(Task* parent, s32 id, u8* found);
    virtual s32 Update();
    void DrawBeam();
    void Check();
};

extern LaserPoint D_800E7D48[];

#endif /* GL_08_LASER_H */
