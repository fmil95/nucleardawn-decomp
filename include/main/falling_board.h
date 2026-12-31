#ifndef MAIN_FALLING_BOARD_H
#define MAIN_FALLING_BOARD_H

#pragma interface

#include "game.h"
#include "main/stage.h"

struct FallingBoardInfo
{
    u32 model;
    s16 x, y, z;
    s16 rot[3];
};

extern FallingBoardInfo D_800CFEE0[];

/* It drops to the floor and then falls on its side */
class FallingBoard : public Task
{
public:
    enum { eWaiting, eDropping, eDropped, eTipping, eTipped, eEnd };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 state;
    s32 flags; /* used without a flag id */
    s32 speed;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;

    FallingBoard(SpawnParam* param, Task* parent, u32 id); /* func_800BA380 */
    virtual s32 Update(); /* func_800BA4BC */
    s32 func_800BAB24();  /* must it fall? */
    virtual ~FallingBoard(); /* func_800BAB6C */
};

extern "C"
{
FallingBoard* func_800BABD0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);
ModelData* func_800BAC48(Resource* model);
}

#endif /* MAIN_FALLING_BOARD_H */
