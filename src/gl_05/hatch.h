#ifndef GL_05_HATCH_H
#define GL_05_HATCH_H

#include "game.h"
#include "stage.h"

struct HatchPlace {
    Vec3 pos;
    s16 rx;
    s16 ry;
    s16 rz;
    s16 unk12;
};

/* Lid of a triggering device */
class Hatch : public Task {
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
    s32 IsOpen();
};

extern "C" {
void func_800300C4(s32 angle, MATRIX* m); /* rotate x and multiply to the GTE matrix */
Hatch* func_800E1E34(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E1EAC(Resource* model);
}

#endif /* GL_05_HATCH_H */
