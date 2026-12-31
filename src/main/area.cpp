#include "main/area.h"

Area::Area(s32 newNo, AreaFile* file)
{
    no = newNo;
    collider = new AreaCollider((HitModel*)&D_800CB61C->models[newNo]);
    if (file != NULL)
    {
        SetFile(file);

        AreaShapes* list = shapes;

        unk1C = 0;
        unk20 = 0;
        unk24 = 0;
        unk28 = 0;
        if (list->floorCount > 0)
        {
            floors = (EdgeCollider**)malloc3(list->floorCount * sizeof(EdgeCollider*));
            for (s32 i = 0; i < list->floorCount; i++)
            {
                EdgeCollider* floor = new EdgeCollider((EdgeList*)list->floors[i], i, newNo);

                D_800CB61C->func_80076A78(floor);
                floors[i] = floor;
            }
        }
        else
        {
            floors = NULL;
        }
        if (list->wallCount > 0)
        {
            walls = (EdgeCollider**)malloc3(list->wallCount * sizeof(EdgeCollider*));
            for (s32 i = 0; i < list->wallCount; i++)
            {
                EdgeCollider2* wall = new EdgeCollider2((EdgeList*)list->walls[i], i, newNo);

                D_800CB61C->func_80076A0C(wall);
                walls[i] = wall;
            }
        }
        else
        {
            walls = NULL;
        }
        finder = new RouteFinder;
        finder->func_8007BAB8((PointList*)models);
    }
    else
    {
        unk1C = 0;
        unk20 = 0;
        unk24 = 0;
        unk28 = 0;
        floors = NULL;
        walls = NULL;
        finder = new RouteFinder;
        finder->func_8007BAB8(NULL);
    }
}

Area::~Area()
{
    delete collider;
    delete finder;

    AreaShapes* list = shapes;

    if (list->floorCount > 0)
    {
        for (s32 i = 0; i < list->floorCount; i++)
        {
            D_800CB61C->func_80076A58(floors[i]);
            delete floors[i];
        }
        if (floors != NULL)
        {
            free3(floors);
        }
    }
    if (list->wallCount > 0)
    {
        for (s32 i = 0; i < list->wallCount; i++)
        {
            D_800CB61C->func_800769EC(walls[i]);
            delete walls[i];
        }
        if (walls != NULL)
        {
            free3(walls);
        }
    }
}
