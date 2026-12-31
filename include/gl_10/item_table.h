#ifndef GL_10_ITEM_TABLE_H
#define GL_10_ITEM_TABLE_H

#include "game.h"

/* Neither table is used by the overlay itself, so the meaning is a guess */
struct ItemPlace
{
    u8 unk00;
    u8 no;
    s16 unk02;
    s16 x;
    s16 y;
    s16 z;
};

extern u8 D_800DE418[3][4];
extern ItemPlace D_800DE424[9];

#endif /* GL_10_ITEM_TABLE_H */
