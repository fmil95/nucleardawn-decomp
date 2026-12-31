#pragma implementation "sound_player.h"

#include "main/sound_player.h"
#include "main/system.h"
#include <libetc.h>
#include "new.h"

extern s32 D_800C9424; /* sound mode of the disc */

u8 D_800C7FFC = 0;
SoundPlayer* D_800C8000 = NULL;

SoundPlayer::SoundPlayer(Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    state = 0;
    previous = D_800C8000;
    D_800C8000 = this;
    func_80028560(0);
    func_80036C9C(0);
    task = new SoundTask(this, (Task*)D_800C7650, 0x7FFF);
    D_800C7FFC = 0;
    func_80036908(0);
    func_80036974(0);
    func_80036948(0, 0);
    VSync(2);
    func_80036C9C(0x7F);
    func_80028EF4(0, 1);
    unk68 = 0x7F;
    func_80028F98(0x7F, 0x7F);
    func_800365F0(8);
    for (s32 i = SEQUENCES - 1; i >= 0; i--)
    {
        sequences[i] = NULL;
    }
    sequenceBuffer = new SoundSequence[SEQUENCES];
    for (s32 i = BANKS - 1; i >= 0; i--)
    {
        banks[i] = NULL;
    }
    bankBuffer = new SoundBank[BANKS];
    bankInfos = NULL;
    tunes = NULL;
    sounds = NULL;
}

inline SoundPlayer::~SoundPlayer()
{
    task->isEnded = 1;
    VSync(2);
    delete[] sequenceBuffer;
    delete[] bankBuffer;
    func_80027A40();
    D_800C8000 = previous;
}

inline void SoundPlayer::func_80036CC4(s32 newUnk20, void* newBanks, void* newTunes, void* newSounds)
{
    unk20 = newUnk20;
    bankInfos = (BankInfo*)newBanks;
    tunes = (TuneInfo*)newTunes;
    sounds = (s16*)newSounds;
}

inline void SoundPlayer::func_80036C9C(s16 volume)
{
    func_800287AC(volume, volume);
}

inline void SoundPlayer::func_80036C38(s16 volume)
{
    volume >>= 1;
    D_800C8020 = volume;
    for (s32 i = 0; i < SEQUENCES; i++)
    {
        if (sequences[i] != NULL)
        {
            sequences[i]->func_80039BF8(0x7F);
        }
    }
}

inline void SoundPlayer::func_80036BFC()
{
    func_80036274();
    func_80036210();
    state |= eStopped;
}

inline void SoundPlayer::func_80036BD0()
{
    func_80036B7C();
    func_80036AEC();
}

inline void SoundPlayer::func_80036B7C()
{
    for (s32 i = 0; i < SEQUENCES; i++)
    {
        if (sequences[i] != NULL)
        {
            sequences[i]->func_80039AA8();
        }
    }
}

inline void SoundPlayer::func_80036AEC()
{
    s32 i = 0;

    while (1)
    {
        if (i >= BANKS)
        {
            break;
        }
        if (banks[i] != NULL)
        {
            s32 slot = bankInfos[banks[i]->no].slot;

            if (slot >= 2)
            {
                banks[i]->func_80039E24(1, 1);
            }
        }
        i++;
    }
}

inline void SoundPlayer::func_80036AC0()
{
    func_80036A54();
    func_800369C4();
}

inline void SoundPlayer::func_80036A54()
{
    for (s32 i = 0; i < SEQUENCES; i++)
    {
        if (sequences[i] != NULL && (sequences[i]->func_800399A8() & 0xF))
        {
            sequences[i]->func_80039A58();
        }
    }
}

inline void SoundPlayer::func_800369C4()
{
    s32 i = 0;

    while (1)
    {
        if (i >= BANKS)
        {
            break;
        }
        if (banks[i] != NULL)
        {
            s32 slot = bankInfos[banks[i]->no].slot;

            if (slot >= 2)
            {
                banks[i]->func_80039EDC(2, 0x7F);
            }
        }
        i++;
    }
}

inline void SoundPlayer::func_80036998(s16 time, s16 volume)
{
    func_80028E50(time, volume);
}

inline void SoundPlayer::func_80036974(s16 kind)
{
    func_800282F0(kind);
}

inline void SoundPlayer::func_80036948(s16 left, s16 right)
{
    func_800283B4(left, right);
}

inline void SoundPlayer::func_80036908(s32 stereo)
{
    s32 mode;

    func_80028554(stereo);
    mode = stereo == 1;
    mode <<= 2;
    D_800C9424 = mode;
}

inline SoundBank* SoundPlayer::func_800367FC(s32 no, u32 data, BankHeader* header)
{
    s32 slot = bankInfos[no].slot;
    s32 kind = bankInfos[no].kind;

    func_80036728(no);
    banks[slot] = new (&bankBuffer[slot]) SoundBank(data, header, bankInfos[no].address << 8, no, kind);
    if (banks[slot] != NULL && banks[slot]->id == -1)
    {
        banks[slot] = NULL;
        PrintDebug(0x8000, "VabOpen::VAB OPEN ERROR [%d] %X %X\n", no, data, header);
    }
    return banks[slot];
}

inline s32 SoundPlayer::func_800367D8()
{
    return func_80027DF4() == 0;
}

inline void SoundPlayer::func_80036728(s32 no)
{
    s32 slot = bankInfos[no].slot;

    if (banks[slot] != NULL)
    {
        s32 i = 0;

        while (banks[slot]->func_8003A178() == -1)
        {
            i++;
            VSync(10);
            if (i >= 60)
            {
                break;
            }
        }
        if (i == 60)
        {
            banks[slot]->id = -1;
        }
        banks[slot] = NULL;
    }
}

inline void SoundPlayer::func_800366A0(s32 slots, s32 time, s16 volume)
{
    for (s32 i = 0; i < BANKS; i++)
    {
        if ((slots >> i) & 1)
        {
            if (banks[i] != NULL)
            {
                banks[i]->func_80039EDC(time, volume);
            }
        }
    }
}

inline void SoundPlayer::func_80036618(s32 slots, s32 time, s16 volume)
{
    for (s32 i = 0; i < BANKS; i++)
    {
        if ((slots >> i) & 1)
        {
            if (banks[i] != NULL)
            {
                banks[i]->func_80039E24(time, volume);
            }
        }
    }
}

inline s32 SoundPlayer::func_800365F0(s16 count)
{
    return (s16)func_80028248(count);
}

inline SoundSequence* SoundPlayer::func_800365C8(s32 no)
{
    return sequences[tunes[no].slot];
}

inline s32 SoundPlayer::func_800365B0(s32 no)
{
    return tunes[no].unk24;
}

inline s32 SoundPlayer::func_80036598(s32 no)
{
    return tunes[no].unk28;
}

inline s32 SoundPlayer::func_80036550(s32 no, s32 second)
{
    return second != 0 ? tunes[no].unk37 : tunes[no].unk32;
}

inline s32 SoundPlayer::func_800364F4(s32 no)
{
    SoundSequence* sequence = sequences[tunes[no].slot];

    return sequence != NULL ? sequence->func_800399A8() : 0;
}

inline void SoundPlayer::func_80036414(s32 no, SequenceHeader* data)
{
    func_800363C0(no);

    SoundBank* bank = banks[bankInfos[tunes[no].bank].slot];
    s32 slot = tunes[no].slot;

    if (bank != NULL)
    {
        sequences[slot] = new (&sequenceBuffer[slot]) SoundSequence(data, bank);
        if (sequences[slot] != NULL && sequences[slot]->id == -1)
        {
            sequences[slot] = NULL;
            PrintDebug(0x8000, "BgmOpen::BGM OPEN ERROR [%d] %X %X\n", no, data, bank);
        }
    }
}

inline void SoundPlayer::func_800363C0(s32 no)
{
    s32 slot = tunes[no].slot;

    if (sequences[slot] != NULL)
    {
        sequences[slot]->func_80039C40();
        sequences[slot] = NULL;
    }
}

inline void SoundPlayer::func_8003636C(s32 no, s16 time, s16 volume)
{
    SoundSequence* sequence = sequences[tunes[no].slot];

    if (sequence != NULL)
    {
        sequence->func_80039B58(time, volume);
    }
}

inline void SoundPlayer::func_8003631C(s32 no, s16 time)
{
    SoundSequence* sequence = sequences[tunes[no].slot];

    if (sequence != NULL)
    {
        sequence->func_80039AF8(time);
    }
}

inline void SoundPlayer::func_800362C8(s32 no, s16 time, s16 volume)
{
    SoundSequence* sequence = sequences[tunes[no].slot];

    if (sequence != NULL)
    {
        sequence->func_800399DC(time, volume);
    }
}

inline void SoundPlayer::func_80036274()
{
    for (s32 i = 0; i < SEQUENCES; i++)
    {
        if (sequences[i] != NULL)
        {
            sequences[i]->func_80039AF8(0);
        }
    }
}

inline void SoundPlayer::func_80036230(Voice* voice)
{
    if (voice->no != -1)
    {
        SoundBank::func_8003A098(voice->no);
    }
    voice->no = -1;
}

inline void SoundPlayer::func_80036210()
{
    func_80029920(1);
}

inline s32 SoundPlayer::Update()
{
    return 0;
}

inline void SoundPlayer::func_800361F8()
{
    task->isEnded = 1;
}

inline SoundTask::SoundTask(SoundPlayer* newPlayer, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    isEnded = 0;
    player = newPlayer;
}

inline SoundTask::~SoundTask() {}

inline s32 SoundTask::Update()
{
    SoundPlayer* current = D_800C8000;

    if (current == player && !(current->state & SoundPlayer::eStopped))
    {
        for (s32 i = 0; i < SoundPlayer::BANKS; i++)
        {
            if (current->banks[i] != NULL)
            {
                current->banks[i]->func_80039DA8();
            }
        }
        func_80021AB4();
    }
    return isEnded;
}

s32 SoundPlayer::func_80035C20(s32 id)
{
    if (id != -1)
    {
        if (IsLoaded(id))
        {
            s16 sound = sounds[id];

            return banks[bankInfos[GetSoundBank(sound)].slot]->func_8003A0BC(GetSoundProgram(sound), GetSoundTone(sound), 0x1000, 0x1000, 0x1000);
        }
        else
        {
            PrintDebug(0x8000, "Se Can't Play [SeNo = %d]\n", id);
            return -1;
        }
    }
    return -1;
}

s32 SoundPlayer::func_80035D24(s32 id, Voice* voice)
{
    if (id != -1)
    {
        if (IsLoaded(id))
        {
            s16 sound = sounds[id];

            voice->no = banks[bankInfos[GetSoundBank(sound)].slot]->func_8003A0BC(GetSoundProgram(sound), GetSoundTone(sound), 0x1000, 0x1000, 0x1000);
            voice->unk02 = id;
            return voice->no;
        }
        else
        {
            PrintDebug(0x8000, "Se Can't Play [SeNo = %d]\n", id);
            return -1;
        }
    }
    return -1;
}

s32 SoundPlayer::func_80035E40(s32 id, s16 left, s16 right)
{
    if (id == -1)
    {
        return -1;
    }
    if (!IsLoaded(id))
    {
        PrintDebug(0x8000, "Se Can't Play [SeNo = %d]\n", id);
        return -1;
    }

    s16 sound = sounds[id];
    s32 slot = bankInfos[GetSoundBank(sound)].slot;
    s32 program = GetSoundProgram(sound);
    s32 tone = GetSoundTone(sound);

    if (right == -1)
    {
        right = left;
    }
    return banks[slot]->func_8003A0BC(program, tone, left, right, 0x1000);
}

s32 SoundPlayer::func_80035F74(s32 id, Voice* voice, s16 left, s16 right)
{
    if (id == -1)
    {
        return -1;
    }
    if (!IsLoaded(id))
    {
        PrintDebug(0x8000, "Se Can't Play [SeNo = %d]\n", id);
        return -1;
    }

    s16 sound = sounds[id];
    s32 slot = bankInfos[GetSoundBank(sound)].slot;
    s32 program = GetSoundProgram(sound);
    s32 tone = GetSoundTone(sound);

    if (right == -1)
    {
        right = left;
    }
    voice->no = banks[slot]->func_8003A0BC(program, tone, left, right, 0x1000);
    voice->unk02 = id;
    return voice->no;
}
