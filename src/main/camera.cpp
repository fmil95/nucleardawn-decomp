#pragma implementation "camera.h"
#include "game.h"
#include "main/camera.h"
#include "main/matrix_stack.h"
#include "main/panorama.h"
#include "poly.h"
#include "prim.h"
#include "main/event_screen.h"
#include "scratch_stack.h"
#include <libgte.h>
#ifdef PLATFORM_PC
#include <math.h>
#endif

struct ShakeKind
{
    s16 speed;
    s16 mask; /* of the frames without a new target */
    s16 x, y, z;
};

struct Kick
{
    s16 x, y, z;
};


extern "C" s32 func_80093490(s16 from, s16 to); /* difference of two angles */

ShakeKind D_800CC5C8[3] = { { 512, 1, 64, 32, 16 }, { 512, 1, 128, 128, 64 }, { 1024, 1, 256, 128, 32 } };
s16 D_800CC5E6 = 512; /* speed of the kick */
Kick D_800CC5E8[2] = { { 32, 0, 0 }, { 0, -48, 0 } }; /* size of the kick: angles, position */
s32 D_800CC5F4 = 0;
s32 D_800CC5F8 = 0;
PlayCamera* D_800CC5FC = NULL;
s16 D_800CC600 = 0;
SVECTOR D_800CC604 = { 0, 0, 0, 0 }; /* added to the angles */

inline void PrintDebug(s32, s32, const char*, ...)
{
}

inline s32 PackXY(s32 x, s32 y) { return (x & 0xFFFF) | y << 16; }

PlayCamera::PlayCamera(Task* parent, s32 id, s32 endId) : Task(parent, id, 2)
{
    mode = eNone;
    isFixed = 0;
    frame = 0;
    turnTime = 0;
    pos.x = pos.y = pos.z = 0;
    rot.vx = rot.vy = rot.vz = 0;
    roll = 0;
    panoramaRot.vx = panoramaRot.vy = panoramaRot.vz = 0;
    unk50.x = unk50.y = unk50.z = 0;
    turnTarget.x = turnTarget.y = turnTarget.z = 0;
    unk74.Identity();
    target.x = target.y = target.z = 0;
    D_800CC604.vx = D_800CC604.vy = D_800CC604.vz = 0;
    zoom = 0x400;
    yMin = -0x800;
    yMax = 0x800;
    xMin = -0x400;
    xMax = 0x400;
    unk4C = 0x400;
    D_800C8004->view.func_8004D644(zoom, 0x1000, 0x40, 0x8000);
    panorama = new Panorama((OrderTable*)&D_800C8004->objects, NULL, 0);
    part = 0;
    lastPart = 0;
    darkParts = 0;
    lastDarkParts = 0;
    for (s32 i = 0; i < 32; i++)
    {
        unk108[i] = 0;
    }
    lightTime = -1;
    func_8007B010();
    end = new CameraEnd(this, parent, endId);
    func_8007AF14();
    *(s32*)&light[0].xy0 = PackXY(WIDE_X(-160), -120);
    *(s32*)&light[0].xy1 = PackXY(WIDE_X(160), -120);
    *(s32*)&light[0].xy2 = PackXY(WIDE_X(-160), 120);
    *(s32*)&light[0].xy3 = PackXY(WIDE_X(160), 120);
    light[0].SetRGB(32, 32, 32);
    light[0].SetSemiTrans();
    light[1] = light[0];
    *(s32*)&dark[0].xy0 = PackXY(WIDE_X(-160), -120);
    *(s32*)&dark[0].xy1 = PackXY(WIDE_X(160), -120);
    *(s32*)&dark[0].xy2 = PackXY(WIDE_X(-160), 120);
    *(s32*)&dark[0].xy3 = PackXY(WIDE_X(160), 120);
    dark[0].SetRGB(0, 0, 0);
    dark[0].SetSemiTrans();
    dark[1] = dark[0];
    setDrawTPage(&lightMode[0], 0, 1, 0x48);
    lightMode[1] = lightMode[0];
    setDrawTPage(&darkMode[0], 0, 1, 8);
    darkMode[1] = darkMode[0];
    unkF4 = 1;
    D_800CC600 = -0x2C0;
}

inline PlayCamera::~PlayCamera()
{
    if (end != NULL)
    {
        end->isDone = 1;
    }
    delete panorama;
}

inline void PlayCamera::func_8007B010()
{
    D_800C7660->func_80030F54();
    if (!isFixed)
    {
        func_80045694(&view, rot.vx, rot.vy, rot.vz);
#ifdef PLATFORM_PC
        nd_view_angles = &rot.vx;
#endif
        view.SetTrans(&pos);
    }
    else
    {
        s32 x = view.t[0];
        s32 y = view.t[1];
        s32 z = view.t[2];

        pos.x = x;
        pos.y = y;
        pos.z = z;
    }
    func_8004D9D4(&D_800C8004->view, &view, 0);
    D_800C7660->func_80030EFC();
}

s32 PlayCamera::Update()
{
    D_800CA2E4->func_8005CE44();
    switch (mode)
    {
    case eNone:
        break;
    case eTarget:
        func_8007AD9C();
        break;
    case eTurn:
        func_8007A180();
        break;
    case ePanorama:
        func_8007A408();
        break;
    case eFree:
        break;
    }
    func_80079A48();
    end->rot.Copy(&rot);
    func_8007B010();
    frame++;
    return 0;
}

inline void PlayCamera::func_8007AF8C(s32 newMode)
{
    switch (newMode)
    {
    case eNone:
    case eFree:
        break;
    case eTarget:
        func_8007AE84();
        break;
    case eTurn:
        func_8007AD94();
        break;
    case ePanorama:
        func_8007AD8C();
        break;
    }
    mode = newMode;
}

inline void PlayCamera::func_8007AF44(s16 newZoom)
{
    zoom = newZoom;
    D_800C8004->view.SetZoom(zoom);
}

inline void PlayCamera::func_8007AF14()
{
    func_8007AE98(0);
    unkF4 = 0;
    kick = 0;
}

inline void PlayCamera::func_8007AED4(s32 kind, s32 time, s16 level, s16 step)
{
    if (shakeTime >= 0)
    {
        isShaking = 1;
        shakeKind = kind;
        shakeLevel = level;
        shakeStep = step;
        if (kind != -1)
        {
            shakeTime = time;
        }
        else
        {
            shakeTime = 0;
        }
        kick = 0;
    }
}

inline void PlayCamera::func_8007AE98(s32 isSlow)
{
    if (!isSlow)
    {
        isShaking = 0;
        shakeTime = 0;
        shakeKind = -1;
        shakeLevel = 0;
        shake.vx = 0;
        shake.vy = 0;
        shake.vz = 0;
        shakeTarget.vx = 0;
        shakeTarget.vy = 0;
        shakeTarget.vz = 0;
    }
    else
    {
        shakeTime = 0;
    }
}

inline s32 PlayCamera::func_8007AE8C() { return shakeTime != 0; }

void PlayCamera::func_80079A48()
{
    if (isShaking)
    {
        if (shakeTime > 0)
        {
            shakeTime--;
        }
        s16 speed = D_800CC5C8[shakeKind].speed;

        if (!(frame & D_800CC5C8[shakeKind].mask))
        {
            s16 x = D_800CC5C8[shakeKind].x;
            s16 y = D_800CC5C8[shakeKind].y;
            s16 z = D_800CC5C8[shakeKind].z;

            shakeTarget.vx = (rand() & (x - 1)) - x / 2;
            shakeTarget.vy = (rand() & (y - 1)) - y / 2;
            shakeTarget.vz = (rand() & (z - 1)) - z / 2;
        }
        shake.vx += (shakeTarget.vx - shake.vx) * speed >> 12;
        shake.vy += (shakeTarget.vy - shake.vy) * speed >> 12;
        shake.vz += (shakeTarget.vz - shake.vz) * speed >> 12;
        if (shakeTime == 0)
        {
            shakeLevel -= shakeStep;
            if (shakeLevel <= 0)
            {
                func_8007AE98(0);
            }
        }
        else if (shakeLevel < 0x1000)
        {
            shakeLevel += shakeStep;
            if (shakeLevel > 0x1000)
            {
                shakeLevel = 0x1000;
            }
        }
        rot.vx += shake.vx * shakeLevel >> 12;
        rot.vy += shake.vy * shakeLevel >> 12;
        rot.vz += shake.vz * shakeLevel >> 12;
    }
    else if (kick > 0)
    {
        s32 n;

        if (mode == ePanorama)
        {
            n = 0;
            rot.vx += Sin(kick) * D_800CC5E8[n].x >> 12;
            rot.vy += Sin(kick) * D_800CC5E8[n].y >> 12;
            rot.vz += Sin(kick) * D_800CC5E8[n].z >> 12;
        }
        else
        {
            n = 1;
            pos.x += Sin(kick) * D_800CC5E8[n].x >> 12;
            pos.y += Sin(kick) * D_800CC5E8[n].y >> 12;
            pos.z += Sin(kick) * D_800CC5E8[n].z >> 12;
        }
        kick -= D_800CC5E6;
        if (kick < 0)
        {
            kick = 0;
        }
    }
}

#ifdef PLATFORM_PC
/* Turns it along d. What the angles are short of is kept: far away it is a lot, and the pictures around it
 * and what is in them would go in jumps. */
static void LookAlong(SVec* rot, const Vec3* d, s32 distance)
{
    double rest;

    rot->vy = nd_ratan2(d->x, d->z, &nd_turn_rest[1]);
    rot->vx = -ratan2(d->y, distance);
    nd_ratan2(d->y, distance, &rest);
    nd_turn_rest[0] = -rest;
    if (d->x != 0 || d->z != 0)
    {
        /* the distance is a whole number too */
        double level = sqrt((double)d->x * d->x + (double)d->z * d->z);

        rest = -atan2((double)d->y, level) * (2048 / 3.14159265358979323846) - rot->vx;
        if (rest > -2 && rest < 2)
        {
            nd_turn_rest[0] = rest;
        }
    }
    nd_turn_rest[2] = 0;
}

/* The angle was put at an end of what there is to see: nothing further than it. */
static void KeepRest(s32 axis, s32 isThere, s32 side)
{
    if (!isThere || nd_turn_rest[axis] * side < 0)
    {
        nd_turn_rest[axis] = 0;
    }
}

/* It went a quarter of `way`, rounded down. */
static void EaseRest(s32 axis, double old, s32 way)
{
    double rest = old + (way + nd_turn_rest[axis] - old) / 4 - (way >> 2);

    nd_turn_rest[axis] = rest > 8 || rest < -8 ? 0 : rest;
}
#endif

inline void PlayCamera::func_8007AE84()
{
}

inline void PlayCamera::func_8007AD9C()
{
    Vec3 d;

    D_800C7660->func_80030F54();
    if (!isFixed)
    {
        d.Sub(&target, &pos);

        s32 distance = SquareRoot0(d.x * d.x + d.z * d.z);

#ifdef PLATFORM_PC
        LookAlong(&rot, &d, distance);
#else
        rot.vy = ratan2(d.x, d.z);
        rot.vx = -ratan2(d.y, distance);
#endif
        rot.vz = roll & 0xFFF;
    }
    D_800C7660->func_80030EFC();
}

inline void PlayCamera::func_8007AD94()
{
}

void PlayCamera::func_8007A180()
{
    Vec3 d;

    D_800C7660->func_80030F54();
    if (!isFixed)
    {
        s32 n = turnTime;

        if (n == 0)
        {
            d.Sub(&target, &pos);
        }
        else
        {
            turnTime = n - 1;
            if (turnTime == 0)
            {
                d.Sub(&target, &pos);
                func_8007AF44(oldZoom);
            }
            else
            {
                d.Sub(&turnTarget, &pos);
            }
        }

        s32 distance = SquareRoot0(d.x * d.x + d.z * d.z);

#ifdef PLATFORM_PC
        LookAlong(&rot, &d, distance);
#else
        rot.vy = ratan2(d.x, d.z);
        rot.vx = -ratan2(d.y, distance);
#endif
        rot.vz = roll & 0xFFF;
    }
    D_800C7660->func_80030EFC();
}

inline void PlayCamera::func_8007AD8C()
{
}

void PlayCamera::func_8007A30C(void* picture, void* data, s32 newPart)
{
    panorama->func_80089C5C(picture, data);
    SetScratchStack(SCRATCH_END);
    panorama->func_800885D8();
    ResetScratchStack();
    pos.Set(&panorama->pos);
    panoramaRot.Copy(&panorama->rot);
    yMin = panorama->data->yMin;
    yMax = panorama->data->yMax;
    xMax = panorama->data->xMax;
    xMin = panorama->data->xMin;
    part = newPart;
}

void PlayCamera::func_8007A408()
{
    Vec3 d;
    SVec old;

    if (!panorama->loaded)
    {
        return;
    }
    D_800C7660->func_80030F54();
    if (!panorama->data->isStill)
    {
        if (!isFixed)
        {
            old = rot;
            s32 n = turnTime;

            if (n == 0)
            {
                d.Sub(&target, &pos);
            }
            else
            {
                turnTime = n - 1;
                if (turnTime == 0)
                {
                    d.Sub(&target, &pos);
                    func_8007AF44(oldZoom);
                }
                else
                {
                    d.Sub(&turnTarget, &pos);
                }
            }

            s32 distance = SquareRoot0(d.x * d.x + d.z * d.z);

#ifdef PLATFORM_PC
            double oldRest[3] = { nd_turn_rest[0], nd_turn_rest[1], nd_turn_rest[2] };

            LookAlong(&rot, &d, distance);
#else
            rot.vy = ratan2(d.x, d.z);
            rot.vx = -ratan2(d.y, distance);
#endif
            rot.vz = roll;

            s16 xEdge = 0x1C0;
            s16 yEdge = YAW_EDGE(panorama->data->yMin, panorama->data->yMax);

            if (abs(panorama->data->yMin) + abs(panorama->data->yMax) >= 0x1000)
            {
                xEdge = 0;
            }

            s32 middle;
            s16 angle;
            s32 low;
            s32 high;
            s16 lowAngle;
            s16 highAngle;

            middle = panorama->rot.vx;
            angle = func_80093490(middle, rot.vx);
            low = panorama->data->xMin;
            lowAngle = low;
            if (angle <= low + xEdge)
            {
                rot.vx = xEdge + (middle + lowAngle);
#ifdef PLATFORM_PC
                KeepRest(0, angle == low + xEdge, 1);
#endif
                PrintDebug(1, 255, "CAMERA X UNDER\n");
            }
            else
            {
                high = panorama->data->xMax;
                highAngle = high;
                if (angle >= high - xEdge)
                {
                    rot.vx = middle + highAngle - xEdge;
#ifdef PLATFORM_PC
                    KeepRest(0, angle == high - xEdge, -1);
#endif
                    PrintDebug(1, 255, "CAMERA X OVER\n");
                }
            }
            middle = panorama->rot.vy;
            angle = func_80093490(middle, rot.vy);
            low = panorama->data->yMin;
            lowAngle = low;
            if (angle <= low + yEdge)
            {
                rot.vy = yEdge + (middle + lowAngle);
#ifdef PLATFORM_PC
                KeepRest(1, angle == low + yEdge, 1);
#endif
                PrintDebug(1, 255, "CAMERA Y UNDER\n");
            }
            else
            {
                high = panorama->data->yMax;
                highAngle = high;
                if (angle >= high - yEdge)
                {
                    rot.vy = middle + highAngle - yEdge;
#ifdef PLATFORM_PC
                    KeepRest(1, angle == high - yEdge, -1);
#endif
                    PrintDebug(1, 255, "CAMERA Y OVER\n");
                }
            }
            if (D_800CC604.vx != 0 || D_800CC604.vy != 0 || D_800CC604.vz != 0)
            {
                s32 x = func_80093490(old.vx, rot.vx + D_800CC604.vx);
                s32 y = func_80093490(old.vy, rot.vy + D_800CC604.vy);
                s32 z = func_80093490(old.vz, rot.vz + D_800CC604.vz);

                rot.vx = old.vx + ((s16)x >> 2);
                rot.vy = old.vy + ((s16)y >> 2);
                rot.vz = old.vz + ((s16)z >> 2);
#ifdef PLATFORM_PC
                /* the quarter of the way, with what the angles before and those to go to are short of */
                EaseRest(0, oldRest[0], (s16)x);
                EaseRest(1, oldRest[1], (s16)y);
                EaseRest(2, oldRest[2], (s16)z);
#endif
            }
            D_800CC5F4 = 20;
            if (!(frame & 0x7F))
            {
                s32 n = rand();

                if (!(n & 15))
                {
                    D_800CC5F8 = 64;
                }
                else if (!(n & 7))
                {
                    D_800CC5F8 = 48;
                }
                else
                {
                    D_800CC5F8 = 32;
                }
            }
        }
        rot.vx &= 0xFFF;
        rot.vy &= 0xFFF;
        rot.vz &= 0xFFF;
    }
    else if (!isFixed)
    {
        s32 x = panorama->rot.vx;

#ifdef PLATFORM_PC
        nd_turn_rest[0] = nd_turn_rest[1] = nd_turn_rest[2] = 0;
#endif
        rot.vx = D_800CC600 - x;
        rot.vy = panorama->rot.vy;
        rot.vz = panorama->rot.vz;
    }

    s32 isDark = 0;

    if (darkParts & (1 << part))
    {
        isDark = 1;
        panorama->isDark = 1;
    }
    else
    {
        panorama->isDark = 0;
    }
    if (part == lastPart && (lastDarkParts & ~darkParts & (1 << part)))
    {
        lightTime = 0;
    }
    if (lightTime >= 0)
    {
        isDark = lightTime >= 2;
        if (lightTime >= 3)
        {
            isDark = 0;
        }
        if (lightTime >= 4)
        {
            isDark = 1;
        }
        lightTime++;
        if (lightTime >= 14)
        {
            lightTime = -1;
        }
    }
    if (isDark == 1)
    {
        OrderTable* table = &D_800C8004->table;

        light[frame & 1].Add(table->GetTag(12));
        lightMode[frame & 1].Add(table->GetTag(12));
        dark[frame & 1].Add(table->GetTag(12));
        darkMode[frame & 1].Add(table->GetTag(12));
    }
    panorama->unk3642 = unk108[part];
    lastPart = part;
    lastDarkParts = darkParts;
    D_800C7660->func_80030EFC();
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/camera", func_8007A408__10PlayCamera); }

inline void PlayCamera::func_8007AD4C()
{
    Vec3* old = &oldPos;

    old->x = pos.x;
    old->y = pos.y;
    old->z = pos.z;
    oldRot.Copy(&rot);
    oldZoom = zoom;
}

inline void PlayCamera::func_8007ACD0()
{
    Vec3* old = &oldPos;

    pos.x = old->x;
    pos.y = old->y;
    pos.z = old->z;
    rot.Copy(&oldRot);
    func_8007AF44(oldZoom);
}

inline CameraEnd::CameraEnd(PlayCamera* newCamera, Task* parent, s32 id) : Task(parent, id, 2)
{
    camera = newCamera;
    isDone = 0;
}

inline CameraEnd::~CameraEnd()
{
}

inline s32 CameraEnd::Update()
{
    if (isDone == 1)
    {
        return 1;
    }
    if (camera->mode == PlayCamera::ePanorama && camera->panorama != NULL && camera->panorama->loaded)
    {
        SetScratchStack(SCRATCH_END);
#ifdef PLATFORM_PC
        nd_view_angles = &rot.vx;
#endif
        camera->panorama->func_80088924(&rot);
        ResetScratchStack();
    }
    return 0;
}
