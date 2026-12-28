#ifndef GL_17_H
#define GL_17_H

#include "game.h"
#include "stage.h"
#include "message.h"
#include "talk.h"
#include "start.h"

extern MessageInfo D_800DE090[];
extern const char* const* D_800DE0A8;
extern const char* const* D_800DE0AC;
extern const char* const* D_800DE0B0;
extern const char* const* D_800DE0B4;
extern const char* const* D_800DE0B8;
extern const char* const* D_800DE0BC;
extern const char* const* D_800DE0C4;
extern const char* const* D_800DE0C8;
extern const char* const* D_800DE0CC;
extern const char* const* D_800DE0D0;
extern const char* const* D_800DE0D4;
extern void* D_800DE0C0;
extern void* D_800DE0D8;

extern "C" {
void func_8008C564(void);
s32 func_80037130(World* world);
void func_8004EBD0(void* fade, s32 from, s32 to, s32 frames, s32, s32, s32, s32);
s32 func_800D90E0(void);
void func_800DB274(Scenario* scenario, s16 n);
}

#endif /* GL_17_H */
