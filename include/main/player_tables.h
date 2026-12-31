#ifndef MAIN_PLAYER_TABLES_H
#define MAIN_PLAYER_TABLES_H

#include "game.h"

/* The place in front of the player where a box can be */
struct BoxPlace
{
    s16 height;
    s16 distance;
    s16 range;
};

/* The tables that player.cpp and player_actions.cpp share: they were one source, the tables come after its vtables */
extern const s16 D_80017F84[4]; /* power of a button, for each level */
extern const s8 D_80017F8C[2][2]; /* speed to turn */
extern const SVec2 D_80017F90[2][2]; /* height and distance of the places to climb down */
extern const BoxPlace D_80017FA0[2];
extern const s16 D_80017FAC[4];
extern const s16 D_80017FB4[4]; /* time without damage after a hit, for each level */

#endif /* MAIN_PLAYER_TABLES_H */
