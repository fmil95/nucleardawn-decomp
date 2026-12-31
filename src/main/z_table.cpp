#pragma implementation "z_table.h"

#include "main/z_table.h"

inline ZTable::ZTable(s32 priority, s32 size, s32 newCount, s32 newMin, s32 newMax)
    : TagTable(priority, size, newCount)
{
    entries = NULL;
    func_80046444(newMin, newMax);
}

inline ZTable::~ZTable()
{
    if (entries != NULL)
    {
        free3(entries);
    }
}

/* The entries are not proportional to the depth: the near ones are finer */
void ZTable::func_80046444(s32 newMin, s32 newMax)
{
    s32 n = (u32)(newMax - newMin + 3) >> 2;

    if (entries != NULL)
    {
        free3(entries);
    }
    entries = (u16*)malloc3(n * sizeof(u16));

    u16* entry = entries + n;
    s32 range = n * 4;
    s32 z = range;
    s32 last = count - 1;

    do
    {
        z -= 4;
        entry--;

        s32 pri = (z << 15) / range - 0x8000;
        pri = pri * pri / 0x8000;
        pri = pri * pri / 0x8000;
        *entry = (0x8000 - pri) * last / 0x8000;
    } while (z > 0);
    minZ = newMin;
    maxZ = newMax;
}
