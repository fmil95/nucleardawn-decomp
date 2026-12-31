#ifndef GL_17_CREATE_H
#define GL_17_CREATE_H

#include "game.h"
#include "main/stage.h"
#include "gl_17/hatch.h"
#include "gl_17/container.h"
#include "gl_17/block.h"

extern EnemyInfo D_800DE05C[];

extern "C"
{
s32 func_800D8BCC(EnemyParam* param);
void func_800D8CDC(s32 level, const char* format, ...);
Task* func_800D8CF0(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag);
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BC44C(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
}

#endif /* GL_17_CREATE_H */
