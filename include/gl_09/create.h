#ifndef GL_09_CREATE_H
#define GL_09_CREATE_H

#include "game.h"
#include "gl_09/crate.h"
#include "gl_09/lamp.h"

extern "C"
{
Task* func_800DBF0C(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag); /* create an object of the area */
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BA2FC(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BABD0(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
}

#endif /* GL_09_CREATE_H */
