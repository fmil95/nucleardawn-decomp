#ifndef ENEMY_EZAKO_RP_H
#define ENEMY_EZAKO_RP_H

/* Big enemy that turns on its place and shoots (eZRP) */

#include "main/enemy.h"

class Ezako_RP : public Enemy
{
public:
    enum State
    {
        eZRP_Default,
        eZRP_Search,
        eZRP_Return,
        eZRP_Door,
        eZRP_Dead,
        eZRP_5,
        eZRP_ATTACK_TIMEATTACK,
        eZRP_ATTACK_SETNAVIPOINT,
        eZRP_ATTACK_THISPOISITION
    };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s32 range;
    s16 unk2B0;
    s16 unk2B2;
    s16 headAngle;
    s16 angleMode;
    s16 routePoint;
    s16 route[2];
    s16 unk2BE;
    Vec3 basePos;
    s16 unk2CC;
    s16 unk2CE;
    s16 unk2D0;
    Voice* voice;
    s16 unk2D8;
    s16 unk2DA;

    Ezako_RP(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Ezako_RP()
    {
        if (voice != NULL)
        {
            D_800CA2E4->func_80063E08(voice);
            Voice* v = voice;
            if (v != NULL)
            {
                v->~Voice();
                free3(v);
            }
        }
    }

    void AimAtPlayer();

    virtual s32 func_800A6B14(s32 no, Command* cmd);
    virtual s32 func_800A6F30(s32 no, Command* cmd);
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

/* Not members: the overlay holds no copies of them, and it would of members */
inline s32 IsInSight(Ezako_RP* enemy, s32 weapon)
{
    s32 result = 0;

    if (abs(enemy->headAngle) < D_800CBE30[weapon].unk08)
    {
        result = enemy->unk204.Exists();
    }
    return result;
}

inline void CalcHeadAngle(Ezako_RP* enemy)
{
    enemy->headAngle = enemy->angle.vy;
    if (enemy->headAngle > 0x800) enemy->headAngle -= 0x1000;
    if (enemy->headAngle < -0x800) enemy->headAngle += 0x1000;
    enemy->headAngle -= enemy->unk234;
    if (enemy->headAngle > 0x800) enemy->headAngle -= 0x1000;
    if (enemy->headAngle < -0x800) enemy->headAngle += 0x1000;
}

#endif /* ENEMY_EZAKO_RP_H */
