#ifndef GL_21_H
#define GL_21_H

#include "enemy.h"

/* Camera shot of the scene with the prisoner */
struct Shot {
    s32 path; /* index in D_8001B780 */
    s32 start;
    s32 end;
    s32 time;
};

extern const s16* D_8001B780[]; /* camera paths */
extern const s16* D_8001B794;
extern const s16* D_8001B798;
extern const s16* D_8001B79C;
extern s8 D_800CA388;
extern Vec3 D_800CA38C;

extern "C" {
void func_800DEC24(void);
void func_800DF910(void);
void func_800DFBF4(void);
s32 func_800E5318(void);
void func_800E6734(Scenario* scenario, s16 n);
s32 func_80037130(World* world);
void func_8004EBD0(void* fade, s32 from, s32 to, s32 frames, s32, s32, s32, s32);
void func_800E673C(s32 x, s32 y, const char* format, ...);
void func_800E674C(void);
}

#endif /* GL_21_H */
