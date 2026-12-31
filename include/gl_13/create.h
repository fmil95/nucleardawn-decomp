#ifndef GL_13_CREATE_H
#define GL_13_CREATE_H

#include "game.h"
#include "gl_13/book_door.h"

extern "C"
{
Task* func_800DD240(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag); /* create an object of the area */
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9EC0(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BC44C(s32, s32, s32, s32, s32, Task*, s32);
}

#endif /* GL_13_CREATE_H */
