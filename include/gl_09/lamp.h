#ifndef GL_09_LAMP_H
#define GL_09_LAMP_H

#include "game.h"
#include "main/stage.h"

/* Lamp with another model while its flag is set */
class Lamp : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    s32 isOn;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;

    Lamp(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Lamp();
    s32 IsSet();
};

extern "C"
{
Lamp* func_800E48FC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E4974(Resource* model);
}

#endif /* GL_09_LAMP_H */
