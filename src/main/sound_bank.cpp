#pragma implementation "sound_bank.h"

#include "game.h"
#include "main/sound_bank.h"
#include <libetc.h>

s16 D_800C8020 = 0;
s16 D_800C8022 = 0;

inline SoundBank::SoundBank(u32 newData, BankHeader* newHeader, u32 newAddress, s32 newNo, s32 newKind)
{
    id = func_80027C2C(newData, newHeader, newAddress);
    no = newNo;
    kind = newKind;
    if (id == -1)
    {
        data = 0;
        header = NULL;
        address = 0;
        PrintDebug(0xFFFF, "Vab::Vab VabOpenErro %X %X %Xr\n", newData, newHeader, newAddress);
    }
    else
    {
        data = newData;
        header = newHeader;
        address = newAddress;
    }
    fade = 0;
    frames = 0;
    step = 0;
    target = D_800C8022 << 8;
    volume = target;
    func_80039EDC(1, -1);
}

inline SoundBank::~SoundBank()
{
    func_8003A178();
}

inline s16 SoundBank::func_8003A178()
{
    s16 result = 0;

    if (id != -1)
    {
        result = func_80027E18(id);
        if (result != -1)
        {
            id = -1;
        }
    }
    return result;
}

inline s16 SoundBank::func_8003A0BC(s16 program, s16 tone, s16 left, s16 right, s16 pitch)
{
    s16 result = -1;

    if (id != -1)
    {
        s16 left2 = left;
        s16 right2 = right;

        if (left == 0)
        {
            left2 = 1;
        }
        if (right == 0)
        {
            right2 = 1;
        }
        if (left2 > 0x1000)
        {
            left2 = 0x1000;
        }
        if (right2 > 0x1000)
        {
            right2 = 0x1000;
        }
        result = func_800296C0(id, program, tone, left2, right2, pitch);
    }
    return result;
}

inline void SoundBank::func_8003A098(s16 voices)
{
    func_80029794(voices);
}

inline s16 SoundBank::func_80039FC0(s16 voices, s16 left, s16 right)
{
    s32 playing = func_8002859C(2);
    s32 mask = 1 << voices;

    if (!(playing & mask))
    {
        PrintDebug(0x8000, "Sound::Vab::SetVolumeWide Error %d\n", voices);
        return -1;
    }
    s16 left2 = left;
    s16 right2 = right;

    if (left == 0)
    {
        left2 = 1;
    }
    if (right == 0)
    {
        right2 = 1;
    }
    if (left2 > 0x1000)
    {
        left2 = 0x1000;
    }
    if (right2 > 0x1000)
    {
        right2 = 0x1000;
    }
    func_80029A70(voices, left2, right2);
    return voices;
}

inline void SoundBank::func_80039F94(s16 voices, s16 pitch)
{
    func_80029B04(voices, pitch);
}

inline void SoundBank::func_80039EDC(s32 time, s16 newVolume)
{
    s32 max;

    fade = 1;
    max = D_800C8022;
    if (newVolume > max || newVolume < 0)
    {
        newVolume = max;
    }
    target = newVolume << 8;
    if (time == 0)
    {
        volume = target;
        fade = 0;
        func_80028B30(id, volume / 256);
    }
    else
    {
        step = (target - volume) / time;
    }
    frames = time;
}

inline void SoundBank::func_80039E24(s32 time, s16 newVolume)
{
    s32 max;

    fade = 2;
    max = D_800C8022;
    if (newVolume > max || newVolume < 0)
    {
        newVolume = max;
    }
    target = newVolume << 8;
    if (time == 0)
    {
        volume = target;
        fade = 0;
        func_80028B30(id, volume / 256);
    }
    else
    {
        step = (target - volume) / time;
    }
    frames = time;
}

inline void SoundBank::func_80039DA8()
{
    if (fade != 0)
    {
        if (--frames <= 0)
        {
            volume = target;
            fade = 0;
        }
        else
        {
            volume += step;
        }
        func_80028B30(id, volume / 256);
    }
}

inline SoundSequence::SoundSequence(SequenceHeader* header, SoundBank* newBank)
{
    bank = NULL;
    id = -1;
    if (newBank != NULL && newBank->id != -1)
    {
        id = func_80027F3C(newBank->id, header);
    }
}

inline SoundSequence::~SoundSequence()
{
    func_80039C40();
}

inline s16 SoundSequence::func_80039C40()
{
    s16 result = 0;

    if (id != -1)
    {
        s32 i;

        func_80039AF8(0);
        i = 0;
        while (func_800399A8() != 0)
        {
            i++;
            if (i > 600)
            {
                PrintDebug(0xFFFF, "Bgm::Close() Status Error [%d]\n", id);
            }
            VSync(0);
        }
        result = func_800281A4(id);
        if (bank != NULL)
        {
            delete bank;
            bank = NULL;
        }
        id = -1;
    }
    return result;
}

inline void SoundSequence::func_80039BF8(s16 volume)
{
    if (id != -1)
    {
        func_800287F4(id, volume * D_800C8020 >> 7);
    }
}

inline void SoundSequence::func_80039BB4(s16 volume, s16 channel, s16 time)
{
    if (id != -1)
    {
        func_80028A2C(id, channel, volume, time);
    }
}

inline void SoundSequence::func_80039B58(s16 time, s16 volume)
{
    if (id != -1)
    {
        result = func_800293D0(id, time, volume * D_800C8020 >> 12);
    }
}

inline void SoundSequence::func_80039AF8(s16 time)
{
    if (id != -1)
    {
        if (time == 0)
        {
            func_800290E0(id, 0);
            result = -1;
        }
        else
        {
            result = func_80029518(id, time, 0);
        }
    }
}

inline void SoundSequence::func_80039AA8()
{
    if (id != -1 && (func_800398B0(3) & 1))
    {
        func_800290E0(id, 2);
    }
}

inline void SoundSequence::func_80039A58()
{
    if (id != -1 && (func_800398B0(3) & 2))
    {
        func_800290E0(id, 2);
    }
}

inline void SoundSequence::func_800399DC(s16 time, s16 volume)
{
    if (id != -1)
    {
        s16 value = volume * D_800C8020 >> 12;

        if (volume > 0 && value == 0)
        {
            value = 1;
        }
        result = func_80029518(id, time, value);
    }
}

inline s16 SoundSequence::func_800399A8()
{
    s16 result = 0;

    if (id != -1)
    {
        result = func_800295FC(id) & 0x3F;
    }
    return result;
}

inline s16 SoundSequence::func_800398B0(s16 mask)
{
    s16 result = 0;
    s32 i = 0;

    if (id != -1)
    {
        while (1)
        {
            result = func_800399A8();
            if ((mask & result) || result == 0)
            {
                break;
            }
            VSync(0);
            i++;
            if (i > 1200)
            {
                PrintDebug(1, "Sound::Bgm::WaitStatus Error %d[%X & %d]\n", id, func_800399A8(), mask);
                break;
            }
        }
    }
    return result;
}
