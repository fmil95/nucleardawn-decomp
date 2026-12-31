#pragma implementation "file_loader.h"

#include "game.h"
#include "main/file_loader.h"
#include <strings.h>

/* Data of the index of packs */
union FilePlace
{
    s32* data;
    DslLOC pos;
};

FileSystem* D_800C81B4 = NULL;

/* 1: the file is in the index of packs */
static inline s32 IsFound(s32* place)
{
    return *place != 0;
}

/* Matching trick: the same store in both branches makes the test read the place back from memory */
static inline void SetPlace(s32** place, s32* data, s32 any)
{
    if (any != 0)
    {
        *place = data;
    }
    else
    {
        *place = data;
    }
}

/* File with the list of packs */
struct PackList
{
    s32 unk0;
    s32 count;
    struct Pack
    {
        s16 id;
        char name[30];
    } packs[1];
};

inline FileSystem::FileSystem(s32 count) : FileIndex(count) {}

inline FileLoader::FileLoader()
{
    for (s32 i = 0; i < SLOTS; i++)
    {
        slots[i].flags = 0;
    }
}

inline FileLoader::~FileLoader()
{
    func_8003BAD4();
}

s32 FileSystem::func_8003B1E8(const char* name)
{
    DslFILE file;
    u8 data[0x1000];
    char path[32];
    DslLOC pos;

    if (name == NULL)
    {
        strcpy(path, "\\IDL.DAT");
    }
    else
    {
        strcpy(path, name);
    }
    strcat(path, ";1");
    if ((u32)DsSearchFile(&file, path) + 1 < 2)
    {
        PrintDebug(4, "Can't Seach %s\n", path);
        return 1;
    }
    if (D_800C9430 == NULL)
    {
        PrintDebug(4, "Can't Use packfile. Must Init gFileSys!!");
        return 1;
    }
    D_800C9430->func_80051020(0, 0, file.size, file.pos, data);
    while (1)
    {
        DiscDrive* drive = D_800C9430;
        if (drive->func_80050E54(drive->func_80051064(0, 0)) == DiscRequest::eDone)
        {
            break;
        }
    }
    D_800C9430->func_80050144(0, 0);

    s32 count = ((PackList*)data)->count;

    func_800511FC();

    s32 i = 0;

    if (i < count)
    {
        PackList::Pack* pack = ((PackList*)data)->packs;

        do
        {
            strcpy(path, pack->name);
            strcat(path, ";1");
            if ((u32)DsSearchFile(&file, path) + 1 >= 2)
            {
                pos = file.pos;
                func_800512B4(pack->id, *(s32**)&pos);
            }
            i++;
            pack++;
        } while (i < count);
    }
    return 0;
}

inline s32 FileLoader::func_8003BC08(s32 file)
{
    id = file;
    if (D_800C81B4 != NULL)
    {
        SetPlace((s32**)&pos, GetFile(D_800C81B4, file), file);
        if (IsFound((s32*)&pos))
        {
            D_800C9430->func_80051020(file, 0, 0x800, pos, (u8*)index);
            return 0;
        }
        PrintDebug(4, "Can't Nothing File Number!! %d\n", file);
    }
    return 1;
}

inline s32 FileLoader::func_8003BB94()
{
    DiscDrive* drive = D_800C9430;

    if (drive->func_80050E54(drive->func_80051064(id, 0)) == DiscRequest::eDone)
    {
        D_800C9430->func_80050144(id, 0);
        return 0;
    }
    return 1;
}

inline s32 FileLoader::func_8003BB30(s32 slot)
{
    s32 size = 0;

    if (slot >= 0 && slot < func_8003BAC8())
    {
        size = index[slot + 1].size;
    }
    return size;
}

inline s32 FileLoader::func_8003BAD4()
{
    s32 result = 0;

    for (s32 i = 0; i < SLOTS; i++)
    {
        result |= func_8003B848(i);
    }
    return result;
}

static inline DslLOC GetFilePos(FileLoader* loader, s32 slot)
{
    DslLOC pos;

    *(s32*)&pos = 0;
    if (slot >= 0 && slot < loader->func_8003BAC8())
    {
        DsIntToPos(DsPosToInt(&loader->pos) + ((loader->index[slot + 1].pos + 0x7FF) >> 11), &pos);
    }
    return pos;
}


inline s32 FileLoader::func_8003BAC8()
{
    return index[0].size;
}

inline s32 FileLoader::func_8003BA04(s32 file, s32 channel, s32 seconds, s32 volume)
{
    if (D_800C81B4 != NULL)
    {
        FilePlace place;

        SetPlace(&place.data, GetFile(D_800C81B4, file), channel);
        if (IsFound((s32*)&place))
        {
            return D_800C9430->func_80050D38(place.pos, channel, seconds, volume);
        }
    }
    return 1;
}

inline s32 FileLoader::func_8003B934(s32 file, s32 length, s32 start, s32 x, s32 y)
{
    if (D_800C81B4 != NULL)
    {
        FilePlace place;

        SetPlace(&place.data, GetFile(D_800C81B4, file), length);
        if (IsFound((s32*)&place))
        {
            return D_800C9430->func_80050C24(place.pos, length, start, x, y);
        }
    }
    return 1;
}

/* 1: the slot is still used */
static inline s32 FreeSlot(FileLoader* loader, s32 slot)
{
    if (loader->slots[slot].flags & FileLoader::eLoaded)
    {
        loader->slots[slot].flags = 0;
    }
    return (s16)loader->slots[slot].flags != 0;
}

/* Id of the requests of a file */
static inline s32 GetRequestId(FileLoader* loader, s32 slot)
{
    return (loader->id << 8) | (slot + 1);
}

static inline s32 CloseSlot(FileLoader* loader, s32 slot)
{
    if (loader->slots[slot].flags & FileLoader::eAllocated)
    {
        PrintDebug(4, "Already Allocated Memory %ld\n", slot);
        return 1;
    }
    switch (loader->func_8003B760(slot))
    {
    case DiscRequest::eWaiting:
    case DiscRequest::eReading:
    case DiscRequest::eReplaced:
        PrintDebug(4, "Must Close File %ld\n", slot);
        break;
    }
    return FreeSlot(loader, slot);
}

s32 FileLoader::func_8003B3C8(s32 slot, s32 priority, u32 addr)
{
    if (!(slots[slot].flags & eAllocated))
    {
        while (CloseSlot(this, slot))
        {
        }
    }
    slots[slot].priority = priority;
    slots[slot].address = (u8*)addr;
    slots[slot].flags |= eStarted;

    s32 size = func_8003BB30(slot);
    DslLOC filePos = GetFilePos(this, slot);

    D_800C9430->func_80051020(GetRequestId(this, slot), priority, size, filePos, (u8*)addr);
    return addr;
}

s32 FileLoader::func_8003B5A4(s32 slot, s32 priority)
{
    while (CloseSlot(this, slot))
    {
    }

    s32 size = (func_8003BB30(slot) + 3) & ~3;
    u32* data = (u32*)malloc3(size / 4 * sizeof(u32));

    if (data == NULL)
    {
        PrintDebug(4, "Can't Get Memory %08lx ,%ld\n", 0, size);
        return 0;
    }
    slots[slot].flags |= eAllocated;

    s32 result = func_8003B3C8(slot, priority, (u32)data);

    if (result == 0)
    {
        PrintDebug(4, " Read Falut Remove Malloc Memory!! %ld\n", slot);
        slots[slot].flags &= ~eAllocated;
        free3(data);
    }
    return result;
}

s32 FileLoader::func_8003B760(s32 slot)
{
    s32 state = 0;

    if (slots[slot].flags & eLoaded)
    {
        state = DiscRequest::eDone;
    }
    else if (slots[slot].flags & eStarted)
    {
        DiscDrive* drive = D_800C9430;

        state = drive->func_80050E54(drive->func_80051064(GetRequestId(this, slot), slots[slot].priority));
        switch (state)
        {
        case DiscRequest::eDone:
            D_800C9430->func_80050144(GetRequestId(this, slot), slots[slot].priority);
        case DiscRequest::eNotFound:
            slots[slot].flags |= eLoaded;
            slots[slot].flags &= ~eStarted;
            break;
        }
    }
    return state;
}

s32 FileLoader::func_8003B848(s32 slot)
{
    switch (func_8003B760(slot))
    {
    case DiscRequest::eWaiting:
    case DiscRequest::eReading:
    case DiscRequest::eReplaced:
        D_800C9430->func_80050144(GetRequestId(this, slot), slots[slot].priority);
        break;
    }
    if (slots[slot].flags & eAllocated)
    {
        if (slots[slot].address != NULL)
        {
            free3(slots[slot].address);
        }
        slots[slot].flags &= ~eAllocated;
    }
    return FreeSlot(this, slot);
}

