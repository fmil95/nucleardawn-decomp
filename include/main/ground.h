#ifndef MAIN_GROUND_H
#define MAIN_GROUND_H

#include "game.h"
#include "resource_list.h"

#pragma interface

/* Map of tiles; its size is a power of 2 */
struct GroundMap
{
    u16 columnBits;
    u16 rowBits;
    u16* cells; /* 0x8000, 0x4000: the tile is mirrored */

    u32 GetCell(u32 x, u32 z)
    {
        return cells[((x >> 13) & ((1 << columnBits) - 1)) + (((z >> 13) & ((1 << rowBits) - 1)) << columnBits)];
    }
};

/* A square of the ground */
struct GroundTile
{
    struct GroundPart* parts;
    u16 partCount;
    u16 texture; /* which quarter of the page */
    u8 heights[8 * 8];
    u8 colors[8 * 8];
};

class GroundFile : public ResourceList<GroundMap>
{
public:
    GroundTile* tiles;
    struct GroundPart* parts;
    u32* unk1C;
    CVECTOR colors[256];
};

/* The files in memory */
class GroundTable : public GroundFile
{
public:
    GroundTable();
    void* operator new(size_t size) { return malloc3(size); }
    GroundFile* func_8003535C(u32 id);         /* remove */
    GroundFile* func_8003537C(GroundFile* file); /* add */
};

class Ground
{
public:
    ResourceRef<GroundMap> map;
    GroundFile* file;
    ModelFile* models; /* with the same id */

    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    Ground();
    ~Ground();
    GroundTile* GetTile(u32 cell) { return &file->tiles[cell & 0x3FF]; }
    s32 IsLoaded() { return map.info != NULL; }
    GroundFile* func_800356E0(GroundTable* table, u32 id); /* load */
    GroundFile* func_800356A0();                           /* free */
    void func_80034888(ObjList* objects, Vec3* pos);       /* draw */
    s32 func_800354E0(u32 x, u32 z);                       /* height of a corner */
    s32 func_800355A0(s32 x, s32 z);                       /* height */
};

extern GroundTable* D_800C7FF8;

#endif /* MAIN_GROUND_H */
