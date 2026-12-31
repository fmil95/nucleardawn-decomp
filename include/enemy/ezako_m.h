#ifndef ENEMY_EZAKO_M_H
#define ENEMY_EZAKO_M_H

/* Enemy that stays at its place, looks for the player and shoots */

#include "main/enemy.h"

class Ezako_M : public Enemy
{
public:
    enum { eModeDefault, eModeSearch, eModeAttack, eModeReturn, eModeSetPosition, eModeDead, eModeDebug };

    s16 unk2A0;
    s16 unk2A2;
    s16 unk2A4;
    s16 unk2A6;
    u8 unk2A8[0xA];
    s16 mode;
    s16 wait;
    s16 unk2B6;
    Vec3 homePos;
    s16 lostLimit;
    s16 range;
    s16 homeSector;
    s16 shots;
    s16 shotWait;
    s16 attack; /* 1: standing, 2: moves */
    s16 volley1;
    s16 volley0;

    Ezako_M(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_M() {}

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_M_H */
