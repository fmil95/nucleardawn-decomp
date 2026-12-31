#ifndef ENEMY_EZAKO_DOG_H
#define ENEMY_EZAKO_DOG_H

/* Guard dog (eZDog) */

#include "main/enemy.h"

struct EnemyModel
{
    u8 unk00[0x38];
    Vec3 offset;
};

class Ezako_Dog : public Enemy
{
public:
    enum State { eZDog_Default, eZDog_Away, eZDog_Door, eZDog_Return, eZDog_Dead };

    s32 unk2A0;
    s32 state;
    s32 wait;
    Voice* voice;
    s16 unk2B0; /* distance of the attack */
    s16 unk2B2;
    s16 attackCount;
    s16 targetSector;
    s16 unk2B8;
    s16 unk2BA;
    s16 unk2BC;
    s16 homeSector;

    Ezako_Dog(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_Dog()
    {
        Voice* v = voice;

        if (v != NULL)
        {
            v->~Voice();
            free3(v);
        }
    }

    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);
    virtual s32 func_800A8264(s32 weapon)
    {
        switch (weapon)
        {
        case 0:
        case 1:
        case 2:
        case 3:
            func_800566C4(0x210, 0);
            /* fallthrough */
        case 4:
        case 5:
        case 6:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            func_800566C4(0x228, 0);
            break;
        case 19:
            break;
        }
    }
    s32 StartMove(Command* cmd);
};

#endif /* ENEMY_EZAKO_DOG_H */
