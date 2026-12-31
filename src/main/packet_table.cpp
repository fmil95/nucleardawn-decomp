#pragma implementation "packet_table.h"

#include "main/packet_table.h"

u32* PacketTable::GetOrderTable()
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
        *tags[no ^ 1] |= 0xFFFFFF;
        flags ^= eBuffer;
    }
    return tags[no];
}

void PacketTable::func_80046934()
{
    if (!HasForeignMemory())
    {
        if (packets[0] != NULL)
        {
            free3(packets[0]);
        }
    }
    packet = NULL;
    packets[1] = NULL;
    packets[0] = NULL;
}

void PacketTable::func_80046990(s32 size, u32* memory)
{
    func_80046934();
    packets[0] = memory;
    packets[1] = memory + size;
    packet = packets[GetBuffer()];
    flags |= eForeignMemory;
}

void PacketTable::func_80046A00(s32 size)
{
    func_80046934();
#ifdef PLATFORM_PC
    size *= 2; /* a wider view has more in it */
#endif
    packets[0] = (u32*)malloc3(size * 2 * sizeof(u32));
    packets[1] = packets[0] + size;
    packet = packets[GetBuffer()];
    flags &= ~eForeignMemory;
}
