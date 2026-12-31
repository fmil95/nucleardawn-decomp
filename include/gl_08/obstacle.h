#ifndef GL_08_OBSTACLE_H
#define GL_08_OBSTACLE_H

#include "game.h"
#include "main/stage.h"

/* Model that goes away when its flag is set */
class Obstacle : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 isGone;
    s32 flags; /* used without a flag id */
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;

    Obstacle(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Obstacle();
    s32 IsSet();
};

extern "C"
{
Obstacle* func_800E43C0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E4438(Resource* model);
}

#endif /* GL_08_OBSTACLE_H */
