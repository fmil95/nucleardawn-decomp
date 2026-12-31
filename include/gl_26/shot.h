#ifndef GL_26_SHOT_H
#define GL_26_SHOT_H

#include "main/enemy.h"
#include "gl_26/burst.h"
#include "main/bullet.h"
#include <libgte.h>

/* Shot of the boss; flies to a place and explodes there */
class Shot : public Bullet
{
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
