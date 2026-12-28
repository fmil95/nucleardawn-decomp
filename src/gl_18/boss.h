#ifndef GL_18_BOSS_H
#define GL_18_BOSS_H

#include "enemy.h"
#include "prim.h"

/* Shots of an enemy that fly in a fixed direction */
class SpreadShot : public Task {
public:
    u8 unk1C[0xE8];

    SpreadShot(Matrix* m, s32 area, s32 weapon, Collider* self, s32 angle, s32 kind); /* func_800C0DA0 */
    virtual s32 Update();
    virtual ~SpreadShot();
};

/* Boss of the freight train; shoots from the containers of car 2 */
class Boss : public Enemy {
public:
    enum Mode { eBb_None = -1, eBb_Default = 0, eBb_SideWinder = 3, eBb_Hard = 6, eBb_Strike, eBb_Chase };

    s32 goal; /* part of the car to walk to */
    s32 ownSector;
    s32 playerSector;
    s32 ownSide;
    s32 playerSide;
    s16 unk2B4;
    u8 unk2B6[2];
    s16 ringRow; /* way around the containers */
    s16 ringNo;
    s16 area; /* part of the way */
    FastParam way;
    s16 aimTime;
    s16 shots;
    s16 blocked; /* times that something was between the boss and the player */
    s16 mWaitWork;
    s16 frame;
    s16 mode;
    s16 lastAction;
    s16 mGuru;
    s16 anger; /* the player was seen shooting */
    s16 patience;
    s16 maxAnger;
    s32 unk2D8;
    s16 stayTime;
    s16 staySide;
    s16 unk2E0;
    s16 hitTime;
    s16 mSideAreaTime;
    s16 nextAction;
    s16 shootStep;
    s16 pause;
    s16 shootAngle;
    u8 unk2EE[0xA];
    LinePrim lines[2];

    Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Boss();

    virtual s32 Think(s32 no, Command* cmd);
    virtual s32 func_800A6B14(s32 no, Command* cmd);
    virtual s32 func_800A6F30(s32 no, Command* cmd);
    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 func_800A770C(s32 no, Command* cmd);

    s32 Shoot(Command* cmd);
    s32 CheckSideArea();
    s32 GetNextSector();
    void Fire();
};

#endif /* GL_18_BOSS_H */
