#ifndef GL_11_FLAP_H
#define GL_11_FLAP_H

#include "game.h"
#include "main/stage.h"

struct FlapInfo
{
    s32 model;
    Vec3 pos;
};

/* Lever that is turned when its flag is set */
class Flap : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 state; /* 0: closed, 1: open */
    s32 flags; /* used without a flag id */
    s16 angle;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;

    Flap(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Flap();
    s32 IsOpen();
};

extern "C"
{
Flap* func_800E1CF0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E1D68(Resource* model);
}

#endif /* GL_11_FLAP_H */
