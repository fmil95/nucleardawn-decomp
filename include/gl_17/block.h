#ifndef GL_17_BLOCK_H
#define GL_17_BLOCK_H

#include "game.h"
#include "main/stage.h"

/* Obstacle that disappears with its flag */
class Block : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;
    Collider* collider;


    Block(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Block();
    s32 IsHidden();
};

extern "C"
{
Block* func_800DD888(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800DD900(Resource* model);
}

#endif /* GL_17_BLOCK_H */
