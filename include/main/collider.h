#ifndef MAIN_COLLIDER_H
#define MAIN_COLLIDER_H

/* Included by game.h */

#pragma interface

#include "main/tree.h"

class CollisionMap;
class HitShape;

struct HitModel
{
    Model* model;
};

/* What a point touches */
struct Touch
{
    s32 isHit;
    s16 no; /* in the list */
    s16 unk06;
    s32 depth; /* squared */
    class ColliderBase* collider;
};

/* Upright cylinder that others can touch; the ones of a kind are in a list */
class ColliderBase : public TreeNode
{
public:
    s32 flags; /* 1: enabled */
    s32 unk14;
    s8 kind;
    s8 unk19;
    s16 unk1A;
    s16 top;    /* radius */
    s16 bottom; /* height */
    Vec3 pos;
    s32 unk2C;
    HitInfo unk30;

    void SetOwner(s32 n) { unk1A = n; }
    void AddFlags(s32 n) { flags |= n; }
    void SetKind(s32 n) { kind = n; }
    void SetPart(s32 n) { unk19 = n; }
    void SetPlace(const Vec3* newPos)
    {
        pos.x = newPos->x;
        pos.y = newPos->y;
        pos.z = newPos->z;
    }
    s32 IsUsed() { return ((u32)flags >> 1) & 1; } /* the player examined it */
    void ClearUsed() { flags &= ~2; }
    void Enable() { flags |= 1; }
    void Disable() { flags &= ~1; }
    void DisableBody() { flags &= ~4; }
    s32 GetOwner() { return unk1A; }
    s32 GetTop() { return top; }
    s32 GetBottom() { return bottom; }

    void* operator new(size_t size) { return malloc3(size); }

    ColliderBase();                  /* func_80077960 */
    virtual ~ColliderBase();         /* func_80077928 */
    virtual s32 GetType();           /* func_80077B90 */
    virtual void SetPos(SVec* pos);
    virtual void SetPos(Vec3* pos);
    virtual void SetMatrix(Matrix* m);
    virtual Vec3& GetPos();
    virtual void SetRadius(s32 radius);
    virtual s16 GetRadius();
    virtual void SetHeight(s32 height);
    virtual s16 GetHeight();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();
    virtual s32 IsInside(Vec3* point, Touch* touch);                 /* 1: the point is inside */
    virtual s32 GetSquaredDepth(Vec3* point, s16 radius);                   /* squared depth, -1: outside */
    virtual s32 GetDepth(Vec3* point, s32 angle, s16 radius, s16 height); /* depth, -1: outside */
    virtual s32 func_80070698(Vec3* point, s16 angle, s16 radius);
    virtual s32 Push(Vec3* from, s16 angle, s16 unused, s16 distance); /* func_80077B88 */
};

/* Walls and floors of an area */
class AreaCollider : public ColliderBase
{
public:
    HitModel* model;
    CollisionMap* map;

    AreaCollider(HitModel* newModel); /* func_80076E70 */
    virtual ~AreaCollider();          /* func_80076E00 */
    virtual s32 GetType();
    void SetModelMatrix(Matrix* m) { model->model->local.Copy(m); }
    void func_80076D98(HitShape* shape); /* set the walls */
};

class BoxCollider : public ColliderBase
{
public:
    s16 angle;
    s16 unk56;
    s16 unk58;

    void SetBox(s32 area, s32 newTop, s32 newBottom)
    {
        top = newTop;
        bottom = newBottom;
        unk2C = 0;
        SetOwner(area);
    }
    void SetPos(const struct FlyVec* v); /* gl_27 */
    void SetTurn(s16 n) { angle = n; }
    void Place(const Vec3* newPos, s16 newAngle)
    {
        angle = newAngle;
        pos.x = newPos->x;
        pos.y = newPos->y;
        pos.z = newPos->z;
    }
    BoxCollider();
    virtual ~BoxCollider();
    virtual s32 GetType();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();
};

class Collider : public ColliderBase
{
public:
    s16 angle;

    Collider();
    virtual ~Collider();
    virtual s32 GetType();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();
    virtual s32 GetDepth(Vec3* point, s32 angle, s16 radius, s16 height); /* func_80070AA4 */
};

/* Collider with a top that can be stood on */
class Platform : public ColliderBase
{
public:
    s16 angle;

    Platform();
    virtual ~Platform();
    virtual s32 GetType();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();

    void* operator new(size_t size) { return malloc3(size); }
};

/* Collider with four sides */
class BoxShape : public ColliderBase
{
public:
    s16 angle;
    s16 halfWidth;
    s16 halfDepth;

    BoxShape();          /* func_800774BC */
    virtual ~BoxShape(); /* func_80077484 */
    virtual s32 GetType();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();
    virtual s32 Push(Vec3* from, s16 angle, s16 unused, s16 distance); /* func_80077B1C */
    virtual s32 func_80077B14();
    void func_800773DC(s16 width, s16 depth, s16 height); /* set the size */

    void* operator new(size_t size) { return malloc3(size); }
};

/* Kind 5 */
class SpotCollider : public ColliderBase
{
public:
    s16 unk54;
    s16 unk56; /* -1: none */
    s16 unk58;

    SpotCollider();          /* func_80077348 */
    virtual ~SpotCollider(); /* func_80077310 */
    virtual s32 GetType();
};

/* Thing with a direction */
class TurnedCollider : public ColliderBase
{
public:
    s16 angle;
    s32 unk58;

    TurnedCollider() { angle = 0; }
    TurnedCollider(SVec* newPos, s16 radius, s16 newAngle, s16 area);
    virtual ~TurnedCollider(); /* func_800772D8 */
    virtual s32 GetType();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();
};

class PlacedCollider : public TurnedCollider
{
public:
    s16 unk5C;
    s32 unk60;

    PlacedCollider(SVec* newPos, s16 radius, s16 newAngle, s32 area, s16 newUnk5C, s32 newUnk60); /* func_800771D0 */
    virtual ~PlacedCollider(); /* func_80077198 */
};

/* Types 8 to 10 only differ in their number */
class TurnedCollider8 : public ColliderBase
{
public:
    s16 angle;
    s32 unk58;

    TurnedCollider8() { angle = 0; }
    virtual ~TurnedCollider8(); /* func_80077160 */
    virtual s32 GetType();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();
};

class TurnedCollider9 : public ColliderBase
{
public:
    s16 angle;
    s32 unk58;

    TurnedCollider9() { angle = 0; }
    virtual ~TurnedCollider9(); /* func_80077128 */
    virtual s32 GetType();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();
};

class TurnedCollider10 : public ColliderBase
{
public:
    s16 angle;
    s32 unk58[4];

    TurnedCollider10() { angle = 0; }
    virtual ~TurnedCollider10(); /* func_800770F0 */
    virtual s32 GetType();
    virtual void SetAngle(s16 angle);
    virtual s16 GetAngle();
};

/* Side of a face of an area */
struct EdgeList;

class EdgeCollider : public ColliderBase
{
public:
    EdgeList* edges;
    s8 unk58;
    s8 unk59; /* picture of the camera */
    s8 unk5A;
    s8 unk5B;
    s8 unk5C;
    s8 unk5D;
    s8 unk5E;
    s8 unk5F; /* file of the camera */

    EdgeCollider()
    {
        edges = NULL;
        unk59 = -1;
        unk58 = -1;
    }
    EdgeCollider(EdgeList* newEdges, s32 newUnk58, s32 area); /* func_8007703C */
    virtual ~EdgeCollider();                               /* func_80077004 */
    virtual s32 GetType();
    virtual s32 IsInside(Vec3* point, Touch* touch); /* func_80070F00 */
};

class EdgeCollider2 : public EdgeCollider
{
public:
    EdgeCollider2() { edges = NULL; }
    EdgeCollider2(EdgeList* newEdges, s32 newUnk58, s32 area); /* func_80076F40 */
    virtual ~EdgeCollider2();                               /* func_80076F08 */
    virtual s32 GetType();
};

static inline s32 IsNone(TreeNode* node) { return node == NULL; }

/* The colliders of a kind */
class ColliderList : public TreeNode
{
public:
    TreeNode* GetFirst() { return child; }
    void Add(ColliderBase* collider)
    {
        TreeNode* first = GetFirst();

        if (IsNone(first))
        {
            func_80043ECC(collider);
        }
        else
        {
            ((TreeNode*)first->next)->func_800440D4(collider);
        }
    }
};

#endif /* MAIN_COLLIDER_H */
