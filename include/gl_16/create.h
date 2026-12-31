#ifndef GL_16_CREATE_H
#define GL_16_CREATE_H

#include "game.h"
#include "gl_16/bath_water.h"

extern "C"
{
Task* func_800DDBE4(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag); /* create an object of the area */
Task* func_800B9218(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9EC0(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BA2FC(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BC44C(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800E5564(s32, s32, s32, s32, s32, Task*, s32); /* in another overlay */
}

#endif /* GL_16_CREATE_H */
