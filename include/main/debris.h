#ifndef MAIN_DEBRIS_H
#define MAIN_DEBRIS_H

#pragma interface

#include "game.h"

struct DebrisFrame
{
    s8 model; /* -1: delete it, -2: it is not drawn, 0: start again */
    s8 time;
};

struct DebrisKind
{
    const DebrisFrame* frames;
    s16 scale;
    s16 speed;
};

extern DebrisKind D_800CEEBC[];

/* Animated model that is thrown and bounces off the floor */
class Debris : public Task
{
public:
    s32 pri; /* -1: not drawn */
    s32 scale;
    s32 kind;
    s16 area;
    s16 wait;
    s16 frame;
    s16 bounces;
    s16 order;
    s16 age;
    Vec3 pos;
    Vec3 speed;
    SVec turn;
    Matrix matrix;
    Resource model;

    Debris(Task* parent, u32 id, Matrix* m, s32 newKind, s32 newPri, s32 newArea); /* func_800B3504 */
    virtual s32 Update(); /* func_800B3780 */
    virtual ~Debris();    /* func_800B3CA0 */
};

#endif /* MAIN_DEBRIS_H */
