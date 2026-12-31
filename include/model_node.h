#ifndef MODEL_NODE_H
#define MODEL_NODE_H

/* Included by game.h: it needs its first classes */
#include "game.h"

/* What hangs from a model */
class NodeBase : public RefObj
{
public:
    Ref<Model> model;
    s32 flags; /* 1: visible */

    NodeBase() { flags = 1; }
};

/* Color or direction */
struct ShortVec
{
    s16 x, y, z;

    ShortVec()
    {
        x = 0;
        y = 0;
        z = 0;
    }
    void Set(s32 nx, s32 ny, s32 nz)
    {
        x = nx;
        y = ny;
        z = nz;
    }
};

/* Colors of three lights */
struct ColorMatrix
{
    ShortVec red, green, blue;

    void Set(s32 i, s32 r, s32 g, s32 b)
    {
        s16* p = &red.x + i;

        p[0] = r;
        p[3] = g;
        p[6] = b;
    }
    void Set(s32 i, const SVECTOR* v) { Set(i, v->vx, v->vy, v->vz); }
};

/* Light on a model */
struct LightEntry
{
    u32 brightness;
    SVec color;
    SVec direction;
};

class Light : public NodeBase
{
public:
    Link link;
    ShortVec color;

    Light() : link(this) {}
    virtual LightEntry* Shine(LightEntry* entry, const MATRIX* m) = 0; /* returns the next entry */
};

/* Lights that a model gets */
class ModelNode : public NodeBase
{
public:
    Link link;
    LightMatrix directions;
    ColorMatrix colors;
    Vec3 ambient;

    ModelNode();
};

#endif /* MODEL_NODE_H */
