#ifndef MAIN_PLAYER_H
#define MAIN_PLAYER_H

#pragma interface

/* The player. The other files see it as the struct Player of game.h */

#include "human.h"
#include "body_effect.h"
#include "weapon.h"

/* What the player holds, found by its number */
struct HandInfo {
    u8 no;
    u8 unk01[2];
    u8 unk03;
    u8 unk04;
    u8 unk05[2];
};

extern "C" {
s32 func_8007DA38(s32 no); /* HandInfo::unk03 */
s32 func_8007DA78(s32 no); /* HandInfo::unk04 */
}

/* The weapon of the player and its ammunition; the light of struct Player */
class PlayerWeapon {
public:
    enum { SLOTS = 8 };

    u8 unk00[2];
    u8 count;
    u8 unk03;
    s32 unk04;
    u16* slots; /* kind << 8 | count */
    s32 unk0C;
    u8* unk10; /* 800 bytes of D_800CC698 */
    struct {
        u8 unk00[0x20];
        u8 weapons[1]; /* number, 0x80: flag */
    }* unk14;
    WeaponInfo* info;
    u8 no;
    u8 flag;

    PlayerWeapon(s32 a, s32 b, s32 c, u16* newSlots); /* func_8007D9E0 */
    void func_8007D6FC(u16* slot, s32 newCount);      /* set the count */
    u16* func_8007D74C(s32 kind);                      /* find the slot, NULL: none */
    void func_8007D794(s32 kind);                      /* store the count */
    void func_8007D8C8(s32 index);                    /* take a weapon */

    static void SetSlot(u16* slot, s32 kind, s32 count) { *slot = kind << 8 | count; }
};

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
    u8 unk1E4[8];
    s32 time; /* in the step */
    s32 step; /* of the action */
    u8 unk1F4[0x68];
    TargetMark* mark;
    u8 unk260[0x14];
    s16 unk274;
    u8 unk276[0x2E];
    s16 unk2A4;
    s32 unk2A8;
    s32 unk2AC;

    s32 func_800868F8(ColliderBase* other);                /* it is the target */
    s16 func_80086A1C(s32 toArea, Vec3* to, s16 part);     /* turn to a place, returns what is left */
    s32 func_80086B34(Vec3* to);                           /* one step to a place, 1: it is there */
    s32 func_80086C74(s16 angle);                          /* turn, 1: finished */
    void func_80086D00();
    void func_80086D14();
    void func_80087278();         /* counts the time of the step */
    void func_80087794(s32 no);   /* start something else */
    s32 func_800877FC();
    void func_80087834(s16 n);
};

#endif /* MAIN_PLAYER_H */
