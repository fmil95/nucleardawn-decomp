#ifndef MAIN_SIGNAL_LAMP_H
#define MAIN_SIGNAL_LAMP_H

#pragma interface

#include "main/lamp.h"

/* Glow of a lamp. Types 0 and 1: red or green by a flag, 2 and up: white and orange, they turn with something */
class SignalLamp : public Task
{
public:
    s8 type;
    s8 place; /* of the types 0 and 1 */
    Vec3 pos;
    s16* angle;
    s32 area;
    u32 flag;
    SVec corners[4];
    TrailPoly polys[2];

    SignalLamp(Task* parent, u32 id, s32 newArea, s8 newType, u32 newFlag, s16* newAngle); /* func_800AA7EC */
    virtual s32 Update();  /* func_800AAD98 */
    void DrawGlow();       /* func_800AAA1C */
};

#endif /* MAIN_SIGNAL_LAMP_H */
