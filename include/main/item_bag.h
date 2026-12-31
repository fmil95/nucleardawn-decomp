#ifndef MAIN_ITEM_BAG_H
#define MAIN_ITEM_BAG_H

#include "game.h"

/* What the player carries: 9 places with the number of the item << 8 and its count */
extern "C"
{
s32 func_8008C454(s32 item);                      /* can the item be used here */
void func_8008C564(void);                         /* use one of the selected item */
s32 func_8008C618(s32 item);                      /* use one; result: how many are left */
s32 func_8008C6E4(s32 item);                      /* count, -1: none */
void func_8008C798(s32 item, s32 count);          /* put in the selected place */
s32 func_8008C848(s32 a, s32 b, s32 c, s32 d);    /* set the items that the place needs */
}

#endif /* MAIN_ITEM_BAG_H */
