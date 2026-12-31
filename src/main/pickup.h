#ifndef MAIN_PICKUP_H
#define MAIN_PICKUP_H

#pragma interface

#include "game.h"
#include "effect.h"
#include "flag_table.h"
#include "play_camera.h"
#include "hit_table.h"

/* What each kind of pickup looks like */
struct PickupInfo {
    u8 unk00;
    u8 glow; /* 1, 2: the effect it has */
    s16 unk02;
    u32 model;
};

extern const PickupInfo D_800CDC5C[];
extern u32 D_800CDC58; /* bank of the models */
extern u32 D_800CDE80; /* model of the other kinds */

/* Thing that can be picked up */
class Pickup : public Task {
public:
    enum { eStageItem = 0x44 }; /* the kinds from here on are not in the table */
    enum { eStill = 1, eHidden = 2, eNoCollider = 4, eTurns = 8, eBreaks = 16, eInFront = 32 };

    Matrix matrix;
    Vec3 pos;
    SVec rot;
    s16 area;
    s16 count;
    s8 isTaken;
    s8 kind;
    s16 unk56;
    s32 time;
    s32 pri; /* -2: not known yet */
    u32 flag;
    s32 state;
    u32 modelId;
    Resource model;
    SpotCollider* spot;
    u8 glow;

    Pickup(s32 newArea, Vec3* newPos, SVec* newRot, s32 newKind, s32 newCount, s32 newFlag, s32 newState); /* func_8007F768 */
    virtual s32 Update();  /* func_8007FA70 */
    virtual ~Pickup();     /* func_8007FF08 */
    void func_8007FC50();  /* draw */
    s32 func_8007FE58();   /* 1: it broke */
    s32 func_8007FE98();   /* 1: somebody took it */
};

#endif /* MAIN_PICKUP_H */
