#pragma implementation "stream_task.h"

#include "main/sound_player.h"
#include "main/draw_screen.h"
#include "main/stream_task.h"
#include "main/sound_driver.h"

static MusicTask* D_800D5E70;

u8 D_800C8024[16] = { 12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 13, 0, 0 };

MovieInfo D_800C8034[77] = {
    { 13, 0, 362 },
    { 0, 7, 249 },
    { 0, 262, 300 },
    { 0, 568, 210 },
    { 0, 786, 210 },
    { 0, 2728, 210 },
    { 0, 1216, 210 },
    { 0, 1000, 210 },
    { 0, 1432, 210 },
    { 0, 1648, 210 },
    { 0, 2080, 210 },
    { 0, 2296, 210 },
    { 0, 2512, 210 },
    { 0, 1864, 210 },
    { 0, 2728, 210 },
    { 0, 2944, 1601 },
    { 0, 4551, 896 },
    { 1, 7, 5953 },
    { 1, 5966, 350 },
    { 1, 6322, 415 },
    { 2, 7, 2896 },
    { 2, 2909, 1569 },
    { 2, 4484, 1533 },
    { 3, 7, 1263 },
    { 3, 1276, 942 },
    { 3, 2224, 1861 },
    { 4, 7, 793 },
    { 4, 806, 918 },
    { 4, 1730, 1391 },
    { 4, 3127, 3623 },
    { 4, 3127, 3623 },
    { 5, 7, 724 },
    { 5, 737, 709 },
    { 5, 1452, 1191 },
    { 5, 2649, 761 },
    { 5, 3416, 1212 },
    { 6, 7, 361 },
    { 6, 374, 316 },
    { 6, 696, 462 },
    { 6, 1164, 371 },
    { 6, 1541, 1024 },
    { 6, 2571, 408 },
    { 6, 2985, 655 },
    { 6, 3646, 2067 },
    { 7, 7, 2875 },
    { 7, 2888, 306 },
    { 8, 7, 692 },
    { 8, 705, 1761 },
    { 8, 2472, 1391 },
    { 8, 3869, 1540 },
    { 9, 7, 3200 },
    { 9, 3213, 2541 },
    { 9, 5760, 2101 },
    { 9, 7867, 1094 },
    { 10, 7, 661 },
    { 10, 674, 459 },
    { 10, 1139, 764 },
    { 10, 1909, 1121 },
    { 10, 3036, 281 },
    { 10, 3323, 1484 },
    { 10, 4813, 735 },
    { 11, 7, 720 },
    { 11, 733, 564 },
    { 11, 1303, 497 },
    { 11, 1806, 3212 },
    { 11, 1806, 3212 },
    { 12, 7, 1481 },
    { 12, 1494, 423 },
    { 12, 1923, 451 },
    { 12, 2380, 301 },
    { 12, 2687, 639 },
    { 12, 3332, 510 },
    { 12, 3848, 610 },
    { 12, 4464, 1217 },
    { 12, 5687, 1047 },
    { 12, 6740, 909 },
    { 0, 1, 100 },
};

u8 D_800C8168[4] = { 14, 0, 0, 0 };

MusicInfo D_800C816C[8] = {
    { 0, 0, 160, 0, 0, 1, 0 },
    { 0, 0, 82, 1, 0, 1, 0 },
    { 0, 0, 209, 2, 1, 0, 0 },
    { 0, 0, 98, 3, 1, 0, 0 },
    { 0, 0, 136, 4, 1, 0, 0 },
    { 0, 0, 90, 5, 1, 0, 0 },
    { 0, 0, 185, 6, 1, 0, 0 },
    { 0, 0, 8, 7, 1, 0, 0 },
};

s8 D_800C81AC = 0;
s8 D_800C81AD = 0;
s8 D_800C81AE = 0;
MovieTask* D_800C81B0 = NULL;

inline void MovieTask::func_8003B1C8()
{
    D_800C81AE = 0;
}

inline MovieTask::MovieTask(s32 newNo, s32 newOptions) : Screen(2)
{
    D_800C81AD = 0;
    D_800C81B0 = this;
    no = newNo;
    options = newOptions;
    D_800C81AE++;
#ifdef PLATFORM_PC
    nd_movie++;
    nd_logo = newNo == 0;
#endif
    file = D_800C8024[D_800C8034[newNo].file];
    start = D_800C8034[newNo].start;
    length = D_800C8034[newNo].length;
    loader = NULL;
    state = eWait;
    stateTime = 0;
    time = 0;
    D_800C7634->func_8002E2C4();
}

inline MovieTask::~MovieTask()
{
    D_800C81AE--;
#ifdef PLATFORM_PC
    nd_movie--;
#endif
    D_800C7654->Show();
}

inline void MusicTask::func_8003B060()
{
    D_800C81AC = 0;
}

inline MusicTask::MusicTask(s32 newNo, s32 newUnk28, Task* parent, s32 id) : Task(parent, id, eEnabled)
{
    unk28 = newUnk28;
    no = newNo;
    D_800C81AC++;
    file = D_800C8168[D_800C816C[newNo].file];
    start = D_800C816C[newNo].start;
    seconds = D_800C816C[newNo].seconds;
    channel = D_800C816C[newNo].channel;
    times = D_800C816C[newNo].times;
    if (times == 0)
    {
        times = 0x7FFFFFFF;
    }
    else
    {
        times--;
    }
    usesVolume = D_800C816C[newNo].usesVolume;
    fadeKind = D_800C816C[newNo].fadeKind;
    loader = NULL;
    isReleased = 0;
    state = eIdle;
    stateTime = 0;
    time = 0;
}

inline MusicTask::~MusicTask()
{
    D_800C81AC--;
}

inline void MusicTask::func_8003AE88()
{
    func_8003AE10(0);
    isReleased = 1;
}

inline s32 MusicTask::func_8003AE74()
{
    return state >= eEnd;
}

inline void MusicTask::func_8003AE58(s32 unused)
{
    if (state == eIdle)
    {
        state = eWait;
    }
}

inline void MusicTask::func_8003AE10(s32)
{
    switch (state)
    {
    case eWait:
    case eDelay:
    case eOpen:
        state = eClose;
        break;
    case eSeek:
        state = eClose;
        break;
    case ePlay:
        state = eStop;
        break;
    }
}

/* The sound chip plays what comes from the disc */
static inline void StartDiscSound()
{
    func_80028EF4(1, 1);
    func_80028F98(D_800C8000->unk68, D_800C8000->unk68);
}

static inline void EndDiscSound()
{
    func_80028EF4(0, 1);
    func_80028F98(0, 0);
}

/* The disc is used by one task at a time */
static inline s32 IsMovieFree()
{
    s32 result = 0;

    if (D_800C81AC == 0)
    {
        result = D_800C81AE == 1;
    }
    return result;
}

static inline s32 IsMusicFree()
{
    s32 result = 0;

    if (D_800C81AC == 1)
    {
        result = D_800C81AE == 0;
    }
    return result;
}

static inline void SetMusicFade(s32 usesVolume, s32 kind)
{
    D_800C9421 = usesVolume;
    D_800C9420 = kind;
}

s32 MovieTask::Update()
{
    s32 result = 0;
    PadManager* pads = D_800C7634;
    s32 oldState = state;

    switch (state)
    {
    case eWait:
        if (!func_80044960())
        {
            return 0;
        }
        if (IsMovieFree())
        {
            StartDiscSound();
            state = eDelay;
        }
        break;
    case eDelay:
        if (stateTime >= 2)
        {
            state = eOpen;
        }
        break;
    case eOpen:
        D_800C9430->hasMusic = (s32)this;
        loader = new FileLoader;
        if (loader == NULL)
        {
            state = eClose;
            break;
        }
        state = eSeek;
    case eSeek:
        if (D_800C9430->func_80050A98() == 8)
        {
            if (loader->func_8003B934(file, length, start, 0, 32) != 0)
            {
                state = eFailed;
            }
            else
            {
                state = ePlay;
            }
        }
        break;
    case ePlay:
        if (D_800C9430->func_80050A98() == 11)
        {
            D_800C9430->func_80050BB4();
            state = eClose;
        }
        if (pads->pads->trigger & 0x800)
        {
            D_800C81AD = 1;
            state = eStop;
        }
        break;
    case eStop:
        if (loader != NULL)
        {
            if (D_800C9430->func_80050A98() == 11 || D_800C9430->func_80050A98() == 8)
            {
                D_800C9430->func_80050BB4();
                state = eClose;
            }
        }
        else
        {
            state = eClose;
        }
        break;
    case eClose:
        if (loader != NULL)
        {
            delete loader;
            loader = NULL;
        }
        EndDiscSound();
        result = 1;
        break;
    case eFailed:
        state = eStop;
        break;
    }
    if (state != oldState)
    {
        stateTime = 0;
    }
    else
    {
        stateTime++;
    }
    time++;
    return result;
}

s32 MusicTask::Update()
{
    s32 oldState = state;
    s32 result = 0;
    s32 player;

    PrintDebug(1, "XA PHASE %d\n", oldState);
    switch (state)
    {
    case eIdle:
        break;
    case eWait:
        if (IsMusicFree())
        {
            StartDiscSound();
            state = eDelay;
        }
        break;
    case eDelay:
        if (stateTime >= 2)
        {
            state = eOpen;
        }
        break;
    case eOpen:
        D_800C9430->hasMusic = (s32)this;
        loader = new FileLoader;
        if (loader == NULL)
        {
            state = eEnd;
            break;
        }
        state = eSeek;
    case eSeek:
        player = D_800C9430->func_80050A98();
        if (player == 8)
        {
            SetMusicFade(usesVolume, fadeKind);
            player = loader->func_8003BA04(file, channel, seconds, times);
            if (player != 0)
            {
                state = eClose;
                break;
            }
            state = ePlay;
        }
        PrintDebug(1, "STAT = %d\n", player);
        PrintDebug(1, "XA STAT = %d\n", D_800C9430->func_80050A98());
        break;
    case ePlay:
        player = D_800C9430->func_80050A98();
        if (player == 11)
        {
            D_800C9430->func_80050BB4();
            state = eClose;
        }
        PrintDebug(1, "STAT4 = %d\n", player);
        break;
    case eStop:
        if (loader != NULL)
        {
            D_800C9430->func_80050B74();
        }
        state = eStopping;
        break;
    case eStopping:
        if (loader != NULL)
        {
            PrintDebug(1, "STAT6 = %d\n", D_800C9430->func_80050A98());
            if (D_800C9430->func_80050A98() == 11 || D_800C9430->func_80050A98() == 8)
            {
                D_800C9430->func_80050BB4();
                state = eClose;
            }
        }
        else
        {
            state = eClose;
        }
        break;
    case eClose:
        if (loader != NULL)
        {
            delete loader;
            loader = NULL;
        }
        state = eEnd;
        break;
    case eFailed:
        state = eClose;
        break;
    case eEnd:
        EndDiscSound();
    case eEnded:
        if (isReleased == 1)
        {
            result = 1;
        }
        break;
    }
    if (state != oldState)
    {
        stateTime = 0;
    }
    else
    {
        stateTime++;
    }
    time++;
    return result;
}

/* Turn flags of a list on and off */
static inline void ChangeFlags(void* list, s32 on, s32 off)
{
    ((DrawNode*)list)->flags = (((DrawNode*)list)->flags | on) & ~off;
}

static inline void HideWorld(World* world)
{
    ChangeFlags(&world->objects, 8, 2);
    ChangeFlags(&world->table, 8, 2);
    ChangeFlags(&world->back, 8, 2);
}

static inline void ShowWorld(World* world)
{
    ChangeFlags(&world->back, 2, 8);
    ChangeFlags(&world->table, 2, 8);
    ChangeFlags(&world->objects, 2, 8);
}

s32 func_8003A94C(s32 no, s32 options)
{
    RECT rect;
    u32 back;

    D_800C8BD8 = -1;
    back = *(u32*)&D_800C7654->back;
    D_800C7654->SetBackColor(0);
    D_800C7654->Hide();
    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = 480;
    func_8002DB28(&rect, 0, 0, 0);
    D_800C8000->func_80036BD0();
    HideWorld(D_800C8004);

    MovieTask* movie = new MovieTask(no, options);

    movie->func_8001FD9C();
    delete movie;
    D_800C8000->func_80036AC0();
    ShowWorld(D_800C8004);
    D_800C7654->SetBackColor(back);
    D_800C7654->Show();
    if (!(options & 1))
    {
        World* world = D_800C8004;

        func_8004EBD0(&world->fade2, 255, 0, 15, 0, func_80037138(world), 0, 2);
    }
    D_800C7634->func_8002E2C4();
    return D_800C81AD;
}

void func_8003AC14(s32 no, s32 unk28, Task* parent, s32 id)
{
    D_800D5E70 = new MusicTask(no, unk28, parent, id);
    D_800D5E70->func_8003AE58(0);
}

s32 func_8003AD88(void)
{
    s32 count = D_800C81AC;

    PrintDebug(1, "XaTaskCount = %d\n", count);
    return D_800C81AC != 0;
}

void func_8003ADC4(s32)
{
    if (D_800D5E70 != NULL)
    {
        D_800D5E70->func_8003AE88();
        D_800D5E70 = NULL;
    }
}
