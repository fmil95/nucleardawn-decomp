#ifndef GL_12_DEBRIS_H
#define GL_12_DEBRIS_H

#include "game.h"
#include <rand.h>

/* Particle of a cloud */
class Debris {
public:
    u8 unk00[0x46];
    u8 time;
    u8 step;
    u8 unk48[2];
    s16 angle; /* with DebrisInfo: drifts to the left */
    s16 speedY;
    s16 gravity;
    s16 maxSpeedY;
    s16 scale;
    Vec3 speed;
    u8 unk60[8];
    s8 kind;
    s8 color;
    u8 r;
    u8 g;
    u8 b;
    u8 unk6D[7];
    Vec3 pos;

    s32 Rise();
    s32 Fall();

    /* gl_05 */
    s32 Drift();
};

/* Movement of a kind of particle */
struct DebrisInfo {
    s8 speedY;
    s8 gravity;
    s8 maxSpeedY;
    s8 color; /* number */
    s16 scale;
    s16 growth;
    s16 maxScale;
    s8 fade;
    s8 speedX;
    s8 speedZ;
    s8 accelX;
    s8 randomZ;
    s8 unk0F;
};

struct DebrisColor {
    u8 r, g, b;
};

extern "C" {
extern DebrisInfo D_800CE5C4[];
extern DebrisColor D_800CE444[];
}

#endif /* GL_12_DEBRIS_H */
