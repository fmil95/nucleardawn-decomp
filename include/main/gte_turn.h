#ifndef MAIN_GTE_TURN_H
#define MAIN_GTE_TURN_H

/* Changes of the matrix that the GTE has */

#include "game.h"

extern "C"
{
void func_8002F5D0(s32 x, s32 y, s32 z);              /* set the rotation, x is the last one */
void func_8002F8E4(s32 x, s32 y, s32 z);              /* the same, y is the last one */
void func_8002FBF8(MATRIX* m);                        /* multiply by a rotation */
void func_8002FCD0(s32 x, s32 y, s32 z);              /* move in the space of the matrix */
void func_8002FDD8(s32 angle, MATRIX* out);           /* rotation turned around x */
void func_8002FF50(s32 angle, MATRIX* out);           /* around y */
void func_800300C4(s32 angle, MATRIX* out);           /* around z */
void func_80030238(s32 x, s32 y, s32 z, MATRIX* out); /* by angles, y is the last one */
void func_80030670(s32 x, s32 y, s32 z, MATRIX* out); /* the same, x is the last one */
void func_80030AC0(s32 sin, s32 cos, MATRIX* out);    /* around y */
void func_80030B4C(s32 x, s32 y, s32 z, s32* out);    /* transform a point */
void func_80030C58(s32 x, s32 y, s32 z, s32* out);    /* only turn it */
void func_80030D58(MATRIX* m);                        /* set the inverse */
void func_80030E24(MATRIX* m);                        /* set the inverse of the rotation */
void func_80030E78();                                 /* invert the rotation */
}

#endif /* MAIN_GTE_TURN_H */
