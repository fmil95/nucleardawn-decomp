#ifndef MAIN_VECTOR_TOOLS_H
#define MAIN_VECTOR_TOOLS_H

#include "game.h"

/* Directions and distances between two points; the plain ones ignore the height */
extern "C"
{
s32 func_8008F880(ShortPos from, ShortPos to);    /* direction */
s32 func_8008F8C8(ShortPos* a, ShortPos* b);      /* squared distance */
s32 func_8008F900(Vec3 from, Vec3 to);            /* angle up or down */
s32 func_8008F974(Vec3 from, Vec3 to);            /* direction */
s32 func_8008F9B0(Vec3* a, Vec3* b);              /* squared distance */
s32 func_8008F9E8(Vec3* a, Vec3* b);              /* distance */
}

#endif /* MAIN_VECTOR_TOOLS_H */
