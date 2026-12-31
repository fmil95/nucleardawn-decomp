#ifndef MAIN_RAY_H
#define MAIN_RAY_H

#pragma interface

#include "game.h"
#include "prim.h"

struct RayKind
{
    s16 length;
    u8 speed;
    s8 time;
    u8 r, g, b;
    u8 unk07;
};

extern RayKind D_800CEDFC[];

/* Bright triangle that flies away from a hit */
class Ray : public Task
{
public:
    s32 pri; /* -2: always check the area */
    s16 time;
    s8 bright;
    u8 r, g, b;
    s8 kind;
    s8 area;
    s8 visible; /* -1: it is not */
    Texture texture;
    Matrix matrix;
    SVec corners[3];
    TrianglePrim polys[2];
    DR_TPAGE modes[2];
    Vec3 speed;

    Ray(Task* parent, u32 id, s32 newPri, Matrix* m, s8 newKind, s32 newArea); /* func_800B3068 */
    virtual s32 Update(); /* func_800B2FCC */

    void Start(Matrix* m, s8 newKind, s32 newArea); /* func_800B2CBC */
    void DrawRay();                                   /* func_800B2930 */
};

#endif /* MAIN_RAY_H */
