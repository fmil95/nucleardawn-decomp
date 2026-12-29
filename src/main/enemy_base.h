#ifndef MAIN_ENEMY_BASE_H
#define MAIN_ENEMY_BASE_H

#pragma interface

/* Base class of the enemies. The overlays see it as in enemy.h */

#include "human.h"
#include "enemy_parts.h"

extern "C" {
s16 func_80058AD8(); /* next voice */
s32 func_80058BAC(); /* a free frame to look for the player */
void func_80058B48(s32 slot);
}

/* How an enemy starts */
struct EnemySpawn {
    s16 action;
    s16 unk02;
    u16 no; /* order */
    s16 param;
    s16 unk08;
    s16 state;
    s16* data;
    s16 sightAngle;
    s16 nearSight; /* it notices the player in all directions */
    s16 sight;
    s16 turnSpeed;
    s8 aim; /* how fast it aims better */
    s8 slot;
    u16 item; /* it leaves behind, 0xFFFF: none */
    u16 itemLevels; /* bit for each difficulty */
    s16 guardTime; /* after a hit */
    const char** lastWords;
};

class Enemy : public Human {
public:
    enum { LIST_END = 0x7FFF }; /* of the points of a route */
    enum { RUN_WAIT = 1, RUN_TURN = 5, RUN_MOVE = 9 };

    s32 unk1C4;
    EnemySpawn spawn;
    s16 action; /* running one */
    s16 unk1EE;
    Command command;
    s16 aim; /* how likely it hits */
    s8 unk1FE;
    s16 guard; /* it can't be hit, -1: always */
    s16 guardTime;
    LineHit seen; /* what is between it and the player */
    s16 distance;  /* to the player */
    s16 sightDistance; /* to the player, -1: not in sight */
    s16 playerTurn; /* angle from its own direction */
    s16 playerAngle;
    s16 obstacle; /* between it and the player, -1: none */
    s16 damage; /* last hit */
    s16 damageWeapon;
    s16 damageAngle;
    void* unk240;
    s16 sightScale;
    s8 awareness; /* how well it sees the player */
    s8 isDead;
    s16 unk248;
    s16 voiceNo;
    s32 unk24C;
    /* several uses */
    s32 work0;
    s32 work1;
    s32 work2;
    s32 work3;
    /* of each action */
    s32 unk260;
    s32 damageStep;
    s32 unk268;
    s32 deathStep;
    s32 itemStep;
    s32 patrolStep;
    s32 unk278;
    s32 idleNo;
    s32 lookStep;
    s32 routeNo;
    s32 crouchStep;
    s32 unk28C;
    s32 turnNo;
    s32 attackStep;
    s16 moveNo;
    s16 turnTime;
    u16 attackNo;

    Enemy(const EnemySpawn* newSpawn, HumanInfo* newInfo, EnemyParam* newParam, Task* parent, u32 id);
    virtual ~Enemy();
    virtual s32 func_80056814();                    /* func_800A54A4: choose the action and carry it out */
    /* actions: they return the next one. command->state 0: not finished */
    virtual s32 func_800A8458(s32 no, Command* cmd);
    virtual s32 func_800A8398(s32 no, Command* cmd); /* wait */
    virtual s32 func_800A5A2C(s32 no, Command* cmd); /* look around */
    virtual s32 func_800A5BC8(s32 no, Command* cmd); /* walk */
    virtual s32 func_800A682C(s32 no, Command* cmd); /* crouch */
    virtual s32 func_800A6A10(s32 no, Command* cmd); /* jump */
    virtual s32 func_800A6B14(s32 no, Command* cmd); /* hit */
    virtual s32 func_800A8390(s32 no, Command* cmd);
    virtual s32 func_800A6CB0(s32 no, Command* cmd); /* turn */
    virtual s32 func_800A6F30(s32 no, Command* cmd); /* shoot */
    virtual s32 func_800A7314(s32 no, Command* cmd); /* die */
    virtual s32 func_800A770C(s32 no, Command* cmd); /* leave the item behind */
    virtual s32 func_800A783C(s32 no, Command* cmd); /* patrol */
    virtual s32 func_800A8388(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);         /* func_800A8468: next action */
    virtual s32 func_800A7CF0(s32 weapon);           /* muzzle flash */
    virtual s32 func_800A7EC0(s32 count);            /* blood */
    virtual s32 func_800A8264(s32 weapon);           /* sound of a hit */
    virtual s32 func_800A455C();                     /* what is between it and the player, -1: nothing */
    virtual void func_800A4B98(s32 weapon, s32 mode);/* shoot at the player */
    virtual s32 func_800A4F30(s32 no);               /* check the hits */

    s32 func_800A41AC(s16 range, s16 nearRange, s16 maxAngle); /* distance to the player, -1: not in sight */
    s32 func_800A47E4(s32 weapon);          /* how likely the player is hit */
    s32 func_800A493C(HitInfo* hit);        /* motion of the death */
    s32 func_800A510C(s32 weapon);          /* how well it sees the player */
    s32 func_800A5208(s32 to, s32 area);    /* angle to a part of an area */
    s16* func_800A8470(s32 list, s32 no);   /* number of a list of the spawn data */
    s32 func_800A8500();                    /* what the player is doing */
    s32 func_800A8598(s32 angle);           /* angle within -0x800 to 0x800 */
};

inline s32 Enemy::func_800A8388(s32 no, Command* cmd) { return no; }
inline s32 Enemy::func_800A8390(s32 no, Command* cmd) { return no; }

inline s32 Enemy::func_800A8398(s32 no, Command* cmd) {
    if (no != action || idleNo != cmd->no) {
        moveMode = 0;
        switch (cmd->no) {
        case 0:
            func_8005423C(2, -1);
            break;
        case 1:
            func_8005423C(cmd->unk02, -1);
            break;
        }
    }
    if (awareness >= 2) {
        cmd->state = 1;
    } else {
        cmd->state = 0;
    }
    idleNo = cmd->no;
    return no;
}

inline s32 Enemy::func_800A8458(s32 no, Command* cmd) {
    cmd->state = 1;
    return no;
}

inline s32 Enemy::Think(s32 no, Command* cmd) { return no; }

inline s32 Enemy::func_800A8598(s32 angle) {
    if (angle > 0x800) {
        angle = func_800A8598(angle - 0x1000);
    } else if (angle < -0x800) {
        angle = func_800A8598(angle + 0x1000);
    }
    return angle;
}

inline Enemy::~Enemy() {
    func_80058B48(spawn.slot);
    if (unk240 != NULL) {
        free3(unk240);
    }
}

#endif /* MAIN_ENEMY_BASE_H */
