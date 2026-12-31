#ifndef GL_15_AREA_TABLE_H
#define GL_15_AREA_TABLE_H

#include "main/stage.h"

struct ModelPlace
{
    u32 model;
    s16 x;
    s16 y;
    s16 z;
    s16 unk0A;
    u8 unk0C[4];
    s32 unk10;
};

/* Placement of the parts of the two floors of the car */
extern const ModelPlace D_800E8830[2];
extern const AreaPlace D_800E8858[12];

#endif /* GL_15_AREA_TABLE_H */
