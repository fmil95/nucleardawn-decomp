#ifndef ENEMY_EZAKO_A_OUT_H
#define ENEMY_EZAKO_A_OUT_H

/* Enemy that attacks outdoors */

#include "main/enemy.h"

class Ezako_A_Out : public Enemy
{
public:
    enum State { eZAo_Default, eZAo_Search, eZAo_Return, eZAo_Jump, eZAo_Door, eZAo_Dead, eZAo_Debug };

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
    s32 unk2C0;

    Ezako_A_Out(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_A_Out() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_A_OUT_H */
