#ifndef GL_20_CREATE_H
#define GL_20_CREATE_H

#include "game.h"

extern "C" {
/* Makes the object of a kind that only this stage has */
Task* func_800DBE78(Task* parent, s32 id, s32 kind, s32 a, s32 b, s32 flag);
Task* func_800B8104(s32 no, s32 b, s32 a, s32 type, s32 flag, Task* parent, s32 id);
Task* func_800BB124(s32 no, s32 b, s32 a, s32 type, s32 flag, Task* parent, s32 id);
Task* func_800E2B54(s32 no, s32 b, s32 a, s32 type, s32 flag, Task* parent, s32 id);
}

#endif /* GL_20_CREATE_H */
