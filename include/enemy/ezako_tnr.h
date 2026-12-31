#ifndef ENEMY_EZAKO_TNR_H
#define ENEMY_EZAKO_TNR_H

/* Guard that turns to the player before it attacks (eZTnr) */

#include "main/enemy.h"

class Ezako_Tnr : public Enemy
{
public:
    enum State { eZTnr_Default, eZTnr_Move, eZTnr_Attack = 3, eZTnr_Search, eZTnr_Return, eZTnr_Door, eZTnr_Dead };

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

    Ezako_Tnr(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_Tnr() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_TNR_H */
