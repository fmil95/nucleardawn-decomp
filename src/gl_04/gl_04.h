#ifndef GL_04_H
#define GL_04_H

#include "game.h"
#include "stage.h"
#include "door.h"
#include "message.h"
#include "start.h"

extern "C" {
s32 func_800D8BCC(EnemyParam* param);
void func_800D8CD4(s32 level, const char* format, ...);
Task* func_800D8CE8(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag);
Task* func_800B9628(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BA2FC(s32, s32, s32, s32, s32, Task*, s32);
Task* func_800BDB74(s32, s32, s32, s32, s32, Task*, s32);
s32 func_800D8E14(void);
}

#endif /* GL_04_H */
