#ifndef MAIN_MAIN_PARTS_H
#define MAIN_MAIN_PARTS_H

/* What the main program uses of the rest */

#include "game.h"
#include "game_state.h"
#include "menu.h"
#include "main/sound_player.h"
#include "main/archive.h"
#include "main/draw_screen.h"
#include "main/small_font.h"
#include "main/text_line.h"
#include "main/stage_task.h"
#include "gl_02/load_task.h"
#include <inline_c.h>
#include "gte_ext.h"
#include <libds.h>
#include <libetc.h>
#include <strings.h>

#include "main/ground.h"
#include "main/rails.h"
#include "main/font.h"
#include "main/sound_tables.h"

struct SaveData
{
    u8 data[0x2000];
};

extern s32 D_800C74B4;       /* frames */
extern SaveData* D_800C74C0; /* flags of the game */
extern SaveData* D_800C74C4; /* copy */
extern FileLoader* D_800C74D8;
extern u32 D_80012FCC; /* addresses of the code */
extern u32 D_80012FDC;
extern u32 D_80012FE0;

extern "C"
{
void func_8003D0D8(MainProgram* program);
void func_8002DB28(RECT* rect, s32 r, s32 g, s32 b); /* clear a part of the video memory */
void func_80040390(MainProgram* program);
void func_8003B1C8();
void func_8003B060();
void func_8002B38C(const void* in); /* set the settings */
void func_8002B3B0();               /* default settings */
void func_8003EE20(s32 mission, s32 level); /* start a new game */
s32 func_8003AD88();
s32 func_8003A94C(s32, s32);        /* show a movie */
}

#endif /* MAIN_MAIN_PARTS_H */
