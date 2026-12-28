#ifndef GL_17_OBJECT_TABLE_H
#define GL_17_OBJECT_TABLE_H

#include "game.h"

/* Placement of the numbered objects of the stage */
struct ObjectPlace {
    u32 id;
    s16 x;
    s16 y;
    s16 z;
    s16 no;
    u8 unk0C;
    u8 unk0D;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
};

extern const ObjectPlace D_800DDD00[11];

#endif /* GL_17_OBJECT_TABLE_H */
