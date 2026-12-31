#ifndef ENEMY_EZAKO_28_H
#define ENEMY_EZAKO_28_H

/* Enemy that follows the player from the start; type 28 */

#include "main/enemy.h"

class Ezako_28 : public Enemy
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

    Ezako_28(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_28() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_28_H */
