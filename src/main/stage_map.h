#ifndef MAIN_STAGE_MAP_H
#define MAIN_STAGE_MAP_H

#pragma interface

#include "game.h"
#include "viewport.h"
#include "prim_list.h"
#include "text_line.h"

/* An area on the map */
struct MapRoom {
    s8 area; /* -1: end of the list */
    s16 scale;
    u32 map : 3;
    u32 floor : 4;
    u32 part : 1; /* half of the building */
    s8 x;
    s8 y;
    s8 textX;
    s8 textY;
    const s16** shapes; /* walls, polygons of the rooms, places of the rooms */
    const char** name;
};

struct MapInfo {
    const MapRoom* rooms;
    s8 floors;
    s32 unk8;
};

/* Arrow at the side of the map */
struct MapArrow {
    PrimXY xy[4];
    s16 u;
    s16 v;
};

/* Map of the stage, a page of the menu */
class StageMap : public Task {
public:
    enum { eUp = 1, eDown = 2, eLeft = 4, eRight = 8 }; /* arrows */
    enum { eShow, eChange };                            /* states */

    s32 frame;
    s32 isInside;
    s32 area;
    s32 stage;
    s32 unk2C;
    s32 map;
    s32 floor;
    s32 ownFloor; /* place of the player */
    s32 ownPart;
    s32 ownMap;
    s32 mapDown; /* maps that the buttons open, -1: none */
    s32 mapUp;
    s32 depth; /* number of the underground area */
    s32 x;
    s32 y;
    s32 z;
    s32 angle;
    s32 offset;
    TextLine** texts;
    Viewport viewport;
    PrimList ot;
    u8 unk170[0x14];
    s32 arrows;
    s32 state;
    s32 time;
    s32 result;

    StageMap(Task* parent); /* func_80091000 */
    virtual s32 Update();   /* func_80091748 */
    virtual ~StageMap();    /* func_80093208 */

    void func_80091EB0(const s16* shape, s32 kind, u32 visible, OrderTable* ot, s32 isBright);
    void func_80092424(s32 frame, OrderTable* ot);                         /* the player */
    void func_80092B5C(s32 arrows, s32 isBright, s32 frame, OrderTable* ot); /* the arrows */
    void func_80093138(OrderTable* ot, s32 isBright);                      /* the room */
    void DrawName(s32 no);
};

extern const MapInfo D_80018AE0[];
extern const s8 D_80018B34[]; /* floors of the underground areas */
extern const s8 D_80018B48[];
extern const SVec2 D_80018B5C; /* place of the map on the screen */
extern const SVec2 D_80018B60; /* size */
extern MapArrow D_800CE10C[];
extern u32* D_800CE15C;
extern u32* D_800CE160; /* rooms of the area that the player has seen */
extern const MapRoom* D_800CE164;

extern "C" {
void func_80091D9C(s32 map, s32 floor, s32 part); /* choose the area */
void func_80092E94();                             /* the player sees the room */
void func_800931FC();                             /* no area */
}

#endif /* MAIN_STAGE_MAP_H */
