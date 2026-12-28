#ifndef GL_08_BURST_H
#define GL_08_BURST_H

#include "../gl_20/effects.h"

/* Particle that shakes around its place while it grows */
class Spark {
public:
    u8 unk00[0x47];
    u8 step;
    u8 unk48[0xA];
    s16 scale;
    Vec3 start;
    u8 unk60[9];
    s8 alpha;
    u8 unk6A[6];
    s16 angle;
    Vec3 pos;

    void Fade();
    void Grow();
};

/* Column of smoke of an explosion */
class SmokePillar : public Task {
public:
    u8 unk1C[0x7D4];

    SmokePillar(Task* parent, s32 id, s32 area, Vec3* pos, s32);
};

#endif /* GL_08_BURST_H */
