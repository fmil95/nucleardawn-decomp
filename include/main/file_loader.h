#ifndef MAIN_FILE_LOADER_H
#define MAIN_FILE_LOADER_H

/* Included by game.h */

#pragma interface

#include <libds.h>

#include "main/file_index.h"

/* Reads the files of one of the packs of the disc. The first sector of a pack is its index. */
class FileLoader
{
public:
    enum { SLOTS = 255 };
    enum { eStarted = 1, eLoaded = 8, eAllocated = 16 };

    struct Slot
    {
        u8* address;
        s16 priority;
        u16 flags;
    };
    struct IndexEntry
    {
        s32 pos;
        s32 size;
    };

    DslLOC pos;
    s32 id; /* of the pack */
    Slot slots[SLOTS];
    IndexEntry index[256]; /* the first one has the number of files */

    FileLoader();
    ~FileLoader();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    s32 func_8003B3C8(s32 slot, s32 priority, u32 addr);
    s32 func_8003B5A4(s32 slot, s32 priority); /* load to the heap */
    s32 func_8003B760(s32 slot); /* state, 7: loaded */
    s32 func_8003B848(s32 slot); /* close a file */
    s32 func_8003B934(s32 file, s32 length, s32 start, s32 x, s32 y); /* play a movie */
    s32 func_8003BA04(s32 file, s32 channel, s32 seconds, s32 volume); /* play music */
    s32 func_8003BAC8(); /* number of files */
    s32 func_8003BAD4(); /* close */
    s32 func_8003BB30(s32 slot); /* size of a file */
    s32 func_8003BB94(); /* 1: the index is not ready */
    s32 func_8003BC08(s32 file); /* open */
};

/* Where the packs are: ids and DslLOC */
class FileSystem : public FileIndex
{
public:
    FileSystem(s32 count);
    void* operator new(size_t size) { return malloc3(size); }
    s32 func_8003B1E8(const char* name); /* read the list of packs */
};

extern FileSystem* D_800C81B4;

#endif /* MAIN_FILE_LOADER_H */
