#pragma implementation "tag_table.h"

#include "main/tag_table.h"

u32* TagTable::GetOrderTable()
{
    s32 no;

    if (IsStopped())
    {
        no = GetBuffer() ^ 1;
    }
    else
    {
        no = GetBuffer();
        packet = packets[no ^ 1];
        ClearOTagR((u_long*)tags[no ^ 1], count);
        flags ^= eBuffer;
    }
    return tags[no] + count - 1;
}

void TagTable::func_80046734(s32 newCount)
{
    if (tags[0] != NULL)
    {
        free3(tags[0]);
    }
    tags[0] = (u32*)malloc3(newCount * 2 * sizeof(u32));
    tags[1] = tags[0] + newCount;
    count = newCount;
    ClearOTagR((u_long*)tags[GetBuffer()], newCount);
}
