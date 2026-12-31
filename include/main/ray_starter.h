#ifndef MAIN_RAY_STARTER_H
#define MAIN_RAY_STARTER_H

#pragma interface

#include "game.h"

/* Starts a ray next to the line between two places */
class RayStarter : public Task
{
public:
    s16 time;

    /* func_800AD4D0 */
    RayStarter(Task* parent, u32 id, s32 area, Vec3* start, s32 goalArea, Vec3* goal, s32);
    virtual s32 Update() { return --time == -1 ? 2 : 0; } /* func_800AD87C */
};

#endif /* MAIN_RAY_STARTER_H */
