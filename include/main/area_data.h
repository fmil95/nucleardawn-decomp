#ifndef MAIN_AREA_DATA_H
#define MAIN_AREA_DATA_H

#include "game.h"

/* Tables of the file of an area; the offsets in it are in bytes, from the start of the table */
struct AreaFile
{
    s32 offsets[4];
};

struct AreaModels
{
    s32 count;
    s32** entries;

    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    AreaModels()
    {
        count = 0;
        entries = NULL;
    }
};

struct AreaShapes
{
    enum { LISTS = 4 };

    s32 counts[LISTS];
    s32 floorCount;
    s32 wallCount;
    s32* lists[LISTS];
    s32** floors;
    s32** walls;

    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    AreaShapes()
    {
        wallCount = 0;
        floorCount = 0;
        counts[3] = 0;
        counts[2] = 0;
        counts[1] = 0;
        counts[0] = 0;
        lists[0] = NULL;
        lists[1] = NULL;
        lists[2] = NULL;
        lists[3] = NULL;
        floors = NULL;
        walls = NULL;
    }
};

struct AreaPlaces
{
    s32 count;
    s32* places;

    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    AreaPlaces() { count = 0; }
};

class AreaData
{
public:
    AreaModels* models;
    AreaShapes* shapes;
    AreaPlaces* places;
    AreaPlaces* places2;

    AreaData();                 /* func_800ADD5C */
    ~AreaData();                /* func_800AD8EC */
    void SetFile(AreaFile* file); /* func_800ADA08 */
#ifdef AREA_DATA_LIBRARY
    /* The game does not see it */
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
#endif
};

#endif /* MAIN_AREA_DATA_H */
