#ifndef TEXT_BASE_H
#define TEXT_BASE_H

#include "game.h"
#include "prim.h"

#pragma interface

/* Size of the letters and how many there are */
struct FontInfo {
    s16 count;
    s8 width;
    s8 height;
};

/* Letters of the font are ordered by their code */
struct FontLetter {
    u8 code;
    s8 width;
    u8 unk02;
};

/* A letter of a line */
struct TextLetter {
    u8 no; /* in the font */
    u8 color;
};

/* Letters with their shadows */
class TextBase {
public:
    enum { MAX_LETTERS = 28 };
    enum { eSlanted = 1, eCentered = 2 };

    QuadPoly* polys[2];
    QuadPoly* shadows[2];
    SVec2 pos;
    SVec2 drawPos;
    s16 unk18;
    s16 max;
    s16 length;
    s16 brightness; /* 0x1000: 1.0 */
    s8 color;
    s8 buffer;
    s8 changed; /* buffers to update; 2: the text changed */
    u8 flags;
    TextLetter* letters;

    TextBase(s16 x, s16 y);
    virtual ~TextBase();
    virtual void func_8003FED8(const u8* text, s32 count, s32 start); /* store letters */
    void func_8003F5B0(); /* update the polygons */
    void func_8003F898(OrderTable* ot, s32 pri); /* draw */
    s32 func_8003F9C8(u8 code); /* number of a letter, -1: it is not in the font */
    void func_8003FAC4(s32 letter, s32 color, QuadPoly* poly, QuadPoly* shadow);
    s32 func_8003FD7C(); /* width */
    void func_8003FDD4(SVec2 place, const u16* colors, s32 no); /* palette; does nothing */
    void func_8003FDDC(); /* clear */
    s32 func_8003FDFC(const char* text, s32 color); /* add a text */
    void func_8003FF90(SVec2 size, SVec2 pos);
};

extern FontLetter* D_800C88F8;
extern FontInfo* D_800C88FC;
extern const u8 D_8001429C[16][3]; /* colors of the letters */

extern "C" void func_8003F240(FontInfo* info, FontLetter* letters, u_long* image); /* load the font */

#endif /* TEXT_BASE_H */
