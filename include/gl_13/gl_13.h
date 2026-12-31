#ifndef GL_13_GL_13_H
#define GL_13_GL_13_H

#include "game.h"
#include "main/sound_player.h"
#include "main/stage.h"
#include "gl_13/talk.h"
#include "gl_13/message.h"
#include "gl_13/place.h"
#include "gl_13/start.h"

struct Point
{
    s16 x;
    s16 y;
    s16 z;
};

extern "C"
{
s32 func_800DD5EC(void);
s32 func_800DF6D8(void);
void func_8009E758(s32, s32, s32 flag);
void func_8008C564();
}

#endif /* GL_13_GL_13_H */
