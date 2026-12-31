#pragma implementation
#include "main/ray.h"
#include "main/main_program.h"
#include "gte_ext.h"
#include <inline_c.h>

RayKind D_800CEDFC[10] = {
    { 3, 70, 20, 254, 198, 64, 0 },
    { 120, 80, 1, 254, 86, 30, 0 },
    { 250, 80, 1, 254, 86, 30, 0 },
    { 250, 80, 1, 50, 80, 128, 0 },
    { 600, 60, 4, 255, 67, 5, 0 },
    { 100, 60, 1, 255, 67, 5, 0 },
    { 700, 60, 4, 255, 67, 5, 0 },
    { 4300, 100, 14, 255, 67, 5, 0 },
    { 200, 255, 6, 254, 86, 30, 0 },
    { 200, 255, 3, 120, 120, 255, 0 },
};

/* Adds a primitive at a depth of the world */
static inline void AddAt(OrderTable* table, void* prim, s32 z, s32 offset)
{
    s32 n = table->func_80046ACC(z);

    if (n >= 0)
    {
        n += offset;
        if (n >= 0 && n < table->unk24)
        {
            u32* tag = table->GetTag(n);

            addPrim(tag, prim);
        }
    }
}

void Ray::DrawRay()
{
    PrimXY xy[4];
    Vec3 dir;
    Matrix33 rot;
    long flag;
    long otz;
    s32 isFirst = 0;

    if ((D_800CA2E4->unk74 != 0 || pri == -2) && !D_800CA2E4->func_80067B58())
    {
        isFirst = 1;
    }
    if (isFirst)
    {
        pri = 0;
    }
    if (D_800CA2E4->unk74 != 0)
    {
        if (D_800CA2E4->func_80067A00(area, (Vec3*)matrix.t))
        {
            visible = 0;
        }
        else
        {
            visible = -1;
        }
    }
    if (visible < 0)
    {
        return;
    }

    s32 order = D_800CA2E4->func_800677C0(area, pri, &matrix, 0, 0);
    if (order < 0)
    {
        return;
    }
    gte_ldv3(&corners[0], &corners[1], &corners[2]);
    gte_rtpt();
    gte_stflg(&flag);
    if (flag < 0)
    {
        return;
    }
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&otz);

    s32 angle = ratan2(xy[0].x - xy[2].x, xy[0].y - xy[2].y);

    func_80045694((MATRIX*)&rot, 0, 0, 0x3DE - angle);
    dir.Set(0, 0x1000, 0);
    func_80070270((VECTOR*)&dir, (MATRIX*)&rot, (VECTOR*)&dir);
    xy[2].x += dir.x * 2 >> 12;
    xy[2].y += dir.y * 2 >> 12;

    TrianglePrim* poly = &polys[D_800C8004->objects.flags & 1];

    poly->SetXY(xy);
    AddAt((OrderTable*)&D_800C74D4->world->objects, poly, otz << 2, order);
    AddAt((OrderTable*)&D_800C74D4->world->objects, &modes[D_800C8004->objects.flags & 1], otz << 2, order);
}

void Ray::Start(Matrix* m, s8 newKind, s32 newArea)
{
    area = newArea;
    kind = newKind;
    matrix.Copy(m);
    r = D_800CEDFC[kind].r;
    g = D_800CEDFC[kind].g;
    b = D_800CEDFC[kind].b;
    bright = 127;

    s32 length = D_800CEDFC[kind].length << (D_800CA2E4->func_80067B58() ^ 1);

    corners[0].Set(0, -length, 0);
    corners[1].Set(0, 0, 0);
    corners[2].Set(0, 0, 0);
    polys[0].SetSemiTrans();
    polys[0].SetRGB(r * bright >> 7, g * bright >> 7, b * bright >> 7);
    polys[1] = polys[0];
    setDrawTPage(&modes[0], 0, 1, 0x28);
    setDrawTPage(&modes[1], 0, 1, 0x28);
    speed.Set(0, -0x1000, 0);

    LightMatrix rot = *(LightMatrix*)&matrix;

    func_80070270((VECTOR*)&speed, (MATRIX*)&rot, (VECTOR*)&speed);
    speed.x = speed.x * D_800CEDFC[kind].speed >> 12;
    speed.y = speed.y * D_800CEDFC[kind].speed >> 12;
    speed.z = speed.z * D_800CEDFC[kind].speed >> 12;
    time = D_800CEDFC[kind].time;
    visible = 0;
}

s32 Ray::Update()
{
    if (time-- < 0)
    {
        return 2;
    }
    DrawRay();
    if (kind == 0)
    {
        speed.y += 7;
    }
    matrix.t[0] += speed.x;
    matrix.t[1] += speed.y;
    matrix.t[2] += speed.z;
    return 0;
}

Ray::Ray(Task* parent, u32 id, s32 newPri, Matrix* m, s8 newKind, s32 newArea) : Task(parent, id, eEnabled)
{
    Start(m, newKind, newArea);
    pri = newPri;
}
