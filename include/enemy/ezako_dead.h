#ifndef ENEMY_EZAKO_DEAD_H
#define ENEMY_EZAKO_DEAD_H

/* Enemy that pretends to be dead when it is hit (eZDead) */

#include "main/enemy.h"

class Ezako_Dead : public Enemy
{
public:
    enum State { eZDead_Start, eZDead_Default, eZDead_Door, eZDead_Attack, eZDead_Fake, eZDead_Dead };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s32 unk2AC;
    s16 fake; /* 0: not yet, 1: lies, 2: stands up */
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;

    Ezako_Dead(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_Dead() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_DEAD_H */
