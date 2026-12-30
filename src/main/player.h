#ifndef MAIN_PLAYER_H
#define MAIN_PLAYER_H

#pragma interface

/* The player. The other files see it as the struct Player of game.h */

#include "human.h"
#include "body_effect.h"

/* Mark on what the player can hit */
class TargetMark : public Task {
public:
    s32 time;
    ColliderBase* target; /* NULL: none */
    BodyEffect* effect;
    Vec3 pos;
    SVec size;

    TargetMark(Task* parent, s32 id); /* func_80086894 */
    virtual s32 Update();             /* func_800867F4 */
    virtual ~TargetMark();            /* func_8008682C */
    void func_800866C8();             /* draw */
    s32 func_800867E0(ColliderBase* other); /* it is the target */

    ColliderBase* GetTarget() {
        ColliderBase* result = NULL;

        if (target != NULL) {
            s32 kind = target->kind;

            if (kind == 2 || kind == 3) {
                result = target;
            }
        }
        return result;
    }
};

class MainPlayer : public Human {
public:
    enum { SPEED = 8 }; /* of the steps to a place */

    s32 unk1C4;
    s32 unk1C8;
    s32 weapon;
    s32 unk1D0;
    s32 state; /* flags */
    s32 action;
    s32 unk1DC;
    s32 unk1E0;
    u8 unk1E4[0x78];
    TargetMark* mark;

    s32 func_800868F8(ColliderBase* other);                /* it is the target */
    s16 func_80086A1C(s32 toArea, Vec3* to, s16 part);     /* turn to a place, returns what is left */
    s32 func_80086B34(Vec3* to);                           /* one step to a place, 1: it is there */
    s32 func_80086C74(s16 angle);                          /* turn, 1: finished */
    void func_80086D00();
    void func_80086D14();
    s32 func_800877FC();
    void func_80087834(s16 n);
};

#endif /* MAIN_PLAYER_H */
