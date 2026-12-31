#ifndef GL_15_GL_15_H
#define GL_15_GL_15_H

#include "game.h"
#include "menu.h"
#include "main/sound_player.h"
#include "main/stage.h"
#include "gl_15/message.h"
#include "gl_15/talk.h"
#include "gl_15/place.h"
#include "gl_15/start.h"
#include <rand.h>

extern "C"
{
s32 func_8009E758(s32, s32, s32 flag); /* pick a lock */
void func_8008C564(void);
void func_8008C618(s32);
void func_8008C798(s32, s32);

s32 func_800DCFDC(void); /* upper floor */
s32 func_800DF0D0(void); /* lower floor */
void func_800E05B4(Scenario* scenario, s16 n);
}

#endif /* GL_15_GL_15_H */
