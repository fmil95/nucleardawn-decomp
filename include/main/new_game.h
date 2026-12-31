#ifndef MAIN_NEW_GAME_H
#define MAIN_NEW_GAME_H

#include "game.h"

/* Items at the start: nine that are carried and two in the box. An item is its number << 8 and the count */
struct StartItems
{
    u16 items[11];
};

/* For each difficulty and the second game */
struct StartTable
{
    StartItems first[4];
    StartItems second[4]; /* of the other player */
};

extern StartTable D_800C81D0;

extern "C" void func_8003EE20(s32 mission, s32 level);

/* Where a stage starts */
struct StageStart
{
    s8 area;
    s8 door;
    s8 unk02;
    s8 unk03;
    const char* name;
};

struct DemoInfo
{
    u32 area : 6;
    u32 chapter : 3;
    u32 mission : 7;
    u32 second : 1;
    u32 unk0_17 : 4;
    u32 door : 4;
    u32 unk0_25 : 6;
    u32 unk0_31 : 1;
    u32 unk4_0 : 5;
    u32 file : 8;
    u32 length : 8; /* in seconds */
    u32 weapon : 8;
    u32 unk4_29 : 3;
};

extern StageStart D_800C8864[];
extern DemoInfo D_800C8824[];

#endif /* MAIN_NEW_GAME_H */
