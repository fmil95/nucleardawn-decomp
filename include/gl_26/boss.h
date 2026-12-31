#ifndef GL_26_BOSS_H
#define GL_26_BOSS_H

#include "main/enemy.h"
#include "gl_26/glow.h"
#include "gl_26/rock.h"
#include "gl_26/shot.h"

struct FloorPos
{
    s16 x;
    s16 z;
};

/* Boss of the stage; shoots with both hands and makes the ceiling fall down */
class Boss : public Enemy
{
public:
    enum State { DECIDE, ANGRY, HIT, REST };
    enum Zone { NEAR, MIDDLE, FAR, OUTSIDE };
    enum Action
    {
        NONE,
        WALK,      /* to the next point of its way */
        GO_BACK,
        TURN,      /* to the player */
        LOOK,      /* along the hall */
        SHOOT_UP,  /* rocks fall on the player */
        SHOOT_BOTH,
        SHOOT_FAN,
        SHOOT_AT,
        SHOOT_NEAR,
        SHOOT_NEAR2,
        STRIKE
    };

    s32 nearRange;
    s32 middleRange;
    s32 farRange;
    s32 delay;
    s32 shots;
    s16 wait;
    s32 zone; /* distance to the player */
    s32 unk2BC;
    s32 state;
    s32 lastState;
    s32 olderState;
    Matrix hands[2];
    Vec3 goals[2]; /* of the shots */
    Vec3 playerPos;
    s32 playerArea;
    FastParam goal;
    u8 unk338[4];
    s16 place; /* on its way */
    u32 action;
    s16 rockTime;
    s32 rockKind; /* 0: over the player, 1: over the boss */
    s16 hand;
    s16 side;
    s16 anger;
    Glow* glows[2];
    s16 glowTime[2];

    Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Boss();

    virtual s32 Think(s32 no, Command* cmd);
    virtual s32 func_800A4F30(s32 no);
    virtual s32 func_800A6B14(s32 no, Command* cmd);
    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 func_800A770C(s32 no, Command* cmd);
    virtual s32 func_800A8264(s32 weapon);
    virtual s32 func_800A7CF0(s32);
    virtual s32 func_800A6F30(s32 no, Command* cmd);
    virtual s32 func_800A455C();

    s32 ShootUp(s32 no, Command* cmd);
    s32 ShootBoth(s32 no, Command* cmd);
    s32 ShootFan(s32 no, Command* cmd);
    s32 ShootAt(s32 no, Command* cmd);
    s32 Strike(s32 no, Command* cmd);
    void DrawGlows();
    void UpdateRocks();
    s32 CanShoot(s32 action);
};

#endif /* GL_26_BOSS_H */
