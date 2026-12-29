#ifndef MAIN_PARTS_H
#define MAIN_PARTS_H

/* What the main program uses of the rest */

#include "game.h"
#include "game_state.h"
#include "menu.h"
#include "sound.h"
#include "archive.h"
#include "draw_screen.h"
#include "small_font.h"
#include "text_line.h"
#include "stage_task.h"
#include "../gl_02/load_task.h"
#include <inline_c.h>
#include "gte_ext.h"
#include <libds.h>
#include <libetc.h>
#include <strings.h>

#include "ground.h"
#include "rails.h"

struct SaveData {
    u8 data[0x2000];
};

extern s32 D_800C74B4;       /* frames */
extern SaveData* D_800C74C0; /* flags of the game */
extern SaveData* D_800C74C4; /* copy */
extern FileLoader* D_800C74D8;
extern FontInfo D_800C7D54;
extern FontLetter D_800C7D58[];
extern s32 D_800C7678;
extern s32 D_800C767C;
extern s32 D_800C77F8;
extern s32 D_800C7878;
extern s32 D_800D5108;       /* what was chosen in the title screen, -2: nothing */
extern s32 D_800D510C;       /* it is the second disc */
extern s32 D_800D5110;
extern Settings D_800D5114;  /* settings before the title screen */
extern u8 D_800D5120;
extern s16 D_800D5122;       /* state of the loading of code */
extern s8 D_800D5124;        /* kind of game */
extern u32 D_80012FCC; /* addresses of the code */
extern u32 D_80012FDC;
extern u32 D_80012FE0;

extern "C" {
void func_800E3C98(s32);
void func_8003D0D8(MainProgram* program);
void func_8002DB28(RECT* rect, s32 r, s32 g, s32 b); /* clear a part of the video memory */
void func_8001C708(s32 width, s32 height); /* start the drawing */
void func_80040390(MainProgram* program);
void func_8003B1C8();
void func_8003B060();
void func_8002B38C(const void* in); /* set the settings */
void func_8002B3B0();               /* default settings */
void func_8003EE20(s32 mission, s32 level); /* start a new game */
s32 func_8003AD88();
s32 func_8003A94C(s32, s32);        /* show a movie */
}

#endif /* MAIN_PARTS_H */
