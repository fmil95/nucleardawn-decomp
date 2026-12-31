#ifndef GL_29_GUNNER_H
#define GL_29_GUNNER_H

#include "gl_29/guns.h"
#include "gl_29/tracer.h"

/* The player at the machine guns */
class Gunner : public Task
{
public:
    s16 heat; /* 0x1000: cold */
    s16 turnSpeed;
    s16 level;
    s16 firing;
    Guns* guns;
    s8 state;
    u8 shots;
    s8 direction;
    s8 soundDirection; /* direction the sound is played for */
    s8 soundOn;
    Voice* turnVoice;
    Voice* fireVoice;
    Voice engineVoice;
    Voice voice;
    s32 area;
    Matrix view;
    Vec3 pos;
    PrimXY angle;
    s16 turnX;
    s16 turnY;
    s16 volume;

    Gunner();
    virtual s32 Update();
    virtual ~Gunner();

    s32 Control();
};

inline Matrix GetView(Gunner* gunner) { return gunner->view; }

extern s32 D_800E9A00; /* the stage is over */
extern s16 D_800E99F8; /* direction the player looks in */

#endif /* GL_29_GUNNER_H */
