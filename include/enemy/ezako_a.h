#ifndef ENEMY_EZAKO_A_H
#define ENEMY_EZAKO_A_H

/* Enemy that patrols and attacks (eZA) */

#include "main/enemy.h"

class Ezako_A : public Enemy
{
public:
    enum State { eZA_Default, eZA_Search, eZA_Return, eZA_NearCheck, eZA_Door, eZA_Dead, eZA_6 };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s16 unk2AC;
    s16 unk2AE;
    s16 unk2B0;
    s16 unk2B2;
    s16 unk2B4;
    u8 unk2B6[2];
    s16 unk2B8;
    s16 unk2BA;

    Ezako_A(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_A() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_A_H */
