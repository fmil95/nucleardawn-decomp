#ifndef MAIN_ROUTE_FINDER_H
#define MAIN_ROUTE_FINDER_H

#include "game.h"
#include "main/path_walker.h"

/* Way from a place to another one */
struct RouteLink
{
    s16 no;
    s16 cost;
};

/* Place of an area that the enemies walk through */
struct RoutePlace
{
    s16 x, y, z;
    u16 count;
    s16 sector; /* parts of the area */
    s16 sector2;
    RouteLink links[1];
};

struct RouteNode
{
    enum { eNew, eOpen, eClosed };

    RouteNode* prev;
    RouteNode* next;
    s8 unk08;
    s8 kind;
    s16 unk0A;
    s16 no;
    s16 steps; /* from the start */
    s16 from;  /* the one before, -1: it is the first one */
    s16 state;
    u32 cost;

    RouteNode()
    {
        steps = 0;
        kind = -1;
        unk0A = -1;
        unk08 = 0;
    }
    void* operator new[](size_t size) { return malloc3(size); }
};

/* Finds the shortest way between two places of an area */
class RouteFinder : public AreaPoints
{
public:
    s32 openCount;
    RouteNode* open;
    s32 from;
    s32 to;
    WalkPath* path;
    /* search of the closest place */
    Vec3* pos;
    s32 sector; /* -1: any */
    s32 mode;   /* 1: only places with links */
    s32 nearest;
    s32* distance; /* squared; the one found has to be closer */

    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }

    RouteFinder();
    ~RouteFinder();
    s32 func_8007BAB8(PointList* newPlaces);                             /* set the places */
    s32 func_8007BBB8();                                                   /* find the way */
    void func_8007BDEC(s32 from, s32 to);                                  /* search */
    void func_8007C068();                                                  /* find the closest place */
    void func_8007C1F0(Vec3* newPos, s32 newSector, s32* newDistance, s32 newMode); /* what is searched */
    s32 func_8007C208(s32 kind);                                           /* number of a node, -1: none */
    void func_8007C254(s32 newFrom, s32 newTo, WalkPath* newPath);
    void Push(RouteNode* node)
    {
        if (open != NULL)
        {
            open->prev = node;
        }
        node->prev = NULL;
        node->next = open;
        open = node;
        openCount++;
    }
    void Open(RouteNode* node)
    {
        if (node->state == RouteNode::eNew)
        {
            node->state = RouteNode::eOpen;
            Push(node);
        }
    }
    void Remove(RouteNode* node)
    {
        if (node->prev != NULL)
        {
            node->prev->next = node->next;
        }
        else if (node == open)
        {
            open = node->next;
        }
        if (node->next != NULL)
        {
            node->next->prev = node->prev;
        }
        else if (node == open)
        {
            open = node->prev;
        }
        openCount--;
    }
    RoutePlace* GetPlace(s32 no) { return (RoutePlace*)list->points[no]; }
    void Reset()
    {
        open = NULL;
        openCount = 0;

        s32 i = count - 1;
        RouteNode* node = nodes;

        while (1)
        {
            if (i < 0)
            {
                break;
            }
            i--;
            node->state = RouteNode::eNew;
            node->cost = -1;
            node++;
        }
    }
};

extern PointList D_800CC620; /* no places */

#endif /* MAIN_ROUTE_FINDER_H */
