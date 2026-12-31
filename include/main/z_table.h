#ifndef MAIN_Z_TABLE_H
#define MAIN_Z_TABLE_H

#pragma interface

#include "main/tag_table.h"

/* Finds the entry of a depth */
class ZTable : public TagTable
{
public:
    u16* entries;
    u16 minZ;
    u16 maxZ;

    ZTable(s32 priority, s32 size, s32 newCount, s32 newMin, s32 newMax);
    virtual ~ZTable();
    void func_80046444(s32 newMin, s32 newMax);
    s32 func_80046ACC(s32 z);  /* -1: too far */
    u32* func_80046B18(s32 z); /* tag, NULL: too far */
    s32 Find(s32 z)
    {
        if (z < minZ || z >= maxZ)
        {
            return -1;
        }
        return entries[(z - minZ) >> 2];
    }
    s32 GetPri(s32 z)
    {
        s32 pri = -1;

        if (z < minZ)
        {
            return pri;
        }
        if (z >= maxZ)
        {
            return pri;
        }
        return entries[(z - minZ) >> 2];
    }
};

#endif /* MAIN_Z_TABLE_H */
