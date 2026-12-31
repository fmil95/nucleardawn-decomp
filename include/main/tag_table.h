#ifndef MAIN_TAG_TABLE_H
#define MAIN_TAG_TABLE_H

#pragma interface

#include "main/packet_table.h"

/* The same with several entries: the last one is drawn first */
class TagTable : public PacketTable
{
public:
    s32 count;

#ifdef PLATFORM_PC
    __declspec(noinline) /* other sources call it, as OrderTable's */
#endif
    TagTable(s32 priority, s32 size, s32 newCount) : PacketTable(priority, size) { func_80046734(newCount); }
    virtual ~TagTable() {}
    virtual u32* GetOrderTable();
    void func_80046734(s32 newCount);
};

#endif /* MAIN_TAG_TABLE_H */
