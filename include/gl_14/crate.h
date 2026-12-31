#ifndef GL_14_CRATE_H
#define GL_14_CRATE_H

#include "game.h"
#include "main/stage.h"

struct CrateInfo
{
    s8 model;
    s8 delay; /* until it explodes with the others, in 2 frames */
    s16 x;
    s16 y;
    s16 z;
};

/* Box that explodes when it is shot */
class Crate : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 state; /* 0: whole, 1: explodes, 2: gone */
    s32 flags; /* used without a flag id */
    s32 damage;
    s32 delay;
    s32 isGone;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;
    Platform* platform;

    Crate(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Crate();
    void SetFlag();
    s32 TestFlag(s32 mask);
};

extern "C"
{
Crate* func_800E37E4(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E385C(Resource* model);
}

#endif /* GL_14_CRATE_H */
