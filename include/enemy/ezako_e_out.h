#ifndef ENEMY_EZAKO_E_OUT_H
#define ENEMY_EZAKO_E_OUT_H

/* Enemy outside of the train cars (eZEoo) */

#include "main/enemy.h"

class Ezako_E_Out : public Enemy
{
public:
    enum State { eZEoo_Default, eZEoo_Search, eZEoo_Return, eZEoo_Jump, eZEoo_Door, eZEoo_Dead, eZEo_Debug };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s16 unk2AC; /* attack range */
    s16 unk2AE;
    s16 unk2B0; /* frames without thinking */
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;
    s16 unk2BC;
    s16 unk2BE;
    s16 unk2C0;
    s16 unk2C2;
    s16 unk2C4;
    s16 unk2C6;

    Ezako_E_Out(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_E_Out() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_E_OUT_H */
