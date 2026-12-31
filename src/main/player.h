#ifndef MAIN_PLAYER_H
#define MAIN_PLAYER_H

#pragma interface

/* The player. The other files see it as the struct Player of game.h */

#include "human.h"
#include "body_effect.h"
#include "weapon.h"
#include "player_weapon.h"
#include "fading_body.h"
#include "skin.h"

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
};

struct PlayerClothes;

class MainPlayer : public Human {
public:
    enum { SPEED = 8 }; /* of the steps to a place */

    s32 unk1C4;
    s32 unk1C8;
    s32 frames; /* counts them */
    s32 unk1D0;
    s32 state; /* flags */
    s32 action;
    s32 unk1DC;
    s32 unk1E0;
    s32 unk1E4;
    s32 unk1E8;
    s32 time; /* in the step */
    s32 step; /* of the action */
    const u16* unk1F4; /* motions of the direction */
    s32 unk1F8;
    s16 power;   /* of the buttons, to get up again */
    s16 hand;    /* what it holds, -1: nothing */
    s16 unk200;
    s16 unk202;
    s16 unk204;
    s16 unk206;
    s16 nextArea;
    s16 nextAngle;
    Vec3 nextPos;
    s16 routeAngle;
    Vec3 routePos;
    u8 unk228[0x20];
    s8 unk248;
    s8 unk249;
    s16 unk24A;
    ColliderBase* unk24C;
    PlayerWeapon* gun;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    s16 unk25A;
    TargetMark* mark;
    s8 unk260;
    ColliderBase* unk264;
    Voice* voice2;
    s16 lockTime; /* <0: until it is unlocked */
    s32 lockedMode;
    s16 unk274;
    s16 damageLight;    /* the body is red for this time */
    FadingBody* body;   /* pictures of the clothes */
    s16 unk27C;
    s16 unk27E;
    s32 unk280;
    ColliderBase* box;  /* it can push */
    s32 unk288;
    s32 unk28C;
    s32 unk290;
    s16 unk294;
    s16 unk296;
    s16 unk298;
    s16 routeIndex;
    s16 routeStart;
    s32 route;
    s16 unk2A4;
    Skin* skin;
    s32 unk2AC;
    s32 unk2B0;
    s32 unk2B4;

    MainPlayer(EnemyParam* newParam, Task* parent, u32 id); /* func_80080008 */
    void func_800803AC(struct PlayerClothes* clothes);      /* change the clothes */
    void func_80080630(Vec3* out);                          /* where it aims from */
    s32 func_8008691C(s32 area, Vec3* from, s16 angle, ColliderBase** target, s16* found); /* look for a target */
    s32 func_80084A14(s32 area, Vec3* from, s16 angle, s16 distance, s16 width, ColliderBase** target, s16* found);
    s32 func_80086D28(s32 area, Vec3* from, s16 angle, const s16 range, const s16 width, ColliderBase** found); /* look for a thing to use */
    s32 func_80086E3C();                                    /* start to climb */
    s32 func_80086F40();                                    /* it is at a place with a route */
    s32 func_80086FEC(s16 angle, s16 distance);             /* push the box */
    s32 func_80084DEC(); /* damage; 1: motion, -1: dead */
    void func_80085220(s32 no); /* effect of the damage */
    void func_80085A04(ColliderBase* target, s32 area, Vec3* from, s32 weaponNo, s32 isHit); /* attack */
    void func_80085DB8(s32 weaponNo, Matrix* place); /* effects of a shot */
    void func_80080E80(); /* choose the mode and do its action */
    void func_80081708(); /* walk and shoot */
    void func_800868F0(); /* nothing */
    s32 func_800841E0(s32 no);                              /* it can climb down there */
    ColliderBase* func_800844FC();                          /* the box in front, NULL: none */
    ColliderBase* func_800847B0();                          /* somebody to talk to */
    s32 func_800848B0();                                    /* 1: a ladder, 2: a door */
    ColliderBase* func_800857E0();                          /* somebody with the back to it */
    s16 func_800862BC(s32 ground, s32 foot, s32 kind);      /* sound of a step */
    s16 func_800863D4(s32 no, s32 foot, s32 unused);                  /* sound of a motion */
    s32 func_80086508();                                    /* direction to the nearest part of the area */
    /* the actions */
    void func_800824D0(); /* dead */
    void func_80082800();
    void func_800829A8();
    void func_80082AF8();
    void func_80082EFC();
    void func_80083044();
    void func_800831B4();
    void func_800832F4();
    void func_80083418();
    void func_80083538();
    void func_80083674();
    void func_800837A4();
    void func_800838D4();
    void func_80083A04();
    void func_80083B88();
    void func_80083D4C();
    void func_80083EAC();
    void func_80083FF4();
    void func_8008704C();
    void func_80087144();
    void func_800871B4();
    void func_800872B4();
    void func_80087380();
    void func_80087418();
    void func_8008748C();
    void func_80087584();
    void func_80087714(s16 angle, s16 start, s32 newRoute, s16 newArea);
    virtual s32 func_80056814(); /* func_800806F8 */
    virtual s32 func_800567F4(); /* func_80087644 */
    virtual ~MainPlayer(); /* func_80087860 */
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
