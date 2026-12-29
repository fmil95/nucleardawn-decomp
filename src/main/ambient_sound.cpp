#pragma implementation
#include "ambient_sound.h"

AmbientSound::AmbientSound(Task* parent, u32 id, s32 newArea, s32 newNo, s32 newUnk1E, u32 newFlag) : Task(parent, id, eEnabled) {
    s16 sounds[6] = {0xBB, 0xBC, 0xBD, 0x1F1, 0x1F2, 0x1F3};
    AmbientInfo* info;

    area = newArea;
    no = newNo;
    unk1E = newUnk1E;
    flag = newFlag;
    if (newFlag == 0) {
        parts = 0;
        oldParts = 0;
        hasFlag = 0;
    } else {
        hasFlag = 1;
    }
    isStarted = 0;
    delay = 0;
    if (D_800CA2E4->func_80067B58()) {
        info = &D_800CE100;
    } else {
        info = &D_800CDEA8[area];
    }
    volumes = info->volumes;
    count = info->count;
    voices[0] = new Voice;
    D_800C8000->func_80035D24(sounds[D_800CA2E4->func_80067B58() * 3 + no], voices[0]);
    func_80039FC0(voices[0]->no, 0, 0);

    const s16* sound = info->sounds - 1;

    for (s32 i = 1; i < count; i++) {
        voices[i] = new Voice;
        D_800C8000->func_80035D24(*++sound, voices[i]);
        func_80039FC0(voices[i]->no, 0, 0);
    }
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/ambient_sound", __12AmbientSoundP4TaskUiiiiUi);
}

s32 AmbientSound::Update() {
    s16 levels[4] = {0, 0x555, 0xCCC, 0x1000};

    if (delay < 2) {
        delay++;
        return 0;
    }
    if (hasFlag) {
        oldParts = parts;
        parts = D_800C5640->func_8001CD64(flag);
    }

    s32 isMoving = 0;

    if (D_800CA2E4->unk74 != 0 || D_800CA2E4->unk3C8 != 0) {
        isMoving = 1;
    }
    if (!isMoving && isStarted && parts == oldParts) {
        return 0;
    }

    s32 isHere = 0;
    s8 part = D_800CA2E4->unk76;

    if (part != -1 || D_800CA2E4->func_80067B58()) {
        isHere = 1;
    }
    if (!isHere) {
        return 0;
    }
    isStarted = 1;
    if (D_800CA2E4->func_80067B58()) {
        part = 0;
    }

    u8 volume = volumes[part];
    s16 now[4];

    now[0] = levels[volume >> 6];
    now[1] = levels[(volume >> 4) & 3];
    now[2] = levels[(volume >> 2) & 3];
    now[3] = levels[volume & 3];

    s8 bits = parts;

    for (s32 i = 0; i < count; i++) {
        if (bits & 1) {
            now[i] = 0;
        }
        bits >>= 1;
        func_80039FC0(voices[i]->no, now[i], now[i]);
    }
    return 0;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/ambient_sound", Update__12AmbientSound);
}

AmbientSound::~AmbientSound() {
    for (s32 i = 0; i < count; i++) {
        D_800C8000->func_80036230(voices[i]);
        delete voices[i];
    }
}
