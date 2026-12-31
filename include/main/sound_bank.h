#ifndef MAIN_SOUND_BANK_H
#define MAIN_SOUND_BANK_H

/* Sound banks and sequences of the sound driver */

#pragma interface

#include "main/sound_driver.h"

/* A bank with its samples in the memory of the sound chip (VAB) */
class SoundBank
{
public:
    s16 id; /* of the driver, -1: closed */
    s16 no;
    s16 kind;
    u32 data;
    BankHeader* header;
    u32 address;
    s32 fade; /* 0: none, 1: to a volume, 2: to pause */
    s32 frames;
    s32 target; /* 256: 1 */
    s32 volume;
    s32 step;

    SoundBank(u32 newData, BankHeader* newHeader, u32 newAddress, s32 newNo, s32 newKind);
    SoundBank() {}
    ~SoundBank();
    void* operator new(size_t size, void* place) { return place; }
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    s16 func_8003A178(); /* close */
    s16 func_8003A0BC(s16 program, s16 tone, s16 left, s16 right, s16 pitch); /* play; result: voices */
    static void func_8003A098(s16 voices); /* stop */
    static s16 func_80039FC0(s16 voices, s16 left, s16 right); /* change the volume */
    static void func_80039F94(s16 voices, s16 pitch);
    void func_80039EDC(s32 time, s16 newVolume);
    void func_80039E24(s32 time, s16 newVolume);
    void func_80039DA8(); /* run a frame */
};

/* A sequence that is played with a bank */
class SoundSequence
{
public:
    s16 id; /* of the driver, -1: closed */
    s32 unk4;
    s32 unk8;
    SoundBank* bank; /* its own bank */
    s16 result; /* of the last call to the driver */

    SoundSequence(SequenceHeader* header, SoundBank* bank);
    SoundSequence() {}
    ~SoundSequence();
    void* operator new(size_t size, void* place) { return place; }
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    s16 func_80039C40(); /* close */
    void func_80039BF8(s16 volume);
    void func_80039BB4(s16 volume, s16 channel, s16 time); /* volume of a channel */
    void func_80039B58(s16 time, s16 volume); /* play */
    void func_80039AF8(s16 time); /* stop */
    void func_80039AA8(); /* pause */
    void func_80039A58(); /* continue */
    void func_800399DC(s16 time, s16 volume); /* fade */
    s16 func_800399A8(); /* state */
    s16 func_800398B0(s16 mask); /* wait for a state */
};

extern s16 D_800C8020; /* volume of the music */
extern s16 D_800C8022; /* volume of the sounds */

#endif /* MAIN_SOUND_BANK_H */
