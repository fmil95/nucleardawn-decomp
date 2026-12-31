#ifndef ENEMY_EZAKO_R_H
#define ENEMY_EZAKO_R_H

/* Enemy that plays a scene until a flag is set (eZR) */

#include "main/enemy.h"

class Ezako_R : public Enemy
{
public:
    enum State { eZR_Geki, eZR_Default, eZR_Dead };

    s16 unk2A0;
    s16 state;
    s16 wait;
    s16 unk2A6;
    s32 range;
    s16 unk2AC;
    s16 unk2AE;
    s16 unk2B0;
    s16 unk2B2;
    s16 unk2B4;
    s16 gekiNo;
    s16 flag; /* starts the walk to another place, -1: none */
    s16 unk2BA;

    Ezako_R(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_R() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_R_H */
