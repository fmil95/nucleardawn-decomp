#ifndef ENEMY_EZAKO_EB_H
#define ENEMY_EZAKO_EB_H

/* Enemy that shoots when it sees the player in its range; the name is a guess, from the text "EbDamage" */

#include "main/enemy.h"

class Ezako_Eb : public Enemy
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
    u8 unk2BC[6];
    s16 homeArea;
    s32 homeAngle;
    SVec homePos;
    s32 unk2D0;

    Ezako_Eb(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_Eb() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_EB_H */
