#ifndef ENEMY_EZAKO_SS_H
#define ENEMY_EZAKO_SS_H

/* Enemy that stays at its place: sits, or watches from behind a corner */

#include "main/enemy.h"

class Ezako_SS : public Enemy
{
public:
    enum State
    {
        eZSS_Start,
        eZSS_Default,
        eZSS_Search,
        eZSS_3,
        eZSS_Shoot,
        eZSS_Rolling,
        eZSS_Door,
        eZSS_Attack,
        eZSS_Box, /* hits a box that is in the way */
        eZSS_Dead,
        eZSS_10
    };
    enum Dir { eEsdLeft, eEsdRight, eEsdSit };

    s32 unk2A0;
    s32 wait;
    s32 unk2A8;
    s16 unk2AC;
    s16 unk2AE;
    s16 state;
    s16 unk2B2;
    s16 step;
    s16 unk2B6;
    s16 angle;
    s16 dir;
    s16 unk2BC;
    s16 unk2BE;
    s16 unk2C0;
    s16 unk2C2;
    s16 checkBox;
    s16 checkBoxTime;
    s16 unk2C8;
    s16 unk2CA;
    s16 unk2CC;

    Ezako_SS(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_SS() {}

    s32 CheckBox(); /* is there a box in front? */

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_SS_H */
