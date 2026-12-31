#ifndef GL_14_SHUTTER_H
#define GL_14_SHUTTER_H

#include "game.h"
#include "main/stage.h"

struct ShutterPart
{
    s32 model;
    Vec3 pos;
    SVECTOR rot;
};

struct ShutterView
{
    s16 unk00;
    s16 view;
};

/* Shutter of two parts that goes up */
class Shutter : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    Vec3 pos;
    Vec3 offset; /* between the two parts */
    SVec rot;
    u8 unk58[8];
    s16 height;
    s16 state; /* 0: closed, 1: waits, 2: opens, 3: open, 4: waits, 5: closes */
    s32 count;
    Matrix matrix;
    Resource models[2];

    Shutter(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    s32 IsOpen();
};

extern "C" Shutter* func_800E4520(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);

#endif /* GL_14_SHUTTER_H */
