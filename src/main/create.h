#ifndef MAIN_CREATE_H
#define MAIN_CREATE_H

#include "game.h"

typedef Task* (*CreateFunction)(Task* parent, u32 id, s32 kind, s32 no, s32 value, s32 flag);

extern CreateFunction D_800CE168[]; /* of the stages */

extern "C" {
Task* func_800932FC(Task* parent, u32 id, s32 kind, s32 no, s32 value, s32 flag); /* create an object */
Task* func_800933A0(Task* parent, u32 id, s32 kind, s32 no, s32 value, s32 flag); /* create one that all the stages have */
}

#endif /* MAIN_CREATE_H */
