#ifndef MAIN_RAILS_H
#define MAIN_RAILS_H

#include "game.h"
#include "train_car.h"
#include "main/ground.h"
#include "resource_list.h"
#include "main/z_table.h"

#pragma interface

/* Rotation in the files */
struct RailTurn
{
    s16 m[10];
};

/* Point of the rails */
struct RailNode
{
    RailTurn turn;
    Vec3 pos;
    u32 length; /* until the next one */
};

/* Part of the rails, to find quickly what is visible */
struct RailBox
{
    enum { eDownX = 1, eDownZ = 2 };

    s32 flags; /* the coordinates go down */
    s32 minX;
    s32 minZ;
    s32 maxX;
    s32 maxZ;
    u16 first;
    u16 last;
};

/* What is drawn along the rails */
struct RailUV
{
    s16 u, v, w, h;
};

struct RailShape
{
    s32 count;
    const s32* points; /* x, y */
    const RailUV* uvs;
    const u16* tpages;
    const u16* cluts;
};

/* Result of the GTE */
struct RailVertex
{
    s32 xy;
    u32 z;
};

/* Rails that are repeated for ever */
struct RailTrack
{
    Vec3 start;
    Vec3 step; /* from a lap to the next one */
    s32 minX;
    s32 minZ;
    s32 maxX;
    s32 maxZ;
    u16 nodeCount;
    u16 boxCount;
    RailNode* nodes;
    RailBox* boxes;

    void func_80037820(ZTable* table, ViewPoint* view, RailShape* shape);                                        /* draw */
    s32 func_80037DB4(ZTable* table, ViewPoint* view, RailNode* node, RailNode* end, s32 lap, RailShape* shape); /* draw a part */
    RailNode* GetLast() { return nodes + nodeCount - 1; }
};

typedef ResourceList<RailTrack> RailFile;

/* The files in memory */
class RailTable : public RailFile
{
public:
    RailTable();
    void* operator new(size_t size) { return malloc3(size); }
    RailFile* func_800371B4(RailFile* file); /* add */
};

/* Position of a train */
class RailRide
{
public:
    ResourceRef<RailTrack> track;
    RailFile* file;
    RailNode* node;
    u32 distance; /* from the node */
    u16 lap;
    u16 startY;

    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    RailRide();
    ~RailRide();
    void func_800372C8(s32 speed, Car* cars, s32 count); /* move the train */
    void func_80038614(u32 newDistance);                 /* go to a place */
    void func_80038690(RailTable* table);                /* free */
    RailFile* func_800386CC(RailTable* table, u32 id, Ground* ground);
};

extern RailTable* D_800C8008;
extern s32 D_800C800C; /* added to the priority */

#endif /* MAIN_RAILS_H */
