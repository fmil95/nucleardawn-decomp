#ifndef MAIN_STAGE_WALLS_H
#define MAIN_STAGE_WALLS_H

#pragma interface

#include "game.h"
#include "hit_table.h"

/* Gives the first area its walls while it exists */
class StageWalls : public Task
{
public:
    s32 unk1C;
    s32 time;
    Vec3 pos;
    AreaCollider* collider;
    s32 unk34;

    StageWalls(u32 shape, s32 unused, Task* parent, u32 id); /* func_800879A4 */
    virtual s32 Update();
    virtual ~StageWalls(); /* func_80087C54 */
};

#endif /* MAIN_STAGE_WALLS_H */
