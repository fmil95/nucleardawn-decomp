#ifndef MAIN_SOUND_PLAYER_H
#define MAIN_SOUND_PLAYER_H

/* Sound player of the main executable */

#pragma interface

#include "game.h"
#include "main/sound_bank.h"

/* Bank of a sound; its slot is where it is loaded */
struct BankInfo
{
    u32 slot : 4;
    u32 kind : 8;
    u32 file : 8; /* 0: none */
    u32 address : 12; /* 256 bytes */
};

struct TuneInfo
{
    u32 slot : 8;
    u32 bank : 8;
    u32 file : 8;
    u32 unk24 : 4;
    u32 unk28 : 4;
    s32 unk32 : 5;
    s32 unk37 : 5;
};

/* Number of a sound: bits 0-5: tone, 6-8: program, 9-15: bank */
inline s32 GetSoundTone(s16 sound) { return sound & 0x3F; }
inline s32 GetSoundProgram(s16 sound) { return (sound >> 6) & 7; }
inline s32 GetSoundBank(s16 sound) { return (sound >> 9) & 0x7F; }

class SoundPlayer;

/* Runs the sound driver every frame */
class SoundTask : public Task
{
public:
    s32 isEnded;
    SoundPlayer* player;

    SoundTask(SoundPlayer* newPlayer, Task* parent, u32 id);
    virtual s32 Update();
    virtual ~SoundTask();
};

class SoundPlayer : public Task
{
public:
    enum { eStopped = 1 };
    enum { SEQUENCES = 2, BANKS = 7 };

    s32 state;
    s32 unk20;
    BankInfo* bankInfos;
    TuneInfo* tunes;
    s16* sounds;
    SoundSequence* sequences[SEQUENCES];
    SoundBank* banks[BANKS];
    SoundPlayer* previous;
    s32 unk58;
    SoundTask* task;
    SoundSequence* sequenceBuffer;
    SoundBank* bankBuffer;
    s16 unk68; /* volume of the disc */

    void SetMusicVolume(s16 volume)
    {
        unk68 = volume;
        /* both arms are the same; the original has a branch here that the compiler merged */
        if (volume >= 0)
        {
            func_80028F98(volume, volume);
        }
        else
        {
            func_80028F98(volume, volume);
        }
    }
    s32 IsBankLoaded(s32 kind, s32 slot) { return banks[slot] != NULL ? banks[slot]->kind == kind : 0; }
    s32 IsLoaded(s32 id)
    {
        s32 no = GetSoundBank(sounds[id]);

        return IsBankLoaded(bankInfos[no].kind, bankInfos[no].slot);
    }
    SoundSequence* GetSequence(s32 no) { return sequences[tunes[no].slot]; }

    SoundPlayer(Task* parent, u32 id);
    virtual s32 Update();
    virtual ~SoundPlayer();
    virtual void func_80036CC4(s32 newUnk20, void* newBanks, void* newTunes, void* newSounds); /* set the tables */
    virtual s32 func_80036E7C(s32, s32, s32) { return 0; }
    virtual s32 func_80036E74() { return 1; } /* finished */
    virtual void func_80036E6C(s32) {}
    virtual s32 func_80036E64(s32, s32) { return 0; }
    virtual s32 func_80036E5C() { return 1; }
    virtual void func_80036E54(s32) {}
    virtual s32 func_80036E4C(s32) { return 0; }
    virtual void func_80036E44() {}

    s32 func_80035C20(s32 id); /* play; result: voices, -1: it can not */
    s32 func_80035D24(s32 id, struct Voice* voice);
    s32 func_80035E40(s32 id, s16 left, s16 right);
    s32 func_80035F74(s32 id, struct Voice* voice, s16 left, s16 right);
    void func_80036C9C(s16 volume); /* of everything */
    void func_80036C38(s16 volume); /* of the music */
    void func_80036BFC(); /* stop all */
    void func_80036BD0(); /* pause */
    void func_80036B7C();
    void func_80036AEC();
    void func_80036AC0(); /* continue */
    void func_80036A54();
    void func_800369C4();
    void func_80036998(s16 time, s16 volume);
    void func_80036974(s16 kind); /* reverb */
    void func_80036948(s16 left, s16 right);
    void func_80036908(s32 stereo);
    SoundBank* func_800367FC(s32 no, u32 data, BankHeader* header); /* open a bank */
    s32 func_800367D8(); /* the samples are loaded */
    void func_80036728(s32 no); /* close a bank */
    void func_800366A0(s32 slots, s32 time, s16 volume); /* fade banks in */
    void func_80036618(s32 slots, s32 time, s16 volume); /* fade banks out */
    s32 func_800365F0(s16 count);
    SoundSequence* func_800365C8(s32 no);
    s32 func_800365B0(s32 no);
    s32 func_80036598(s32 no);
    s32 func_80036550(s32 no, s32 second);
    s32 func_800364F4(s32 no); /* state of a sequence */
    void func_80036414(s32 no, SequenceHeader* data); /* open a sequence */
    void func_800363C0(s32 no); /* close */
    void func_8003636C(s32 no, s16 time, s16 volume); /* play */
    void func_8003631C(s32 no, s16 time); /* stop */
    void func_800362C8(s32 no, s16 time, s16 volume); /* fade */
    void func_80036274(); /* stop the sequences */
    void func_80036230(struct Voice* voice); /* stop */
    void func_80036210();
    void func_800361F8(); /* stop the driver */
};

extern SoundPlayer* D_800C8000;

#endif /* MAIN_SOUND_PLAYER_H */
