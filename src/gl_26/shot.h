#ifndef GL_26_SHOT_H
#define GL_26_SHOT_H

#include "enemy.h"
#include "burst.h"
#include <libgte.h>

/* Bright line that follows a shot */
class Trail {
public:
    u8 unk00[0x9C];

    Trail(s32, s32 area); /* func_800C280C */
    ~Trail();             /* func_800C31CC */
    void* operator new(size_t size) { return malloc3(size); }
    void func_800C3100(s32 pri, Matrix m, s32); /* draw */
};

/* Shot of a weapon (main executable) */
class Bullet : public Task {
public:
    Collider* owner;
    s16 unk20;
    s16 maxSteps;
    u8 unk24[8];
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

/* Shot of the boss; flies to a place and explodes there */
class Shot : public Bullet {
public:
    Trail* trail;
    s32 kind;
    Vec3 target;
    s32 hasTarget;
    Vec3 lastPos;
    LineHit hit;
    s16 near;  /* passed the camera */
    s32 time;
    u8 unkCC[4];

    Shot(Matrix* m, s16 area, Collider* owner, s32 kind, Vec3* target, s32 time);
    virtual s32 Update();
    virtual ~Shot();
    virtual void Move();
    virtual void Reset();
    virtual void DrawTrail();

    s32 CheckHit(); /* kind of the thing that was hit, -1: nothing */
};

#endif /* GL_26_SHOT_H */
