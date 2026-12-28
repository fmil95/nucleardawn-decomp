#ifndef SOUND_H
#define SOUND_H

/* Sound player of the main executable */

#include "game.h"

extern "C" void func_80028F98(s16 left, s16 right);

class SoundPlayer : public Task {
public:
    u8 unk1C[0x4C];
    s16 unk68;

    void SetMusicVolume(s16 volume) {
        unk68 = volume;
        /* both arms are the same; the original has a branch here that the compiler merged */
        if (volume >= 0) {
            func_80028F98(volume, volume);
        } else {
            func_80028F98(volume, volume);
        }
    }
    virtual void unkVirtual4();
    virtual void unkVirtual5();
    virtual void unkVirtual6();
    virtual void unkVirtual7();
    virtual void unkVirtual8();
    virtual void unkVirtual9();
    virtual void unkVirtual10();
    virtual s32 unkVirtual11(s32);

    void func_80035C20(s32 id);
    void func_80035D24(s32 id, struct Voice* voice);
    void func_80036230(struct Voice* voice); /* stop */
    void func_800366A0(s32, s32, s32);
    void func_80036908(s32 stereo);
    void func_80036948(s32, s32);
    void func_80036C38(s16 volume);
    void func_80036A54();
};

extern SoundPlayer* D_800C8000;

#endif /* SOUND_H */
