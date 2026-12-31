#pragma implementation
#include "main/sound_spot.h"
#include <libgte.h>

SoundSpotInfo D_800CFC40[6] = {
    { 560, 0, 919, 300, 2048, 12708 },
    { 0, 0, -6400, 322, 2048, 15 },
    { 0, 0, -3000, 363, 2048, 198912 },
    { -400, 800, -1400, 334, 2048, 96257 },
    { -400, 800, -3400, 375, 2048, 109648 },
    { -400, 800, -6800, 356, 2048, 1311632 },
};

s16 func_80039FC0(s16 voices, s16 left, s16 right);

static inline void SetPlace(Vec3* pos, s16 x, s16 y, s16 z)
{
    pos->x = x;
    pos->y = y;
    pos->z = z;
}

void SoundSpot::func_800B9A68()
{
    Voice* v;

    if (func_800B9C7C() & eShared)
    {
        v = (Voice*)D_800C8000->func_80036E4C(0);
    }
    else
    {
        v = &voice;
    }
    if (func_800B9CC0() & 1)
    {
        s16 left;
        s16 right;

        D_800CA2E4->func_8005A364(param.unk04, &pos, ((u32)volumes >> (D_800CA2E4->unk75 << 1) & 3) * 0x555, &left, &right, 1, 0);

        s32 distance = SquareRoot0(left * left + right * right);

        /* Make both sides more alike */
        s32 middle = distance * spread >> 12;

        left = left * (0x1000 - spread) >> 12;
        right = right * (0x1000 - spread) >> 12;
        left = left + middle;
        right = right + middle;
        if (left > 0x1000)
        {
            left = 0x1000;
        }
        else if (left <= 0)
        {
            left = 1;
        }
        if (right > 0x1000)
        {
            right = 0x1000;
        }
        else if (right <= 0)
        {
            right = 1;
        }
        if (v->no == -1)
        {
            D_800C8000->func_80035F74(sound, v, left, right);
        }
        else
        {
            func_80039FC0(v->no, left, right);
        }
    }
    else if (v->no != -1)
    {
        func_8003A098(v->no);
        v->no = -1;
    }
}

s32 SoundSpot::func_800B9C7C()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) : eOn;
}

s32 SoundSpot::func_800B9CC0()
{
    s32 state = func_800B9C7C();
    s32 change;

    if (state & eOn)
    {
        change = eStarted;
        if (!(lastState & eOn))
        {
            change = ePlaying;
        }
    }
    else
    {
        change = (lastState & eOn) << 1;
    }
    lastState = state;
    return change;
}

s32 SoundSpot::Update()
{
    func_800B9A68();
    count++;
    return 0;
}

SoundSpot::~SoundSpot() {}

SoundSpot::SoundSpot(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    SoundSpotInfo* info = &D_800CFC40[param.GetType()];

    SetPlace(&pos, info->x, info->y, info->z);
    sound = info->sound;
    volumes = info->volumes;
    spread = info->spread;
    func_800B9A68();
    count = 0;
    lastState = 0;
}

extern "C" SoundSpot* func_800B9EC0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new SoundSpot(&param, parent, id);
}
