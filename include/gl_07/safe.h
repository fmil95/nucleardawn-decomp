#ifndef GL_07_SAFE_H
#define GL_07_SAFE_H

#include "game.h"
#include "main/stage.h"

/* Safe behind the painting */
class Safe : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource models[2];

    Safe(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Safe();
    s32 IsFlagSet(s32 mask);
};

extern "C"
{
Safe* func_800E1C4C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E1CC4(Resource* model);
}

#endif /* GL_07_SAFE_H */
