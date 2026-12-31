#ifndef MAIN_SHOCK_WAVE_H
#define MAIN_SHOCK_WAVE_H

#pragma interface

#include "game.h"
#include "prim.h"

struct ShockWaveKind
{
    u8 time;
    u8 texture;
    u8 growth;
    u8 fade;
    u8 r, g, b;
    u8 height;
    s16 tilt;
};

extern ShockWaveKind D_800CEF2C[];

/* Ring that grows from an explosion */
class ShockWave : public Task
{
public:
    enum { PARTS = 24 };

    s32 pri; /* -2: always check the area */
    s32 clut;
    s8 step;
    s8 bright;
    u8 r, g, b;
    s8 growth;
    s8 visible; /* -1: it is not */
    Texture texture;
    s32 kind;
    s32 area;
    s16 time;
    s16 radius;
    s16 height;
    Vec3 pos;
    SVec corners[4];
    QuadPoly polys[PARTS][2];
    s16 picture;
    s8 pictureTime;

    ShockWave(Task* parent, u32 id, s32 newArea, Vec3* newPos, s32 newKind, s32 newPri); /* func_800B44C8 */
    ShockWave(Task* parent, u32 id, s32 newArea, Vec3* newPos, s32 newKind);             /* func_800B4570 */
    virtual s32 Update(); /* func_800B43C4 */

    void Start(s32 newArea, Vec3* newPos, s32 newKind); /* func_800B4198 */
    void DrawRing();                                    /* func_800B3D04 */
};

#endif /* MAIN_SHOCK_WAVE_H */
