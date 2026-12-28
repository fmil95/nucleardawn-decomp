#ifndef GL_23_BOSS_H
#define GL_23_BOSS_H

#include "enemy.h"

/* Shots of an enemy that fly in a fixed direction */
class SpreadShot : public Task {
public:
    u8 unk1C[0xE8];

    SpreadShot(Matrix* m, s32 area, s32 weapon, Collider* self, s32 angle, s32 kind); /* func_800C0DA0 */
    virtual s32 Update();
    virtual ~SpreadShot();
};

/* Boss of the stage; runs along the cars and shoots from cover */
class Boss : public Enemy {
public:
    enum Mode { eBb_Default, eBb_DamageMode, eBb_2, eBb_3 };
    /* Part of the way; Bef: this side of the train, Aft: the other side */
    enum Position {
        ePos_Start,
        ePos_CarNo4_Bef,
        ePos_CarNo5_Bef,
        ePos_CarNo6_Bef,
        ePos_CarNo6_Aft,
        ePos_CarNo5_Aft,
        ePos_CarNo4_Aft,
        ePos_End
    };
    enum Jump { NONE, JUMP, TURN };

    u8 unk2A0[4];
    s32 mode;
    s32 unk2A8;
    s32 goal; /* part of the area to walk to */
    s16 lastSector;
    u8 unk2B2[6];
    s16 routeIndex;
    s16 position;
    FastParam way;
    s16 jumpArea;
    s16 jumpSector;
    s16 jump;
    s16 jumpAgain;
    u8 unk2C8[2];
    s16 shots;
    s16 damaged;
    s16 bursts; /* left to shoot */
    s16 maxBursts;
    s16 surprised; /* has shot at the player who came near */
    s32 mWaitWork;
    s16 stuckTime;
    u8 unk2DA[2];
    s32 frame;
    s16 unk2E0;
    u8 unk2E2[2];
    s32 shootStep;
    u8 unk2E8[4];

    Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Boss();

    virtual s32 Think(s32 no, Command* cmd);
    virtual s32 func_800A6A10(s32 no, Command* cmd);
    virtual s32 func_800A6B14(s32 no, Command* cmd);
    virtual s32 func_800A6F30(s32 no, Command* cmd);
    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 func_800A770C(s32 no, Command* cmd);

    s32 Shoot(Command* cmd);
    s32 ThinkDamage(s32 no, Command* cmd);
    s32 GetNextSector();
    s32 Fire();
    s32 IsStuck();

};

#endif /* GL_23_BOSS_H */
