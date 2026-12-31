#ifndef MAIN_SOUND_SPOT_H
#define MAIN_SOUND_SPOT_H

#pragma interface

#include "game.h"
#include "main/stage.h"
#include "main/sound_player.h"

struct SoundSpotInfo
{
    s16 x, y, z;
    s16 sound;
    s16 spread;
    s32 volumes; /* two bits for each map */
};

extern SoundSpotInfo D_800CFC40[];

/* Sound that comes from a place */
class SoundSpot : public Task
{
public:
    enum { eOn = 1, eShared = 2 };
    enum { eStarted = 1, eStopped = 2, ePlaying = 3 };

    SpawnParam param;
    s32 unk30;
    s32 count;
    s32 lastState;
    Vec3 pos;
    u8 unk48[8];
    Voice voice;
    s16 sound;
    s32 volumes;
    s32 spread; /* 0x1000: the same volume on both sides */

    SoundSpot(SpawnParam* param, Task* parent, u32 id); /* func_800B9DCC */
    void func_800B9A68(); /* play */
    s32 func_800B9C7C();  /* state */
    s32 func_800B9CC0();  /* change of the state */
    virtual s32 Update(); /* func_800B9D28 */
    virtual ~SoundSpot(); /* func_800B9D60 */
};

extern "C" SoundSpot* func_800B9EC0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);

#endif /* MAIN_SOUND_SPOT_H */
