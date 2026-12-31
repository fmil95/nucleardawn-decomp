#ifndef GL_24_FIREBALL_H
#define GL_24_FIREBALL_H

#include "gl_24/fire.h"

/* Height of the floor of an area between two places */
struct FloorHeight
{
    s16 area; /* -1: end */
    s16 min;
    s16 max;
    s16 side;
    s16 middle;
};

extern FloorHeight D_800E9440[];

/* Burning shot that runs along the floor and leaves smaller ones behind */
class Fireball : public Task
{
public:
    s16 time;
    s16 scale;
    s16 children;
    s16 area;
    s16 maxSpeed;
    s16 speed;
    s16 weapon;
    s16 hitKind;
    s32 unk2C;
    s32 alive;
    Matrix matrix;
    Matrix start;
    Collider* owner;
    Vec3 lastPos;
    Fire* fire;
    s32 steps;

    Fireball(Matrix m, s16 area, Collider* owner, s16 children, s16 maxSpeed, s16 scale);
    virtual s32 Update();
    virtual ~Fireball();
    virtual void DrawFire();
    virtual void Move();

    s32 CheckHit(); /* kind of the thing that was hit, -1: nothing */
};

#endif /* GL_24_FIREBALL_H */
