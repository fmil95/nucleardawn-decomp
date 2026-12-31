#ifndef MAIN_BUTTON_HINT_H
#define MAIN_BUTTON_HINT_H

#include "game.h"
#include "prim.h"
#include "main/fade.h"
#include "main/game_sound.h"
#include "main/hit_files.h"

/* A hint is made of up to four pictures */
struct HintPicture
{
    s16 x;
    s16 y;
    s32 texture; /* -1: none */
};

struct Hint
{
    enum { PICTURES = 4 };

    HintPicture pictures[PICTURES];
};

extern ShapeTable* D_800CA5B8;
extern HitModelTable* D_800CA5B4;
extern class Lock* D_800CA40C;
extern QuadPoly* D_800C897C[2];

extern "C"
{
void func_80040390(Task* program);
void func_800404CC(s32 x, s32 y, s32 texture, QuadPoly* poly); /* put a texture on a polygon */
void func_80040630(s32 no, OrderTable* ot, s32 pri); /* draw a hint, -1: none */
}

#endif /* MAIN_BUTTON_HINT_H */
