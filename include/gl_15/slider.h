#ifndef GL_15_SLIDER_H
#define GL_15_SLIDER_H

#include "game.h"
#include "main/stage.h"

/* Slides back and forth until something is in its way */
class Slider : public Task
{
public:
    SpawnParam param;
    Platform* collider;
    s16 unk34;
    s32 phase;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;
    Vec3 offset;

    Slider(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Slider();
};

extern "C"
{
Slider* func_800E60A4(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E611C(Resource* model);
}

#endif /* GL_15_SLIDER_H */
