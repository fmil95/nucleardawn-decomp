#ifndef MAIN_LIFT_GATE_H
#define MAIN_LIFT_GATE_H

#pragma interface

#include "game.h"
#include "main/stage.h"
#include "hit_table.h"

struct LiftGateInfo
{
    u32 models[2];
    u32 shape; /* of the walls */
    s16 pos[3];
    s16 rot[3];
    s32 area; /* its walls are the ones of this area */
    s16 sound;
    s16 endSound;
    u32 opensOnce : 1;     /* it stays closed or open after that */
    u32 isDrawnBehind : 1; /* while it closes */
};

extern LiftGateInfo D_800CF760[];
extern s32 D_800CF880; /* added to the depth while it closes */

/* Gate that goes up while its flag is set, with a lamp */
class LiftGate : public Task
{
public:
    enum { eStuck = -1, eClosed, eOpening, eOpen, eClosing };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    s32 blink;
    Vec3 pos;
    SVec rot;
    s16 height;
    s16 state;
    s16 wait;
    s16 sound;
    s16 endSound;
    Voice voice;
    Matrix matrix;
    Resource models[2]; /* gate, lamp */
    AreaCollider* collider;
    s32 isDrawnBehind;

    LiftGate(SpawnParam* param, Task* parent, u32 id); /* func_800B7260 */
    virtual s32 Update(); /* func_800B7644 */
    void func_800B7A58(Matrix* m); /* move the walls */
    s32 func_800B7C98(); /* is it open? */
    virtual ~LiftGate(); /* func_800B7CE0 */
};

extern "C"
{
LiftGate* func_800B7DB0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);
ModelData* func_800B7E28(Resource* model);
}

#endif /* MAIN_LIFT_GATE_H */
