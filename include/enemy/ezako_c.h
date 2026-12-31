#ifndef ENEMY_EZAKO_C_H
#define ENEMY_EZAKO_C_H

/* Enemy that guards a door and attacks (eZC) */

#include "main/enemy.h"

class Ezako_C : public Enemy
{
public:
    enum State { eZC_Start, eZC_Default, eZC_Search, eZC_Return, eZC_Door, eZC_Attack, eZC_Dead };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s32 unk2AC;
    s16 unk2B0;
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 target[2];
    s16 unk2BC; /* was hit */
    s16 unk2BE;
    s16 unk2C0;

    Ezako_C(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_C() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_C_H */
