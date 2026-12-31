#ifndef ENEMY_EZAKO_GEKI6_H
#define ENEMY_EZAKO_GEKI6_H

/* Enemy that walks through a room, runs to a switch and then attacks (eZGeki6) */

#include "main/enemy.h"

class Ezako_Geki6 : public Enemy
{
public:
    enum State
    {
        eZGeki6_MoveInRoom,
        eZGeki6_SearchInRoom,
        eZGeki6_ActionSwitch,
        eZGeki6_Attack,
        eZGeki6_MoveToPlayer,
        eZGeki6_NearCheck,
        eZGeki6_StepBack,
    };

    s16 unk2A0;
    s16 state;
    s16 isWaiting; /* the enemy waited at the end of its way */
    s32 wait;
    s16 way[2]; /* point to walk to, end */
    s16 unk2B0;
    s16 unk2B2;
    s16 range0;
    s16 range1;
    s16 isHit;
    s16 unk2BA;
    s16 unk2BC;

    Ezako_Geki6(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_Geki6() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_GEKI6_H */
