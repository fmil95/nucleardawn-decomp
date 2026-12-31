#ifndef ENEMY_EZAKO_27_H
#define ENEMY_EZAKO_27_H

/* Enemy that waits, follows the player and returns to its place; type 27 */

#include "main/enemy.h"

class Ezako_27 : public Enemy
{
public:
    s32 unk2A0;
    s32 unk2A4;
    s32 unk2A8;
    s16 unk2AC;
    s16 wait;
    s16 lostTime;
    s16 lostLimit;
    u16 unk2B4; /* 1: careful, 2: was hit */
    s32 state;
    s16 unk2BC;
    s16 route[2];
    s16 homeArea;
    s32 homeAngle;
    SVec homePos;
    s32 unk2D0;

    Ezako_27(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_27() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_27_H */
