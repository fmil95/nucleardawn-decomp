#ifndef MAIN_BULLET_H
#define MAIN_BULLET_H

#include "game.h"
#include "main/trail.h"

/* Shot of a weapon (main executable) */
class Bullet : public Task
{
public:
    Collider* owner;
    s16 unk20;
    s16 maxSteps;
    s16 angle; /* of the shots that turn */
    s16 range;
    u8 unk28[4];
    s16 hitKind;
    s16 weapon;
    s32 alive;
    s32 unk34;
    Resource model;
    s16 steps;
    s16 unk42;
    s32 drawn;
    s32 unk48;
    s16 area;
    s16 speed;
    Matrix matrix;
    s32 pri;

    Bullet(Matrix m, s32 area, s32 weapon, Collider* owner, u32 model); /* func_800C213C */
    virtual s32 Update();
    virtual ~Bullet(); /* func_800C279C */
    virtual void Move();
    virtual void Reset();
    virtual void DrawTrail();
    virtual void func_800C24B8(); /* draw */

    s16 func_800C256C(); /* kind of the thing that was hit, -1: nothing */
};

#endif /* MAIN_BULLET_H */
