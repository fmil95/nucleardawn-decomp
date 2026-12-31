#ifndef MAIN_MOVED_MODEL_H
#define MAIN_MOVED_MODEL_H

#pragma interface

#include "game.h"
#include "main/stage.h"

struct MovedModelInfo
{
    u32 model;
    s16 x, y, z;
    s16 rot[3];
    s16 movedX, movedY, movedZ;
    s16 movedRot[3];
};

extern MovedModelInfo D_800CFA10[];

/* Model that changes its place when its flag is set */
class MovedModel : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    Vec3 pos; /* x is -1: hidden */
    SVec rot;
    u8 unk4C[0x10];
    Matrix matrix;
    Resource model;

    MovedModel(SpawnParam* param, Task* parent, u32 id); /* func_800B9560 */
    virtual s32 Update(); /* func_800B929C */
    s32 func_800B94B4();  /* is it moved? */
    virtual ~MovedModel(); /* func_800B94FC */
};

extern "C"
{
MovedModel* func_800B9628(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);
ModelData* func_800B96A0(Resource* model);
}

#endif /* MAIN_MOVED_MODEL_H */
