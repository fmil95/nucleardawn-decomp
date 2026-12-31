#ifndef MAIN_GTE_MOVE_H
#define MAIN_GTE_MOVE_H

#include "game.h"

/* The matrix of the GTE */
struct GteMatrix
{
    static void func_8004F498(const Vec3* v); /* move it */
    static void func_8004F4D0(MATRIX* m);     /* multiply it */
    static void func_8004F53C(const Vec3* v); /* move it by a long vector */
};

#endif /* MAIN_GTE_MOVE_H */
