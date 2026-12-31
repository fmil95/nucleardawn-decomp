#ifndef ENEMY_EZAKO_RA_H
#define ENEMY_EZAKO_RA_H

/* Machine that hangs from the ceiling or drives on the floor (eZRA) */

#include "main/enemy.h"

class Ezako_RA : public Enemy
{
public:
    enum State
    {
        eZRA_Default,
        eZRA_Search,
        eZRA_Return,
        eZRA_Door,
        eZRA_Dead,
        eZRA_Jump,
        eZRA_Fall,
        eZRA_Explode
    };

    u8 unk2A0[8];
    s32 state;
    s32 wait;
    s32 range;
    s32 aimed;
    s16 shots;
    s16 unk2BA;
    s32 floorY;
    s16 floorAngle;
    s16 fallSpeed;
    s16 unk2C4;
    s16 ceilingY; /* 0: on the floor */
    s16 unk2C8;
    Voice* voice;
    s16 moving;
    s16 looksBack;

    Ezako_RA(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_RA()
    {
        Voice* v = voice;
        if (v != NULL)
        {
            v->~Voice();
            free3(v);
        }
    }

    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 func_800A7EC0(s32 count);
    virtual s32 func_800A8264(s32 weapon)
    {
        switch (weapon)
        {
        case 0: case 1: case 2: case 3:
            func_800566C4(0x212, 0);
            break;
        case 4: case 5: case 6: case 9: case 10: case 11: case 12:
            func_800566C4(0x25, 0);
            break;
        }
    }
    virtual s32 func_800A4F30(s32 no);

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* ENEMY_EZAKO_RA_H */
