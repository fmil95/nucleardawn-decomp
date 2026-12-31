#ifndef MAIN_PATH_WALKER_H
#define MAIN_PATH_WALKER_H

#include "game.h"

/* Angle that wraps: only 12 bits count */
struct Angle
{
    s32 value;

    Angle() {}
    Angle(s32 n) { value = n; }
    s32 Get() const { return value << 20 >> 20; }
};

inline Angle operator+(const Angle& a, const Angle& b) { return Angle(a.value + b.value); }
inline Angle operator-(const Angle& a, const Angle& b) { return Angle(a.value - b.value); }

/* Middles of the parts of an area */
struct PointList
{
    s32 count;
    ShortPos** points;
};

struct AreaPoints
{
    s32 count;
    struct RouteNode* nodes;
    PointList* list;

    ShortPos* func_8007BA18(s32 no);
    ShortPos* Get(s32 no);
};

struct WalkPath
{
    s32 count;
    s16* points; /* numbers of the points */
    AreaPoints* area;

    WalkPath()
    {
        count = 0;
        points = NULL;
    }
    ShortPos* GetPoint(s32 n) { return area->Get(points[n]); }
    ~WalkPath()
    {
        if (points != NULL)
        {
            free3(points);
        }
        points = NULL;
    }
    void Free()
    {
        if (points != NULL)
        {
            free3(points);
        }
        points = NULL;
    }
};

inline ShortPos* AreaPoints::Get(s32 no) { return list->points[no]; }

struct WalkHit : public LineHit
{
    s16 unk2C; /* angle */
    ColliderBase* unk30; /* door or area */
    Vec3 pos; /* end of the movement */
    Vec3 wall;
    s32 unk4C;

    WalkHit()
    {
        Clear();
        unk30 = NULL;
    }
    ColliderBase* GetCollider() { return unk24; }
    s32 GetAngle() { return unk2C; }
    s32 GetArea() { return unk30 != NULL ? unk30->unk1A : 0; }
};

/* Follows a path and turns at the walls */
class PathWalker
{
public:
    enum { MAX_TRIES = 3 };

    s32 no; /* of the point */
    s32 turnSpeed;
    s32 distance; /* to the point */
    s32 tryNo;    /* that worked */
    s32 hits;     /* one after the other */
    s32 wall;     /* the last one */
    s8 isReached;
    Vec3 pos[MAX_TRIES];
    s32 angles[MAX_TRIES];

    PathWalker()
    {
        no = 0;
        turnSpeed = 0x200;
        tryNo = 0;
        hits = 0;
        wall = 0;
    }
    void* operator new(size_t size) { return malloc3(size); }
    Vec3* GetPos() { return &pos[tryNo]; }

    /* result: kind of the obstacle */
    s32 func_8007B158(ColliderBase* body, s16 angle, s32 range, WalkHit* hit, s32 last, s32 mask);
    s32 func_8007B7BC(ColliderBase* body, WalkPath* path); /* angle to the next point */
    s32 func_8007B914(ColliderBase* body, WalkPath* path, s32 range, WalkHit* hit);
};

#endif /* MAIN_PATH_WALKER_H */
