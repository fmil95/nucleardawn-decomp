#ifndef MAIN_MAP_PLACES_H
#define MAIN_MAP_PLACES_H

#include "common.h"

/* Picture and name of a place */
struct MapPlace
{
    s16 image; /* files */
    s16 pack;
    u32 texture;
    const char* name;
};

/* The code of the map sees the table as constant; func_800B1E7C fills it when the program starts */
#if defined(PLATFORM_PC) && !defined(MAP_PLACES_SOURCE)
extern struct MapPlace D_800D8A0C[31]; /* a compiler may leave out what is written to a constant */
#elif !defined(MAP_PLACES_SOURCE)
extern const struct MapPlace D_800D8A0C[31];
#endif

#endif /* MAIN_MAP_PLACES_H */
