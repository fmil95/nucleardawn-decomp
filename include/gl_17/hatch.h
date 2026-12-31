#ifndef GL_17_HATCH_H
#define GL_17_HATCH_H

#include "game.h"
#include "main/stage.h"

/* Hatch of the tank */
class Hatch : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource models[2];
    s16 angle;
    s16 state; /* 0: closed, 1: open */
    Platform* platform;


    Hatch(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Hatch();
    s32 IsHidden();
    s32 IsOpen();
};

extern "C"
{
Hatch* func_800DCF80(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800DCFF8(Resource* model);
}

#endif /* GL_17_HATCH_H */
