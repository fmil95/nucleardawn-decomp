#ifndef MAIN_SHOT_ACCEL_H
#define MAIN_SHOT_ACCEL_H

#pragma interface

#include "game.h"

/* Shot that gets faster, like a rocket */
class ShotAccel : public Task
{
public:
    Collider* owner;
    s32 unk20;
    s16 unk24[3];
    s16 range;
    s16 unk2C[2];
    s16 hitKind;
    s16 weapon;
    s32 alive;
    s32 unk38;
    Resource model;
    s32 steps;
    s32 unk48[3];
    s16 area;
    s16 speed;
    s16 accel;
    s16 maxSpeed;
    Matrix matrix;
    Vec3 start;
    Vec3 last;
    s32 pri;

    ShotAccel(Matrix* m, s32 newArea, s32 newWeapon, Collider* newOwner, u32 newModel); /* func_800AB88C */
    virtual s32 Update(); /* func_800ABFA4 */
    virtual ~ShotAccel() {} /* func_800AC084 */
    virtual void Move() /* func_800ABF44 */
    {
        func_80045E88(&matrix, 0, 0, speed);
        if (speed < maxSpeed)
        {
            speed += accel;
        }
    }
    virtual void Reset(); /* func_800AC070 */
    virtual void DrawTrail() {} /* func_800ABED8 */
    virtual void DrawModel() /* func_800ABEE0 */
    {
        if (steps >= 6)
        {
            Vec3 pos;

            matrix.GetTrans(&pos);
            model.GetModel();
            pri = 0;
        }
    }

    s32 FindHit(); /* func_800ABA84: kind of the thing that was hit, -1: nothing */
};

#endif /* MAIN_SHOT_ACCEL_H */
