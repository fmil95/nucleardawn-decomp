#ifndef ENEMY_EZAKO_E26_H
#define ENEMY_EZAKO_E26_H

/* Enemy that patrols and attacks, variant that changes its shots (eZE); type 26 */

#include "main/enemy.h"

class Ezako_E26 : public Enemy
{
public:
    enum State { eZE_Default, eZE_Search, eZE_Return, eZE_Dead, eZE_NearCheck };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s16 unk2AC;
    s16 unk2AE;
    s16 unk2B0;
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 isQuick; /* the last shots were single ones */
    s16 unk2BA;
    s16 unk2BC;
    s16 unk2BE;

    Ezako_E26(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_E26() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_E26_H */
