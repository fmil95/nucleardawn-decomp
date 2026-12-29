/* Sequencer and sound effect driver: it updates the voices of the SPU once per frame */

#include "sound_driver.h"

#include <sys/types.h>
#include <libetc.h>
#include <libapi.h>
#include <memory.h>

/* Update every track: called once per frame */
void func_80021AB4() {
    Track* track = D_800D35B0;
    DriverState* state = &D_800D50BC;

    if (func_80027754() != 0) {
        return;
    }
    func_80026A28();
    for (state->track = 0; state->track < TRACK_COUNT; state->track++, track++) {
        if ((track->opened == 1 && track->playing == 1 && track->effectPlaying == 0 && track->effect == 0) ||
            (track->opened == 0 && track->playing == 0 && track->effectPlaying == 1 && track->effect == 1)) {
            if (func_800239D4(state->track) != NULL) {
                while (track->delay <= 0) {
                    func_80026964(state->track);
                    if (func_80023A7C(state->track) == 0) {
                        state->keysChanged = 0;
                    } else {
                        state->keysChanged = 1;
                        switch (track->status & 0xF0) {
                        case 0xF0:
                            switch (track->data1) {
                            case 0x2F:
                                func_800251E8(state->track);
                                goto end;
                            case 0x51:
                                func_800252BC(state->track);
                                break;
                            }
                            break;
                        case 0xC0:
                            func_80025380(state->track);
                            break;
                        case 0xB0:
                            switch (track->data1) {
                            case 1:
                                func_800253F8(state->track);
                                break;
                            case 2:
                                func_800255D8(state->track);
                                break;
                            case 6:
                                func_80026240(state->track);
                                break;
                            case 7:
                                func_800259B4(state->track);
                                break;
                            case 10:
                                if (state->mono != 0) {
                                    if (track->playing == 1) {
                                        D_800D50B8->pan = D_800D358C[track->position + 2];
                                        track->position += 3;
                                    } else {
                                        track->position += 6;
                                    }
                                } else {
                                    func_80025CC8(state->track);
                                }
                                break;
                            case 64:
                                func_80025FF8(state->track);
                                break;
                            case 65:
                                func_80025800(state->track);
                                break;
                            case 96:
                                func_80026160(state->track);
                                func_800268EC(state->track);
                                if (track->jumped == 1) {
                                    track->delay = 0;
                                }
                                goto end;
                            case 98:
                                func_800265E4(state->track);
                                break;
                            case 99:
                                func_80026668(state->track);
                                break;
                            }
                            break;
                        case 0xE0:
                            func_80026780(state->track);
                            break;
                        case 0x80:
                            func_8002493C(state->track);
                            break;
                        case 0xA0:
                            func_80022054(state->track);
                            break;
                        case 0x90:
                            func_80022828(state->track);
                            break;
                        }
                    }
                    func_800268EC(state->track);
                }
            end:
                if (state->keysChanged != 0) {
                    state->keyOn[0] |= track->keyOn[0];
                    state->keyOn[1] |= track->keyOn[1];
                    state->keyOff[0] |= track->keyOff[0];
                    state->keyOff[1] |= track->keyOff[1];
                    track->keyOn[1] = 0;
                    track->keyOn[0] = 0;
                    track->keyOff[1] = 0;
                    track->keyOff[0] = 0;
                    state->keysChanged = 0;
                }
                if (track->tempo != 0 || track->effect == 1) {
                    track->delay -= track->tick;
                }
                if (track->looping != 0) {
                    track->status = track->loopStatus;
                    track->looping = 0;
                    track->lastStatus = track->loopStatus;
                    track->position = track->loopPosition;
                    if (track->jumped != 0) {
                        track->effect = 1;
                        track->jumped = 0;
                    } else {
                        track->playing = 1;
                        track->delay = 0;
                    }
                }
            }
        }
        func_80026EDC(state->track);
    }
    D_800D35AC->noise[0] = state->noise[0];
    D_800D35AC->noise[1] = state->noise[1];
    D_800D35AC->reverb[0] = state->reverb[0];
    D_800D35AC->reverb[1] = state->reverb[1];
    if (state->keyOff[0] + state->keyOff[1] != 0) {
        D_800D35AC->keyOff[0] = state->keyOff[0];
        D_800D35AC->keyOff[1] = state->keyOff[1];
        func_800239A8(2);
    }
    if (state->keyOn[0] + state->keyOn[1] != 0) {
        D_800D35AC->keyOn[0] = state->keyOn[0];
        D_800D35AC->keyOn[1] = state->keyOn[1];
    }
    state->keyOn[1] = 0;
    state->keyOn[0] = 0;
    state->keyOff[1] = 0;
    state->keyOff[0] = 0;
    func_80022FA8();
    func_800271F8();
    func_80027734(0);
}

/* Start a sound effect */
void func_80022054(u16 no) {
    DriverState* state = &D_800D50BC;
    Track* track = D_800D35B0;
    s16 tone;
    s16 voice;
    s32 volumes;
    u16 left;
    u16 right;
    s16 scaledLeft;
    s16 scaledRight;
    u16 range;
    u16 rootNote;
    u16 note;
    s32 fineTune;
    u16 value;

    track += no;
    if (track->data2 == 0) {
        func_80024784(no);
        return;
    }
    tone = track->data1 - D_800D5100->firstNote;
    if (tone < 0) {
        goto failed;
    }
    D_800D50B0 += tone;
    D_800D50B8->bend = 0x40;
    voice = func_80024140(D_800D50B0->lowNote, D_800D50B0->highNote, track->bank);
    if (voice == -1 || (D_800D2EB8[track->bank].address & 1)) {
    failed:
        track->position += 4;
        state->keysChanged = 0;
        return;
    }
    if (D_800D50B0->flags & 1) {
        D_800D24C8[voice].released = 0;
        D_800D24C8[voice].sustained = 1;
    } else {
        D_800D24C8[voice].released = 1;
        D_800D24C8[voice].sustained = 0;
    }
    D_800D24C8[voice].used = 1;
    D_800D24C8[voice].note = track->data1;
    D_800D24C8[voice].channel = track->status & 0xF;
    D_800D24C8[voice].track = no;
    D_800D24C8[voice].age = state->usedVoices;
    D_800D24C8[voice].tone = tone;
    D_800D24C8[voice].wavePosition = 0;
    D_800D24C8[voice].holding = 0;
    D_800D24C8[voice].effect = 1;
    D_800D24C8[voice].unk1C = 4;
    D_800D24C8[voice].priority = D_800D50B0->highNote;
    D_800D24C8[voice].id = D_800D50B0->lowNote;
    D_800D24C8[voice].bank = track->bank;
    D_800D24C8[voice].unk24 = track->unk24;
    D_800D24C8[voice].unk26 = track->unk22;
    D_800D24C8[voice].channelVolume = D_800D50B8->finalVolume;
    D_800D24C8[voice].programVolume = D_800D5100->volume;
    D_800D24C8[voice].noteVolume = D_800D3598[track->data2 + 2];
    D_800D24C8[voice].toneVolume = D_800D50B0->volume;
    D_800D24C8[voice].pan[0] = D_800C71F8[func_80024E40(4, 0) >> 2][0];
    D_800D24C8[voice].pan[1] = D_800C71F8[func_80024E40(4, 0) >> 2][1];
    D_800D24C8[voice].unk34 = D_800D50B8->volume;
    value = D_800D50B0->fineTune;
    if (value & 0x80) {
        value |= 0xFF00;
    }
    D_800D24C8[voice].fineTune = value;
    D_800D24C8[voice].bend = D_800D50B8->bend;
    D_800D24C8[voice].bendRange = D_800D50B0->bendRange;
    D_800D24C8[voice].waveSpeed = D_800D50B8->waveSpeed;
    D_800D24C8[voice].key = track->data3;
    D_800D24C8[voice].rootNote = D_800D50B0->rootNote;
    D_800D24C8[voice].sliding = 0;
    D_800D24C8[voice].volumeMode = D_800D50B0->volumeMode;
    D_800D24C8[voice].panPosition = D_800D50B0->pan;
    D_800D24C8[voice].slideNote = 0x78;
    D_800D24C8[voice].slideLeft = 0;
    D_800D24C8[voice].fullRange = 0;
    D_800D24C8[voice].rank = 0;
    state->usedVoices += state->usedVoices < VOICE_COUNT;
    if (D_800D50B0->flags & 0x20) {
        if (D_800D50B0->flags & 0x40) {
            D_800D24C8[voice].wave = D_800D5100->wave;
        } else {
            D_800D24C8[voice].wave = D_800D50B0->wave;
        }
        D_800D24C8[voice].waving = 1;
        D_800D24C8[voice].waveDepth = 0x7F;
    } else {
        D_800D24C8[voice].waving = 0;
    }
    volumes = func_80024D08(voice);
    left = volumes >> 16;
    right = volumes;
    if (D_800D50B0->flags & 0x10) {
        range = D_800D5100->bendRange;
    } else {
        range = D_800D50B0->bendRange;
    }
    if (track->scaled != 0) {
        rootNote = D_800D50B0->rootNote;
        note = track->data1;
        fineTune = D_800D50B0->fineTune;
        if (fineTune & 0x80) {
            fineTune |= ~0xFF;
        }
        D_800D35AC->voices[voice].pitch = (func_80024BE8(rootNote, note, fineTune, D_800D50B8->bend, range) *
            track->pitchScale) >> 12;
        scaledLeft = func_800275B8(left, track->volumeScale[0]);
        scaledRight = func_800275B8(right, track->volumeScale[1]);
        if (state->mono != 0) {
            scaledLeft = scaledRight = func_80027530(scaledLeft, scaledRight);
        }
        D_800D24C8[voice].scaled = 1;
    } else {
        u16 rootNote;
        u16 note;
        s32 fineTune;

        rootNote = D_800D50B0->rootNote;
        note = track->data1;
        fineTune = D_800D50B0->fineTune;
        if (fineTune & 0x80) {
            fineTune |= ~0xFF;
        }
        D_800D35AC->voices[voice].pitch = func_80024BE8(rootNote, note, fineTune, D_800D50B8->bend, range);
        scaledLeft = func_800275B8(left, 0x1000);
        scaledRight = func_800275B8(right, 0x1000);
        D_800D24C8[voice].scaled = 0;
    }
    D_800D35AC->voices[voice].volumeLeft = scaledLeft;
    D_800D35AC->voices[voice].volumeRight = scaledRight;
    D_800D35AC->voices[voice].address = D_800D50B0->address + D_800D2EB8[track->bank].address;
    D_800D35AC->voices[voice].adsr1 = D_800D50B0->adsr1;
    D_800D35AC->voices[voice].adsr2 = D_800D50B0->adsr2;
    func_80024A88(no, voice);
    if (track->reverb != 0) {
        if (voice < 16) {
            state->reverb[0] |= 1 << voice;
        } else {
            state->reverb[1] |= 1 << (voice - 16);
        }
    } else if (D_800D50B0->flags & 0x80) {
        if (voice < 16) {
            state->reverb[0] |= 1 << voice;
        } else {
            state->reverb[1] |= 1 << (voice - 16);
        }
    } else {
        if (voice < 16) {
            state->reverb[0] &= ~(1 << voice);
        } else {
            state->reverb[1] &= ~(1 << (voice - 16));
        }
    }
    if (D_800D50B0->flags & 2) {
        func_80024AE4(no, voice);
        D_800D35AC->control = (D_800D35AC->control & 0xC0FF) | (D_800D50B0->rootNote << 8);
    } else {
        if (voice < 16) {
            state->noise[0] &= ~(1 << voice);
        } else {
            state->noise[1] &= ~(1 << (voice - 16));
        }
    }
    D_800D50B0 -= tone;
    track->position += 4;
}

/* Start the notes of a sequence event */
void func_80022828(u16 no) {
    DriverState* state = &D_800D50BC;
    Track* track = D_800D35B0;
    s16 tone;
    s16 voice;
    s32 volumes;
    u16 range;
    u16 rootNote;
    u16 note;
    s32 fineTune;
    u16 value;

    track += no;
    if (track->data2 == 0) {
        func_8002493C(no);
        return;
    }
    if (D_800D50B8->volume != 0 && !(D_800D2EB8[track->bank].address & 1) && D_800D5100->firstNote - track->data1 <= 0) {
        if (D_800D5100->toneCount == 0xFF) {
            track->firstTone = track->lastTone = track->data1 - D_800D5100->firstNote;
        } else {
            if (D_800D5100->toneCount & 0x80) {
                track->lastTone = D_800D5100->toneCount + 0x80;
                state->singleTone = 0;
            } else {
                track->lastTone = D_800D5100->toneCount;
                state->singleTone = 1;
            }
            track->firstTone = 0;
        }
        for (tone = track->firstTone; tone < track->lastTone + 1; tone++) {
            if (func_80024B88(D_800D5100->toneCount, tone, track->data1) != 0) {
                voice = func_80023CCC(tone);
                if (voice == -1) {
                    break;
                }
                D_800D50B0 += tone;
                if (D_800D50B0->flags & 1) {
                    D_800D24C8[voice].released = 0;
                    D_800D24C8[voice].sustained = 1;
                } else {
                    D_800D24C8[voice].released = 1;
                    D_800D24C8[voice].sustained = 0;
                }
                D_800D24C8[voice].used = 1;
                D_800D24C8[voice].note = track->data1;
                D_800D24C8[voice].channel = track->status & 0xF;
                D_800D24C8[voice].track = no;
                D_800D24C8[voice].age = state->usedVoices;
                D_800D24C8[voice].tone = tone;
                D_800D24C8[voice].wavePosition = 0;
                D_800D24C8[voice].effect = 0;
                D_800D24C8[voice].unk1C = 0;
                D_800D24C8[voice].priority = D_800D50B0->highNote;
                D_800D24C8[voice].id = D_800D50B0->lowNote;
                D_800D24C8[voice].bank = track->bank;
                D_800D24C8[voice].channelVolume = D_800D50B8->finalVolume;
                D_800D24C8[voice].programVolume = D_800D5100->volume;
                D_800D24C8[voice].noteVolume = D_800D3598[track->data2 + 2];
                D_800D24C8[voice].toneVolume = D_800D50B0->volume;
                D_800D24C8[voice].pan[0] = D_800C71F8[func_80024E40(0, 0) >> 2][0];
                D_800D24C8[voice].pan[1] = D_800C71F8[func_80024E40(0, 0) >> 2][1];
                D_800D24C8[voice].unk34 = D_800D50B8->volume;
                value = D_800D50B0->fineTune;
    if (value & 0x80) {
        value |= 0xFF00;
    }
    D_800D24C8[voice].fineTune = value;
                D_800D24C8[voice].bend = D_800D50B8->bend;
                D_800D24C8[voice].bendRange = D_800D50B0->bendRange;
                D_800D24C8[voice].waveSpeed = D_800D50B8->waveSpeed;
                D_800D24C8[voice].key = track->data3;
                D_800D24C8[voice].rootNote = D_800D50B0->rootNote;
                D_800D24C8[voice].scaled = 0;
                D_800D24C8[voice].sliding = 0;
                D_800D24C8[voice].volumeMode = D_800D50B0->volumeMode;
                D_800D24C8[voice].panPosition = D_800D50B8->pan;
                D_800D24C8[voice].slideNote = 0x78;
                if (D_800D5100->toneCount == 0xFF) {
                    D_800D24C8[voice].fullRange = 1;
                    D_800D24C8[voice].rank = 0x40;
                } else {
                    D_800D24C8[voice].fullRange = 0;
                    D_800D24C8[voice].rank = D_800D5100->rank;
                }
                if (D_800D50B8->sustain == 0x7F) {
                    D_800D24C8[voice].holding = 1;
                }
                if ((D_800D50B0->flags & 0x20) && D_800D50B8->waveDepth != 0) {
                    if (D_800D50B0->flags & 0x40) {
                        D_800D24C8[voice].wave = D_800D5100->wave;
                    } else {
                        D_800D24C8[voice].wave = D_800D50B0->wave;
                    }
                    D_800D24C8[voice].waving = 1;
                    D_800D24C8[voice].waveDepth = D_800D50B8->waveDepth;
                } else {
                    D_800D24C8[voice].waving = 0;
                    D_800D24C8[voice].waveDepth = 0;
                }
                if (D_800D50B0->flags & 0x10) {
                    range = D_800D5100->bendRange;
                } else {
                    range = D_800D50B0->bendRange;
                }
                rootNote = D_800D50B0->rootNote;
                note = track->data1;
                fineTune = D_800D50B0->fineTune;
                if (fineTune & 0x80) {
                    fineTune |= ~0xFF;
                }
                D_800D35AC->voices[voice].pitch = func_80024BE8(rootNote, note, fineTune, D_800D50B8->bend, range);
                volumes = func_80024D08(voice);
                D_800D35AC->voices[voice].volumeLeft = volumes >> 16;
                D_800D35AC->voices[voice].volumeRight = volumes;
                D_800D35AC->voices[voice].address = D_800D50B0->address + D_800D2EB8[track->bank].address;
                D_800D35AC->voices[voice].adsr1 = D_800D50B0->adsr1;
                D_800D35AC->voices[voice].adsr2 = D_800D50B0->adsr2;
                func_80024A88(no, voice);
                if (D_800D50B0->flags & 0x80) {
                    if (voice < 16) {
                        state->reverb[0] |= 1 << voice;
                    } else {
                        state->reverb[1] |= 1 << (voice - 16);
                    }
                } else {
                    if (voice < 16) {
                        state->reverb[0] &= ~(1 << voice);
                    } else {
                        state->reverb[1] &= ~(1 << (voice - 16));
                    }
                }
                if (voice < 16) {
                    state->noise[0] &= ~(1 << voice);
                } else {
                    state->noise[1] &= ~(1 << (voice - 16));
                }
                state->usedVoices += state->usedVoices < VOICE_COUNT;
                D_800D50B0 -= tone;
                if (state->singleTone != 0) {
                    state->singleTone = 0;
                    break;
                }
            }
        }
    }
    track->position += 3;
}

/* Update the vibrato, slides and fades of the voices */
void func_80022FA8() {
    Track* track = D_800D35B0;
    DriverState* state = &D_800D50BC;
    s16 i;
    u16 note;
    u16 rootNote;
    s16 fineTune;
    u16 bend;
    u16 range;
    s32 waves;
    s32 level;
    s32 scale;
    s32 volumes;
    s32 pitch;
    u16 left;
    u16 right;

    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].used == 1 && D_800D24C8[i].track < TRACK_COUNT) {
            track += D_800D24C8[i].track;
            if ((D_800D24C8[i].waving == 1 || D_800D24C8[i].sliding == 1 || track->pitchScaled == 1) && track->opened == 0 && track->playing == 0) {
                fineTune = D_800D24C8[i].fineTune;
                note = D_800D24C8[i].note;
                rootNote = D_800D24C8[i].rootNote;
                bend = D_800D24C8[i].bend;
                range = D_800D24C8[i].bendRange;
                if (D_800D24C8[i].waving == 1 || D_800D24C8[i].sliding == 1) {
                    if (rootNote <= note) {
                        rootNote = 0x78 - (note - rootNote);
                    } else {
                        rootNote = rootNote - note + 0x78;
                    }
                    if (D_800D24C8[i].waving != 0) {
                        if (state->frameRate == 60 && (D_800D24C8[i].waveSpeed & 0xFFF) == 0x78) {
                            if ((D_800D24C8[i].waveSpeed & 0xF000) != 0) {
                                D_800D24C8[i].waveSpeed = (D_800D24C8[i].waveSpeed & 0xFFF) | ((D_800D24C8[i].waveSpeed & 0xF000) - 0x1000);
                                D_800D24C8[i].wavePosition += D_800D24C8[i].waveSpeed & 0xFFF;
                            } else {
                                D_800D24C8[i].waveSpeed |= 0x6000;
                            }
                        } else {
                            D_800D24C8[i].wavePosition += D_800D24C8[i].waveSpeed & 0xFFF;
                        }
                        if (((s32)D_800D2EB8[track->bank].header & 3) == 0) {
                            D_800D35A8 = D_800D2EB8[track->bank].header;
                            waves = (s32)D_800D35A8 + D_800D35A8->waves;
                            if (waves != -1) {
                                if ((waves & 1) == 0) {
                                D_800D359C = (u16*)waves;
                                D_800D35A0 = (u8*)waves;
                                if (D_800D24C8[i].wavePosition >= 0xF0) {
                                    D_800D24C8[i].wavePosition = (D_800D24C8[i].waveSpeed & 0xFFF) >> 1;
                                }
                                level = D_800D35A0[D_800D359C[1 + D_800D24C8[i].wave] + D_800D24C8[i].wavePosition / 4];
                                } else {
                                level = 0x80;
                                }
                            } else {
                                level = 0x80;
                            }
                        } else {
                                level = 0x80;
                        }
                        note = D_800D24C8[i].slideNote;
                        if (D_800D24C8[i].unk1C == 0) {
                            if (D_800D24C8[i].bend >= 0x40) {
                                s32 change = (D_800D24C8[i].bend - 0x40) * D_800D24C8[i].bendRange;
                                s32 semitones = change / 64;
                                note += semitones;
                                fineTune += change / 4 - (semitones << 4);
                            } else {
                                s32 change = (0x40 - D_800D24C8[i].bend) * D_800D24C8[i].bendRange;
                                s32 semitones = change / 64;
                                note -= semitones;
                                fineTune += -(change / 4) + (semitones << 4);
                            }
                            range = 1;
                        }
                        bend = level * D_800D24C8[i].waveDepth / 255 - (((D_800D24C8[i].waveDepth + 1) >> 1) - 0x40);
                    }
                    if (D_800D24C8[i].sliding != 0) {
                        D_800D24C8[i].slideLeft &= 0x7FFF;
                        if (D_800D24C8[i].slideLeft != 0) {
                            D_800D24C8[i].slideLeft--;
                            if (D_800D24C8[i].slideTo & 0x80) {
                                s32 change = (D_800D24C8[i].slideTime - D_800D24C8[i].slideLeft) * (u8)-(u8)D_800D24C8[i].slideTo;
                                change = change * 192 / (D_800D24C8[i].slideTime * 120);
                                note = D_800D24C8[i].slideNote - (D_800D24C8[i].slideTime - D_800D24C8[i].slideLeft) * (0x100 - D_800D24C8[i].slideTo) / 10 / D_800D24C8[i].slideTime;
                                fineTune -= change % 16;
                            } else {
                                s32 change = (D_800D24C8[i].slideTime - D_800D24C8[i].slideLeft) * D_800D24C8[i].slideTo;
                                change = change * 192 / (D_800D24C8[i].slideTime * 120);
                                note = D_800D24C8[i].slideNote + (D_800D24C8[i].slideTime - D_800D24C8[i].slideLeft) * D_800D24C8[i].slideTo / 10 / D_800D24C8[i].slideTime;
                                fineTune += change % 16;
                            }
                            if (note < 13) {
                                note = 12;
                            }
                            if (note >= 243) {
                                note = 243;
                            }
                            track->slideNote = note;
                            if (D_800D24C8[i].slideLeft == 0) {
                                D_800D24C8[i].slideNote = note;
                                D_800D24C8[i].sliding = 0;
                            }
                        }
                    }
                }
                if (D_800D24C8[i].scaled == 1 || track->pitchScaled == 1) {
                    scale = track->pitchScale;
                } else {
                    scale = 0x1000;
                }
                pitch = (scale * func_80024BE8(rootNote, note, fineTune, bend, range)) >> 12;
                D_800D35AC->voices[i].pitch = pitch;
            }
            if (D_800D24C8[i].effect == 1 && (D_800D24C8[i].fading == 1 || D_800D24C8[i].panning == 1 || track->volumeScaled == 1)) {
                if (D_800D24C8[i].fading == 1) {
                    if (D_800D24C8[i].fadeTo == D_800D24C8[i].fadeFrom) {
                        D_800D24C8[i].fading = 0;
                    } else {
                        D_800D24C8[i].fadeLeft &= 0x7FFF;
                        if (D_800D24C8[i].fadeLeft != 0) {
                            D_800D24C8[i].noteVolume = func_80026E80(D_800D24C8[i].fadeTo, D_800D24C8[i].fadeFrom, D_800D24C8[i].fadeTime, D_800D24C8[i].fadeLeft);
                            D_800D24C8[i].fadeLeft--;
                        } else {
                            D_800D24C8[i].noteVolume = D_800D24C8[i].fadeTo;
                            D_800D24C8[i].fading = 0;
                        }
                    }
                }
                if (D_800D24C8[i].panning == 1) {
                    if (D_800D24C8[i].panTo == D_800D24C8[i].panFrom) {
                        D_800D24C8[i].panning = 0;
                    } else {
                        D_800D24C8[i].panLeft &= 0x7FFF;
                        if (D_800D24C8[i].panLeft != 0) {
                            D_800D24C8[i].panPosition = func_80026E80(D_800D24C8[i].panTo, D_800D24C8[i].panFrom, D_800D24C8[i].panTime, D_800D24C8[i].panLeft);
                            D_800D24C8[i].panLeft--;
                        } else {
                            D_800D24C8[i].panPosition = D_800D24C8[i].panTo;
                            D_800D24C8[i].panning = 0;
                        }
                        D_800D24C8[i].pan[0] = D_800C71F8[D_800D24C8[i].panPosition >> 2][0];
                        D_800D24C8[i].pan[1] = D_800C71F8[D_800D24C8[i].panPosition >> 2][1];
                    }
                }
                volumes = func_80024D08(i);
                left = volumes >> 16;
                right = volumes;
                if (D_800D24C8[i].scaled == 1 || track->volumeScaled == 1) {
                    left = func_800275B8(left, track->volumeScale[0]);
                    right = func_800275B8(right, track->volumeScale[1]);
                }
                if (state->mono != 0) {
                    left = right = func_80027530(left, right);
                }
                D_800D35AC->voices[i].volumeLeft = left;
                D_800D35AC->voices[i].volumeRight = right;
            }
            track -= D_800D24C8[i].track;
        }
    }
}

/* Wait a few SPU cycles */
void func_800239A8(s32 count) {
    s32 i = count * 0x300;

    while (--i != -1) {
    }
}

/* Program and volume tables of the bank of a track */
BankHeader* func_800239D4(u16 no) {
    DriverState* state = &D_800D50BC;
    Track* track = D_800D35B0;
    BankHeader* header;

    track += no;
    header = D_800D2EB8[track->bank].header;
    if (((u32)header & 3) == 0) {
        D_800D35A8 = header;
        state->header = (u8*)header;
        D_800D358C = track->sequence;
        D_800D3598 = (u8*)header + header->volumes;
        D_800D3594 = D_800D3590 = (u16*)((u8*)header + *(s32*)((u8*)header + track->effect * 0x10 + 0x10));
    } else {
        header = NULL;
    }
    return header;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_800239D4);

/* Select the program, the channel and the first tone of an event */
u16 func_80023A7C(u16 no) {
    DriverState* state = &D_800D50BC;
    Track* track = D_800D35B0;
    u16 found;
    u8 channel;

    track += no;
    if (track->playing == 0 && track->effect == 1 && D_800D35A8->effectPrograms != -1) {
        found = 1;
        D_800D5100 = (Program*)(state->header + D_800D35A8->effectPrograms +
                                (D_800D3590[D_800D358C[track->position + 3] + 0xC9] + 0x190));
        D_800D50B0 = (Tone*)(D_800D3590[D_800D358C[track->position + 3] + 0xC9] + (state->header + D_800D35A8->effectPrograms) + 0x198);
        D_800D50B4 = state->header + D_800D35A8->effectPrograms;
        D_800D50B8 = (Channel*)(state->header + D_800D35A8->effectPrograms + (no * 0x10 + 0x10));
    } else {
        if (track->playing == 0 || track->effect == 1) {
            return 0;
        }
        channel = track->status;
        channel &= 0xF;
        if (track->status < 0xA0 && (D_800D3590[D_800D358C[channel * 0x10 + 0x12] + 1] == 0xFFFF ||
                                     D_800D3590[0] < D_800D358C[channel * 0x10 + 0x12] || D_800D35A8->programs == -1)) {
            found = 0;
            track->position += 3;
        } else {
            found = 1;
            D_800D5100 = (Program*)(D_800D35A8->programs + state->header + D_800D3590[D_800D358C[channel * 0x10 + 0x12] + 1]);
            D_800D50B0 = (Tone*)(D_800D35A8->programs + state->header + D_800D3590[D_800D358C[channel * 0x10 + 0x12] + 1] + 8);
            D_800D50B4 = track->sequence;
            D_800D50B8 = (Channel*)(track->sequence + (channel * 0x10 + 0x10));
        }
    }
    return found;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_80023A7C);

/* DriverVoice for a note of a sequence, or -1 */
s16 func_80023CCC(u16 tone) {
    DriverState* state = &D_800D50BC;
    u16 oldest = VOICE_COUNT;
    s16 voice = -1;
    s16 no;
    u8 rank;
    u16 i;

    D_800D50B0 += tone;
    if (D_800D5100->toneCount == 0xFF && D_800D50B0->lowNote != 0) {
        for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
            no = state->nextVoice % VOICE_COUNT;
            if (D_800D24C8[no].used == 1 && D_800D24C8[no].effect == 0 && D_800D24C8[no].fullRange == 1 &&
                D_800D24C8[no].id == D_800D50B0->lowNote) {
                voice = no;
                D_800D50B0 -= tone;
                goto found;
            }
        }
    }
    D_800D50B0 -= tone;
    for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
        no = state->nextVoice % VOICE_COUNT;
        if (D_800D24C8[no].used == 0 && D_800D24C8[no].effect == 0) {
            return no;
        }
    }
    for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
        no = state->nextVoice % VOICE_COUNT;
        if (D_800D24C8[no].used == 1 && D_800D24C8[no].effect == 0 && D_800D24C8[no].released == 1 && D_800D24C8[no].age < oldest) {
            if (D_800D24C8[no].fullRange == 1) {
                rank = 0x40;
            } else {
                rank = D_800D5100->rank;
            }
            if (rank >= D_800D24C8[no].rank) {
                oldest = D_800D24C8[voice].age;
                voice = no;
            }
        }
    }
    if (oldest == VOICE_COUNT) {
        for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
            no = state->nextVoice % VOICE_COUNT;
            if (D_800D24C8[no].used == 1 && D_800D24C8[no].effect == 0 && D_800D24C8[no].released == 0 && D_800D24C8[no].age < oldest) {
                if (D_800D24C8[no].fullRange == 1) {
                    rank = 0x40;
                } else {
                    rank = D_800D5100->rank;
                }
                if (rank >= D_800D24C8[no].rank) {
                    oldest = D_800D24C8[voice].age;
                    voice = no;
                }
            }
        }
        if (oldest == VOICE_COUNT) {
            return voice;
        }
    }
found:
    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].age > oldest) {
            D_800D24C8[i].age--;
        }
    }
    state->usedVoices--;
    return voice;
}

/* DriverVoice for a sound effect, or -1 */
s16 func_80024140(u16 id, u16 priority, u16 bank) {
    DriverState* state = &D_800D50BC;
    s16 oldest = VOICE_COUNT;
    s16 voice = -1;
    s16 no;
    u16 rank;
    s16 i;
    s16 j;
    s32 used;

    if (id != 0) {
        for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
            no = state->nextVoice % VOICE_COUNT;
            if (D_800D24C8[no].effect == 1 && D_800D24C8[no].id == id && D_800D24C8[no].bank == bank) {
                for (j = 0; j < VOICE_COUNT; j++) {
                    if (D_800D24C8[no].age < D_800D24C8[j].age && D_800D24C8[no].age != 0xFFFF) {
                        D_800D24C8[j].age--;
                    }
                }
                state->usedVoices--;
                return no;
            }
        }
    }
    used = 0;
    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].effect == 1 && D_800D24C8[i].used == 1) {
            used++;
        }
    }
    if (used >= state->effectVoices) {
        for (j = 0; j < VOICE_COUNT; j++) {
            for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
                no = state->nextVoice % VOICE_COUNT;
                if (D_800D24C8[no].used == 1 && D_800D24C8[no].effect == 1 && D_800D24C8[no].age >= j && D_800D24C8[no].age < oldest) {
                    oldest = D_800D24C8[no].age;
                    voice = no;
                }
            }
            if (oldest != VOICE_COUNT && D_800D24C8[voice].priority <= priority) {
                goto found;
            }
            oldest = VOICE_COUNT;
        }
        return -1;
    }
    for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
        no = state->nextVoice % VOICE_COUNT;
        if (D_800D24C8[no].used == 0) {
            return no;
        }
    }
    for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
        no = state->nextVoice % VOICE_COUNT;
        if (D_800D24C8[no].used == 1 && D_800D24C8[no].released == 1 && D_800D24C8[no].effect == 0 && D_800D24C8[no].age < oldest) {
            if (D_800D24C8[no].fullRange == 1) {
                rank = 0x40;
            } else {
                rank = priority;
            }
            if (D_800D24C8[no].rank <= (s16)rank) {
                oldest = D_800D24C8[no].age;
                voice = no;
            }
        }
    }
    if (oldest == VOICE_COUNT) {
        for (i = 0; i < VOICE_COUNT; i++, state->nextVoice++) {
            no = state->nextVoice % VOICE_COUNT;
            if (D_800D24C8[no].used == 1 && D_800D24C8[no].released == 0 && D_800D24C8[no].effect == 0 && D_800D24C8[no].age < oldest) {
                if (D_800D24C8[no].fullRange == 1) {
                    rank = 0x40;
                } else {
                    rank = priority;
                }
                if (D_800D24C8[no].rank <= (s16)rank) {
                    oldest = D_800D24C8[no].age;
                    voice = no;
                }
            }
        }
        if (oldest == VOICE_COUNT) {
            return -1;
        }
    }
found:
    for (j = 0; j < VOICE_COUNT; j++) {
        if (D_800D24C8[j].age > oldest && D_800D24C8[j].age != 0xFFFF) {
            D_800D24C8[j].age--;
        }
    }
    state->usedVoices--;
    return voice;
}

/* Release the voices of a sound effect */
u16 func_80024784(u16 no) {
    u32 own = 0;
    u32 others = 0;
    Track* track = D_800D35B0;
    u16 i;

    track += no;
    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].used == 1 && D_800D24C8[i].effect == 1 && D_800D24C8[i].sustained == 1 &&
            D_800D24C8[i].key == track->data3 && D_800D24C8[i].note == track->data1 && D_800D24C8[i].bank == track->bank) {
            if (D_800D24C8[i].track == no) {
                own |= 1 << i;
            } else {
                others |= 1 << i;
            }
        }
    }
    if (own == 0) {
        own = others;
    }
    for (i = 0; i < VOICE_COUNT; i++) {
        if (own & (1 << i)) {
            func_80024B2C(no, i);
            D_800D24C8[i].released = 1;
        }
    }
    track->position += 4;
    return i;
}

/* Note off */
u16 func_8002493C(u16 no) {
    Track* track = D_800D35B0;
    u16 i;

    track += no;
    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].used == 1 && D_800D24C8[i].effect == 0 && D_800D24C8[i].track == no &&
            D_800D24C8[i].note == track->data1 && D_800D24C8[i].bank == track->bank &&
            D_800D24C8[i].channel == (track->status & 0xF)) {
            if (D_800D24C8[i].sustained != 0) {
                if (D_800D24C8[i].holding == 0) {
                    D_800D24C8[i].released = 1;
                } else {
                    D_800D24C8[i].holding = 0;
                }
            } else {
                D_800D24C8[i].released = 1;
                D_800D24C8[i].holding = 0;
            }
            func_80024B2C(no, i);
        }
    }
    track->position += 3;
    return no;
}

/* Add a voice to the ones a track starts */
void func_80024A88(u16 no, u16 voice) {
    Track* track = D_800D35B0;

    track += no;
    if (voice < 16) {
        track->keyOn[0] |= 1 << voice;
    } else {
        track->keyOn[1] |= 1 << (voice - 16);
    }
}

/* Make a voice play noise */
void func_80024AE4(u16 no, u16 voice) {
    DriverState* state = &D_800D50BC;

    if (voice < 16) {
        state->noise[0] |= 1 << voice;
    } else {
        state->noise[1] |= 1 << (voice - 16);
    }
}

/* Add a voice to the ones a track stops */
void func_80024B2C(u16 no, u16 voice) {
    Track* track = D_800D35B0;

    track += no;
    if (voice < 16) {
        track->keyOff[0] |= 1 << voice;
    } else {
        track->keyOff[1] |= 1 << (voice - 16);
    }
}

/* Whether a tone of the program plays a note */
u16 func_80024B88(u16 kind, u16 tone, u16 note) {
    if (kind == 0xFF) {
        kind = 1;
    } else {
        D_800D50B0 += tone;
        kind = D_800D50B0->lowNote <= note && D_800D50B0->highNote >= note;
        D_800D50B0 -= tone;
    }
    return kind;
}

/* Pitch of a note */
u16 func_80024BE8(u16 root, u16 note, s16 fineTune, u16 bend, u16 range) {
    if (note < root) {
        return D_800C6938[((12 - (root - note) % 12) << 4) + (((range * (bend - 0x40)) >> 2) + 0xD0) + fineTune] >>
               ((root - note) / 12 + 1);
    } else {
        return D_800C6938[(((note - root) % 12) << 4) + (((range * (bend - 0x40)) >> 2) + 0xD0) + fineTune] << ((note - root) / 12);
    }
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_80024BE8);

/* Volume of a voice: the left one in the high half */
s32 func_80024D08(u16 no) {
    DriverState* state = &D_800D50BC;
    s32 volume;
    s16 mode;
    s32 scaled;
    s16 left;
    s16 right;
    s16 value;
    s16 i;

    volume = (D_800D24C8[no].channelVolume * D_800D24C8[no].programVolume * D_800D24C8[no].noteVolume * D_800D24C8[no].toneVolume) >> 14;
    mode = D_800D24C8[no].volumeMode;
    left = right = 0;
    for (i = 0; i < 2; i++) {
        scaled = (volume * VOICE_VALUES[no][i + 0x18]) >> 7;
        value = scaled;
        if (mode != 0) {
            value = ((s16)scaled >> 7) | (mode << 8);
        }
        if (i == 0) {
            left = value;
        } else {
            right = value;
        }
    }
    if (state->mono != 0) {
        left = right = func_80027530(left, right);
    }
    return (left << 16) | right;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_80024D08);

/* Pan of a tone, combined with those of the program and the channel */
u16 func_80024E40(u16 kind, u16 tone) {
    u16 no = tone;

    D_800D50B0 += no;
    if (kind == 4) {
        tone = D_800D50B0->pan;
    } else {
        tone = D_800C6DF8[(D_800D50B0->pan >> 2) + ((D_800D5100->pan >> 2) << 5)];
        tone = D_800C6DF8[(tone >> 2) + ((D_800D50B8->pan >> 2) << 5)];
    }
    kind = tone;
    D_800D50B0 -= no;
    return kind;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_80024E40);

/* Tone of a sound effect, or 0 */
s32 func_80024EE8(u16 bank, u16 program, u16 tone) {
    DriverState* state = &D_800D50BC;
    BankHeader* header = D_800D2EB8[bank].header;
    u16* effects;

    if (((u32)header & 3) == 0 && bank < BANK_COUNT && program < 128 && tone < 128) {
        state->header = (u8*)header;
        D_800D35A8 = header;
        D_800D35A4 = effects = (u16*)((u8*)header + header->effects);
        if (state->effectVoices != 0 && D_800D2EB8[bank].used == 1 && header->magic == 0x64685353 && header->effectPrograms != -1 &&
            effects[0] >= program && effects[program + 1] != 0xFFFF && effects[effects[program + 1] / 2] >= tone) {
            D_800D3590 = (u16*)((u8*)header + header->effectPrograms);
            D_800D3598 = (u8*)header + header->volumes;
            return (s32)((u8*)header + effects[tone + effects[program + 1] / 2 + 1] + header->effects);
        }
        return 0;
    }
    return 0;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_80024EE8);

/* Play a sound effect */
s16 func_80025028(u16 bank, u16 program, u16 tone) {
    Track* track = D_800D35B0;
    DriverState* state = &D_800D50BC;
    s16 result = -1;
    s32 data;
    s16 i;

    data = func_80024EE8(bank, program, tone);
    if (data != 0) {
        for (i = 0; i < TRACK_COUNT; i++, track++) {
            if (track->opened == 0 && track->playing == 0 && track->effectPlaying == 0 && track->effect == 0) {
                track->effectPlaying = 1;
                track->effect = 1;
                track->delay = 0;
                track->ended = 0;
                track->sequence = (u8*)data;
                track->position = 0;
                track->bank = bank;
                track->unk24 = program;
                track->unk22 = tone;
                track->tempo = 60;
                track->tick = 0x1E0000 / state->frameRate;
                if (state->reverbNext != 0) {
                    track->reverb = 1;
                    state->reverbNext = 0;
                } else {
                    track->reverb = 0;
                }
                track->jumped = 0;
                track->loopCount = 0;
                track->looping = 0;
                track->volumeScale[1] = 0;
                track->volumeScale[0] = 0;
                track->scaled = 0;
                if (state->scaleNext != 0) {
                    track->scaled = 1;
                    track->volumeScale[0] = state->nextVolume[0];
                    track->volumeScale[1] = state->nextVolume[1];
                    track->pitchScale = state->nextPitch;
                    state->nextPitch = 0;
                    state->nextVolume[1] = 0;
                    state->nextVolume[0] = 0;
                    state->scaleNext = 0;
                }
                result = i;
                break;
            }
        }
    }
    return result;
}

/* End of the track */
void func_800251E8(u16 no) {
    Track* track = D_800D35B0;
    s16 i;

    track += no;
    if (track->effect == 1) {
        track->ended = 1;
        track->delay = 0;
        track->effect = 0;
        track->pitchScaled = 0;
        track->volumeScaled = 0;
        track->scaled = 0;
        track->reverb = 0;
    } else {
        track->position = 0x110;
        track->playing = 0;
    }
    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].track == no && D_800D24C8[i].effect == 0) {
            D_800D24C8[i].waving = 0;
            D_800D24C8[i].bend = 0x40;
        }
    }
    track->lastStatus = track->status;
}

/* Tempo change */
void func_800252BC(u16 no) {
    Track* track = D_800D35B0;
    u8* data;

    track += no;
    data = track->sequence + track->position;
    track->tempo = data[2] | (data[3] << 8);
    track->tick = (((track->resolution * track->tempo) << 12) / D_800D50BC.frameRate) / 60;
    track->position += 4;
}

/* Program change */
void func_80025380(u16 no) {
    Track* track = D_800D35B0;

    track += no;
    if (track->effect == 0) {
        D_800D50B8->program = D_800D358C[track->position + 1];
        D_800D50B8->bend = 0x40;
        D_800D50B8->sustain = 0x40;
    }
    track->position += 2;
}

/* Modulation */
void func_800253F8(u16 no) {
    Track* track = D_800D35B0;
    u16 i;

    track += no;
    if (track->effect != 0) {
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].effect == 1 && D_800D24C8[i].key == D_800D358C[track->position + 3] &&
                D_800D24C8[i].note == D_800D358C[track->position + 4] && D_800D24C8[i].bank == track->bank &&
                D_800D24C8[i].track == no && D_800D24C8[i].used == 1) {
                D_800D24C8[i].waveDepth = D_800D358C[track->position + 2];
                D_800D24C8[i].waving = 1;
            }
        }
        track->position += 5;
    } else {
        D_800D50B8->waveDepth = D_800D358C[track->position + 2];
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].channel == (track->status & 0xF) && D_800D24C8[i].bank == track->bank && D_800D24C8[i].track == no &&
                D_800D24C8[i].used == 1) {
                D_800D24C8[i].waveDepth = D_800D358C[track->position + 2];
                D_800D24C8[i].waving = 1;
            }
        }
        track->position += 3;
    }
}

/* Speed of the modulation */
void func_800255D8(u16 no) {
    Track* track = D_800D35B0;
    u16 speed;
    u16 i;

    track += no;
    speed = 240 / (60 - D_800D358C[track->position + 2] * 58 / 127);
    if (track->effect != 0) {
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].channel == (track->status & 0xF) && D_800D24C8[i].key == D_800D358C[track->position + 3] &&
                D_800D24C8[i].note == D_800D358C[track->position + 4] && D_800D24C8[i].bank == track->bank &&
                D_800D24C8[i].track == no && D_800D24C8[i].used == 1) {
                D_800D24C8[i].waveSpeed = speed;
            }
        }
        track->position += 5;
    } else {
        D_800D50B8->waveSpeed = speed;
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].channel == (track->status & 0xF) && D_800D24C8[i].bank == track->bank && D_800D24C8[i].track == no &&
                D_800D24C8[i].used == 1) {
                D_800D24C8[i].waveSpeed = speed;
            }
        }
        track->position += 3;
    }
}

/* Slide to another note */
void func_80025800(u16 no) {
    Track* track = D_800D35B0;
    DriverState* state = &D_800D50BC;
    u16 i;

    track += no;
    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].used == 1 && D_800D24C8[i].effect == 1 && D_800D24C8[i].bank == track->bank &&
            D_800D24C8[i].key == D_800D358C[track->position + 4] && D_800D24C8[i].note == D_800D358C[track->position + 5] &&
            D_800D24C8[i].track == no) {
            if (D_800D24C8[i].slideLeft != 0) {
                D_800D24C8[i].slideNote = track->slideNote;
            }
            D_800D24C8[i].sliding = 1;
            D_800D24C8[i].slideTo = D_800D358C[track->position + 3];
            D_800D24C8[i].slideLeft = (D_800D358C[track->position + 2] << 2) * state->frameRate / 60;
            D_800D24C8[i].slideTime = (D_800D358C[track->position + 2] << 2) * state->frameRate / 60;
        }
    }
    track->position += 6;
}

/* Volume of a channel, or fade of an effect */
void func_800259B4(u16 no) {
    Track* track = D_800D35B0;
    DriverState* state = &D_800D50BC;
    s32 volumes;
    s16 i;

    track += no;
    if (track->effect != 0) {
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].used == 1 && D_800D24C8[i].effect == 1 && D_800D24C8[i].bank == track->bank &&
                D_800D24C8[i].key == D_800D358C[track->position + 4] && D_800D24C8[i].note == D_800D358C[track->position + 5] &&
                D_800D24C8[i].track == no) {
                D_800D24C8[i].fading = 1;
                D_800D24C8[i].fadeTo = D_800D358C[track->position + 3];
                D_800D24C8[i].fadeFrom = D_800D24C8[i].noteVolume;
                D_800D24C8[i].fadeLeft = (D_800D358C[track->position + 2] << 2) * state->frameRate / 60;
                D_800D24C8[i].fadeTime = (D_800D358C[track->position + 2] << 2) * state->frameRate / 60;
            }
        }
        track->position += 6;
    } else {
        D_800D50B8->volume = D_800D358C[track->position + 2];
        D_800D50B8->finalVolume = (*D_800D50B4 * D_800D50B8->volume) >> 7;
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].used == 1 && D_800D24C8[i].channel == (track->status & 0xF) && D_800D24C8[i].bank == track->bank &&
                D_800D24C8[i].released != 1 && D_800D24C8[i].track == no) {
                D_800D24C8[i].channelVolume = D_800D50B8->finalVolume;
                volumes = func_80024D08(i);
                D_800D35AC->voices[i].volumeLeft = volumes >> 16;
                D_800D35AC->voices[i].volumeRight = volumes;
            }
        }
        track->position += 3;
    }
}

/* Pan of a channel, or its slide in an effect */
void func_80025CC8(u16 no) {
    Track* track = D_800D35B0;
    DriverState* state = &D_800D50BC;
    s32 volumes;
    u16 i;

    track += no;
    if (track->effect != 0) {
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].used == 1 && D_800D24C8[i].effect == 1 && D_800D24C8[i].bank == track->bank &&
                D_800D24C8[i].key == D_800D358C[track->position + 4] && D_800D24C8[i].note == D_800D358C[track->position + 5] &&
                D_800D24C8[i].track == no) {
                D_800D24C8[i].panning = 1;
                D_800D24C8[i].panTo = D_800D358C[track->position + 3];
                D_800D24C8[i].panFrom = D_800D24C8[i].panPosition;
                D_800D24C8[i].panLeft = (D_800D358C[track->position + 2] << 2) * state->frameRate / 60;
                D_800D24C8[i].panTime = (D_800D358C[track->position + 2] << 2) * state->frameRate / 60;
            }
        }
        track->position += 6;
    } else {
        D_800D50B8->pan = D_800D358C[track->position + 2];
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].channel == (track->status & 0xF) && D_800D24C8[i].bank == track->bank && D_800D24C8[i].track == no &&
                D_800D24C8[i].released != 1 && D_800D24C8[i].used == 1) {
                D_800D24C8[i].panPosition = D_800D358C[track->position + 2];
                D_800D24C8[i].pan[0] = D_800C71F8[func_80024E40(0, D_800D24C8[i].tone) >> 2][0];
                D_800D24C8[i].pan[1] = D_800C71F8[func_80024E40(0, D_800D24C8[i].tone) >> 2][1];
                volumes = func_80024D08(i);
                D_800D35AC->voices[i].volumeLeft = volumes >> 16;
                D_800D35AC->voices[i].volumeRight = volumes;
            }
        }
        track->position += 3;
    }
}

/* Sustain pedal */
void func_80025FF8(u16 no) {
    Track* track = D_800D35B0;
    u16 i;

    track += no;
    D_800D50B8->sustain = D_800D358C[track->position + 2];
    if (D_800D358C[track->position + 2] == 0) {
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].channel == (track->status & 0xF) && D_800D24C8[i].bank == track->bank && D_800D24C8[i].track == no &&
                D_800D24C8[i].sustained != 0) {
                if (D_800D50B8->sustain == 0) {
                    func_80024B2C(no, i);
                    D_800D24C8[i].released = 1;
                } else {
                    D_800D24C8[i].holding = 1;
                }
            }
        }
    }
    track->position += 3;
}

/* Jump back in an effect, a number of times or for ever */
void func_80026160(u16 no) {
    Track* track = D_800D35B0;
    u8 status;

    track += no;
    track->looping = 1;
    track->jumped = 1;
    if (D_800D358C[track->position + 4] != 0) {
        if (track->loopCount == D_800D358C[track->position + 4]) {
            track->looping = 0;
            track->loopCount = 0;
            track->jumped = 0;
        } else {
            track->loopPosition = (D_800D358C[track->position + 3] << 8) + D_800D358C[track->position + 2];
            status = D_800D358C[track->loopPosition];
            track->loopCount++;
            track->loopStatus = status;
        }
    } else {
        track->loopPosition = D_800D358C[track->position + 3] << 8;
        track->loopPosition |= D_800D358C[track->position + 2];
        track->loopStatus = D_800D358C[track->loopPosition];
    }
    track->position += 5;
}

/* Value of the selected parameter */
void func_80026240(u16 no) {
    Track* track = D_800D35B0;
    u16 i;

    track += no;
    switch (track->parameter) {
    case 0:
        track->parameter = 0;
        track->loopTimes = track->data2;
        break;
    case 4:
        D_800D50B0->adsr1 &= 0xFF;
        D_800D50B0->adsr1 |= (127 - track->data2) << 8;
        goto apply;
    case 5:
        D_800D50B0->adsr1 &= 0xFF;
        D_800D50B0->adsr1 = D_800D50B0->adsr1 | ((127 - track->data2) << 8) | 0x8000;
        goto apply;
    case 6:
        D_800D50B0->adsr1 &= 0xFF0F;
        D_800D50B0->adsr1 |= ((127 - track->data2) >> 3) << 4;
        goto apply;
    case 7:
        D_800D50B0->adsr1 &= 0xFFF0;
        D_800D50B0->adsr1 |= track->data2 >> 3;
        goto apply;
    case 8:
        D_800D50B0->adsr2 &= 0x3F;
        D_800D50B0->adsr2 |= (127 - track->data2) << 6;
        D_800D50B0->adsr2 |= 0x4000 - track->sustainDirection;
        goto apply;
    case 9:
        D_800D50B0->adsr2 &= 0x3F;
        D_800D50B0->adsr2 = (u16)(D_800D50B0->adsr2 | ((127 - track->data2) << 6)) | 0x8000;
        D_800D50B0->adsr2 |= 0x4000 - track->sustainDirection;
        goto apply;
    case 10:
        D_800D50B0->adsr2 &= 0xFFC0;
        D_800D50B0->adsr2 |= (127 - track->data2) >> 2;
        goto apply;
    case 11:
        D_800D50B0->adsr2 &= 0xFFC0;
        D_800D50B0->adsr2 = D_800D50B0->adsr2 | ((127 - track->data2) >> 2) | 0x20;
        goto apply;
    case 12:
        if (track->data2 >= 65) {
            track->sustainDirection = 0x4000;
        } else {
            track->sustainDirection = 0;
        }
        goto apply;
    case 15:
        func_800282F0(track->data2);
        break;
    case 16:
        func_800283B4(track->data2, track->data2);
        break;
    case 17:
        func_800284EC(track->data2);
        break;
    case 18:
    case 19:
        func_80028444(track->data2);
        break;
    default:
    apply:
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].note == 1 && D_800D24C8[i].channel == (track->status & 0xF) && D_800D24C8[i].effect == 0 &&
                D_800D24C8[i].track == no && (track->parameterTone == 0xFF || D_800D24C8[i].tone == track->parameterTone)) {
                D_800D35AC->voices[i].adsr1 = D_800D50B0->adsr1;
                D_800D35AC->voices[i].adsr2 = D_800D50B0->adsr2;
            }
        }
        break;
    }
    track->position += 3;
}

/* Parameter that the next value sets */
void func_800265E4(u16 no) {
    Track* track = D_800D35B0;

    track += no;
    switch (track->parameterKind) {
    case 0:
        track->parameter = 0;
        track->loopTimes = track->data2;
        break;
    case 1:
        track->parameter = track->data2;
        break;
    case 2:
        track->parameter = track->data2;
        break;
    }
    track->position += 3;
}

/* Loops, and kind of parameter */
void func_80026668(u16 no) {
    Track* track = D_800D35B0;

    track += no;
    switch (track->data2) {
    case 20:
        track->parameterKind = 0;
        track->parameter = 0;
        track->loopStatus = track->status;
        track->loopPosition = track->position;
        break;
    case 30:
        if (track->loopTimes != 127) {
            if (track->loopCount >= track->loopTimes) {
                track->loopPosition = 0;
                track->looping = 0;
                track->loopCount = 0;
            } else {
                track->loopCount++;
                track->looping = 1;
            }
        } else {
            track->looping = 1;
        }
        track->parameterKind = 0;
        break;
    case 16:
        track->parameterKind = 1;
        break;
    case 127:
        track->parameterKind = 2;
        track->parameterTone = 0xFF;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        track->parameterKind = 2;
        track->parameterTone = track->data2;
        break;
    }
    track->position += 3;
}

/* Pitch bend */
void func_80026780(u16 no) {
    Track* track = D_800D35B0;
    u16 i;

    track += no;
    D_800D50B8->bend = D_800D358C[track->position + 1];
    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].channel == (track->status & 0xF) && D_800D24C8[i].bank == track->bank && D_800D24C8[i].track == no &&
            D_800D24C8[i].used == 1) {
            D_800D35AC->voices[i].pitch =
                func_80024BE8(D_800D24C8[i].rootNote, D_800D24C8[i].note, D_800D24C8[i].fineTune, D_800D50B8->bend, D_800D24C8[i].bendRange);
            D_800D24C8[i].bend = D_800D358C[track->position + 1];
        }
    }
    track->position += 2;
}

/* Read the time until the next event */
void func_800268EC(u16 no) {
    s32 time = 0;
    Track* track = D_800D35B0;
    u8 value;

    track += no;
    do {
        value = D_800D358C[track->position++];
        time <<= 7;
        time |= value & 0x7F;
    } while (value & 0x80);
    if (track->tempo != 0) {
        track->delay += time << 12;
    }
}

/* Read the next event */
void func_80026964(u16 no) {
    Track* track = D_800D35B0;

    track += no;
    if (D_800D358C[track->position] & 0x80) {
        track->lastStatus = D_800D358C[track->position];
        track->status = D_800D358C[track->position];
    } else {
        track->position--;
        track->status = track->lastStatus;
    }
    track->data1 = D_800D358C[track->position + 1];
    track->data2 = D_800D358C[track->position + 2];
    track->data3 = D_800D358C[track->position + 3];
}

/* Free the tracks and voices that ended */
void func_80026A28() {
    Track* track = D_800D35B0;
    DriverState* state = &D_800D50BC;
    u16 i;
    u16 j;

    for (i = 0; i < TRACK_COUNT; i++, track++) {
        if (track->ended == 1 && track->effectPlaying == 1) {
            for (j = 0; j < VOICE_COUNT; j++) {
                if (D_800D24C8[j].track == i) {
                    goto next;
                }
            }
            track->delay = 0;
            track->ended = 0;
            track->volumeScale[1] = 0;
            track->volumeScale[0] = 0;
            track->pitchScaled = 0;
            track->volumeScaled = 0;
            track->bank = 0;
            track->reverb = 0;
            track->effect = 0;
            track->effectPlaying = 0;
            state->scaleNext = 0;
        }
    next:;
    }
    for (i = 0; i < VOICE_COUNT; i++) {
        if ((D_800D35AC->voices[i].envelope & 0x7FFF) < 16 && D_800D24C8[i].released == 1) {
            for (j = 0; j < VOICE_COUNT; j++) {
                if (D_800D24C8[i].age < D_800D24C8[j].age && D_800D24C8[j].age != 0xFFFF) {
                    D_800D24C8[j].age--;
                }
            }
            for (j = 0; j < sizeof(DriverVoice) / 2; j++) {
                VOICE_VALUES[i][j] = 0;
            }
            D_800D24C8[i].track = 0xFFFF;
            D_800D24C8[i].unk26 = 0xFFFF;
            D_800D24C8[i].unk24 = 0xFFFF;
            D_800D24C8[i].bank = 0xFFFF;
            D_800D24C8[i].age = 0xFFFF;
            D_800D24C8[i].slideNote = 0x78;
            state->usedVoices -= state->usedVoices != 0;
        }
    }
}

/* Set the function called when the transfers end */
void func_80026C5C(void (*callback)()) {
    DMACallback(4, callback);
}

/* The transfer of a block ended */
void func_80026C80() {
    DriverState* state = &D_800D50BC;
    u16 i;
    u16 j;

    D_800D35AC->control &= ~0x30;
    state->transferring = 0;
again:
    if (state->transferCount != 0) {
        if ((D_800D34B8[0][1] & 0x7FFFFFFF) == 0) {
            for (i = 0; i < state->transferCount - 1; i++) {
                for (j = 0; j < 3; j++) {
                    D_800D34B8[i][j] = D_800D34B8[i + 1][j];
                }
            }
            state->transferCount--;
            goto again;
        }
        if (D_800D34B8[0][1] & 0x80000000) {
            func_80027608(1, D_800D34B8[0][0], D_800D34B8[0][1] & 0x7FFFFFFF, D_800D34B8[0][2]);
        } else {
            func_80027608(0, D_800D34B8[0][0], D_800D34B8[0][1], D_800D34B8[0][2]);
        }
        for (i = 0; i < state->transferCount - 1; i++) {
            for (j = 0; j < 3; j++) {
                D_800D34B8[i][j] = D_800D34B8[i + 1][j];
            }
        }
        state->transferCount--;
        return;
    }
    if (state->callbackSet != 0) {
        D_800D5104();
    }
}

/* Value of a fade */
u8 func_80026E80(u8 from, u8 to, u8 time, u8 left) {
    return from + (to - from) * left / time;
}

/* Advance the volume fades of a track */
void func_80026EDC(u16 no) {
    Track* track = D_800D35B0;
    s16 active = 0;
    u8 i;
    u8 j;

    track += no;
    if (track->fading != 0) {
        if (track->fades[FADE_ON][0] != 0) {
            D_800D50B4 = track->sequence;
            if (*D_800D50B4 != track->fades[FADE_TO][0]) {
                if (track->fades[FADE_LEFT][0] != 0) {
                    *D_800D50B4 = func_80026E80(track->fades[FADE_TO][0], track->fades[FADE_FROM][0], track->fades[FADE_TIME][0],
                                                track->fades[FADE_LEFT][0]);
                    track->fades[FADE_LEFT][0]--;
                } else {
                    *D_800D50B4 = track->fades[FADE_TO][0];
                }
                func_800287F4(no, *D_800D50B4);
                active++;
            }
        }
        D_800D50B8 = (Channel*)(track->sequence + 0x10);
        for (i = 0; i < 16; i++) {
            if (D_800D50B8->volume != track->channelFades[FADE_TO][i] && track->channelFades[FADE_ON][i] == 1) {
                if (track->channelFades[FADE_LEFT][i] != 0) {
                    D_800D50B8->volume = func_80026E80(track->channelFades[FADE_TO][i], track->channelFades[FADE_FROM][i],
                                                       track->channelFades[FADE_TIME][i], track->channelFades[FADE_LEFT][i]);
                    track->channelFades[FADE_LEFT][i]--;
                } else {
                    D_800D50B8->volume = track->channelFades[FADE_TO][i];
                }
                func_80027398(no, i, D_800D50B8->volume);
                active++;
            }
            D_800D50B8++;
        }
        if (active == 0) {
            for (i = 0; i < 10; i++) {
                for (j = 0; j < 16; j++) {
                    track->channelFades[i][j] = 0;
                }
            }
            if (track->stopAfterFade != 0) {
                func_800290E0(no, 1);
                track->stopAfterFade = 0;
            }
            track->fading = 0;
        }
    }
}

/* Start the fade of a channel, or of the whole track */
s16 func_80027124(s16 no, s16 time, u16 channel, s16 volume) {
    Track* track = D_800D35B0;
    u8 last;

    track += no;
    if (channel == 0xFFFF) {
        D_800D50B4 = track->sequence;
        track->fades[FADE_ON][0] = 1;
        track->fades[FADE_TO][0] = volume;
        track->fades[FADE_LEFT][0] = time;
        track->fades[FADE_TIME][0] = time;
        track->fades[FADE_FROM][0] = *D_800D50B4;
        last = *D_800D50B4;
    } else {
        D_800D50B8 = (Channel*)(track->sequence + 0x10 + channel * 0x10);
        track->channelFades[FADE_ON][channel] = 1;
        track->channelFades[FADE_TO][channel] = volume;
        track->channelFades[FADE_LEFT][channel] = time;
        track->channelFades[FADE_TIME][channel] = time;
        track->channelFades[FADE_FROM][channel] = D_800D50B8->volume;
        last = D_800D50B8->volume;
    }
    track->fading = 1;
    return last;
}

/* Fade the whole sound in or out */
void func_800271F8() {
    DriverState* state = &D_800D50BC;

    if (state->fadingIn != 0) {
        if (D_800C748A == state->fadeTime) {
            D_800C748A = 0;
            state->fadingIn = 0;
        } else {
            s16 volume = state->fadeVolume * D_800C748A / state->fadeTime;

            D_800C748A++;
            func_800287AC(volume, volume);
        }
    }
    if (state->fadingOut != 0) {
        if (D_800C748A == state->fadeTime) {
            D_800C748A = 0;
            state->fadingOut = 0;
        } else {
            func_800287AC(state->fadeOutVolume[0] * (state->fadeTime - D_800C748A) / state->fadeTime,
                          state->fadeOutVolume[1] * (state->fadeTime - D_800C748A) / state->fadeTime);
            D_800C748A++;
        }
    }
}

/* Volume of a channel */
void func_80027398(s16 no, s16 channel, s16 volume) {
    Track* track = D_800D35B0;
    s32 volumes;
    s16 i;

    track += no;
    D_800D50B4 = track->sequence;
    D_800D50B8 = (Channel*)(track->sequence + 0x10 + channel * 0x10);
    D_800D50B8->volume = volume;
    D_800D50B8->finalVolume = (volume * *D_800D50B4) >> 7;
    for (i = 0; i < VOICE_COUNT; i++) {
        if (D_800D24C8[i].used == 1 && D_800D24C8[i].effect == 0 && D_800D24C8[i].bank == track->bank &&
            D_800D24C8[i].track == no && D_800D24C8[i].channel == channel) {
            D_800D24C8[i].channelVolume = D_800D50B8->finalVolume;
            volumes = func_80024D08(i);
            D_800D35AC->voices[i].volumeLeft = volumes >> 16;
            D_800D35AC->voices[i].volumeRight = volumes;
        }
    }
}

/* Louder of both */
s16 func_80027530(s16 left, s16 right) {
    if (left > right) {
        return left;
    }
    return right;
}

/* Limit a volume, which may have its phase inverted */
s16 func_80027558(s16 limit, s16 volume) {
    s16 result = volume;

    if (volume & 0x8000) {
        result = -volume;
        if (result > limit) {
            result = limit;
        }
        result |= 0x8000;
    } else if (limit < volume) {
        result = limit;
    }
    return result;
}

/* Scale a volume, in 4096ths */
s16 func_800275B8(u16 volume, u16 scale) {
    s32 value;
    s32 a;
    s32 b;

    if (volume & 0x8000) {
        a = scale & 0x7FFF;
        b = (volume & 0x7F) << 7;
    } else {
        a = volume;
        b = scale & 0x7FFF;
    }
    value = (a * b) >> 12;
    volume = value;
    if (scale & 0x8000) {
        volume = 0x7FFF - value;
    }
    return volume;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_800275B8);

/* Start the DMA of a block */
s16 func_80027608(u16 kind, u32 data, u32 size, u32 address) {
    DriverState* state = &D_800D50BC;
    s32 control = 0;
    u16 mode;
    s32 delay;
    s32 direction = 0;
    s16 blocks;

    if (kind != 0) {
        mode = 0x30;
        delay = 0x22000000;
        direction = 0;
    } else {
        mode = 0x20;
        delay = 0x20000000;
        direction = 1;
    }
    control = D_800D35AC->control;
    D_800D35AC->transferAddress = address >> 3;
    state->transferring = 1;
    control &= 0xFFCF;
    control |= mode;
    func_800239A8(1);
    D_800D35AC->control = control;
    func_800239A8(1);
    *D_800D3588 = (*D_800D3588 & 0xF0FFFFFF) | delay;
    func_800239A8(1);
    *D_800D3578 = data;
    blocks = (size / 64) + (size % 64 ? 1 : 0);
    *D_800D357C = (blocks << 16) | 0x10;
    control = direction | 0x01000200;
    *D_800D3580 = control;
    return blocks;
}

/* Set the lock of the driver, or read it */
s32 func_80027734(s32 value) {
    if (value < 2) {
        D_800C748C = value;
    }
    return D_800C748C;
}

/* Take the lock: 1 if the driver was busy */
s32 func_80027754() {
    if (func_80027734(2) == 1) {
        func_80027734(0);
        return 1;
    }
    return 0;
}

/* Start the driver */
void func_8002778C() {
    DriverState* state = &D_800D50BC;

    u16* registers = (u16*)0x1F801C00;
    u8 block[16] = { 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 };
    s16 i;

    for (i = 0; i < 256; i++) {
        registers[i] = 0;
    }
    D_800D35AC = (SpuRegisters*)0x1F801C00;
    D_800D3578 = (u32*)0x1F8010C0;
    D_800D357C = (u32*)0x1F8010C4;
    D_800D3580 = (u32*)0x1F8010C8;
    D_800D3584 = (u32*)0x1F8010F0;
    D_800D3588 = (u32*)0x1F801014;
    D_800D35AC->transferControl = 4;
    ExitCriticalSection();
    func_80026C5C(func_80026C80);
    state->dmaEvent = OpenEvent(0xF0000009, 0x20, 0x2000, NULL);
    EnableEvent(state->dmaEvent);
    EnterCriticalSection();
    *D_800D3584 |= 0xB0000;
    state->effectVoices = 8;
    state->usedVoices = 0;
    state->frameRate = 60;
    D_800D35AC->control = 0xC000;
    func_800239A8(2);
    func_80027AE0((u32)block, 0x1010, sizeof(block));
    while (func_80027C1C() != 0) {
    }
    for (i = 0; i < VOICE_COUNT; i++) {
        D_800D35AC->voices[i].volumeLeft = 0;
        D_800D35AC->voices[i].volumeRight = 0;
        D_800D35AC->voices[i].pitch = 0x1000;
        D_800D35AC->voices[i].address = 0x1010;
        D_800D35AC->voices[i].adsr1 = 0;
        D_800D35AC->voices[i].adsr2 = 0;
    }
    D_800D35AC->keyOn[0] = 0xFFFF;
    D_800D35AC->keyOn[1] = 0xFF;
    func_800239A8(4);
    D_800D35AC->keyOff[0] = 0xFFFF;
    D_800D35AC->keyOff[1] = 0xFF;
    memset(D_800D24C8, 0, sizeof(D_800D24C8));
    memset(D_800D2EB8, 0, sizeof(D_800D2EB8));
    for (i = 0; i < VOICE_COUNT; i++) {
        D_800D24C8[i].track = 0xFFFF;
        D_800D24C8[i].slideNote = 0x78;
    }
}

/* Stop the driver */
void func_80027A40() {
    DriverState* state = &D_800D50BC;

    D_800D35AC->keyOff[0] = 0;
    D_800D35AC->keyOff[1] = 0;
    D_800D35AC->reverbVolume[0] = 0;
    D_800D35AC->reverbVolume[1] = 0;
    D_800D35AC->mainVolume[0] = 0;
    D_800D35AC->mainVolume[1] = 0;
    D_800D35AC->control = 0;
    D_800D35AC->transferControl = 0;
    ExitCriticalSection();
    func_80026C5C(NULL);
    CloseEvent(state->dmaEvent);
    DisableEvent(state->dmaEvent);
    EnterCriticalSection();
    memset(D_800D24C8, 0, sizeof(D_800D24C8));
    memset(D_800D2EB8, 0, sizeof(D_800D2EB8));
}

/* Send a block to the SPU */
s16 func_80027AE0(u32 data, u32 address, u32 size) {
    DriverState* state = &D_800D50BC;
    s16 result;

    if (func_80027754() != 0) {
        return -1;
    }
    if (address <= 0x80000 && size <= 0x80000 && (data & 3) == 0) {
        if (state->transferring != 0) {
            if (++state->transferCount <= 32) {
                D_800D34B8[state->transferCount - 1][0] = data;
                D_800D34B8[state->transferCount - 1][1] = size;
                D_800D34B8[state->transferCount - 1][2] = address;
                result = 0;
            } else {
                state->transferCount--;
                result = -1;
            }
        } else {
            func_80027608(0, data, size, address);
            result = 1;
        }
    } else {
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* Whether a transfer to the SPU is going on */
s16 func_80027C1C() {
    return D_800D50BC.transferring;
}

/* Open a bank: send its waves to the SPU */
s16 func_80027C2C(u32 data, BankHeader* header, u32 address) {
    DriverState* state = &D_800D50BC;
    s16 result;
    u32 size;
    u16 i;

    if (func_80027754() != 0) {
        return -1;
    }
    if ((data & 3) == 0 && ((u32)header & 3) == 0 && address <= 0x80000 && (address & 0xF) == 0) {
        size = header->waveSize;
        if (header->magic == 0x64685353) { /* "SShd" */
            if (state->transferring != 0) {
                if (++state->transferCount <= 32) {
                    D_800D34B8[state->transferCount - 1][0] = data;
                    D_800D34B8[state->transferCount - 1][1] = size;
                    D_800D34B8[state->transferCount - 1][2] = address;
                } else {
                    state->transferCount--;
                    goto failed;
                }
            } else if (size != 0) {
                func_80027608(0, data, size, address);
            } else {
                state->transferring = 0;
            }
            result = -1;
            for (i = 0; i < BANK_COUNT - 1; i++) {
                if (D_800D2EB8[i].used == 0) {
                    result = i;
                    D_800D2EB8[i].used = 1;
                    D_800D2EB8[i].header = header;
                    D_800D2EB8[i].address = address >> 3;
                    break;
                }
            }
        } else {
            goto failed;
        }
    } else {
    failed:
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* The same */
s16 func_80027DF4() {
    return func_80027C1C();
}

/* Close a bank */
s16 func_80027E18(s16 no) {
    s16 result;
    s16 i;

    if (func_80027754() != 0) {
        return -1;
    }
    if ((no & 0xFF80) == 0) {
        if (D_800D2EB8[no].used == 1) {
            for (i = 0; i < VOICE_COUNT; i++) {
                if (D_800D24C8[i].used == 1 && D_800D24C8[i].bank == no) {
                    goto failed;
                }
            }
            result = 0;
            D_800D2EB8[no].used = 0;
            D_800D2EB8[no].header = NULL;
            D_800D2EB8[no].address = 0;
        } else {
            goto failed;
        }
    } else {
    failed:
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* Open a sequence */
s16 func_80027F3C(s16 bank, SequenceHeader* header) {
    DriverState* state = &D_800D50BC;
    Track* track = D_800D35B0;
    s16 i;
    s16 j;
    u8* data;

    if (func_80027754() != 0) {
        return -1;
    }
    if (((u32)header & 3) != 0 || (bank & 0xFF80) != 0) {
        goto failed;
    }
    if (header->magic != 0x71735353) { /* "SSsq" */
        goto failed;
    }
    for (i = 0; i < TRACK_COUNT; i++, track++) {
        if (track->opened == 0 && track->playing == 0 && track->effectPlaying == 0 && track->effect == 0) {
            if (D_800D2EB8[bank].used != 1) {
                goto failed;
            }
            D_800D358C = (u8*)header;
            track->opened = 1;
            track->playing = 0;
            track->effectPlaying = 0;
            track->effect = 0;
            track->ended = 0;
            track->delay = 0;
            track->sequence = (u8*)header;
            track->position = 0x110;
            track->status = D_800D358C[0x110];
            track->data1 = D_800D358C[track->position + 1];
            track->data2 = D_800D358C[track->position + 2];
            track->bank = bank;
            track->lastStatus = track->status;
            for (j = 0; j < 16; j++) {
                D_800D358C[j * 16 + 0x1E] = (*D_800D358C * D_800D358C[j * 16 + 0x13]) >> 8;
            }
            data = (u8*)header + 2;
            track->resolution = *(u16*)data;
            track->tempo = *(u16*)(data + 2);
            track->tick = (((track->resolution * track->tempo) << 12) / state->frameRate) / 60;
            bank = i;
            goto end;
        }
    }
    goto end;
failed:
    bank = -1;
end:
    func_80027734(0);
    return bank;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_80027F3C);

/* Close a sequence */
s16 func_800281A4(s16 no) {
    Track* track = D_800D35B0;
    s16 result;

    track += no;
    if (func_80027754() != 0) {
        return -1;
    }
    if ((u16)no < TRACK_COUNT) {
        result = -1;
        if (track->playing != 1) {
            result = 0;
            track->opened = 0;
            track->playing = 0;
            track->effectPlaying = 0;
            track->effect = 0;
            track->ended = 0;
        }
    } else {
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* Reserve voices for the sound effects */
s32 func_80028248(s16 count) {
    DriverState* state = &D_800D50BC;
    s16 used;
    s16 i;

    if (count > 0 && count <= VOICE_COUNT) {
        used = 0;
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].effect == 1) {
                used++;
            }
        }
        if (used <= count) {
            state->effectVoices = count;
            return 0;
        }
        return -1;
    }
    return -1;
}

/* Select the kind of reverberation */
void func_800282F0(s16 kind) {
    SpuRegisters* spu = (SpuRegisters*)0x1F801C00;
    u16 i;

    D_800D50BC.reverbKind = kind;
    if (kind != 0) {
        kind--;
        spu->reverb[1] = 0;
        spu->reverb[0] = 0;
        spu->control |= 0x80;
        spu->reverbAddress = D_800C7238[kind * 33];
        for (i = 0; i < 32; i++) {
            ((u16*)spu)[i + 0xE0] = D_800C7238[kind * 33 + i + 1];
        }
    } else {
        spu->keyOn[1] = 0;
        spu->keyOn[0] = 0;
        spu->reverbVolume[1] = 0;
        spu->reverbVolume[0] = 0;
        spu->control &= ~0x80;
    }
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_800282F0);

/* Volume of the reverberation */
void func_800283B4(s16 left, s16 right) {
    DriverState* state = &D_800D50BC;
    SpuRegisters* spu = (SpuRegisters*)0x1F801C00;
    s16 a;
    s16 b;

    if (state->reverbKind != 0 && left < 0x80 && right < 0x80) {
        a = left << 8;
        b = right << 8;
        if (state->mono != 0) {
            a = b = func_80027530(a, b);
        }
        spu->reverbVolume[0] = a;
        spu->reverbVolume[1] = b;
    }
}

/* Delay of the echo */
void func_80028444(s16 delay) {
    SpuRegisters* spu = (SpuRegisters*)0x1F801C00;

    if ((D_800D50BC.reverbKind == 7 || D_800D50BC.reverbKind == 8) && delay < 0x80) {
        s32 offset;

        spu->reverbSettings[10] = (delay << 13) / 127 - 1;
        offset = (delay << 12) / 127;
        spu->reverbSettings[11] = offset - 1;
        spu->reverbSettings[12] = offset + 5;
        spu->reverbSettings[16] = offset + 5;
        spu->reverbSettings[26] = offset + 4;
        spu->reverbSettings[27] = offset + 2;
    }
}

/* Feedback of the echo */
void func_800284EC(s16 feedback) {
    SpuRegisters* spu = (SpuRegisters*)0x1F801C00;

    if ((D_800D50BC.reverbKind == 7 || D_800D50BC.reverbKind == 8) && feedback < 0x80) {
        spu->reverbSettings[7] = feedback * 0x8100 / 127;
    }
}

/* Choose between mono and stereo */
void func_80028554(s16 mono) {
    D_800D50BC.mono = mono;
}

/* Select NTSC or PAL */
void func_80028560(s16 mode) {
    DriverState* state = &D_800D50BC;

    switch (mode) {
    case 0:
        state->frameRate = 60;
        break;
    case 1:
        state->frameRate = 50;
        break;
    }
}

/* Mask of the voices or tracks in use */
s32 func_8002859C(s16 kind) {
    s32 mask = 0;
    Track* track = D_800D35B0;
    u16 i;

    if (func_80027754() != 0) {
        return 0;
    }
    for (i = 0; i < VOICE_COUNT; i++) {
        switch (kind) {
        case 0:
            mask |= (D_800D24C8[i].effect == 1 && D_800D24C8[i].used == 1) << i;
            break;
        case 1:
            mask |= (D_800D24C8[i].effect == 0 && D_800D24C8[i].used == 1) << i;
            break;
        case 2:
            for (i = 0; i < TRACK_COUNT; i++, track++) {
                mask |= track->effectPlaying << i;
            }
            goto end;
        case 3:
            if (D_800D24C8[i].track < TRACK_COUNT) {
                track += D_800D24C8[i].track;
                if (track->effectPlaying == 1) {
                    mask |= (D_800D24C8[i].used == 1 && D_800D24C8[i].effect == 1) << D_800D24C8[i].track;
                }
                track -= D_800D24C8[i].track;
            }
            break;
        }
    }
end:
    func_80027734(0);
    return mask;
}

/* Main volume */
void func_800287AC(s16 left, s16 right) {
    s16 a;
    s16 b;

    if (left & 0x80) {
        a = (left << 7) + 0x7FFF;
    } else {
        a = left << 7;
    }
    if (right & 0x80) {
        b = (right << 7) + 0x7FFF;
    } else {
        b = right << 7;
    }
    D_800D35AC->mainVolume[0] = a;
    D_800D35AC->mainVolume[1] = b;
}

/* Volume of a sequence */
s16 func_800287F4(s16 no, s16 volume) {
    Track* track = D_800D35B0;
    s32 volumes;
    s16 result;
    s16 last;
    s16 i;

    if (func_80027754() != 0) {
        return -1;
    }
    if ((u16)no < TRACK_COUNT && (volume & 0xFF80) == 0 && (track += no, track->opened == 1)) {
        D_800D50B4 = track->sequence;
        last = *D_800D50B4;
        *D_800D50B4 = volume;
        D_800D50B8 = (Channel*)(track->sequence + 0x10);
        for (i = 0; i < 16; i++) {
            D_800D50B8->finalVolume = (D_800D50B8->volume * volume) >> 7;
            D_800D50B8++;
        }
        D_800D50B8 -= 16;
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].used == 1 && D_800D24C8[i].bank == track->bank && D_800D24C8[i].effect == 0 &&
                D_800D24C8[i].track == no) {
                D_800D50B8 += D_800D24C8[i].channel;
                D_800D24C8[i].channelVolume = D_800D50B8->finalVolume;
                D_800D50B8 -= D_800D24C8[i].channel;
                volumes = func_80024D08(i);
                D_800D35AC->voices[i].volumeLeft = volumes >> 16;
                D_800D35AC->voices[i].volumeRight = volumes;
            }
        }
        result = last;
    } else {
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* Fade the volume of a channel */
s16 func_80028A2C(s16 no, s16 channel, s16 volume, s16 time) {
    Track* track = D_800D35B0;
    s16 result;

    track += no;
    if (func_80027754() != 0) {
        return -1;
    }
    if ((u16)no < TRACK_COUNT && channel >= 0 && channel < 16 && (volume & 0xFF80) == 0 &&
        (time & 0xFF00) == 0 && track->opened == 1) {
        result = func_80027124(no, time, channel, volume);
    } else {
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* Volume of the sound effects of a bank */
s16 func_80028B30(s16 bank, s16 volume) {
    DriverState* state = &D_800D50BC;
    Track* track = D_800D35B0;
    s32 volumes;
    s16 left;
    s16 right;
    s16 result;
    u16 last;
    u16 i;

    if (func_80027754() != 0) {
        return -1;
    }
    if ((bank & 0xFF80) == 0 && (volume & 0xFF80) == 0 && ((u32)D_800D2EB8[bank].header & 3) == 0 && D_800D2EB8[bank].used == 1 &&
        (D_800D35A8 = D_800D2EB8[bank].header)->effectPrograms != -1) {
        D_800D50B4 = (u8*)D_800D2EB8[bank].header + D_800D35A8->effectPrograms;
        last = *D_800D50B4;
        *D_800D50B4 = volume;
        D_800D50B8 = (Channel*)((u8*)D_800D2EB8[bank].header + D_800D35A8->effectPrograms + 0x10);
        for (i = 0; i < TRACK_COUNT; i++) {
            D_800D50B8->finalVolume = (D_800D50B8->volume * volume) >> 7;
            D_800D50B8++;
        }
        D_800D50B8 -= TRACK_COUNT;
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].used == 1 && D_800D24C8[i].effect == 1 && D_800D24C8[i].bank == bank &&
                D_800D24C8[i].track < TRACK_COUNT) {
                D_800D50B8 += D_800D24C8[i].track;
                D_800D24C8[i].channelVolume = D_800D50B8->finalVolume;
                D_800D50B8 -= D_800D24C8[i].track;
                volumes = func_80024D08(i);
                left = volumes >> 16;
                right = volumes;
                track += D_800D24C8[i].track;
                if (D_800D24C8[i].scaled == 1 || track->volumeScaled == 1) {
                    left = func_800275B8(left, track->volumeScale[0]);
                    right = func_800275B8(right, track->volumeScale[1]);
                }
                track -= D_800D24C8[i].track;
                if (state->mono != 0) {
                    left = right = func_80027530(left, right);
                }
                D_800D35AC->voices[i].volumeLeft = left;
                D_800D35AC->voices[i].volumeRight = right;
            }
        }
        result = last;
    } else {
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* Fade the whole sound in */
s16 func_80028E50(s16 time, s16 volume) {
    DriverState* state = &D_800D50BC;
    s16 result;

    if (func_80027754() != 0) {
        return -1;
    }
    if ((time & 0xFF00) == 0 && (volume & 0xFF80) == 0 && state->fadingOut == 0) {
        func_800287AC(0, 0);
        result = 0;
        state->fadingIn = 1;
        state->fadeTime = time;
        state->fadeVolume = volume;
    } else {
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* Turn on the input of the disc or its reverberation */
void func_80028EF4(s16 on, s16 disc) {
    switch (on) {
    case 0:
        if (disc != 0) {
            D_800D35AC->control &= ~1;
        } else {
            D_800D35AC->control &= ~2;
        }
        break;
    case 1:
        if (disc != 0) {
            D_800D35AC->control |= 1;
        } else {
            D_800D35AC->control |= 2;
        }
        break;
    }
}

/* Volume of the disc */
void func_80028F98(s16 left, s16 right) {
    s16 a = left << 8;
    s16 b = right << 8;

    if (D_800D50BC.mono != 0) {
        a = b = func_80027530(a, b);
    }
    D_800D35AC->cdVolume[0] = a;
    D_800D35AC->cdVolume[1] = b;
}

/* Play a sequence */
void func_80028FF4(s16 no) {
    Track* track = D_800D35B0;

    track += no;
    if (func_80027754() != 0) {
        return;
    }
    if ((u16)no < TRACK_COUNT && ((u32)D_800D2EB8[track->bank].header & 3) == 0) {
        D_800D35A8 = D_800D2EB8[track->bank].header;
        if (track->opened == 1 && D_800D35A8->programs != -1 && D_800D2EB8[track->bank].used == 1) {
            track->playing = 1;
            track->paused = 0;
        }
        track->unk18 = 0;
    }
    func_80027734(0);
}

/* Stop, pause or continue a sequence */
void func_800290E0(s16 no, s16 mode) {
    u16 silent = 0;
    Track* track = D_800D35B0;
    u16 i;

    track += no;
    if (func_80027754() != 0) {
        return;
    }
    if ((u16)no < TRACK_COUNT && ((u32)D_800D2EB8[track->bank].header & 3) == 0) {
        D_800D35A8 = D_800D2EB8[track->bank].header;
        if (track->opened == 1 && D_800D35A8->programs != -1 && D_800D2EB8[track->bank].used == 1) {
            switch (mode) {
            case 0:
                track->position = 0x110;
                track->playing = 0;
                track->unk18 = 1;
                track->paused = 0;
                track->loopCount = 0;
                track->fading = 0;
                break;
            case 1:
                silent = 1;
                track->position = 0x110;
                track->playing = 0;
                track->unk18 = 1;
                track->paused = 0;
                track->loopCount = 0;
                track->fading = 0;
                break;
            case 2:
                if (track->playing == 1) {
                    track->playing = 0;
                    track->paused = 1;
                } else if (track->unk18 != 1) {
                    track->playing = 1;
                    track->paused = 0;
                    goto end;
                }
                break;
            case 3:
                if (track->playing != 1) {
                    if (track->unk18 != 1) {
                        track->playing = 1;
                        track->paused = 0;
                    }
                } else {
                    track->playing = 0;
                    track->paused = 1;
                }
                goto end;
            default:
                goto end;
            }
            for (i = 0; i < VOICE_COUNT; i++) {
                if (D_800D24C8[i].track == no && D_800D24C8[i].effect == 0) {
                    D_800D24C8[i].released = 1;
                    D_800D24C8[i].used = 0;
                    D_800D24C8[i].bend = 0x40;
                    D_800D24C8[i].waving = 0;
                    D_800D24C8[i].waveDepth = 0;
                    func_80024B2C(no, i);
                    if (silent) {
                        D_800D35AC->voices[i].adsr1 = 0;
                        D_800D35AC->voices[i].adsr2 = 0;
                    }
                }
            }
            D_800D50B8 = (Channel*)(track->sequence + 0x10);
            for (i = 0; i < 16; i++) {
                D_800D50B8->waveDepth = 0;
                D_800D50B8++;
            }
            D_800D35AC->keyOff[0] = track->keyOff[0];
            func_800239A8(2);
            D_800D35AC->keyOff[1] = track->keyOff[1];
            track->keyOff[1] = 0;
            track->keyOff[0] = 0;
        }
    }
end:
    func_80027734(0);
}

/* Play a sequence, raising its volume */
s16 func_800293D0(s16 no, s16 time, s16 volume) {
    Track* track = D_800D35B0;
    s16 result;

    track += no;
    if (func_80027754() != 0) {
        return -1;
    }
    D_800D50B4 = track->sequence;
    if ((u16)no < TRACK_COUNT && (time & 0xFF00) == 0 && (volume & 0xFF80) == 0) {
        if (track->playing != 0) {
            result = -1;
            if (track->playing != 1 || *D_800D50B4 >= volume) {
                goto end;
            }
            track->stopAfterFade = 0;
        } else {
            func_800287F4(no, 0);
            func_80028FF4(no);
            track->stopAfterFade = 0;
        }
        result = func_80027124(no, time, 0xFFFF, volume);
    } else {
    failed:
        result = -1;
    }
end:
    func_80027734(0);
    return result;
}

/* Lower the volume of a sequence; stop it at zero */
s16 func_80029518(s16 no, s16 time, s16 volume) {
    Track* track = D_800D35B0;
    s16 result;

    track += no;
    if (func_80027754() != 0) {
        return -1;
    }
    if ((u16)no < TRACK_COUNT && (time & 0xFF00) == 0 && (volume & 0xFF80) == 0 && track->playing == 1) {
        if (volume == 0) {
            track->stopAfterFade = 1;
        }
        result = func_80027124(no, time, 0xFFFF, volume);
    } else {
        result = -1;
    }
    func_80027734(0);
    return result;
}

/* State of a sequence */
s16 func_800295FC(s16 no) {
    DriverState* state = &D_800D50BC;
    Track* track = D_800D35B0;
    s16 playing;
    s16 fading;
    s16 result;

    track += no;
    if (func_80027754() != 0) {
        return -1;
    }
    playing = track->playing | (track->paused << 1);
    if (track->fading == 0) {
        fading = playing;
    } else {
        if (track->stopAfterFade == 0) {
            fading = playing | 4;
        } else {
            fading = playing;
        }
        fading |= track->stopAfterFade << 3;
    }
    result = fading | (state->fadingIn << 4) | (state->fadingOut << 5);
    func_80027734(0);
    return result;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/sound_driver", func_800295FC);

/* Play a sound effect with its own volume and pitch */
s16 func_800296C0(s16 bank, s16 program, s16 tone, s16 left, s16 right, s16 pitch) {
    DriverState* state = &D_800D50BC;
    s16 result;

    if (func_80027754() != 0) {
        result = -1;
    } else {
        state->nextVolume[0] = func_80027558(0x1000, left);
        state->nextVolume[1] = func_80027558(0x1000, right);
        state->nextPitch = pitch;
        state->scaleNext = 1;
        result = func_80025028(bank, program, tone);
    }
    func_80027734(0);
    return result;
}

/* Stop a sound effect; at once with the highest bit */
void func_80029794(s16 no) {
    Track* track = D_800D35B0;
    u16 i;

    if (func_80027754() != 0) {
        return;
    }
    if ((no & 0x7FFF) < TRACK_COUNT && no < TRACK_COUNT) {
        track += no & 0x7FFF;
        if (track->effectPlaying == 1) {
            track->delay = 0;
            track->effect = 0;
            track->effectPlaying = 0;
            track->ended = 0;
            track->volumeScaled = 0;
            track->pitchScaled = 0;
            track->jumped = 0;
            track->loopCount = 0;
            track->looping = 0;
            track->reverb = 0;
        }
        for (i = 0; i < VOICE_COUNT; i++) {
            if (D_800D24C8[i].effect == 1 && (D_800D24C8[i].track == no || D_800D24C8[i].track == (no & 0x7FFF))) {
                if (no & 0x8000) {
                    D_800D35AC->voices[i].adsr1 = 0;
                    D_800D35AC->voices[i].adsr2 = 0;
                    D_800D24C8[i].used = 0;
                }
                D_800D24C8[i].released = 1;
                if (i < 16) {
                    D_800D35AC->keyOff[0] = 1 << i;
                } else {
                    D_800D35AC->keyOff[1] = 1 << (i - 16);
                }
                func_800239A8(2);
            }
        }
    }
    func_80027734(0);
}

/* Stop every sound effect */
void func_80029920(s16 now) {
    Track* track = D_800D35B0;
    u16 i;

    if (func_80027754() != 0) {
        return;
    }
    for (i = 0; i < VOICE_COUNT; i++, track++) {
        if (D_800D24C8[i].effect == 1) {
            D_800D24C8[i].released = 1;
            if (now != 0) {
                D_800D35AC->voices[i].adsr1 = 0;
                D_800D35AC->voices[i].adsr2 = 0;
                D_800D24C8[i].used = 0;
            }
            if (i < 16) {
                D_800D35AC->keyOff[0] = 1 << i;
            } else {
                D_800D35AC->keyOff[1] = 1 << (i - 16);
            }
            func_800239A8(2);
        }
        if (track->effectPlaying == 1) {
            track->delay = 0;
            track->effectPlaying = 0;
            track->effect = 0;
            track->volumeScaled = 0;
            track->pitchScaled = 0;
            track->volumeScale[1] = 0;
            track->volumeScale[0] = 0;
            track->scaled = 0;
            track->ended = 0;
            track->reverb = 0;
        }
    }
    func_80027734(0);
}

/* Volume of a sound effect */
void func_80029A70(s16 no, s16 left, s16 right) {
    Track* track = D_800D35B0;

    track += no;
    if (func_80027754() == 0) {
        track->volumeScale[0] = func_80027558(0x1000, left);
        track->volumeScale[1] = func_80027558(0x1000, right);
        track->volumeScaled = 1;
        func_80027734(0);
    }
}

/* Pitch of a sound effect */
void func_80029B04(s16 no, s16 pitch) {
    Track* track = D_800D35B0;

    track += no;
    if (func_80027754() == 0) {
        track->pitchScale = pitch & 0x3FFF;
        track->pitchScaled = 1;
        func_80027734(0);
    }
}
