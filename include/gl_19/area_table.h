#ifndef GL_19_AREA_TABLE_H
#define GL_19_AREA_TABLE_H

#include "main/stage.h"

/* Placement of the doors of the church */
struct DoorPlace
{
    u8 unk00[4];
    s16 x;
    s16 y;
    s16 z;
    s16 unk0A;
    u8 unk0C[4];
    s16 sounds[2];
};

extern const DoorPlace D_800E4618[13];

#endif /* GL_19_AREA_TABLE_H */
