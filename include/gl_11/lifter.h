#ifndef GL_11_LIFTER_H
#define GL_11_LIFTER_H

#include "game.h"
#include "main/stage.h"
#include "main/push_box.h"
#include "main/matrix_stack.h"
#include "main/gte_turn.h"

/* Thing with a blinking lamp that is lifted by a motor */
class Lifter : public Task
{
public:
    SpawnParam param;
    BoxPlatform* collider;
    s32 view;
    s32 flags; /* used without a flag id */
    s32 blink;
    Vec3 pos;
    Vec3 unk4C;
    Vec3 lampPos;
    SVec rot;
    SVec unk6C;
    SVec unk74;
    s16 height;
    s16 state; /* 0: down, 1: rises, 2: up, 3: sinks */
    Matrix matrix;
    Resource models[3];

    Lifter(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Lifter();
    s32 IsOn();
};

extern "C"
{
Lifter* func_800E2534(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
ModelData* func_800E25AC(Resource* model);
}

#endif /* GL_11_LIFTER_H */
