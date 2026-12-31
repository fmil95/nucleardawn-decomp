#ifndef GL_08_EVENTS_H
#define GL_08_EVENTS_H

#include "game.h"

/* Particle of a smoke puff */
struct SmokeWork
{
    u8 unk00[0x47];
    u8 step;
    u8 unk48[0xA];
    s16 scale;
    s32 speedX;
    u8 unk58[4];
    s32 speedZ;
    u8 unk60[9];
    s8 alpha;
    s8 r;
    s8 g;
    s8 b;
    u8 unk6D;
    s16 unk6E;
    u8 unk70[4];
    s32 x;
    s32 y;
    s32 z;
};

extern "C"
{
void func_800E4444(void);
void func_800E4750(void);
s32 func_800E4AEC(SmokeWork* work); /* the main executable calls it; 1: finished */
}

#endif /* GL_08_EVENTS_H */
