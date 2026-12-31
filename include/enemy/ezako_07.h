#ifndef ENEMY_EZAKO_07_H
#define ENEMY_EZAKO_07_H

/* Enemy that waits behind a cover and leaves it to shoot; type 7 */

#include "main/enemy.h"

class Ezako_07 : public Enemy
{
public:
    s32 unk2A0;
    s32 unk2A4;
    s32 unk2A8;
    s16 unk2AC;
    s16 unk2AE;
    s16 chance; /* to stand up */
    s16 wait;
    s16 flag; /* starts the walk to another place */
    s16 moved;
    s16 hideTime;
    s16 shots;
    u16 unk2BC; /* 1: crouched, 2: was hit */
    s32 state;
    s32 unk2C4;
    s16 homeArea;
    s32 homeAngle;
    SVec homePos;
    s16 checkTime;
    LineHit hit;
    s32 sight; /* 0: nothing in front of the player */
    s32 unk30C;

    Ezako_07(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_07() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_07_H */
