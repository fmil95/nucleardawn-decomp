#ifndef MAIN_H
#define MAIN_H

/* Start of the program and change to the program of the other disc */

#include "game.h"
#include "sound_driver.h"
#include "game_state.h"
#include <kernel.h>
#include <libapi.h>
#include <libds.h>
#include <libetc.h>
#include <libmcrd.h>
#include <libpad.h>
#include <strings.h>

#define HEAP_START 0x8013B000
#define HEAP_SIZE 0xC3000

extern s32 D_800C561C; /* size of the stack */
extern s32 D_800C5620; /* start of the stack */
extern s32 D_800C5638;
extern s32 D_800C563C;
extern DISPENV D_800D0B6C;
extern DRAWENV D_800D0B8C;

extern "C" {
void func_8001CA80(s32 level, const char* format, ...); /* debug print, removed from the final version */
s32 func_8001C5E4();
void func_8001C638(s32 isValid);
void func_8001C6B8();
void func_800201D4(Task* root); /* run the tasks */
void func_8002B368(void* out); /* get the settings */
void _96_init();
void _96_remove();
}

#endif /* MAIN_H */
