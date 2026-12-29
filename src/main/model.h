#ifndef MAIN_MODEL_H
#define MAIN_MODEL_H

#include "game.h"

#pragma interface

/* The matrix of the GTE */
struct GteMatrix {
    static void func_8004F498(const Vec3* v); /* move it */
    static void func_8004F4D0(MATRIX* m);     /* multiply it */
    static void func_8004F53C(const Vec3* v); /* move it by a long vector */
};

extern "C" Model* func_8004ECC4(Model* model, MATRIX* view); /* matrices of the models below it, on the screen */

#endif /* MAIN_MODEL_H */
