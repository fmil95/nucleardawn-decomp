#include "fog.h"

inline void SetArea(RECT* rect, s32 x, s32 y, s32 w, s32 h) {
    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = h;
}

struct FogColor {
    u8 r;
    u8 g;
    u8 b;
    s8 semiTrans;
};

void FogPalette::MakeFades(s32 r, s32 g, s32 b, s32 strength) {
    u16* clut = (u16*)malloc3(colors * sizeof(u16));
    FogColor* old = (FogColor*)malloc3(colors * sizeof(FogColor));
    RECT rect;
    s32 n;
    s32 newR, newG, newB;

    SetArea(&rect, x, y, colors, 1);
    StoreImage(&rect, (u_long*)clut);
    DrawSync(0);
    for (n = 0; n < colors; n++) {
        old[n].r = (clut[n] & 0x1F) << 3;
        old[n].g = (clut[n] >> 2) & 0xF8;
        old[n].b = (clut[n] >> 7) & 0xF8;
        if (clut[n] & 0x8000) {
            old[n].semiTrans = 1;
        } else {
            old[n].semiTrans = 0;
        }
    }
    for (n = 0; n < 7; n++) {
        s32 i;

        for (i = 0; i < colors; i++) {
            if (old[i].r == 0 && old[i].g == 0 && old[i].b == 0 && old[i].semiTrans == 0) {
                clut[i] = 0;
            } else {
                if (old[i].semiTrans) {
                    newR = old[i].r;
                    newG = old[i].g;
                    newB = old[i].b;
                } else {
                    newR = old[i].r + (r - old[i].r) * n * strength / 24576;
                    newG = old[i].g + (g - old[i].g) * n * strength / 24576;
                    newB = old[i].b + (b - old[i].b) * n * strength / 24576;
                }
                clut[i] = ((newR >> 3) & 0x1F) | ((newG << 2) & 0x3E0) | ((newB << 7) & 0x7C00) | (old[i].semiTrans << 15);
            }
        }
        rect.y++;
        LoadImage(&rect, (u_long*)clut);
        DrawSync(0);
    }
    if (clut != NULL) {
        free3(clut);
    }
    if (old != NULL) {
        free3(old);
    }
}

void FogPalette::Add() {
    DR_MOVE* move = moves[table->buffer & 1];

    for (s32 i = 0; i < 7; i++) {
        s16 n = pri[i];

        if (n >= 0) {
            u32* tag = table->GetTag(n);
            addPrim(tag, move);
        }
        move++;
    }
}

FogPalette::~FogPalette() {
    RECT rect;

    SetArea(&rect, x, y + 1, colors, 1);
    MoveImage(&rect, x, y);
}

FogPalette::FogPalette(s32 start, u32 range, s32 newX, s32 newY, s32 newColors, DepthTable* newTable) {
    RECT rect;

    x = newX;
    y = newY;
    colors = newColors;
    table = newTable;
    SetArea(&rect, newX, newY, newColors, 1);
    DR_MOVE* move;
    s32 i;

    for (i = 0; i < 7; i++) {
        rect.y++;
        move = &moves[0][i];
        SetDrawMove(move, &rect, newX, newY);
        SetDrawMove(move + 7, &rect, newX, newY);
    }
    for (i = 0; i < 6; i++) {
        pri[i] = newTable->GetPri(start + range * i / 7);
    }
    pri[6] = newTable->GetLast();
}

/* The compiled code uses other registers for the variables of these two */
INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/fog", MakeFades__10FogPaletteiiii);
INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/fog", __10FogPaletteiUiiiiP10DepthTable);
