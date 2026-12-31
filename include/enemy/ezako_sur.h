#ifndef ENEMY_EZAKO_SUR_H
#define ENEMY_EZAKO_SUR_H

/* Guard that is surprised by the player and talks before it shoots (eZSUR) */

#include "main/enemy.h"

class Ezako_SUR : public Enemy
{
public:
    enum State { eZSUR_Start, eZSUR_Default, eZSUR_Happy, eZSUR_Door, eZSUR_Runaway, eZSUR_Attack, eZSUR_Dead, eZSUR_Arrive };

    s32 unk2A0;
    s32 state;
    s16 wait;
    s16 unk2AA;
    s16 unk2AC;
    s16 unk2AE;
    s16 unk2B0; /* distance of the attack */
    s16 unk2B2;
    s16 unk2B4; /* it recognizes the player in this distance */
    u8 unk2B6[6];
    s16 unk2BC;
    s16 unk2BE;
    s16 unk2C0;
    s16 isHappy;
    s16 surprise; /* 1: looks at the player */
    s16 unk2C6;
    s16 shouted;
    const char** happyWords;
    const char** surpriseWords;
    const char** lastWords;
    s32 unk2D8;
    s16 deadStep;
    s16 blinkCount;
    s16 blinkWait;
    s16 blinkTime;

    Ezako_SUR(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_SUR() {}

    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_SUR_H */
