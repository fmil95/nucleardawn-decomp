#pragma implementation
#include "sound_spot.h"
#include <libgte.h>

s16 func_80039FC0(s16 voices, s16 left, s16 right);

static inline void SetPlace(Vec3* pos, s16 x, s16 y, s16 z) {
    pos->x = x;
    pos->y = y;
    pos->z = z;
}

void SoundSpot::func_800B9A68() {
    Voice* v;

    if (func_800B9C7C() & eShared) {
        v = (Voice*)D_800C8000->func_80036E4C(0);
    } else {
        v = &voice;
    }
    if (func_800B9CC0() & 1) {
        s16 left;
        s16 right;

        D_800CA2E4->func_8005A364(param.unk04, &pos, ((u32)volumes >> (D_800CA2E4->unk75 << 1) & 3) * 0x555, &left, &right, 1, 0);

        s32 distance = SquareRoot0(left * left + right * right);

        /* Make both sides more alike */
        left = left * (0x1000 - spread) >> 12;
        right = right * (0x1000 - spread) >> 12;
        left += distance * spread >> 12;
        right += distance * spread >> 12;
        if (left > 0x1000) {
            left = 0x1000;
        } else if (left <= 0) {
            left = 1;
        }
        if (right > 0x1000) {
            right = 0x1000;
        } else if (right <= 0) {
            right = 1;
        }
        if (v->no == -1) {
            D_800C8000->func_80035F74(sound, v, left, right);
        } else {
            func_80039FC0(v->no, left, right);
        }
    } else if (v->no != -1) {
        func_8003A098(v->no);
        v->no = -1;
    }
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_spot", func_800B9A68__9SoundSpot);
}

s32 SoundSpot::func_800B9C7C() {
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) : eOn;
}

s32 SoundSpot::func_800B9CC0() {
    s32 state = func_800B9C7C();
    s32 change;

    if (state & eOn) {
        change = eStarted;
        if (!(lastState & eOn)) {
            change = ePlaying;
        }
    } else {
        change = (lastState & eOn) << 1;
    }
    lastState = state;
    return change;
}

s32 SoundSpot::Update() {
    func_800B9A68();
    count++;
    return 0;
}

SoundSpot::~SoundSpot() {}

SoundSpot::SoundSpot(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled) {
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

extern "C" SoundSpot* func_800B9EC0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id) {
    SpawnParam param(flag, a1, type, 0, a2);

    return new SoundSpot(&param, parent, id);
}
