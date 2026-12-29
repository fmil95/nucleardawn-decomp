#ifndef SOUND_DRIVER_H
#define SOUND_DRIVER_H

/* Sequencer and sound effect driver: plays "SSsq" sequences and the effects of "SShd" banks */

#include "common.h"

#define VOICE_COUNT 24
#define TRACK_COUNT 24
#define BANK_COUNT 128

/* One of the 24 voices of the SPU */
typedef struct {
    /* 0x0 */ s16 volumeLeft;
    /* 0x2 */ s16 volumeRight;
    /* 0x4 */ u16 pitch;
    /* 0x6 */ u16 address;
    /* 0x8 */ u16 adsr1;
    /* 0xA */ u16 adsr2;
    /* 0xC */ u16 envelope;
    /* 0xE */ u16 loopAddress;
} SpuVoice;

/* Registers of the SPU, at 0x1F801C00 */
typedef struct {
    /* 0x000 */ SpuVoice voices[VOICE_COUNT];
    /* 0x180 */ u16 mainVolume[2];
    /* 0x184 */ u16 reverbVolume[2];
    /* 0x188 */ u16 keyOn[2];
    /* 0x18C */ u16 keyOff[2];
    /* 0x190 */ u16 pitchModulation[2];
    /* 0x194 */ u16 noise[2];
    /* 0x198 */ u16 reverb[2];
    /* 0x19C */ u16 ended[2];
    /* 0x1A0 */ u16 unk1A0;
    /* 0x1A2 */ u16 reverbAddress;
    /* 0x1A4 */ u16 irqAddress;
    /* 0x1A6 */ u16 transferAddress;
    /* 0x1A8 */ u16 transferData;
    /* 0x1AA */ u16 control;
    /* 0x1AC */ u16 transferControl;
    /* 0x1AE */ u16 status;
    /* 0x1B0 */ u16 cdVolume[2];
    /* 0x1B4 */ u16 externalVolume[2];
    /* 0x1B8 */ u16 currentVolume[2];
    /* 0x1BC */ u16 unk1BC[2];
    /* 0x1C0 */ u16 reverbSettings[32];
} SpuRegisters;

/* What a voice is playing */
typedef struct {
    /* 0x00 */ u16 used;
    /* 0x02 */ u16 note;
    /* 0x04 */ u16 channel;
    /* 0x06 */ u16 track;
    /* 0x08 */ u16 released;
    /* 0x0A */ u16 age;
    /* 0x0C */ u16 sustained;
    /* 0x0E */ u16 tone;
    /* 0x10 */ u16 wave;
    /* 0x12 */ u16 wavePosition;
    /* 0x14 */ u16 waving;
    /* 0x16 */ u16 waveDepth;
    /* 0x18 */ u16 holding;
    /* 0x1A */ u16 effect; /* 1 for sound effects, 0 for sequences */
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u16 priority;
    /* 0x20 */ u16 id;
    /* 0x22 */ u16 bank;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 channelVolume;
    /* 0x2A */ u16 programVolume;
    /* 0x2C */ u16 noteVolume;
    /* 0x2E */ u16 toneVolume;
    /* 0x30 */ u16 pan[2];
    /* 0x34 */ u16 unk34;
    /* 0x36 */ s16 fineTune;
    /* 0x38 */ u16 bend;
    /* 0x3A */ u16 bendRange;
    /* 0x3C */ u16 waveSpeed;
    /* 0x3E */ u16 key;
    /* 0x40 */ u16 rootNote;
    /* 0x42 */ u16 scaled;
    /* 0x44 */ u16 sliding;
    /* 0x46 */ u16 fading;
    /* 0x48 */ u16 panning;
    /* 0x4A */ u16 volumeMode;
    /* 0x4C */ u16 panPosition;
    /* 0x4E */ u16 slideNote;
    /* 0x50 */ u16 fadeTo;
    /* 0x52 */ u16 fadeFrom;
    /* 0x54 */ u16 fadeLeft;
    /* 0x56 */ u16 fadeTime;
    /* 0x58 */ u16 panTo;
    /* 0x5A */ u16 panFrom;
    /* 0x5C */ u16 panLeft;
    /* 0x5E */ u16 panTime;
    /* 0x60 */ u16 slideTo;
    /* 0x62 */ u16 slideLeft;
    /* 0x64 */ u16 slideTime;
    /* 0x66 */ u16 fullRange;
    /* 0x68 */ u16 rank;
} DriverVoice;

/* The same voices as arrays of values */
typedef struct {
    u16 values[VOICE_COUNT][sizeof(DriverVoice) / 2];
} VoiceValues;
#define VOICE_VALUES (((VoiceValues*)D_800D24C8)->values)

/* Header of a bank file ("SShd") */
typedef struct {
    /* 0x00 */ u32 size;
    /* 0x04 */ u32 waveSize;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 magic;
    /* 0x10 */ s32 programs;
    /* 0x14 */ s32 volumes;
    /* 0x18 */ s32 waves;
    /* 0x1C */ s32 effects;
    /* 0x20 */ s32 effectPrograms;
} BankHeader;

typedef struct {
    /* 0x0 */ s32 used;
    /* 0x4 */ BankHeader* header;
    /* 0x8 */ s32 address; /* in the SPU, divided by 8 */
} Bank;

/* Block that waits for the DMA */
typedef struct {
    /* 0x0 */ u32 data;
    /* 0x4 */ u32 size;
    /* 0x8 */ u32 address;
} Transfer;

enum { FADE_ON, FADE_TO, FADE_LEFT, FADE_TIME, FADE_FROM, FADE_KINDS };

/* Playing sequence or sound effect */
typedef struct {
    /* 0x000 */ u8 status;
    /* 0x001 */ u8 lastStatus;
    /* 0x002 */ u8 data1;
    /* 0x003 */ u8 data2;
    /* 0x004 */ u8 unk4;
    /* 0x005 */ u8 data3;
    /* 0x006 */ u8 unk6[6];
    /* 0x00C */ s32 position;
    /* 0x010 */ u8* sequence;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s16 unk1C;
    /* 0x01E */ u8 firstTone;
    /* 0x01F */ u8 unk1F;
    /* 0x020 */ u16 bank;
    /* 0x022 */ u16 unk22;
    /* 0x024 */ u16 unk24;
    /* 0x026 */ u8 lastTone;
    /* 0x027 */ u8 opened;
    /* 0x028 */ u8 playing;
    /* 0x029 */ u8 effectPlaying;
    /* 0x02A */ u8 effect;
    /* 0x02B */ u8 unk2B;
    /* 0x02C */ s32 loopPosition;
    /* 0x030 */ u8 unk30[5];
    /* 0x035 */ u8 loopCount;
    /* 0x036 */ u8 unk36;
    /* 0x037 */ u8 looping;
    /* 0x038 */ u8 unk38;
    /* 0x039 */ u8 loopStatus;
    /* 0x03A */ u8 stopAfterFade;
    /* 0x03B */ u8 unk3B;
    /* 0x03C */ u8 fading;
    /* 0x03D */ u8 unk3D;
    /* 0x03E */ u8 channelFades[FADE_KINDS][16];
    /* 0x08E */ u8 fades[FADE_KINDS][16]; /* only the first one of each */
    /* 0x0DE */ u16 keyOn[2];
    /* 0x0E2 */ u16 keyOff[2];
    /* 0x0E6 */ u8 jumped;
    /* 0x0E7 */ u8 ended;
    /* 0x0E8 */ u8 paused;
    /* 0x0E9 */ u8 scaled;
    /* 0x0EA */ u8 reverb;
    /* 0x0EB */ u8 unkEB;
    /* 0x0EC */ u16 pitchScale;
    /* 0x0EE */ u16 volumeScale[2];
    /* 0x0F2 */ u8 unkF2[0x12];
    /* 0x104 */ u8 pitchScaled;
    /* 0x105 */ u8 volumeScaled;
    /* 0x106 */ u16 unk106;
    /* 0x108 */ u16 tempo;
    /* 0x10A */ u16 resolution;
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ s32 delay;
    /* 0x114 */ s32 tick;
    /* 0x118 */ u8 slideNote;
    /* 0x119 */ u8 loopTimes;
    /* 0x11A */ u8 parameterKind;
    /* 0x11B */ u8 parameter;
    /* 0x11C */ u8 parameterTone;
    /* 0x11D */ u8 unk11D;
    /* 0x11E */ u16 sustainDirection;
} Track;

/* Program of a bank; its tones follow */
typedef struct {
    /* 0x0 */ u8 toneCount; /* 0xFF: every tone plays one note */
    /* 0x1 */ u8 volume;
    /* 0x2 */ u8 pan;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ u8 bendRange;
    /* 0x5 */ u8 wave;
    /* 0x6 */ u8 firstNote;
    /* 0x7 */ u8 rank;
} Program;

typedef struct {
    /* 0x0 */ u8 lowNote; /* or its identifier in sound effects */
    /* 0x1 */ u8 highNote; /* or its priority */
    /* 0x2 */ u8 rootNote;
    /* 0x3 */ u8 fineTune;
    /* 0x4 */ u16 address;
    /* 0x6 */ u16 adsr1;
    /* 0x8 */ u16 adsr2;
    /* 0xA */ u8 volumeMode;
    /* 0xB */ u8 volume;
    /* 0xC */ u8 pan;
    /* 0xD */ u8 bendRange;
    /* 0xE */ u8 wave;
    /* 0xF */ u8 flags;
} Tone;

typedef struct {
    /* 0x0 */ u8 unk0[2];
    /* 0x2 */ u8 program;
    /* 0x3 */ u8 volume;
    /* 0x4 */ u8 pan;
    /* 0x5 */ u8 unk5[4];
    /* 0x9 */ u8 waveDepth;
    /* 0xA */ u8 bend;
    /* 0xB */ u8 sustain;
    /* 0xC */ u8 waveSpeed;
    /* 0xD */ u8 unkD;
    /* 0xE */ u8 finalVolume;
    /* 0xF */ u8 unkF;
} Channel;

typedef struct {
    /* 0x00 */ u8 usedVoices;
    /* 0x01 */ u8 track;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 effectVoices; /* most voices for sound effects */
    /* 0x04 */ u8 keysChanged;
    /* 0x08 */ u8* header;
    /* 0x0C */ u8 singleTone;
    /* 0x10 */ u32 nextVoice;
    /* 0x14 */ u16 reverb[2];
    /* 0x18 */ u16 noise[2];
    /* 0x1C */ s32 dmaEvent;
    /* 0x20 */ u16 transferring;
    /* 0x22 */ u8 scaleNext;
    /* 0x23 */ u8 reverbNext;
    /* 0x24 */ u16 nextPitch;
    /* 0x26 */ u16 nextVolume[2];
    /* 0x2A */ u8 fadingIn;
    /* 0x2B */ u8 fadingOut;
    /* 0x2C */ u16 fadeTime;
    /* 0x2E */ u16 fadeVolume;
    /* 0x30 */ u16 fadeOutVolume[2];
    /* 0x34 */ u16 reverbKind;
    /* 0x36 */ u16 mono;
    /* 0x38 */ u8 callbackSet;
    /* 0x39 */ u8 transferCount;
    /* 0x3A */ u16 keyOn[2];
    /* 0x3E */ u16 keyOff[2];
    /* 0x42 */ u16 frameRate;
} DriverState;

/* Header of a sequence file ("SSsq") */
typedef struct {
    /* 0x0 */ u8 volume;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u16 resolution;
    /* 0x4 */ u16 tempo;
    /* 0x8 */ u32 unk8;
    /* 0xC */ u32 magic;
    /* 0x10 */ Channel channels[16];
} SequenceHeader;

#ifdef __cplusplus
extern "C" {
#endif

extern u16 D_800C6938[]; /* pitches, 16 per semitone */
extern u8 D_800C6DF8[]; /* combination of two pans */
extern u8 D_800C71F8[][2]; /* volumes of a pan */
extern u16 D_800C7238[]; /* 33 values for each kinds of reverberation: address and registers */
extern u16 D_800C748A; /* time of the fade */
extern s32 D_800C748C; /* lock */

extern DriverVoice D_800D24C8[VOICE_COUNT];
extern Bank D_800D2EB8[BANK_COUNT];
extern u32 D_800D34B8[16][3]; /* blocks that wait for the DMA: data, size, address */
extern u32* D_800D3578; /* registers of the DMA */
extern u32* D_800D357C;
extern u32* D_800D3580;
extern u32* D_800D3584;
extern u32* D_800D3588;
extern u8* D_800D358C; /* current sequence */
extern u16* D_800D3590; /* programs */
extern u16* D_800D3594;
extern u8* D_800D3598; /* volume curve */
extern u16* D_800D359C; /* waves */
extern u8* D_800D35A0;
extern u16* D_800D35A4; /* effects */
extern BankHeader* D_800D35A8; /* current bank */
extern SpuRegisters* D_800D35AC;
extern Track D_800D35B0[TRACK_COUNT];
extern Tone* D_800D50B0; /* current tone */
extern u8* D_800D50B4; /* current sequence volume */
extern Channel* D_800D50B8; /* current channel */
extern DriverState D_800D50BC;
extern Program* D_800D5100; /* current program */
extern void (*D_800D5104)(); /* called when the transfers end */

void func_80021AB4();
void func_80022054(u16 no);
void func_80022828(u16 no);
void func_80022FA8();
void func_800239A8(s32 count);
BankHeader* func_800239D4(u16 no);
u16 func_80023A7C(u16 no);
s16 func_80023CCC(u16 tone);
s16 func_80024140(u16 id, u16 priority, u16 bank);
u16 func_80024784(u16 no);
u16 func_8002493C(u16 no);
void func_80024A88(u16 no, u16 voice);
void func_80024AE4(u16 no, u16 voice);
void func_80024B2C(u16 no, u16 voice);
u16 func_80024B88(u16 kind, u16 tone, u16 note);
u16 func_80024BE8(u16 root, u16 note, s16 fineTune, u16 bend, u16 range);
s32 func_80024D08(u16 no);
u16 func_80024E40(u16 kind, u16 tone);
s32 func_80024EE8(u16 bank, u16 program, u16 tone);
s16 func_80025028(u16 bank, u16 program, u16 tone);
void func_800251E8(u16 no);
void func_800252BC(u16 no);
void func_80025380(u16 no);
void func_800253F8(u16 no);
void func_800255D8(u16 no);
void func_80025800(u16 no);
void func_800259B4(u16 no);
void func_80025CC8(u16 no);
void func_80025FF8(u16 no);
void func_80026160(u16 no);
void func_80026240(u16 no);
void func_800265E4(u16 no);
void func_80026668(u16 no);
void func_80026780(u16 no);
void func_800268EC(u16 no);
void func_80026964(u16 no);
void func_80026A28();
void func_80026C5C(void (*callback)());
void func_80026C80();
u8 func_80026E80(u8 from, u8 to, u8 time, u8 left);
void func_80026EDC(u16 no);
s16 func_80027124(s16 no, s16 time, u16 channel, s16 volume);
void func_800271F8();
void func_80027398(s16 no, s16 channel, s16 volume);
s16 func_80027530(s16 left, s16 right);
s16 func_80027558(s16 limit, s16 volume);
s16 func_800275B8(u16 volume, u16 scale);
s16 func_80027608(u16 kind, u32 data, u32 size, u32 address);
s32 func_80027734(s32 value);
s32 func_80027754();
void func_8002778C();
void func_80027A40();
s16 func_80027AE0(u32 data, u32 address, u32 size);
s16 func_80027C1C();
s16 func_80027C2C(u32 data, BankHeader* header, u32 address);
s16 func_80027DF4();
s16 func_80027E18(s16 no);
s16 func_80027F3C(s16 bank, SequenceHeader* header);
s16 func_800281A4(s16 no);
s32 func_80028248(s16 count);
void func_800282F0(s16 kind);
void func_800283B4(s16 left, s16 right);
void func_80028444(s16 delay);
void func_800284EC(s16 feedback);
void func_80028554(s16 mono);
void func_80028560(s16 mode);
s32 func_8002859C(s16 kind);
void func_800287AC(s16 left, s16 right);
s16 func_800287F4(s16 no, s16 volume);
s16 func_80028A2C(s16 no, s16 channel, s16 volume, s16 time);
s16 func_80028B30(s16 bank, s16 volume);
s16 func_80028E50(s16 time, s16 volume);
void func_80028EF4(s16 on, s16 disc);
void func_80028F98(s16 left, s16 right);
void func_80028FF4(s16 no);
void func_800290E0(s16 no, s16 mode);
s16 func_800293D0(s16 no, s16 time, s16 volume);
s16 func_80029518(s16 no, s16 time, s16 volume);
s16 func_800295FC(s16 no);
s16 func_800296C0(s16 bank, s16 program, s16 tone, s16 left, s16 right, s16 pitch);
void func_80029794(s16 no);
void func_80029920(s16 now);
void func_80029A70(s16 no, s16 left, s16 right);
void func_80029B04(s16 no, s16 pitch);

#ifdef __cplusplus
}
#endif

#endif /* SOUND_DRIVER_H */
