#ifndef MAIN_SMALL_FONT_H
#define MAIN_SMALL_FONT_H

#include "game.h"
#include "new.h"
#include <libgpu.h>

#pragma interface

/* Font with letters of 8x8 pixels, from the space to the code 0x7E */
class SmallFont
{
public:
    u16 mode; /* of the colors */
    u16 clut;
    u16 tpage;
    u8 u;
    u8 v;

    SmallFont(u_long* image); /* func_8003E928 */
};

extern SmallFont* D_800C81CC;

extern "C"
{
/* Draw a text */
void func_8003EA64(SmallFont* font, OrderTable* table, s32 x, s32 y, u32 color, const char* text);
void func_8003EC38(SmallFont* font, OrderTable* table, s32 pri, s32 x, s32 y, u32 color, const char* text);
}

#endif /* MAIN_SMALL_FONT_H */
