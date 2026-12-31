#ifndef ENEMY_EZAKO_A_OUT_SIT_H
#define ENEMY_EZAKO_A_OUT_SIT_H

/* Enemy that attacks outdoors, sitting at first */

#include "main/enemy.h"

class Ezako_A_OutSit : public Enemy
{
public:
    enum State { eZAo_Default, eZAo_Sit, eZAo_Search, eZAo_Return, eZAo_Jump, eZAo_Door, eZAo_Dead, eZAo_Debug };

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

    Ezako_A_OutSit(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_A_OutSit() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_A_OUT_SIT_H */
