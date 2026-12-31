#include "main/route_finder.h"

ShortPos* D_800CC610[4] = { NULL, NULL, NULL, NULL };
PointList D_800CC620 = { 1, D_800CC610 };

inline void FreeNodes(RouteFinder* finder)
{
    if (finder->nodes != NULL)
    {
        free3(finder->nodes);
    }
    finder->nodes = NULL;
}

inline void SetSize(WalkPath* path, s32 count)
{
    path->Free();
    path->points = (s16*)malloc3(count * sizeof(s16));
    path->count = count;
}

inline s32 IsLess(u32 n, u32 a, u32 b)
{
    s32 result = 0;

    if (n < a)
    {
        result = n < b;
    }
    return result;
}

s32 RouteFinder::func_8007BAB8(PointList* newPlaces)
{
    FreeNodes(this);
    if (newPlaces != NULL)
    {
        list = newPlaces;
        count = newPlaces->count;
    }
    else
    {
        list = &D_800CC620;
        count = D_800CC620.count;
    }

    s32 n = count;

    FreeNodes(this);
    nodes = new RouteNode[n];

    RouteNode* node = nodes;
    s32 i = 0;

    while (1)
    {
        if (i >= count)
        {
            break;
        }
        node->no = i;
        node++;
        i++;
    }
    return 1;
}

s32 RouteFinder::func_8007BBB8()
{
    s32 steps;
    s32 i;
    s32 no;

    if (from < 0 || from >= count || to < 0 || to >= count)
    {
        goto fail;
    }
    if (from == to)
    {
        SetSize(path, 1);
        path->area = this;
        path->points[0] = to;
        goto done;
    }
    Reset();
    func_8007BDEC(from, to);
    steps = nodes[to].steps;
    if (steps <= 0)
    {
    fail:
        path->Free();
        return 0;
    }
    SetSize(path, steps);

    i = nodes[to].steps;

    SetSize(path, i);
    path->area = this;

    no = to;

    do
    {
        i--;
        path->points[i] = no;
        no = nodes[no].from;
    } while (no != -1);
done:
    return 1;
}

inline void SetState(RouteNode* n, s32 s) { n->state = s; }
void RouteFinder::func_8007BDEC(s32 start, s32 end)
{
    u32 limit = -1;

    nodes[start].cost = 0;
    nodes[start].steps = 1;
    nodes[start].from = -1;
    Open(&nodes[start]);
    while (1)
    {
        u32 cost = -1;
        RouteNode* best = NULL;
        RouteNode* node = open;

        while (1)
        {
            if (node == NULL)
            {
                break;
            }

            u32 c = node->cost;

            if (IsLess(c, cost, limit))
            {
                cost = c;
                best = node;
            }
            node = node->next;
        }
        if (best == NULL)
        {
            break;
        }

        s32 bestNo = best->no;
        RoutePlace* place = GetPlace(bestNo);
        RouteLink* link = place->links;
        s32 i = place->count - 1;

        while (1)
        {
            if (i < 0)
            {
                break;
            }

            s32 no = link->no;

            if (no != best->from)
            {
                RouteNode* next = &nodes[no];

                if (next->state < RouteNode::eClosed)
                {
                    u32 sum = cost + link->cost;

                    if (sum < limit && sum < next->cost)
                    {
                        next->from = bestNo;
                        next->cost = sum;
                        s32 steps = best->steps + 1;

                        next->steps = steps;
                        if (no != end)
                        {
                            if (next->state == 0)
                            {
                                SetState(next, 1);
                                Push(next);
                            }
                        }
                        else
                        {
                            limit = next->cost;
                        }
                    }
                }
            }
            i--;
            link++;
        }
        SetState(best, 2);
        Remove(best);
    }
}

void RouteFinder::func_8007C068()
{
    s32 best = -1;
    s32* shortest = distance;

    s32 i = count - 1;

    if (i >= 0)
    {
        do
        {
            if (mode == 1 && GetPlace(i)->count == 0)
            {
                continue;
            }
            if (sector != -1)
            {
                if (GetPlace(i)->sector != sector)
                {
                    if (GetPlace(i)->sector2 != sector)
                    {
                        continue;
                    }
                }
            }

            Vec3 d;

            d.x = GetPlace(i)->x - pos->x;
            d.y = GetPlace(i)->y - pos->y;
            d.z = GetPlace(i)->z - pos->z;

            s32 length = d.x * d.x + d.y * d.y + d.z * d.z;

            if (length < *shortest)
            {
                *shortest = length;
                best = i;
            }
        } while (--i >= 0);
    }
    *distance = *shortest;
    nearest = best;
}

void RouteFinder::func_8007C1F0(Vec3* newPos, s32 newSector, s32* newDistance, s32 newMode)
{
    pos = newPos;
    sector = newSector;
    distance = newDistance;
    mode = newMode;
}

s32 RouteFinder::func_8007C208(s32 kind)
{
    s32 result = -1;

    s32 i = 0;

    while (1)
    {
        if (i >= count)
        {
            break;
        }
        if (nodes[i].kind == kind)
        {
            result = i;
            break;
        }
        i++;
    }
    return result;
}

void RouteFinder::func_8007C254(s32 newFrom, s32 newTo, WalkPath* newPath)
{
    from = newFrom;
    to = newTo;
    path = newPath;
}

RouteFinder::~RouteFinder() { FreeNodes(this); }

RouteFinder::RouteFinder() { nodes = NULL; }
