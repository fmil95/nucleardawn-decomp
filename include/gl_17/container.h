#ifndef GL_17_CONTAINER_H
#define GL_17_CONTAINER_H

#include "game.h"
#include "main/stage.h"

/* Container that stands on top of the hatch at first */
class Container : public Task
{
public:
    SpawnParam param;
    Platform* platform;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;


    Container(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Container();
    void SetPlace();
};

extern "C"
{
Container* func_800DD424(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800DD49C(Resource* model);
}

#endif /* GL_17_CONTAINER_H */
