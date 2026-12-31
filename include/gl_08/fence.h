#ifndef GL_08_FENCE_H
#define GL_08_FENCE_H

#include "game.h"
#include "main/stage.h"

/* Ten models in a row, drawn while the flag is set */
class Fence : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource models[10];

    Fence(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Fence();
    s32 IsSet();
};

extern "C"
{
Fence* func_800E36A4(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E371C(Resource* model);
}

#endif /* GL_08_FENCE_H */
