#ifndef GL_19_BROKEN_WALL_H
#define GL_19_BROKEN_WALL_H

#include "game.h"
#include "main/stage.h"
#include "main/enemy.h"

struct WallPlace
{
    s32 model;
    s32 brokenModel;
    Vec3 pos;
};

/* Wall that breaks when it is shot */
class BrokenWall : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 pri;
    s32 broken;
    s32 flags; /* used without a flag id */
    s32 damage;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;
    Platform* platforms[3];

    BrokenWall(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~BrokenWall();
    void Break();
    s32 IsBroken();
};

extern "C"
{
BrokenWall* func_800E17E4(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E185C(Resource* model);
}

#endif /* GL_19_BROKEN_WALL_H */
