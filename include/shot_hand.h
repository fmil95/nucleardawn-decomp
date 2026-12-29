#ifndef SHOT_HAND_H
#define SHOT_HAND_H

#pragma interface

#include "bullet.h"

inline void DebugPrint(s32 x, s32 color, const char* format, ...);

/* Hand grenade: it bounces and rolls until its time is over */
class ShotHand : public Bullet {
public:
    ColliderBase* body;
    s16 direction;
    SVec turn;
    Vec3 pos;
    s16 fall;       /* speed */
    s16 height;     /* up is negative */
    s16 bounced;    /* off a wall */
    s16 soundTime;  /* until the next sound */
    s16 isOutside;  /* it left the area: no more walls */
    Trail* trail;
    s32 time;       /* -1: it exploded */

    /* func_800AC7C4 */
    ShotHand(Matrix* m, s16 newHeight, s16 newDirection, s16 newArea, s16 newWeapon, Collider* newOwner, u32 newModel);
    virtual s32 Update() { /* func_800AD388 */
        DebugPrint(64, 0xFF, "Bomb Timer %d\n", time);
        Move();
        func_800C24B8();
        DrawTrail();
        return time < 0 ? 2 : 0;
    }
    virtual ~ShotHand() { /* func_800AD42C */
        delete body;
        delete trail;
    }
    virtual void Move();   /* func_800ACB50 */
    virtual void Reset() { /* func_800AD420 */
        time = 0;
        drawn = 0;
    }
    virtual void DrawTrail() {} /* func_800AD380 */
};

#endif /* SHOT_HAND_H */
