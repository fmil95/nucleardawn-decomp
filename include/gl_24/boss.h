#ifndef GL_24_BOSS_H
#define GL_24_BOSS_H

#include "main/enemy.h"
#include "main/fading_body.h"
#include "gl_24/fireball.h"
#include "gl_24/flame.h"

inline s32 Abs(s32 n) { return n >= 0 ? n : -n; }

/* Part of an area; the arena has rows of them with two sides */
struct Place
{
    s16 area; /* -1: end */
    s16 firstSector;
    s16 lastSector;
    s16 sector; /* to walk to */
};

/* Boss of the stage; it has a flame thrower and throws fireballs */
class Boss : public Enemy
{
public:
    enum State { DECIDE, WALK, SHOOT, HIT, REST };
    enum Action { NONE, APPROACH, MOVE, STAND, FLAME, FIREBALL, EVADE, STOP };

    s32 nearRange;
    s32 flameRange;
    s32 middleRange;
    s32 farRange;
    s16 turnSpeed;
    s16 wait;
    s32 zone; /* distance to the player */
    u8 unk2B8[4];
    s32 wave;
    s32 canShoot;
    u32 waveAngle;
    u16 mode; /* 1: crouched */
    s32 state;
    Matrix muzzle;
    FadingBody* body;
    Flame* flame;
    FastParam goal;
    u8 unk2FC[4];
    s32 action;
    s32 delay;

    Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Boss();

    virtual s32 Think(s32 no, Command* cmd);
    virtual s32 func_800A4F30(s32 no);
    virtual s32 func_800A6F30(s32 no, Command* cmd);
    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 func_800A770C(s32 no, Command* cmd);
    virtual s32 func_800A8264(s32 weapon);
    virtual s32 func_800A455C();

    s32 GetRow(s32 area, s32 sector); /* -1: none */
    Place GetWay(s32 area, s32 sector);
    void Explode(s32);

    s32 IsBackArea(s32 area);
    s32 CanShoot();
    s32 GetTurn();
    s32 GetSide(s32 area);
    s32 GetFirstRow(s32 area);
};

inline s32 GetSector(Boss* boss) { return boss->sector; }

#endif /* GL_24_BOSS_H */
