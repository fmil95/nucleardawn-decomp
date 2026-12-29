#include "new_game.h"

inline void FillBytes(u8* bytes, s32 count, s32 value) {
    s32 i = count - 1;
    u8* p = &bytes[i];
    do {
        *p = value;
        i--;
        p--;
    } while (i >= 0);
}

inline void ClearBytes(u8* bytes, s32 count) {
    s32 i = count - 1;
    u8* p = &bytes[i];
    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}

/* Start of a new game. level: difficulty, mission: 1 and 2 are the second games; 2 has its own items */
void func_8003EE20(s32 mission, s32 level) {
    s32 kind;

    D_800C5640->func_8001CE18(0, 0);
    kind = 3;
    D_800C5640->func_8001CDEC(0x14, 0);
    D_800C5640->func_8001CDEC(0x16, 0);
    D_800C5640->func_8001CDEC(0x1C, 0);
    D_800C5640->func_8001CE18(0x30, level);
    if (mission != 2) {
        kind = level;
    }
    D_800C5640->func_8001CE18(0x670, mission);
    D_800C5640->func_8001CE18(0x859, -1);
    D_800C5640->func_8001CE18(0x85B, 0);
    D_800C5640->func_8001CE18(0x34, (s16)D_800C81D0.first[kind].items[0] >> 8);
    D_800C5640->func_8001CE18(0x88, (s16)D_800C81D0.first[kind].items[0] >> 8);
    D_800C5640->func_8001CE18(0x35, 0);
    D_800C5640->func_8001CDEC(0x32, 0x1000);
    D_800C5640->func_8001CE18(0x5BD, 0);
    D_800C5640->func_8001CE18(0x6A1, 1);

    u8* fileFlags = (u8*)D_800C5640->func_8001CE44(0x5C0);
    ClearBytes(fileFlags, 32);
    fileFlags[0] = 0;
    D_800C5640->func_8001CE18(0x3A, 0);
    D_800C5640->func_8001CDEC(0x3E, 0);
    D_800C5640->func_8001CDEC(0x40, 0);
    D_800C5640->func_8001CDEC(0x42, 0);
    D_800C5640->func_8001CE18(0x44, -1);
    ClearBytes((u8*)D_800C5640->func_8001CE44(0x48), 64);
    D_800C5640->func_8001CDC0(0x698, 0);
    if (mission == 1) {
        D_800C5640->func_8001CC54(0x698, 9);
    } else if (mission == 2) {
        D_800C5640->func_8001CC54(0x698, 11);
    }

    u16* items = (u16*)D_800C5640->func_8001CE44(0x8C);
    for (s32 i = 0; i < 9; i++) {
        items[i] = D_800C81D0.first[kind].items[i];
    }
    u16* boxItems = (u16*)D_800C5640->func_8001CE44(0xA0);
    boxItems[0] = D_800C81D0.first[kind].items[9];
    boxItems[1] = D_800C81D0.first[kind].items[10];
    for (s32 i = 2; i < 256; i++) {
        boxItems[i] = 0xFF00;
    }
    FillBytes((u8*)D_800C5640->func_8001CE44(0x4BC), 57, -1);

    u16* items2 = (u16*)D_800C5640->func_8001CE44(0x2A4);
    for (s32 i = 0; i < 9; i++) {
        items2[i] = D_800C81D0.second[kind].items[i];
    }
    u16* boxItems2 = (u16*)D_800C5640->func_8001CE44(0x2B8);
    boxItems2[0] = D_800C81D0.second[kind].items[9];
    boxItems2[1] = D_800C81D0.second[kind].items[10];
    for (s32 i = 2; i < 256; i++) {
        boxItems2[i] = 0xFF00;
    }
    FillBytes((u8*)D_800C5640->func_8001CE44(0x53C), 57, -1);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/new_game", func_8003EE20);
}
