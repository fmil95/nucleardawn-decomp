#ifndef PRIM_LIST_H
#define PRIM_LIST_H

#include "viewport.h"

/* Ordering table with its own buffers */
class PrimList : public OrderTable
{
public:
    PrimList(s32, s32, s32, s32, s32);
    ~PrimList();
    void Add(s32 pri, void* prim)
    {
        u32* tag = GetTag(pri);
        addPrim(tag, prim);
    }
};

#endif /* PRIM_LIST_H */
