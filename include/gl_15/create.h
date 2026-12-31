#ifndef GL_15_CREATE_H
#define GL_15_CREATE_H

#include "game.h"
#include "gl_15/generator.h"
#include "gl_15/slider.h"

extern "C"
{
Task* func_800DC9C8(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag); /* create an object of the area */
Task* func_800B9218(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9EC0(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BA2FC(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BC44C(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B5A94(Task*, s32, s32, s32);
}

#endif /* GL_15_CREATE_H */
