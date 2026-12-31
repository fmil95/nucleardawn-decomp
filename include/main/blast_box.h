#ifndef MAIN_BLAST_BOX_H
#define MAIN_BLAST_BOX_H

#pragma interface

#include "game.h"
#include "main/stage.h"
#include "main/push_box.h"

struct BlastBoxInfo
{
    u32 model;
    s16 x, y, z;
    s16 delay;
    s8 kind;
    s8 flags;
    s8 darkens;
    s8 angle; /* half of the degrees */
    s16 sound; /* when it breaks, 0: none */
    s16 moveSound;
};

extern BlastBoxInfo* D_800CFF10[]; /* by map */
extern s16 D_800CFFDC[][4]; /* sounds of the hits */

/* Box that can be pushed, and breaks when it is hit enough */
class BlastBox : public Task
{
public:
    enum { eBarrel = 1, eBig = 2, eOther = 4, eLow = 8 };
    enum { eSolid = 1, eBurning = 2, ePushed = 4, eBroken = 8, eBigBlast = 0x10 };

    SpawnParam param;
    BoxPlatform* box;
    s32 flags; /* used without a flag id */
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 clut;
    s32 delay;
    s32 hitTime;
    s32 sound;
    s32 moveSound;
    s16 depth;
    s16 width;
    s16 height;
    u8 unk56[2];
    s16 kind;
    s16 limit;
    s16 damage;
    s16 darkens;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;
    Voice voice;
    s16 inArea; /* -1: not calculated yet */

    BlastBox(SpawnParam* param, Task* parent, u32 id); /* func_800BB230 */
    virtual s32 Update(); /* func_800BB614 */
    s32 func_800BBD5C(s16 angle); /* dust of a hit */
    void func_800BC2B4(s32 mask); /* set flags */
    s32 func_800BC334(s32 mask);  /* test flags */
    virtual ~BlastBox(); /* func_800BC38C */
};

extern "C"
{
BlastBox* func_800BC44C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);
ModelData* func_800BC4C4(Resource* model);
}

#endif /* MAIN_BLAST_BOX_H */
