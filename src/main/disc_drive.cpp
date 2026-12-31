#pragma implementation "disc_drive.h"
#include "game.h"
#include "main/disc_drive.h"
#include <libapi.h>
#include <libds.h>
#include <libetc.h>

#define TIME_MASK 0x0FFFFFFF

static s32 D_800D8444; /* time of the last sector */

DiscDrive* D_800C9430 = NULL;
DiscRead D_800C9434 = { { 0, 0, 0, 0 }, NULL, 0, 0 };

/* Files are being read, or there is no player */
inline s32 IsDiscBusy(DiscDrive* drive)
{
    if (drive->hasMusic == 0)
    {
        return 1;
    }
    else
    {
        return drive->priority != DiscDrive::NO_PRIORITY;
    }
}

inline void ReadTime() { D_800D8444 = VSync(-1) & TIME_MASK; }

/* Seeks and reads; the callback comes when it starts */
#define StartReading() \
    while (!DsPacket(DslModeSpeed | DslModeSize1, &D_800C9434.pos, DslReadN, func_8005072C, -1))   \
    {                                                                                              \
        PrintDebug(4, "FileSys DsPacket Retry \n"); \
    }

inline DiscDrive::DiscDrive()
{
    for (s32 i = 0; i < PRIORITIES; i++)
    {
        counts[i] = 0;
        last[i] = NULL;
        first[i] = NULL;
    }
    priority = NO_PRIORITY;
    isStarted = 0;
    state = eIdle;
    player = NULL;
    ReadTime();
}

inline void DiscDrive::func_800510A4()
{
    if (!isStarted)
    {
        DsInit();
        isStarted = 1;
    }
    else
    {
        DsControlB(DslStop, NULL, NULL);
        DsReset();
    }
    DsControlB(DslNop, NULL, NULL);
    DsControlB(DslStop, NULL, NULL);
    DsControlB(DslStandby, NULL, NULL);
    DsReadySystemMode(1);
    DsSetDebug(0);
    D_800C9434.state = 0;
    priority = NO_PRIORITY;
    DsReadCallback(NULL);
    PrintDebug(4, "..cFileSys Init stat = %d\n", DsStatus());
}

inline DiscRequest* DiscDrive::func_80051064(s32 id, s32 pri)
{
    DiscRequest* request = first[pri];

    while (request != NULL)
    {
        if (request->id == id)
        {
            break;
        }
        request = request->next;
    }
    return request;
}

s32 DiscDrive::func_8004FFE4()
{
    if (priority == NO_PRIORITY || running->state != DiscRequest::eReading)
    {
        return 1;
    }
    PrintDebug(4, "CD Retry %08lx : %ld ,%08lx", running->pos, running->size, running->address);
    D_800C9434.pos = *(DslLOC*)&running->pos;
    D_800C9434.size = running->size;
    D_800C9434.address = running->address;
    D_800C9434.state = DiscRequest::eWaiting;
    ReadTime();
    ExitCriticalSection();
    DsFlush();
    EnterCriticalSection();
    PrintDebug(4, " Que %d\n", DsQueueLen());
    StartReading();
    return 0;
}

s32 DiscDrive::func_80050144(s32 id, s32 pri)
{
    DiscRequest* request = func_80051064(id, pri);

    if (request != NULL)
    {
        if (request->state == DiscRequest::eReading)
        {
            D_800C9434.state = DiscRequest::eStopping;
            request->state = DiscRequest::eStopping;
            return 1;
        }

        DiscRequest* p = first[pri];
        DiscRequest* previous = p;

        while (1)
        {
            if (p == NULL)
            {
                return 0;
            }
            if (p == request)
            {
                if (p == first[pri])
                {
                    first[pri] = p->next;
                }
                else if (p == last[pri])
                {
                    previous->next = NULL;
                    last[pri] = previous;
                }
                else
                {
                    previous->next = p->next;
                }
                if (p != NULL)
                {
                    free3(p);
                }
                counts[pri]--;
                break;
            }
            previous = p;
            p = p->next;
        }
    }
    return 0;
}

inline DiscRequest* FindWaiting(DiscRequest* request)
{
    while (request != NULL)
    {
        if (request->state == DiscRequest::eWaiting || request->state == DiscRequest::eReading)
        {
            break;
        }
        request = request->next;
    }
    return request;
}

void DiscDrive::func_8005026C()
{
    DiscRequest* request = running;
    u16 newState = D_800C9434.state;

    if (newState == DiscRequest::eDone)
    {
        switch (request->state)
        {
        case DiscRequest::eReplacing:
            request->state = DiscRequest::eReplaced;
            break;
        case DiscRequest::eReading:
        case DiscRequest::eStopping:
            request->state = newState;
            break;
        }
        DiscRequest* next = NULL;
        priority = NO_PRIORITY;
        running = NULL;
        D_800C9434.state = 0;

        s32 i = 0;

        while (1)
        {
            if (i >= PRIORITIES)
            {
                break;
            }
            next = FindWaiting(first[i]);
            if (next != NULL)
            {
                break;
            }
            i++;
        }
        if (next != NULL)
        {
            func_80050384(next, i);
        }
        else
        {
            D_800C9434.state = 0;
            priority = NO_PRIORITY;
            running = NULL;
        }
    }
}

s32 DiscDrive::func_80050384(DiscRequest* request, s32 pri)
{
    if (priority != NO_PRIORITY && request == running)
    {
        return 1;
    }
    if (pri < priority)
    {
        if (priority != NO_PRIORITY)
        {
            DiscRequest* old = running;

            if (old != NULL)
            {
                if (old->state == DiscRequest::eReading)
                {
                    D_800C9434.state = DiscRequest::eReplaced;
                    old->state = DiscRequest::eReplacing;
                }
                else
                {
                    old->state = DiscRequest::eReplaced;
                }
            }
            old->state = DiscRequest::eWaiting;
        }
        else
        {
            priority = pri;
            running = request;
            D_800C9434.pos = *(DslLOC*)&request->pos;
            D_800C9434.size = request->size;
            D_800C9434.address = request->address;
            D_800C9434.state = DiscRequest::eWaiting;
            request->state = DiscRequest::eReading;
            ReadTime();
            StartReading();
        }
    }
    return 0;
}

inline s32 DiscDrive::func_80051020(s32 id, s32 pri, s32 size, DslLOC pos, u8* address)
{
    DiscRequest request;

    request.id = id;
    request.size = size;
    *(DslLOC*)&request.pos = pos;
    request.address = address;
    return func_80050F18(&request, pri);
}

inline s32 DiscDrive::func_80050F18(DiscRequest* request, s32 pri)
{
    DiscRequest* added = NULL;

    if (counts[pri] < MAX_REQUESTS)
    {
        added = (DiscRequest*)malloc3(sizeof(DiscRequest));
        added->size = request->size;
        added->pos = request->pos;
        added->address = request->address;
        added->state = DiscRequest::eWaiting;
        added->id = request->id;
        added->next = NULL;
        if (first[pri] == NULL)
        {
            last[pri] = added;
            first[pri] = added;
        }
        else
        {
            last[pri]->next = added;
            last[pri] = added;
        }
        counts[pri]++;
    }
    if (state == eIdle)
    {
        if (added != NULL)
        {
            return func_80050384(added, pri);
        }
        return 1;
    }
    return 0;
}

inline s32 DiscDrive::func_80050E54(DiscRequest* request)
{
    if (priority != NO_PRIORITY && request == running && request->state == DiscRequest::eReading)
    {
        s32 time = func_80050804();

        if (time > 900)
        {
            PrintDebug(4, "CD Retry Check %08lx : %ld ,%08lx :Count %08lx\n", request->pos, request->size,
                       request->address, time);
            func_8004FFE4();
        }
    }
    if (state == ePlaying)
    {
        return func_80050A98();
    }
    return request != NULL ? request->state : DiscRequest::eNotFound;
}

inline s32 DiscDrive::func_80050D38(DslLOC pos, s32 channel, s32 seconds, s32 volume)
{
    if (!IsDiscBusy(this))
    {
        if (player == NULL)
        {
            player = new StreamPlayer((Task*)hasMusic);
        }
        if (player->func_8004D584() != -1)
        {
            state = ePlaying;
            player->func_8004D480(pos, channel, seconds * 150, volume);
            return 0;
        }
    }
    return 1;
}

inline s32 DiscDrive::func_80050C24(DslLOC pos, s32 length, s32 start, s32 x, s32 y)
{
    if (!IsDiscBusy(this))
    {
        if (player == NULL)
        {
            player = new StreamPlayer((Task*)hasMusic);
        }
        if (player->func_8004D584() != -1)
        {
            state = ePlaying;
            player->func_8004BC6C(pos, start, start + length, x, y);
            return 0;
        }
    }
    return 1;
}

inline s32 DiscDrive::func_80050BB4()
{
    if (player == NULL)
    {
        return 1;
    }
    state = eIdle;
    player->func_8004C304();
    delete player;
    player = NULL;
    return 0;
}

inline s32 DiscDrive::func_80050B74()
{
    s32 result;

    if (player != NULL)
    {
        state = eIdle;
        player->func_8004C260();
        result = 0;
    }
    else
    {
        result = 1;
    }
    return result;
}

inline s32 DiscDrive::func_80050A98()
{
    s32 result;

    s32 isBusy;

    if (hasMusic == 0)
    {
        isBusy = 1;
    }
    else
    {
        isBusy = priority != NO_PRIORITY;
    }
    if (isBusy)
    {
        return -1;
    }
    if (player == NULL)
    {
        return 8;
    }
    switch (player->func_8004D3F8())
    {
    case 0:
        result = 8;
        break;
    case 3:
    case 8:
        result = 9;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
        result = 10;
        break;
    case 9:
        result = 8;
        if (streamState != 9)
        {
            result = 11;
        }
        break;
    case -1:
    default:
        result = -1;
        break;
    }
    streamState = player->func_8004D3F8();
    return result;
}

inline s32 DiscDrive::func_80050A04()
{
    u8 result[8];
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < PRIORITIES; i++)
    {
        count += counts[i];
    }
    if (count != 0)
    {
        PrintDebug(4, "..cFileSys StopMotor Exist Cue Error\n");
        return 1;
    }
    DsFlush();
    if (DsStatus() & DslStatStandby)
    {
        DsControl(DslStop, NULL, result);
    }
    state = eStopped;
    return 0;
}

inline s32 DiscDrive::func_800509E0()
{
    if (DsStatus() & DslStatShellOpen)
    {
        return 0;
    }
    return 1;
}

inline s32 DiscDrive::func_80050964()
{
    if (state != eStopped)
    {
        PrintDebug(4, "..cFileSys CoverOpenEnd Exist Cue Error\n");
        return 1;
    }

    s32 result;
    result = DsStatus() & 0xFF;

    if (!(result & DslStatShellOpen))
    {
        if (result & DslStatStandby)
        {
            result = 2;
        }
        else
        {
            result = 3;
        }
    }
    else
    {
        result = 0;
        state = eStarting;
    }
    return result;
}

inline s32 DiscDrive::func_800508F4()
{
    switch (DsSystemStatus())
    {
    case 1:
        return 0;
    case 3:
        return 3;
    case 2:
        return -1;
    default:
        return 4;
    }
}

inline s32 DiscDrive::func_80050868()
{
    s32 type = DsGetDiskType();

    switch (type)
    {
    case 2:
        type = 1;
        break;
    case 16:
        type = 2;
        break;
    case 1:
        type = 3;
        break;
    case 4:
        state = eIdle;
        type = 0;
        break;
    default:
        type = 4;
        break;
    }
    return type;
}

inline s32 DiscDrive::func_80050804()
{
    s32 time = VSync(-1) & TIME_MASK;

    if (time < D_800D8444)
    {
        s32 last = D_800D8444 - (TIME_MASK + 1);

        time -= last;
    }
    else
    {
        time -= D_800D8444;
    }
    if (time == TIME_MASK)
    {
        time = 0;
    }
    if (0)
    {
        PrintDebug(4, "..cFileSys CD Check Time Over %d  %x:%x:%x \n");
    }
    return time;
}

inline void DiscDrive::func_8005072C(u8 intr, u8*)
{
    if (intr == DslComplete)
    {
        ReadTime();
        if (D_800C9434.state == DiscRequest::eWaiting)
        {
            D_800C9434.state = DiscRequest::eReading;
        }
        DsStartReadySystem(func_800504E0, -1);
    }
    else if (intr == DslDiskError)
    {
        StartReading();
    }
}

inline s32 DiscDrive::func_800506A4(s32 state)
{
    switch (state)
    {
    case 0:
        return 'I';
    case 1:
        return 'W';
    case 2:
        return 'R';
    case 3:
        return 'Q';
    case 4:
        return 'S';
    case 6:
        return 'L';
    case 7:
        return 'E';
    case 8:
        return 'X';
    case 9:
        return 'K';
    case 10:
        return 'P';
    case 11:
        return 'C';
    default:
        return '-';
    }
}

inline void DiscDrive::func_800504E0(u8 intr, u8*, u_long*)
{
    if (intr == DslDataReady)
    {
        ReadTime();
        switch (D_800C9434.state)
        {
        case DiscRequest::eReading:
        {
            s32 size = 0x800;

            if (D_800C9434.size <= 0x800)
            {
                size = D_800C9434.size;
            }
            D_800C9434.size -= size;
            if ((s32)D_800C9434.address >= 0 || D_800C9434.address > (u8*)0x807FFFFF)
            {
                PrintDebug(4, "FileSys Address Error %x\n", (s32)D_800C9434.address);
            }

            DsGetSector(D_800C9434.address, size / 4);
            D_800C9434.address += size / 4 * 4;
            if (D_800C9434.size == 0)
            {
                DsEndReadySystem();
                D_800C9434.state = DiscRequest::eDone;
                D_800C9430->func_8005026C();
            }
            break;
        }
        case DiscRequest::eReplaced:
        case DiscRequest::eStopping:
            DsEndReadySystem();
            D_800C9434.state = DiscRequest::eDone;
            D_800C9430->func_8005026C();
            break;
        }
    }
    else if (intr == DslDiskError)
    {
        DsEndReadySystem();
        StartReading();
    }
}
