#ifndef GL_14_LAMP_H
#define GL_14_LAMP_H

#include "game.h"
#include "main/stage.h"

struct ShortRot
{
    s16 vx;
    s16 vy;
    s16 vz;
};

struct LampInfo
{
    s8 model;
    s16 x;
    s16 y;
    s16 z;
    ShortRot rot;
};

/* Lamp that swings from the ceiling */
class Lamp : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, <0: not visible */
    Vec3 pos;
    SVec rot;
    SVec speed;
    SVec turn;
    Matrix matrix;
    Resource model;

    Lamp(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Lamp();
};

extern "C"
{
Lamp* func_800E3B7C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E3BF4(Resource* model);
}

#endif /* GL_14_LAMP_H */
