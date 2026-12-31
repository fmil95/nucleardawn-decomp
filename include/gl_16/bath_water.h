#ifndef GL_16_BATH_WATER_H
#define GL_16_BATH_WATER_H

#include "game.h"
#include "main/sound_player.h"
#include "main/stage.h"

/* Where the water is drawn, by the part of the car the player is in */
struct ViewPlace
{
    s16 view; /* -1: not visible */
    s16 area;
};

/* Water in the bath tub, it flows out when the plug is pulled */
class BathWater : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 state; /* 0: sways, 1: flows out, 2: gone */
    s32 flags; /* used without a flag id */
    s32 scale;
    s32 isEmpty;
    s32 soundWait;
    Voice voice;
    Vec3 pos;
    SVec rot;
    SVec speed;
    SVec angle;
    Matrix matrix;
    Resource model;

    BathWater(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~BathWater();
    s32 IsPulled();
};

extern "C" BathWater* func_800E18A8(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);

#endif /* GL_16_BATH_WATER_H */
