#ifndef GL_15_START_H
#define GL_15_START_H

#include "game.h"
#include "main/stage.h"

/* Let an enemy that waits appear */
#define START_ENEMY(n) \
    if (D_800CA2E4->func_8006393C(n, 1, 1))   \
    {                                         \
        D_800CA2E4->func_80063A48(n, 0); \
    }

extern "C"
{
/* Place the enemies of each floor */
void func_800E6128(void); /* lower floor */
void func_800E6C9C(void); /* upper floor */
}

#endif /* GL_15_START_H */
