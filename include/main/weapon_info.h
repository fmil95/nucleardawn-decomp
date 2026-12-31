#ifndef MAIN_WEAPON_INFO_H
#define MAIN_WEAPON_INFO_H

#include "game.h"

struct WeaponInfo
{
    s16 damage[3]; /* easy, normal, hard */
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s8 strength; /* a stronger attack replaces another one */
    s8 unk0D;
    s16 muzzle[3]; /* position in the hand */
    s16 cases[3];  /* position of the bullet cases */
    s16 speed;     /* of the bullet */
    s32 unk1C;     /* kind of the damage motion */
    s32 unk20;
};

extern WeaponInfo D_800CBE30[];

#endif /* MAIN_WEAPON_INFO_H */
