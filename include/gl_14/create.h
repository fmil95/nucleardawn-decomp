#ifndef GL_14_CREATE_H
#define GL_14_CREATE_H

#include "game.h"
#include "gl_14/crate.h"
#include "gl_14/lamp.h"
#include "gl_14/sign.h"
#include "gl_14/shutter.h"
#include "gl_14/slide_door.h"

extern "C"
{
Task* func_800DF318(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag); /* create an object of the area */
Task* func_800B9218(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
}

#endif /* GL_14_CREATE_H */
