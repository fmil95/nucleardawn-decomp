#ifndef GL_10_GL_10_H
#define GL_10_GL_10_H

#include "game.h"
#include "main/stage.h"
#include "gl_10/message.h"
#include "gl_10/place.h"
#include "gl_10/start.h"
#include "gl_10/missile.h"

extern MessageInfo D_800DE3A0[];
extern const char** D_800DE3D0;
extern MessageInfo D_800DE3D4[];
extern const char** D_800DE40C;
extern const char** D_800DE410;
extern const char** D_800DE414;

extern "C"
{
Task* func_800B656C(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B6D58(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800DBBD0(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag);
s32 func_800DBDE8(void);
s32 func_800DC29C(void);
}

#endif /* GL_10_GL_10_H */
