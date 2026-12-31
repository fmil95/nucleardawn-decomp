#ifndef MAIN_DROP_ARM_H
#define MAIN_DROP_ARM_H

#pragma interface

#include "game.h"
#include "main/stage.h"

/* What is seen of an object from each map: < 1: used as the view, else the area it is in */
struct ObjectView
{
    s16 area;
    s16 flags;
};

struct DropArmInfo
{
    u32 models[2];
    Vec3 pos;
    s16 rot[3];
    ObjectView* views;
};

extern DropArmInfo D_800CF620[];

/* Heavy arm that falls and hurts who stands below */
class DropArm : public Task
{
public:
    enum { eFalling, eRaised, eDown };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 speed;
    s32 flags; /* used without a flag id */
    Vec3 pos;
    SVec rot;
    s16 angle;
    s16 rodAngle;
    s16 unk54;
    s16 unk56;
    Matrix matrix;
    Resource models[2];
    Platform* platform;

    DropArm(SpawnParam* param, Task* parent, u32 id); /* func_800B5B0C */
    virtual s32 Update(); /* func_800B5D68 */
    s32 func_800B6410();  /* state */
    virtual ~DropArm(); /* func_800B6494 */
};

extern "C" DropArm* func_800B656C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);

#endif /* MAIN_DROP_ARM_H */
