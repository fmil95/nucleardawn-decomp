#ifndef GL_17_AREA_TABLE_H
#define GL_17_AREA_TABLE_H

#include "game.h"

/* Placement of the parts of the hangar */
struct AreaPlace {
    u8 unk00[4];
    s16 x;
    s16 y;
    s16 z;
    s16 no;
    s16 unk0C[2];
};

extern const AreaPlace D_800DDDE0[3];

#endif /* GL_17_AREA_TABLE_H */
