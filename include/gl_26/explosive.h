#ifndef GL_26_EXPLOSIVE_H
#define GL_26_EXPLOSIVE_H

#include "gl_26/burst.h"

extern "C" void func_8009B7F4(Task* parent, s32 id, s32, Vec3* pos, s32, s32 kind, s32 area); /* explosion */

/* Object that explodes */
class Explosive
{
public:
    u8 unk00[0x28];
    s32 unk28;
    s32 id;
    s8 area;
    Task* parent;
    Vec3 pos;

    s32 Explode();
    s32 Smoke();
};

/* Object that keeps burning */
class Burner
{
public:
    u8 unk00[0x24];
    s16 time;
    s16 unk26;
    s32 unk28;
    s32 id;
    s8 area;
    Task* parent;
    u8 unk38[0x2C];
    Vec3 pos;
    u8 unk70;
    u8 step;

    s32 Burn();
};

/* Turning light */
class TurnLight
{
public:
    u8 unk00[0x47];
    u8 step;
    u8 unk48[0xA];
    s16 angle;
    u8 unk54[0x14];
    s8 kind;
    u8 unk69;
    u8 r;
    u8 g;
    u8 b;
    u8 unk6D[3];
    s16 unk70;

    void Turn();
};

#endif /* GL_26_EXPLOSIVE_H */
