#ifndef MAIN_COLORS_H
#define MAIN_COLORS_H

#include "game.h"

/* Setting of four bytes that is stored in the saved game */
struct Setting {
    u8 values[4];
};

extern Setting D_800C74E0; /* default */
extern Setting D_800C74E4; /* current */

extern "C" {
void func_8002B368(Setting* out);      /* get */
void func_8002B38C(const Setting* in); /* set */
void func_8002B3B0();                  /* reset */
}

#endif /* MAIN_COLORS_H */
