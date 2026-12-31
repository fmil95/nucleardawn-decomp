#ifndef ENEMY_EZAKO_E14_H
#define ENEMY_EZAKO_E14_H

/* Enemy that patrols and attacks, variant with a knife (eZE14) */

#include "main/enemy.h"

class Ezako_E14 : public Enemy
{
public:
    enum State { eZE14_Default, eZE14_Search, eZE14_Return, eZE14_Dead, eZE14_NearCheck };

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

    Ezako_E14(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_E14() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_E14_H */
