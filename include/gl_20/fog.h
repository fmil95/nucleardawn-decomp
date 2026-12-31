#ifndef GL_20_FOG_H
#define GL_20_FOG_H

#include "prim.h"
#include <libgte.h>
#include <libgpu.h>

/* Order table that is not divided evenly */
class DepthTable : public OrderTable
{
public:
    u16* pris; /* for every 4th depth */
    u16 first;
    u16 end;

    s32 GetLast() { return unk24 - 1; }
    s32 GetPri(s32 z)
    {
        s32 pri = -1;

        if (z < first)
        {
            return pri;
        }
        if (z >= end)
        {
            return pri;
        }
        return pris[(z - first) >> 2];
    }
};

/* Changes a palette while a scene is drawn, so that far things fade into the color of the fog */
class FogPalette
{
public:
    DepthTable* table;
    s16 x;
    s16 y;
    u16 colors;
    s16 pri[7]; /* where the palette changes, -1: never */
    DR_MOVE moves[2][7];

    FogPalette(s32 start, u32 range, s32 x, s32 y, s32 colors, DepthTable* table);
    ~FogPalette();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }

    void MakeFades(s32 r, s32 g, s32 b, s32 strength);
    void Add();
};

#endif /* GL_20_FOG_H */
