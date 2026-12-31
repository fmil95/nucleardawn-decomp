#ifndef MAIN_PACKET_TABLE_H
#define MAIN_PACKET_TABLE_H

#pragma interface

/* The lists of primitives of a picture, in double buffer. The rest of the game sees all of them
 * as OrderTable (game.h) */

#include "main/draw_screen.h"

/* The end of a list */
struct EndTag
{
    u32 word;

    EndTag() { word = 0xFFFFFF; }
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
};

/* Memory for the primitives and a list with one entry */
class PacketTable : public DrawNode
{
public:
    enum { eBuffer = 1, eForeignMemory = 4, eStopped = 8 };

    u32* packet; /* the next free one */
    u32* packets[2];
    u32* tags[2];

    PacketTable(s32 priority, s32 size) : DrawNode(priority)
    {
        EndTag* newTags = new EndTag[2];

        tags[0] = &newTags[0].word;
        tags[1] = &newTags[1].word;
        packets[0] = NULL;
        func_80046A00(size);
    }
    virtual ~PacketTable()
    {
        func_80046934();
        if (tags[0] != NULL)
        {
            free3(tags[0]);
        }
    }
    virtual u32* GetOrderTable(); /* starts the next picture; result: the start of the finished one */
    void func_80046934();                         /* free the memory */
    void func_80046990(s32 size, u32* memory);    /* use other memory; the size is in words */
    void func_80046A00(s32 size);
    void* operator new(size_t size) { return malloc3(size); }
    s32 GetBuffer() { return flags & eBuffer; }
    s32 HasForeignMemory() { s32 f = flags; return (f >> 2) & 1; }
    s32 IsStopped() { s32 f = flags; return (f >> 3) & 1; }
    void SetPacket(u32* end) { Use(end - packet); }
    void Use(s32 size)
    {
        if (size != 0)
        {
            packet += size;
        }
    }
    u32* GetTags() { return tags[GetBuffer()]; }
};

#endif /* MAIN_PACKET_TABLE_H */
