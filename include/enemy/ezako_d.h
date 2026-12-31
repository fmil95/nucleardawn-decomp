#ifndef ENEMY_EZAKO_D_H
#define ENEMY_EZAKO_D_H

/* Enemy that follows a route and attacks (eZD) */

#include "main/enemy.h"

class Ezako_D : public Enemy
{
public:
    enum State { eZD_Default, eZD_Search, eZD_Dead = 5, eZD_StepBack };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s16 unk2AC;
    s16 unk2AE;
    s16 unk2B0;
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;
    s16 unk2BC;
    s16 unk2BE;
    s16 unk2C0;

    Ezako_D(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_D() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_D_H */
