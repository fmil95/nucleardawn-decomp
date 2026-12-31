#ifndef ENEMY_EZAKO_13_H
#define ENEMY_EZAKO_13_H

/* Enemy that waits, follows the player and returns to its place */

#include "main/enemy.h"

class Ezako_13 : public Enemy
{
public:
    s32 unk2A0;
    s32 unk2A4;
    s32 unk2A8;
    s16 wait;
    s16 lostTime;
    s16 lostLimit;
    u16 unk2B2; /* 1: careful, 2: was hit */
    s32 state;
    s16 unk2B8;
    s16 route[2];
    s16 homeArea;
    s32 homeAngle;
    SVec homePos;
    s32 unk2CC;

    Ezako_13(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_13() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_13_H */
