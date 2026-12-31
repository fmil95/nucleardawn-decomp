#ifndef GL_07_SHUTTER_H
#define GL_07_SHUTTER_H

#include "game.h"
#include "main/stage.h"

/* Shutter that falls down */
class Shutter : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    s32 state; /* 0: open, 1: falls, 2: closed */
    s32 speed;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;

    Shutter(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Shutter();
    s32 IsClosed();
};

extern "C"
{
Shutter* func_800E23BC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E2434(Resource* model);
}

#endif /* GL_07_SHUTTER_H */
