#ifndef MAIN_NEW_GAME_H
#define MAIN_NEW_GAME_H

#include "game.h"

/* Items at the start: nine that are carried and two in the box. An item is its number << 8 and the count */
struct StartItems {
    u16 items[11];
};

/* For each difficulty and the second game */
struct StartTable {
    StartItems first[4];
    StartItems second[4]; /* of the other player */
};

extern StartTable D_800C81D0;

extern "C" void func_8003EE20(s32 mission, s32 level);

#endif /* MAIN_NEW_GAME_H */
