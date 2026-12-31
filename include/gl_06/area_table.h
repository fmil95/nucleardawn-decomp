#ifndef GL_06_AREA_TABLE_H
#define GL_06_AREA_TABLE_H

#include "main/stage.h"

/* Not used by the overlay itself, so the meaning is a guess */
struct PartPlace
{
    u8 unk00[4];
    s16 x;
    s16 y;
    s16 z;
    s16 unk0A;
    u8 unk0C[2];
    s16 unk0E;
    s32 unk10;
};

extern PartPlace D_800DFF08[2];
extern AreaPlace D_800DFF30[8];

#endif /* GL_06_AREA_TABLE_H */
