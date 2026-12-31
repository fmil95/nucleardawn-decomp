#ifndef ENEMY_EZAKO_DNT_H
#define ENEMY_EZAKO_DNT_H

/* Guard at a door: waits until it is called or sees the player, and does actions along its route (eZDNt) */

#include "main/enemy.h"

class Ezako_DNt : public Enemy
{
public:
    enum State { eZDNt_Default, eZDNt_Guard, eZDNt_Attack, eZDNt_Dead };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s32 lostTime;
    s16 range0;
    s16 range1;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;
    s16 naviIndex; /* next action of the route */
    s16 unk2BE;
    s16 unk2C0;
    s16 unk2C2;
    s16 unk2C4;
    s16 isAlone; /* not called by the others */
    s32 alarmed;
    const char** words;

    Ezako_DNt(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_DNt() {}

    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_DNT_H */
