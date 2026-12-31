#pragma implementation "file_index.h"
#include "game.h"
#include "main/file_index.h"

FileIndex* D_800C9444 = NULL;
FileIndex* D_800C9448 = NULL;
FileIndex* D_800C944C = NULL;

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

inline FileIndex::FileIndex(s32 newCount)
{
    count = newCount;
    entries = (Entry*)malloc3(newCount * sizeof(Entry));
    func_800511FC();
}

inline FileIndex::~FileIndex()
{
    delete entries;
}

inline FileIndex::Entry* FileIndex::func_80051398(s32 id)
{
    for (s32 i = 0; i < count; i++)
    {
        if (id == entries[i].id)
        {
            return &entries[i];
        }
    }
    return NULL;
}

inline s32 FileIndex::func_80051364(s32* data)
{
    s32 id;

    data++;
    id = *data++;

    func_800512B4(id, data);
    return id;
}

inline void FileIndex::func_800512B4(s32 id, s32* data)
{
    s32 i;

    for (i = 0; i < count; i++)
    {
        if (entries[i].id == -1)
        {
            break;
        }
    }
    if (i >= count)
    {
        PrintDebug(4, "IndexMan:Index Full %d\n", id);
        return;
    }
    entries[i].id = id;
    entries[i].data = data;
    used++;
}

inline void FileIndex::func_8005124C(s32 id)
{
    Entry* entry = func_80051398(id);

    if (entry != NULL)
    {
        entry->id = -1;
        used--;
    }
}

inline void FileIndex::func_800511FC()
{
    for (s32 i = 0; i < count; i++)
    {
        entries[i].id = -1;
        entries[i].data = NULL;
    }
    used = 0;
}
