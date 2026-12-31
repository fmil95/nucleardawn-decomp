#ifndef MAIN_ROTOR_H
#define MAIN_ROTOR_H

#pragma interface

#include "game.h"
#include "main/stage.h"
#include "main/drop_arm.h"

struct RotorInfo
{
    u32 models[2];
    s16 pos[3];
    s16 rot[3];
    s32 unk14;
    ObjectView* views;
};

extern RotorInfo D_800CF6E8[];
extern s16 D_800CF758; /* speed */

/* Two blades that turn around a platform */
class Rotor : public Task
{
public:
    enum { eTurning, eStopped, eTurned };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    Vec3 pos;
    SVec rot;
    s16 angle;
    s16 bladeAngle;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    Matrix matrix;
    Resource models[3];
    Platform* platform;

    Rotor(SpawnParam* param, Task* parent, u32 id); /* func_800B65E4 */
    virtual s32 Update(); /* func_800B6880 */
    s32 func_800B6BFC();  /* state */
    virtual ~Rotor(); /* func_800B6C80 */
};

extern "C" Rotor* func_800B6D58(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);

#endif /* MAIN_ROTOR_H */
