#ifndef MAIN_BOOT_PICTURES_H
#define MAIN_BOOT_PICTURES_H

#include "game.h"

/* One of the pictures while the game starts: up to two halves side by side */
struct BootPicture
{
    s32 x : 12;
    s32 y : 12;
    u32 mode : 8;         /* of the colors: 0-2: 4, 8, 16 bits */
    u_long* files[2];     /* TIM, NULL: no second half */
};

extern "C" BootPicture D_800D9800[];

#endif /* MAIN_BOOT_PICTURES_H */
