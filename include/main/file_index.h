#ifndef MAIN_FILE_INDEX_H
#define MAIN_FILE_INDEX_H

/* Included by game.h */

#pragma interface

/* Table of ids and where they are (IndexMan in the messages of the game) */
class FileIndex
{
public:
    struct Entry
    {
        s32 id; /* -1: free */
        s32* data;
    };

    s32 used;
    Entry* entries;
    s32 count;

    FileIndex(s32 count);              /* func_80051438 */
    ~FileIndex();                      /* func_800513DC */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    void func_800511FC();              /* clear */
    void func_8005124C(s32 id);        /* remove */
    void func_800512B4(s32 id, s32* data); /* add */
    s32 func_80051364(s32* data);      /* add data that starts with its size and its id; returns the id */
    Entry* func_80051398(s32 id);      /* find */
};

/* NULL: not found */
inline s32* GetFile(FileIndex* index, s32 id)
{
    FileIndex::Entry* entry = index->func_80051398(id);

    return entry != NULL ? entry->data : NULL;
}

extern FileIndex* D_800C9444; /* motions */
extern FileIndex* D_800C9448; /* models */
extern FileIndex* D_800C944C; /* lists of motions */

#endif /* MAIN_FILE_INDEX_H */
