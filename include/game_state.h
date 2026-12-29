#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "common.h"

#define GAME_STATE_MAGIC 0x44464732 /* "2GFD" */

/* Start of the memory. It stays when the game starts the program of the other disc */
struct GameState {
    enum { eStart, eOtherDisc, eLoaded };

    u32 magic;
    s8 oldDisc;
    s8 disc;
    s8 restart;      /* why the program started */
    u8 check[0xF9];  /* 0, 1, 2, ... */
    u8 save[0x2000]; /* flags */
};

extern s32 D_800C5628;    /* language */
extern char* D_800C562C[]; /* program of each disc */
extern GameState* D_800C5634;

#endif /* GAME_STATE_H */
