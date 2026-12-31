#include "game.h"
#include "main/view_point.h"
#include "main/draw_screen.h"
#include "gte_ext.h"
#include "main/vector.h"
#include <inline_c.h>
#include "main/gte_turn.h"

#define SCRATCH ((Vec3*)PSX_SPAD(0x1F800000))

extern "C"
{
void func_8004D9D4(ViewPoint* view, Matrix* camera, s32);
void func_8004DF6C(ViewPoint* view, s32 x, s32 y, s32 z);
s32 func_8004E0FC(ViewPoint* view, s32 radius);
s32 func_8004E19C(ViewPoint* view, s32 radius);
}

inline void SetLens(u32 angle)
{
    angle >>= 1;
    s32 cos = Cos(angle);
    s32 width = D_800C7654->width;
    s32 sin = Sin(angle);
    gte_SetGeomScreen((u32)(cos * width) / (sin * 2));
}

void ViewPoint::func_8004D644(u32 zoom, u32 newDistance, s32 newNear, s32 newFar)
{
    SetLens(zoom);
    distance = newDistance;
    nearZ = newNear;
    farZ = newFar;

    zoom >>= 1;
    s32 x = (Sin(zoom) << 12) / Cos(zoom);
    s32 y = (x * newDistance >> 12) * 2 / 3;
    SVec origin;
    SVec corners[4];

#ifdef PLATFORM_PC
    x = x * WIDE_W(320) / 320;
#endif
    origin.Set(0, 0, 0);
    corners[1].vx = corners[0].vx = -x;
    corners[3].vx = corners[2].vx = x;
    corners[3].vy = corners[0].vy = -y;
    corners[2].vy = corners[1].vy = y;
    corners[3].vz = corners[2].vz = corners[1].vz = corners[0].vz = 0x1000;
    left = -(x * (u32)newFar >> 12);
    right = x * (u32)newFar >> 12;
    top = -(y * (u32)newFar >> 12);
    bottom = y * (u32)newFar >> 12;
    func_8006FE68(&sides[0], &origin, &corners[0], &corners[3]);
    func_8006FE68(&sides[1], &origin, &corners[1], &corners[0]);
    sides[2].SetAngles(-sides[0].vx, -sides[0].vy, sides[0].vz);
    sides[3].SetAngles(-sides[1].vx, -sides[1].vy, sides[1].vz);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/view_point", func_8004D644__9ViewPointUiUiii);
}

/* The coordinates must fit in 16 bits when they are relative to the middle */
#define LIMIT(min, max, middle)              \
    middle = (max + min) / 2;                \
    if (min > 0)                             \
    {                                        \
        min = 0;                             \
        if (max > 0xFFFF)                    \
        {                                    \
            max = 0xFFFF;                    \
            middle = 0x7FFF;                 \
        }                                    \
    }                                        \
    else if (max < 0)                        \
    {                                        \
        max = 0;                             \
        if (min < -0xFFFF)                   \
        {                                    \
            min = -0xFFFF;                   \
            middle = -0x7FFF;                \
        }                                    \
    }                                        \
    else                                     \
    {                                        \
        if (middle < -0x8000)                \
        {                                    \
            middle = -0x8000;                \
        }                                    \
        else if (middle > 0x7FFF)            \
        {                                    \
            middle = 0x7FFF;                 \
        }                                    \
        if (min - middle < -0x8000)          \
        {                                    \
            min = middle - 0x8000;           \
        }                                    \
        if (max - middle > 0x7FFF)           \
        {                                    \
            max = middle + 0x7FFF;           \
        }                                    \
    }

#define INCLUDE_POINT(value, min, max)       \
    if (value < min)                         \
    {                                        \
        min = value;                         \
    }                                        \
    else if (value > max)                    \
    {                                        \
        max = value;                         \
    }

void func_8004D9D4(ViewPoint* view, Matrix* camera, s32)
{
    Matrix m;
    s32 x;
    s32 y;
    s32 z;

    m.Copy(camera);
    gte_SetRotMatrix(&m);
    s32 minX = 0;
    s32 maxX = 0;
    s32 minY = 0;
    s32 maxY = 0;
    s32 minZ = 0;
    s32 maxZ = 0;
    SCRATCH[0].Set(view->left, view->top, view->farZ);
    SCRATCH[1].Set(view->right, view->top, view->farZ);
    SCRATCH[2].Set(view->left, view->bottom, view->farZ);
    SCRATCH[3].Set(view->right, view->bottom, view->farZ);
    Vec3* p = &SCRATCH[3];
    do
    {
        func_80030C58(p->x, p->y, p->z, &p->x);
        s32 ground = -m.t[1];
        s32 height = p->y;
        if (height > ground)
        {
            p->Set(p->x * ground / height, ground, p->z * ground / height);
        }
        INCLUDE_POINT(p->x, minX, maxX);
        INCLUDE_POINT(p->y, minY, maxY);
        INCLUDE_POINT(p->z, minZ, maxZ);
        p--;
    } while (p >= SCRATCH);
    LIMIT(minX, maxX, x);
    LIMIT(minY, maxY, y);
    LIMIT(minZ, maxZ, z);
    s32 atX = m.t[0];
    s32 atY = m.t[1];
    s32 atZ = m.t[2];
    view->min.Set(atX + minX, atY + minY, atZ + minZ);
    view->max.Set(atX + maxX, atY + maxY, atZ + maxZ);
    view->middle.Set(atX + x, atY + y, atZ + z);
    view->pos.Set(atX, atY, atZ);
    func_80030E78();
    s32 zero = 0;
    gte_ldtr(zero, zero, zero);
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_SetGteTrans();
    gte_ReadRotMatrix(view);
#ifdef PLATFORM_PC
    nd_turn_view(view);
    psx_tween_view(view, (const long*)&view->pos);
#endif
}

#define SPLIT(value, high, low)              \
    if (value < 0)                           \
    {                                        \
        low = -value;                        \
        high = -(low >> 15);                 \
        low = -(low & 0x7FFF);               \
    }                                        \
    else                                     \
    {                                        \
        high = value >> 15;                  \
        low = value & 0x7FFF;                \
    }

/* Moves the GTE to a place of the world */
void func_8004DF6C(ViewPoint* view, s32 x, s32 y, s32 z)
{
    x -= view->middle.x;
    y -= view->middle.y;
    z -= view->middle.z;
#ifdef PLATFORM_PC
    s32 fromX = x, fromY = y, fromZ = z;
#endif
    if (x < -0x8000 || x > 0x7FFF || y < -0x8000 || y > 0x7FFF || z < -0x8000 || z > 0x7FFF)
    {
        s32 highX, highY, highZ;
        s32 lowX, lowY, lowZ;
        s32 n;

        SPLIT(x, highX, lowX);
        SPLIT(y, highY, lowY);
        SPLIT(z, highZ, lowZ);
        gte_ldIR(highX, highY, highZ);
        gte_rtir_sf0();
        gte_getMAC(highX, highY, highZ);
        gte_ldIR(lowX, lowY, lowZ);
        gte_rtir();
        x = highX << 3;
        y = highY << 3;
        z = highZ << 3;
        gte_getMAC1(n);
        x += n;
        gte_getMAC2(n);
        y += n;
        gte_getMAC3(n);
        z += n;
        gte_getTR(lowX, lowY, n);
#ifdef PLATFORM_PC
        psx_exact_movetr(x + lowX, y + lowY, z + n);
        nd_exact_place(fromX, fromY, fromZ);
#else
        gte_ldtr(x + lowX, y + lowY, z + n);
#endif
    }
    else
    {
        gte_ldIR(x, y, z);
        gte_rtirtr();
        gte_SetGteTrans();
    }
}

/* Sides of the view that a ball crosses */
s32 func_8004E0FC(ViewPoint* view, s32 radius)
{
    s32 z, y, x;
    s32 sides;
    SVec* side;

    gte_getTRZ0(z);
    if (z + radius < view->nearZ)
    {
        sides = 1;
    }
    else
    {
        sides = (z - radius > view->farZ) << 1;
    }
    gte_getTRXY(x, y);
    side = &view->sides[3];
    radius <<= 12;
    do
    {
        sides <<= 1;
        if (side->vx * x + side->vy * y + side->vz * z > radius)
        {
            sides |= 1;
        }
        side--;
    } while (side >= view->sides);
    return sides;
}

/* A ball is on the screen */
s32 func_8004E19C(ViewPoint* view, s32 radius)
{
    s32 z, y, x;
    SVec* side;

    gte_getTRZ0(z);
    if (z + radius > view->nearZ && z - radius < view->farZ)
    {
        gte_getTRXY(x, y);
        radius <<= 12;
        side = &view->sides[3];
        while (side->vx * x + side->vy * y + side->vz * z < radius)
        {
            if (side <= view->sides)
            {
                return 1;
            }
            side--;
        }
    }
    return 0;
}

ViewPoint::ViewPoint() {}
