#ifndef MAIN_TRAVEL_TEXT_H
#define MAIN_TRAVEL_TEXT_H

#pragma interface

#include "game.h"
#include "prim.h"

/* Name of the next town, written letter by letter over noise while it loads */
class TravelText : public Task {
public:
    enum { TILES = 10, LETTERS = 32, COLUMNS = 16 };
    enum { eText = 1 };
    enum { IMAGE_SIZE = 64 * 33 / 2 };

    s32 unk1C; /* eText: show the name */
    s32 unk20;
    s32 frame;
    s16 shown; /* letters */
    s16 wait;  /* frames until the next letter */
    s8 state;  /* 0: hidden, <0: ending */
    s8 no;     /* of the town */
    s8 unk2E;
    s8 noise;
    QuadPoly tiles[15][2];
    QuadPoly letters[LETTERS][2];
    QuadPoly glows[LETTERS][2];
    s8 bright[LETTERS];
    u32 image[IMAGE_SIZE]; /* what was in the place of the pictures */
    Texture font;
    Texture noises;

    TravelText(Task* parent, u32 id); /* func_80089DC4 */
    virtual s32 Update();             /* func_8008A8A8 */
    virtual ~TravelText();            /* func_8008A930 */

    void func_80089EEC(QuadPoly* poly, s16 x, s16 y, s32 clut);                              /* set a tile of the noise */
    void func_80089FFC(QuadPoly* poly, s8 letter, s16 x, s16 y, u8 light, s32 clut); /* set a letter */
    void func_8008A0BC();                                                                    /* draw */
    s32 func_8008A700(s8 letter);                                                            /* place in the font, -1: none */
    void func_8008A7E0();                                                                    /* stop */
    void func_8008A7EC(s32 newNo, s32 newUnk2E);                                             /* start */
    void func_8008A908();                                                                    /* keep the image */
};

extern RECT D_800CD78C;
extern s8 D_800CD794[]; /* widths of the letters */

extern "C" void func_80089DB0(s32 level, const char* format, ...); /* debug text; does nothing */

#endif /* MAIN_TRAVEL_TEXT_H */
