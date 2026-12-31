#ifndef GL_08_CREATE_H
#define GL_08_CREATE_H

#include "game.h"
#include "gl_08/obstacle.h"

extern "C"
{
Task* func_800DDBB4(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag); /* create an object of the area */
Task* func_800B71DC(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800E36A4(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800E4054(s32, s32, s32, s32, s32, Task*, s32);
}

#endif /* GL_08_CREATE_H */
