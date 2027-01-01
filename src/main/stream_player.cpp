#pragma implementation "stream_player.h"

#include "game.h"
#include "main/stream_player.h"
#include "main/draw_screen.h"
#include "menu.h"
#include "main/sound_player.h"
#include <libapi.h>
#include <libds.h>
#include <libcd.h>
#include <libetc.h>
#include <libpress.h>

#define CODE_TABLE ((u_short*)PSX_WORK(0x800F3000))
#define RING ((u_long*)PSX_WORK(0x800EB000))

struct StreamErrors
{
    u8 commands;
    u8 packets;
    u8 unk2[2];
    u8 callbacks;
};

extern s32 D_800D88A4; /* of the library */
extern s8 D_800C941E;    /* channels of the movies */

static s32 D_800D83E0; /* first strip of the picture */
static MovieBuffers D_800D83F0;
static s32 D_800D842C; /* the movie stops */
static s32 D_800D8430;
static s32 D_800D8434;
static s32 unused_800D8438;
static s8 D_800D843C; /* buffer that is shown */
static StreamPlayer* D_800D8440;

s8 D_800C9418[8] = { 0, 2, 4, 6, 1, 3, 5, 7 };
s8 D_800C9420 = 0; /* speed of the fade */
s8 D_800C9421 = 0; /* the volume of the settings is used */
s8 D_800C9422 = 0; /* the music has to start again */
s32 D_800C9424 = 0; /* sound mode */
StreamErrors D_800C9428 = { 0, 0, { 0, 0 }, 0 };

extern "C"
{
void func_8002DB28(RECT* rect, s32 r, s32 g, s32 b); /* clear a part of the video memory */
void func_8004C480();
void func_8004C76C();
void func_8004CAB8(CdlATV* mix, u16 left, u16 right);
s32 func_8004CCA8(u8 mode, DslLOC* pos, u8 command, DslCB callback, s32 count, s32 once);
s32 func_8004CDB4(u8 command, u8* param, DslCB callback, s32 count, s32 once);
void func_8004D070(u8 status, u8* result);
}

/* Removed from the final version */
inline void func_8004D630(s32 level, const char* format, ...) {}
inline void func_8004D61C(s32 level, const char* format, ...) {}

inline s32 IsPlaying(StreamPlayer* player)
{
    s32 is = 0;

    if (player->state == StreamPlayer::eMusic || player->state == StreamPlayer::eMusicEnds ||
        player->state == StreamPlayer::eMovie || player->state == StreamPlayer::eMovieEnds)
    {
        is = 1;
    }
    return is;
}

inline void FadeIn(StreamPlayer* player)
{
    player->fadeInLeft = 1;
    player->fadeInRight = 1;
    player->fadeOutRight = 0;
    player->fadeOutLeft = 0;
}

inline void FadeOut(StreamPlayer* player)
{
    player->fadeInRight = 0;
    player->fadeInLeft = 0;
    player->fadeOutLeft = 1;
    player->fadeOutRight = 1;
}

inline void StopFade(StreamPlayer* player)
{
    player->fadeOutRight = 0;
    player->fadeOutLeft = 0;
    player->fadeInRight = 0;
    player->fadeInLeft = 0;
}

inline void SetMix(CdlATV* mix, s32 left, s32 right)
{
    func_8004CAB8(mix, left, right);
    CdMix(mix);
}

inline void SetMusicVolume(s16 volume)
{
    D_800C8000->unk68 = volume;
    func_80028F98(volume, volume);
}

inline void ClearScreen()
{
    RECT rect;
    RECT copy;

    rect.x = 0;
    rect.y = 0;
    rect.w = 480;
    rect.h = 480;
    D_800C7654->Set24Bit();
    copy.x = rect.x;
    copy.y = rect.y;
    copy.w = rect.w;
    copy.h = rect.h;
    func_8002DB28(&copy, 0, 0, 0);
}

/* Size in whole blocks */
#define BLOCKS(n) ((((n) - 1) / 16 + 1) * 16)

inline void DecodeStrip()
{
    RECT rect;

    DecDCTout(D_800D83F0.images[D_800D83F0.imageNo], D_800D83F0.strip.w * BLOCKS(D_800D83F0.strip.h) >> 1);
}

inline s32 GetMusicVolume() { return D_800C8000->unk68; }

StreamPlayer::StreamPlayer(Task* parent) : Task(parent, 0, 2)
{
    D_800D8440 = this;
    state = eReady;
    right = 0;
    left = 0;
    StopFade(this);
    if (!D_800C74E4.stereo)
    {
        D_800C9424 = 0;
    }
    else
    {
        D_800C9424 = 4;
    }
    times = 0;
    last = 0;
    first = 0;
    D_800C9422 = 0;
    wasDithered = D_800C7654->Is24Bit();
    oldCallback = (void (*)())VSyncCallback(func_8004C76C);
    D_800D8434 = 0;
    D_800D8430 = 0;
    SetMusicVolume(0);
    mix.val0 = 0;
    mix.val1 = 0;
    mix.val2 = 0;
    mix.val3 = 0;
    SetMix(&mix, 0, 0);
    frames = 0;
}

void StreamPlayer::func_8004BC6C(DslLOC newPos, s32 newChannel, s32 newLast, u32 x, s32 y)
{
    if (IsPlaying(this))
    {
        return;
    }
    D_800D843C = 0;
    VSync(0);
    SetDispMask(0);
    func_8004D404();
    D_800D842C = 0;
    state = eStarting;
    width = 0;
    height = 0;
    func_8004D364(&D_800D83F0, x * 3 / 2, y, x * 3 / 2, y + 240);
    pos = newPos;
    if (newChannel <= 0)
    {
        lockedFrames = 150;
        channel = 7;
    }
    else
    {
        lockedFrames = 0;
        channel = newChannel;
    }
    lastFrame = newLast;
    if (channel != 1)
    {
        if (channel % 7 == D_800C941E)
        {
            channel++;
        }
        DsIntToPos(DsPosToInt(&pos) + (channel - 1) * 5, &pos);
    }
    DecDCTvlcBuild(CODE_TABLE);
    func_8004D2E8(&pos, func_8004C480);
    while (func_8004D23C(&D_800D83F0) == -1)
    {
        func_8004D61C(8, "cPlayXA:: time out in strNext()\n");
        retryPos = pos;
        func_8004D0F8(&retryPos);
    }
    FadeIn(this);
    func_8004CEF0();
    func_8004BEB0();
    state = eMovie;
    hiddenFrames = 2;
}

void StreamPlayer::func_8004BEB0()
{
    DecDCTin(D_800D83F0.codes[D_800D83F0.codeNo], 3);
    DecodeStrip();
    while (func_8004D23C(&D_800D83F0) == -1)
    {
        frame = StGetBackloc(&retryPos);
        func_8004D61C(8, "cPlayXA:: time out in strNext() %d\n", frame);
        if (frame > lastFrame || frame <= 0)
        {
            retryPos = pos;
        }
        func_8004D0F8(&retryPos);
    }
}

s32 StreamPlayer::Update()
{
    PadManager* manager = D_800C7634;

    func_8004D630(8, "Xa VOL = %d %d\n", D_800D8440->left, D_800D8440->right);
    SetMix(&mix, 127, 127);
    switch (state)
    {
    case eMusicEnds:
        if (D_800D8440->func_8004CEA4())
        {
            D_800D8440->func_8004C304();
        }
        break;
    case eMusic:
        if (D_800C9422 == 1)
        {
            D_800D8440->func_8004CFF8(DslModeSpeed | DslModeRT | DslModeSF, DslReadS);
            FadeIn(D_800D8440);
            D_800D8440->func_8004CEF0();
            D_800C9422 = 0;
        }
        break;
    case eMovie:
    case eMovieEnds:
        if (hiddenFrames > 0)
        {
            if (--hiddenFrames == 0)
            {
                SetDispMask(1);
            }
            break;
        }
        while (1)
        {
            func_8004D17C(&D_800D83F0);
            VSync(0);
            D_800D843C ^= 1;
            D_800C7654->ShowBuffer(D_800D843C == 0);
            if (lockedFrames <= 0)
            {
                if (manager->pads->last & PADstart)
                {
                    D_800D842C = 1;
                }
            }
            else
            {
                lockedFrames--;
            }
#ifdef PLATFORM_PC
            if (nd_logo && psx_skip_pressed())
            {
                D_800D842C = 1;
            }
#endif
            if (D_800D842C == 1 || (state == eMovieEnds && D_800D8440->func_8004CEA4()))
            {
                func_8004C304();
                return 0;
            }
            func_8004BEB0();
            SetMix(&mix, 127, 127);
        }
    }
    return 0;
}

void StreamPlayer::func_8004C260()
{
    switch (state)
    {
    case eMusic:
        state = eMusicEnds;
        D_800D8440->left = GetMusicVolume();
        D_800D8440->right = GetMusicVolume();
        FadeOut(this);
        func_8004CEA4();
        break;
    case eMovie:
        state = eMovieEnds;
        FadeOut(this);
        func_8004CEA4();
        break;
    }
}

void StreamPlayer::func_8004C304()
{
    if (!IsPlaying(this))
    {
        return;
    }
    StopFade(this);
    SetMusicVolume(0);
    VSync(0);
    if (state == eMovie || state == eMovieEnds)
    {
        DecDCToutCallback(0);
        StUnSetRing();
        ClearScreen();
        if (wasDithered)
        {
            D_800C7654->Set24Bit();
        }
        else
        {
            D_800C7654->Clear24Bit();
        }
    }
    state = eFinished;
}

/* A strip of the picture is decoded */
void func_8004C480()
{
    RECT rect;
    s32 no;

    if (D_800D83F0.is24Bit)
    {
        if (D_800D88A4)
        {
            StCdInterrupt();
            D_800D88A4 = 0;
        }
    }
    rect = D_800D83F0.strip;
    no = D_800D83F0.imageNo;
    D_800D83F0.imageNo = no == 0;
    s32 rest;
    if (D_800D83E0 && (rest = D_800D83F0.frames[D_800D83F0.frameNo].w % D_800D83F0.strip.w) != 0)
    {
        D_800D83E0 = 0;
        D_800D83F0.strip.x += rest;
    }
    else
    {
        D_800D83F0.strip.x += D_800D83F0.strip.w;
    }
    if (D_800D83F0.strip.x < D_800D83F0.frames[D_800D83F0.frameNo].x + D_800D83F0.frames[D_800D83F0.frameNo].w)
    {
        DecodeStrip();
    }
    else
    {
        D_800D83F0.isDone = 1;
        D_800D83F0.frameNo = D_800D843C != 0;
        D_800D83F0.strip.x = D_800D83F0.frames[D_800D83F0.frameNo].x;
        D_800D83F0.strip.y = D_800D83F0.frames[D_800D83F0.frameNo].y;
        D_800D83E0 = 1;
    }
    LoadImage(&rect, D_800D83F0.images[no]);
}

u_long* StreamPlayer::func_8004C634(MovieBuffers* movie)
{
    u_long* data;
    StHEADER* header;
    s32 count = 2000;

    while (StGetNext(&data, (u_long**)&header))
    {
        if (--count == 0)
        {
            return NULL;
        }
    }
    if (lastFrame - frame < 16)
    {
        FadeOut(this);
        func_8004CEA4();
    }
    frame = header->frameCount;
    if (frame >= lastFrame)
    {
        D_800D842C = 1;
    }
    if (width != header->width || height != header->height)
    {
        width = header->width;
        height = header->height;
    }
    movie->frames[0].w = movie->frames[1].w = width * 3 / 2;
    movie->frames[0].h = movie->frames[1].h = height;
    movie->strip.h = height;
    return data;
}

/* Called for each frame */
inline s32 FadeSpeed()
{
    if (D_800C9420 == 0)
    {
        return 8;
    }
    else if (D_800C9420 == 1)
    {
        return 2;
    }
    return 32;
}

void func_8004C76C()
{
    if (D_800D8440 == NULL)
    {
        func_8004D61C(1, "PlayXA watchdog error\n");
        D_800C9428.callbacks++;
        return;
    }
    if (D_800D8440->oldCallback != NULL)
    {
        D_800D8440->oldCallback();
    }
    if (D_800D8440->state == StreamPlayer::eMusic && (D_800D8440->frames & 31) == 16)
    {
        if (D_800D8440->place > D_800D8440->last - 150)
        {
            FadeOut(D_800D8440);
            D_800D8440->func_8004CEA4();
        }
        if (D_800D8440->place > D_800D8440->last || D_800D8440->place < D_800D8440->first - 300)
        {
            if (D_800D8440->timesPlayed < D_800D8440->times)
            {
                D_800C9422 = 1;
            }
            else if (func_8004CDB4(DslStop, NULL, NULL, 0, 1))
            {
                D_800D8440->state = StreamPlayer::eFinished;
            }
        }
        else
        {
            func_8004CDB4(DslGetlocP, NULL, func_8004D070, 0, 1);
        }
    }

    s32 isFading = 0;
    s32 speed = FadeSpeed();
    if (D_800D8440->fadeInLeft)
    {
        if (D_800D8440->func_8004CF90(&D_800D8440->left, speed))
        {
            D_800D8440->fadeInLeft = 0;
        }
        isFading = 1;
    }
    if (D_800D8440->fadeInRight)
    {
        if (D_800D8440->func_8004CF90(&D_800D8440->right, speed))
        {
            D_800D8440->fadeInRight = 0;
        }
        isFading = 1;
    }
    if (D_800D8440->fadeOutLeft)
    {
        if (D_800D8440->func_8004CF64(&D_800D8440->left, speed))
        {
            D_800D8440->fadeOutLeft = 0;
        }
        isFading = 1;
    }
    if (D_800D8440->fadeOutRight)
    {
        if (D_800D8440->func_8004CF64(&D_800D8440->right, speed))
        {
            D_800D8440->fadeOutRight = 0;
        }
        isFading = 1;
    }
    if (isFading)
    {
        D_800C8000->SetMusicVolume((D_800D8440->left + D_800D8440->right) >> 1);
    }
    D_800D8440->frames++;
}

inline void WaitDecoder(MovieBuffers* movie)
{
    volatile s32 count = 0x800000;

    while (!movie->isDone)
    {
        if (--count == 0)
        {
            func_8004D61C(8, "cPlayXA:: time out in decoding !\n");
            movie->isDone = 1;
            movie->frameNo = movie->frameNo == 0;
            movie->strip.x = movie->frames[movie->frameNo].x;
            movie->strip.y = movie->frames[movie->frameNo].y;
        }
    }
    movie->isDone = 0;
}

void func_8004CAB8(CdlATV* mix, u16 left, u16 right)
{
    u16 ll;
    u16 lr;
    u16 rr;
    u16 rl;
    u8 step;
    s32 delta;

    left &= 0xFF;
    right &= 0xFF;
    switch (D_800C9424)
    {
    case 4:
        ll = left >> 1;
        lr = right >> 1;
        rr = right >> 1;
        rl = left >> 1;
        break;
    case 3:
        ll = 0;
        lr = right;
        rr = 0;
        rl = left;
        break;
    case 1:
        ll = left;
        lr = 0;
        rr = 0;
        rl = left;
        break;
    case 2:
        ll = 0;
        rr = right;
        lr = right;
        rl = 0;
        break;
    case 0:
    default:
        ll = left;
        lr = 0;
        rr = right;
        rl = 0;
        break;
    }
    delta = (ll - mix->val0) / 8;
    step = delta;
    if (abs(delta) < 8)
    {
        step = ll - mix->val0;
    }
    mix->val0 = step + mix->val0;
    delta = (lr - mix->val1) / 8;
    step = delta;
    if (abs(delta) < 8)
    {
        step = lr - mix->val1;
    }
    mix->val1 = step + mix->val1;
    delta = (rr - mix->val2) / 8;
    step = delta;
    if (abs(delta) < 8)
    {
        step = rr - mix->val2;
    }
    mix->val2 = step + mix->val2;
    delta = (rl - mix->val3) / 8;
    step = delta;
    if (abs(delta) < 8)
    {
        step = rl - mix->val3;
    }
    mix->val3 = step + mix->val3;
}

s32 func_8004CCA8(u8 mode, DslLOC* pos, u8 command, DslCB callback, s32 count, s32 once)
{
    s32 result;

    if (!once)
    {
        while ((result = DsPacket(mode, pos, command, callback, count)) == 0)
        {
            D_800C9428.packets++;
            ExitCriticalSection();
            DsFlush();
            EnterCriticalSection();
            VSync(10);
        }
    }
    else
    {
        result = DsPacket(mode, pos, command, callback, count);
        if (result == 0)
        {
            D_800C9428.packets++;
            DsFlush();
        }
    }
    return result;
}

s32 func_8004CDB4(u8 command, u8* param, DslCB callback, s32 count, s32 once)
{
    s32 result;

    if (!once)
    {
        while ((result = DsCommand(command, param, callback, count)) == 0)
        {
            D_800C9428.commands++;
            ExitCriticalSection();
            DsFlush();
            EnterCriticalSection();
            VSync(10);
        }
    }
    else
    {
        result = DsCommand(command, param, callback, count);
        if (result == 0)
        {
            D_800C9428.commands++;
            DsFlush();
        }
    }
    return result;
}

s32 StreamPlayer::func_8004CEA4()
{
    s32 is = 0;

    if ((!fadeOutLeft || left == 0) && (!fadeOutRight || right == 0))
    {
        is = 1;
    }
    return is;
}

s32 StreamPlayer::func_8004CEF0()
{
    s32 full;

    if (state == eMusicEnds || state == eMusic)
    {
        full = D_800C74E4.volume0 >> 1;
    }
    else
    {
        full = 90;
    }
    s32 is = 0;
    if ((!fadeInLeft || left == full) && (!fadeInRight || right == full))
    {
        is = 1;
    }
    return is;
}

s32 StreamPlayer::func_8004CF64(u8* volume, s32 speed)
{
    s32 done;
    if (*volume <= speed)
    {
        *volume = 0;
        done = 1;
    }
    else
    {
        *volume -= speed;
        done = 0;
    }
    return done;
}

s32 StreamPlayer::func_8004CF90(u8* volume, s32 speed)
{
    s32 done;
    s32 full = 90;

    if ((state == eMusicEnds || state == eMusic) && D_800C9421)
    {
        full = D_800C74E4.volume0 >> 1;
    }
    if (*volume >= full - speed)
    {
        *volume = full;
        done = 1;
    }
    else
    {
        *volume += speed;
        done = 0;
    }
    return done;
}

s32 StreamPlayer::func_8004CFF8(u8 mode, u8 command)
{
    DslLOC loc;

    DsIntToPos(first, &loc);
    s32 result = func_8004CCA8(mode, &loc, command, NULL, -1, 0);
    place = first;
    timesPlayed++;
    return result;
}

/* The drive answers with its place */
void func_8004D070(u8 status, u8* result)
{
    if (D_800D8440 == NULL)
    {
        func_8004D61C(1, "PlayXA watchdog error\n");
        D_800C9428.callbacks++;
        return;
    }
    if (status == DslComplete)
    {
        s32 place = DsPosToInt((DslLOC*)&result[5]);
        if (place > 0)
        {
            D_800D8440->place = place;
        }
    }
}

void StreamPlayer::func_8004D0F8(DslLOC* loc)
{
    u8 mode = DslModeSpeed;

    do
    {
        while (DsControlB(DslSetloc, (u8*)loc, 0) == 0)
        {
        }
        while (DsControlB(DslSetmode, &mode, 0) == 0)
        {
        }
        VSync(3);
        if (DsRead2(loc, DslModeStream2 | DslModeSpeed | DslModeRT) != 0)
        {
            break;
        }
        VSync(0);
    } while (1);
}

void StreamPlayer::func_8004D17C(MovieBuffers* movie) { WaitDecoder(movie); }

s32 StreamPlayer::func_8004D23C(MovieBuffers* movie)
{
    u_long* data;
    s32 count = 2000;

    while ((data = func_8004C634(movie)) == NULL)
    {
        if (--count == 0)
        {
            return -1;
        }
    }
    movie->codeNo = movie->codeNo == 0;
    DecDCTBufSize(data);
    DecDCTvlc2(data, movie->codes[movie->codeNo], CODE_TABLE);
    StFreeRing(data);
    return 0;
}

void StreamPlayer::func_8004D2E8(DslLOC* loc, void (*callback)())
{
    DecDCTReset(0);
    DecDCToutCallback(callback);
    StSetRing(RING, 16);
    StSetStream(1, channel, -1, 0, 0);
    func_8004D0F8(loc);
}

void StreamPlayer::func_8004D364(MovieBuffers* movie, s32 x0, s32 y0, s32 x1, s32 y1)
{
    movie->codes[0] = (u_long*)PSX_WORK(0x80104000);
    movie->codes[1] = (u_long*)PSX_WORK(0x8010CB00);
    movie->codeNo = 0;
    movie->images[0] = (u_long*)PSX_WORK(0x80115600);
    movie->images[1] = (u_long*)PSX_WORK(0x80117400);
    movie->imageNo = 0;
    movie->frameNo = 0;
    movie->isDone = 0;
    movie->frames[0].x = x0;
    movie->frames[0].y = y0;
    movie->strip.w = 24;
    movie->frames[1].x = x1;
    movie->frames[1].y = y1;
    movie->is24Bit = 1;
    movie->strip.x = movie->frames[movie->frameNo].x;
    movie->strip.y = movie->frames[movie->frameNo].y;
}

s32 StreamPlayer::func_8004D3F8() { return state; }

void StreamPlayer::func_8004D404() { ClearScreen(); }

void StreamPlayer::func_8004D480(DslLOC newPos, s32 newChannel, s32 length, s32 newTimes)
{
    if (IsPlaying(this))
    {
        return;
    }
    state = eStarting;
    times = newTimes;
    first = DsPosToInt(&newPos);
    place = first;
    last = first + length;
    filter.file = 1;
    filter.chan = newChannel;
    func_8004CDB4(DslSetfilter, (u8*)&filter, NULL, -1, 0);
    func_8004CFF8(DslModeSpeed | DslModeRT | DslModeSF, DslReadS);
    timesPlayed = 0;
    FadeIn(this);
    func_8004CEF0();
    state = eMusic;
}

s32 StreamPlayer::func_8004D584()
{
    if (state != eFailed)
    {
        state = eReady;
    }
    return state;
}

StreamPlayer::~StreamPlayer()
{
    VSyncCallback(oldCallback);
    D_800C9421 = 0;
    D_800C9420 = 0;
    D_800D8440 = NULL;
}
