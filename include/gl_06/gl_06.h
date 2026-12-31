#ifndef GL_06_GL_06_H
#define GL_06_GL_06_H

#include "game.h"
#include "main/stage.h"
#include "gl_06/start.h"
#include "gl_06/place.h"
#include "gl_06/talk.h"
#include "gl_06/message.h"
#include "gl_06/place_name.h"

extern MessageInfo D_800E0498[];
extern MessageInfo D_800E04C0[];

extern "C"
{
Task* func_800B7DB0(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BC44C(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
void func_8008C618(s32);
void func_8009E758(s32, s32, s32 flag);
Task* func_800DCB64(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag);
s32 func_800DCE64(void);
s32 func_800DDB34(void);
void func_800DEBA0(Scenario* scenario, s16 n);
}

#endif /* GL_06_GL_06_H */
