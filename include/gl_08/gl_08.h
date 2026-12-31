#ifndef GL_08_GL_08_H
#define GL_08_GL_08_H

#include "game.h"
#include "main/sound_player.h"
#include "main/stage.h"
#include "gl_08/enemy.h"
#include "gl_08/message.h"
#include "gl_08/events.h"
#include "gl_08/lasers.h"
#include "gl_08/move_player.h"

extern "C"
{
void func_8008C564();
void func_8008C618(s32 item);
void func_800932FC(Task* parent, s32 id, u32 color, s32, s32, s32 flag); /* flash */
s32 func_800DDD58(void); /* upper floor */
s32 func_800DE6E4(void); /* lower floor */

/* gl_07 */
extern const char* D_800E4CC8[];
extern const char* D_800E4488[];
extern const char* D_800E84C8[];
}

#endif /* GL_08_GL_08_H */
