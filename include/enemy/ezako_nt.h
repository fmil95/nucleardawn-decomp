#ifndef ENEMY_EZAKO_NT_H
#define ENEMY_EZAKO_NT_H

/* Guard that calls the others when it notices the player (eZNt) */

#include "main/enemy.h"

class Ezako_Nt : public Enemy
{
public:
    enum State { eZNt_Default, eZNt_Guard, eZNt_Attack, eZNt_Dead };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s32 unk2AC;
    s16 unk2B0;
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;
    s16 unk2BC;
    s16 unk2BE;
    s16 unk2C0;
    s32 alarmed;
    const char** words;

    Ezako_Nt(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_Nt() {}

    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_NT_H */
