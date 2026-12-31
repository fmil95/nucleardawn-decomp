#ifndef MAIN_BREAKABLE_H
#define MAIN_BREAKABLE_H

#pragma interface

#include "game.h"
#include "main/stage.h"

struct BreakableInfo
{
    u32 model;
    s32 brokenModel; /* -1: none */
    s16 x, y, z;
    s16 rot[3];
    s16 width;
    s16 height;
    u32 isSolid : 1;
    s32 unk18 : 1;
    s32 priOffset : 14;
};

extern BreakableInfo D_800CF8A4[];

/* Thing that blows up when its flag is set */
class Breakable : public Task
{
public:
    enum { eWhole, eBlast, eFalling, ePieces = 10, eEnd = 99 };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 pri;
    s32 state;
    s32 unk3C;
    s32 unk40;
    s32 flags; /* used without a flag id */
    s32 speed;
    s32 isBroken;
    s32 unk50;
    s32 brokenModel;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;
    Collider* collider;

    Breakable(SpawnParam* param, Task* parent, u32 id); /* func_800B817C */
    virtual s32 Update(); /* func_800B84C8 */
    s32 func_800B9128();  /* must it break? */
    virtual ~Breakable(); /* func_800B9170 */
};

extern "C"
{
Breakable* func_800B9218(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);
void* func_800B9290(Resource* model);
}

#endif /* MAIN_BREAKABLE_H */
