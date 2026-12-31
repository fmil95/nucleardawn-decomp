#ifndef GL_07_CREATE_H
#define GL_07_CREATE_H

#include "game.h"
#include "gl_07/safe.h"
#include "gl_07/console.h"
#include "gl_07/shutter.h"

extern "C"
{
Task* func_800DC270(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag); /* create an object of the area */
Task* func_800B71DC(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BA2FC(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
}

#endif /* GL_07_CREATE_H */
