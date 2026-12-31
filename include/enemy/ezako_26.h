#ifndef ENEMY_EZAKO_26_H
#define ENEMY_EZAKO_26_H

/* Enemy that takes part in an event before it attacks; type 26 */

#include "main/enemy.h"

class Ezako_26 : public Enemy
{
public:
    s32 unk2A0;
    s32 unk2A4;
    s32 unk2A8;
    s16 wait;
    u16 unk2AE; /* 2: was hit, 4: event started, 8: event is over */
    s32 state;
    FastParam* event;
    s32 unk2B8;

    Ezako_26(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_26() {}

    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_26_H */
