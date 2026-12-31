#ifndef GL_07_CONSOLE_H
#define GL_07_CONSOLE_H

#include "game.h"
#include "main/stage.h"

/* Console of the main system */
class Console : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource models[2];

    Console(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Console();
};

extern "C"
{
Console* func_800E1FC0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E2038(Resource* model);
}

#endif /* GL_07_CONSOLE_H */
