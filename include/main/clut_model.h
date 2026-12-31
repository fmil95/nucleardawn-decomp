#ifndef MAIN_CLUT_MODEL_H
#define MAIN_CLUT_MODEL_H

#pragma interface

#include "game.h"
#include "main/stage.h"

struct ClutModelInfo
{
    u32 model;
    s32 x, y, z;
    s16 rot[3];
    s8 count; /* cluts */
};

extern ClutModelInfo D_800CFCA0[];

/* Model that changes its clut every frame */
class ClutModel : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 clut; /* the first one */
    s32 frame;
    s32 count;
    s32 flags; /* used without a flag id */
    Vec3 pos;
    Matrix matrix;
    Resource model;

    ClutModel(SpawnParam* param, Task* parent, u32 id); /* func_800B9F38 */
    virtual s32 Update(); /* func_800BA07C */
    s32 func_800BA250();  /* is it hidden? */
    virtual ~ClutModel(); /* func_800BA298 */
};

extern "C"
{
ClutModel* func_800BA2FC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);
ModelData* func_800BA374(Resource* model);
}

#endif /* MAIN_CLUT_MODEL_H */
