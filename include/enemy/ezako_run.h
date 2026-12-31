#ifndef ENEMY_EZAKO_RUN_H
#define ENEMY_EZAKO_RUN_H

/* Enemy that only runs along its path and disappears */

#include "main/enemy.h"

class Ezako_Run : public Enemy
{
public:
    enum { eModeRun, eModeDead };

    s16 unk2A0;
    s16 mode;
    s16 wait;
    s16 unk2A6;
    s16 unk2A8;
    s16 unk2AA;
    s16 unk2AC;
    s16 unk2AE;
    s16 unk2B0;

    Ezako_Run(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_Run() {}

    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_RUN_H */
