#define AREA_DATA_LIBRARY
#include "main/area_data.h"

AreaData::~AreaData()
{
    if (models->entries != NULL)
    {
        free3(models->entries);
    }
    if (shapes->floors != NULL)
    {
        free3(shapes->floors);
        shapes->floors = NULL;
    }
    if (shapes->walls != NULL)
    {
        free3(shapes->walls);
        shapes->walls = NULL;
    }
    delete models;
    delete shapes;
    delete places2;
    delete places;
}

void AreaData::SetFile(AreaFile* file)
{
    s32* offsets = file->offsets;
    s32* entries = (s32*)((u8*)file + offsets[0]);
    s32 i;

    models->count = *entries++;
    if (models->count > 0)
    {
        models->entries = (s32**)malloc3(models->count * sizeof(s32*));
        for (i = 0; i < models->count; i++)
        {
            models->entries[i] = (s32*)((u8*)file + offsets[0]) + (entries[i] >> 2);
        }
    }

    s32* table = (s32*)((u8*)file + offsets[1]);
    s32* list0 = table + (table[0] >> 2);
    shapes->counts[0] = *(s16*)list0;
    shapes->lists[0] = ++list0;
    s32* list1 = table + (table[1] >> 2);
    shapes->counts[1] = *(s16*)list1;
    shapes->lists[1] = ++list1;
    s32* list2 = table + (table[2] >> 2);
    shapes->counts[2] = *(s16*)list2;
    shapes->lists[2] = ++list2;
    s32* list3 = table + (table[3] >> 2);
    shapes->counts[3] = *(s16*)list3;
    shapes->lists[3] = ++list3;

    s32* floors = table + (table[4] >> 2);
    shapes->floorCount = *(s16*)floors;
    floors++;
    if (shapes->floorCount > 0)
    {
        shapes->floors = (s32**)malloc3(shapes->floorCount * sizeof(s32*));
        for (i = 0; i < shapes->floorCount; i++)
        {
            shapes->floors[i] = table + (table[4] >> 2) + (floors[i] >> 2);
        }
    }
    s32* walls = table + (table[5] >> 2);
    shapes->wallCount = *(s16*)walls;
    walls++;
    if (shapes->wallCount > 0)
    {
        shapes->walls = (s32**)malloc3(shapes->wallCount * sizeof(s32*));
        for (i = 0; i < shapes->wallCount; i++)
        {
            shapes->walls[i] = table + (table[5] >> 2) + (walls[i] >> 2);
        }
    }

    s32* data = (s32*)((u8*)file + offsets[2]);

    places->count = *(s16*)data;
    places->places = ++data;

    s32* data2 = (s32*)((u8*)file + offsets[3]);

    places2->count = *(s16*)data2;
    places2->places = ++data2;
}

AreaData::AreaData()
{
    models = new AreaModels;
    shapes = new AreaShapes;
    places = new AreaPlaces;
    places2 = new AreaPlaces;
}
