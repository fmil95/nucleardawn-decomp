#ifndef GL_19_CREATE_H
#define GL_19_CREATE_H

#include "game.h"
#include "gl_19/broken_wall.h"
#include "gl_19/swing_door.h"

extern "C"
{
Task* func_800DDED0(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag); /* create an object of the area */
Task* func_800B7DB0(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BC44C(s32, s32, s32, s32, s32, Task*, s32);
}

#endif /* GL_19_CREATE_H */
