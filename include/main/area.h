#ifndef MAIN_AREA_H
#define MAIN_AREA_H

#include "game.h"
#include "main/area_data.h"
#include "main/route_finder.h"

/* Part of a stage that is loaded, with its walls and floors */
class Area : public AreaData
{
public:
    s32 no;
    RouteFinder* finder;
    AreaCollider* collider;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    EdgeCollider** floors;
    EdgeCollider** walls;

    void* operator new(size_t size) { return malloc3(size); }

    Area(s32 no, AreaFile* file); /* func_80087CD0 */
    ~Area();                      /* func_80087EE4 */
};

#endif /* MAIN_AREA_H */
