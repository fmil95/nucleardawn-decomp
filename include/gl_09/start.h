#ifndef GL_09_START_H
#define GL_09_START_H

#include "game.h"
#include "main/stage.h"

/* Let an enemy that waits appear */
#define START_ENEMY(n) START_ENEMY2(n, 1)
#define START_ENEMY2(n, count) \
    if (D_800CA2E4->func_8006393C(n, count, 1))   \
    {                                             \
        D_800CA2E4->func_80063A48(n, 0); \
    }

/* Enemies and items of the car, with and without the guards */
extern "C"
{
void func_800E55E8(void);
void func_800E61A8(void);
}

#endif /* GL_09_START_H */
