#ifndef GL_02_ROUTE_MAP_H
#define GL_02_ROUTE_MAP_H

#include "load_task.h"

/* Map with the route of the player */
class RouteMap : public Task {
public:
    enum { MAX_POINTS = 20, BORDERS = 4 };
    enum { eLoad, eShow, eFadeOut, eClose };

    s16 step;
    s32 frames;
    s32 total;
    s32* count;
    s32 file;
    s32 texture;
    PackedImage* image;
    s32 pointCount;
    QuadPoly pictures[2][2];
    FlatPoly points[MAX_POINTS][2];
    LinePrim lines[MAX_POINTS][2];
    GradPoly borders[BORDERS][2];
    DR_TPAGE modes[2];

    RouteMap(Task* parent, s32 id, s32 no, s32* count);
    virtual s32 Update();
    virtual ~RouteMap();

    void MakePrims();
    void Show();
};

struct MapPicture {
    s32 file;
    s32 texture;
};

/* Place on the map */
struct MapPoint {
    s16 x : 14;
    s16 y : 14;
    s8 size : 4;
};

inline OrderTable* GetScreenTable() { return &D_800C8004->table; }

inline void AddMode(u32* ot, DR_TPAGE* mode) { addPrim(ot, mode); }

/* Darkens or lightens the screen */
inline void FadeScreen(s32 from, s32 to, s32 time, s32 mode) {
    World* world = D_800C8004;
    func_8004EBD0(&world->fade, from, to, time, 0, func_80037130(world), mode, 2);
}

#endif /* GL_02_ROUTE_MAP_H */
