#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#pragma interface

#include "draw_node.h"
#include "menu_work.h"
#include "prim.h"
#include "text_line.h"

/* Place of the world map */
struct MapPoint {
    s16 x : 14;
    s16 y : 14;
    s8 size : 4;
};

/* Picture and name of a place */
struct MapPlace {
    s16 image; /* files */
    s16 pack;
    u32 texture;
    const char* name;
};

/* World map of the menu: the places that were visited, joined with lines */
class MapView : public DrawNode {
public:
    enum { POINTS = 20, PARTS = 6, GRID = 40 };

    ModePrim modes[2];
    GradPoly shades[2];
    GradPoly backs[2];
    QuadPoly parts[PARTS][2];
    FlatPoly blacks[2];
    LinePrim grid[GRID][2];
    FlatPoly squares[POINTS][2];
    LinePrim links[POINTS][2];
    QuadPoly photo[2];
    QuadPoly labels[PARTS][2];
    LinePrim cross[2][2];
    FrameLine frame[2]; /* cursor */
    LinePrim frameEnd[2];
    s16 light;
    s16 x; /* cursor */
    s16 y;
    s16 unk10CE;
    s16 red;
    s16 green;
    s16 blue;
    s16 isRising;
    s16 time;
    s16 unk10DA;
    s8 isChanging;
    s8 page;
    s8 shown; /* points */
    s8 count;
    s32 unk10E0;
    s32 mode; /* 0: first page of the menu */
    s32 firstPage;
    TextLine* text;

    MapView(u32 priority, s32 mode); /* func_800AF9A8 */
    void func_800B0114();            /* load the pictures */
    void func_800B043C();            /* picture of the place */
    virtual ~MapView();              /* func_800B2868 */
    virtual u32* GetOrderTable();    /* func_800B079C */
    void func_800B08B0();
    void func_800B0A0C();
    void func_800B14F8();
    void func_800B187C(s32);
    void func_800B19D4();
    void func_800B1D24();
    s32 func_800B27E8(s32 direction);
};

/* Darkens the menu when it opens and closes */
class MapFade : public Task {
public:
    ModePrim modes[2];
    FlatPoly polys[2];
    s32 level;

    MapFade(Task* parent); /* func_800B1254 */
    virtual s32 Update();  /* func_800B139C */
};

extern const MapPlace D_800D8A0C[31];
extern s8* D_800D8B80; /* places that were visited */
extern s8 D_800D8B84;  /* how many */
extern s16 D_800CEDE0;
extern u32 D_800CEDE4[]; /* pictures of the parts */

#endif /* MAP_VIEW_H */
