#ifndef GL_14_START_H
#define GL_14_START_H

#include "game.h"

/* Let an enemy that waits appear */
#define START_ENEMY(n) \
    if (D_800CA2E4->func_8006393C(n, 1, 1))   \
    {                                         \
        D_800CA2E4->func_80063A48(n, 0); \
    }

/* Enemies and items of both floors */
extern "C"
{
void func_800E549C(void);
void func_800E5F54(void);
}

#endif /* GL_14_START_H */
