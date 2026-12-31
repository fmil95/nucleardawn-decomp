#include "gl_20/flare.h"
#include "main/event_screen.h"
#include <libgte.h>
#include <stdlib.h>

FlareColor D_800E0DF8[] = {
    { 24, 13, 63 },
    { 63, 56, 13 },
    { 62, 33, 16 },
    { 22, 37, 62 },
};

inline void MoveView(Vec3* pos);

inline void ReadView(MATRIX* m) { gte_ReadRotMatrix(m); }

inline void Turn(Vec3* v, Matrix33* m) { func_80070270((VECTOR*)v, (MATRIX*)m, (VECTOR*)v); }

inline s32 GetAngleDiff(s32 a, s32 b)
{
    s32 diff = abs(a - b);

    return diff > 0x800 ? 0x1000 - diff : diff;
}

LensFlare::LensFlare(Task* parent, s32 id, Vec3* newPos, u8 newIsSun, u8 newArea, s16* newOut)
    : Task(parent, id, 2)
{
    pos = *newPos;
    isSun = newIsSun;
    area = newArea;
    out = newOut;
    for (s32 i = 0; i < COUNT; i++)
    {
        Texture texture;

        texture.func_8002F074(D_800C765C, 0x0C020039);
        func_800A3B68(&texture, polys[i], 0x20, 1, 1, 0, 0);
        s32 n = rand() % 4;
        r[i] = D_800E0DF8[n].r;
        g[i] = D_800E0DF8[n].g;
        b[i] = D_800E0DF8[n].b;
    }
    for (s32 i = 0; i < COUNT; i++)
    {
        s32 size;

        if (isSun)
        {
            size = rand() % 60 + 8;
        }
        else
        {
            size = rand() % (31 - i * 6) + 4;
        }
        corners[i][0].Set(-size, -size, 0);
        corners[i][1].Set(size, -size, 0);
        corners[i][2].Set(-size, size, 0);
        corners[i][3].Set(size, size, 0);
    }
    for (s32 i = 0; i < COUNT; i++)
    {
        if (isSun)
        {
            distances[i] = rand() % 160 + 380;
        }
        else
        {
            distances[i] = (500 - i * 90) * (i + 1) + rand() % 60;
        }
    }
    if (isSun == 1)
    {
        Vec3 view;
        Vec3 light;
        Vec3 d;
        SVec angles;
        Matrix m;
        Matrix world;
        Matrix33 rot;
        s32 length;

        func_80045694(&m, 0, 0, 0);
        m.SetTrans(&pos);
        SetView(&D_800CB61C->models[area]->local);
        MoveView((Vec3*)m.t);
        func_8002FBF8(&m);
        ReadView(&world);
        world.GetTrans(&light);
        GetCameraPos(&view);
        d.Set(light.x - view.x, light.y - view.y, light.z - view.z);
        /* angles that look along the direction */
        length = SquareRoot0(d.x * d.x + d.z * d.z);
        angles.vy = ratan2(d.x, d.z);
        angles.vx = -ratan2(d.y, length);
        angles.vz = 0;
        rot.SetRot(&angles);
        d.Set(0, 0, 0x1000);
        Turn(&d, &rot);
        pos.x = d.x * 2000 >> 12;
        pos.y = d.y * 2000 >> 12;
        pos.z = d.z * 2000 >> 12;
    }
}

void LensFlare::Step()
{
    Vec3 d;
    Vec3 view;
    SVec viewAngles;
    SVec angles;
    Matrix33 rot;
    Vec3 dir;
    SVec a;
    SVec b;
    Vec3 eye;
    Vec3 light;
    s32 length;

    if (isSun == 0)
    {
        Matrix m;
        Matrix world;

        func_80045694(&m, 0, 0, 0);
        m.SetTrans(&pos);
        SetView(&D_800CB61C->models[area]->local);
        MoveView((Vec3*)m.t);
        func_8002FBF8(&m);
        ReadView(&world);
        world.GetTrans(&light);
    }
    GetCameraPos(&view);
    eye = view;
    if (isSun == 1)
    {
        points[0].x = view.x + pos.x;
        points[0].y = view.y + pos.y;
        points[0].z = view.z + pos.z;
    }
    else
    {
        points[0].x = light.x;
        points[0].y = light.y;
        points[0].z = light.z;
    }
    GetCameraAngles(&viewAngles);
    rot.SetRot(&viewAngles);
    d.Set(0, 0, 0x1000);
    Turn(&d, &rot);
    view.x += d.x * 400 >> 12;
    view.y += d.y * 400 >> 12;
    view.z += d.z * 400 >> 12;
    d.Sub(&points[0], &view);
    /* angles that look along the direction */
    length = SquareRoot0(d.x * d.x + d.z * d.z);
    angles.vy = ratan2(d.x, d.z);
    angles.vx = -ratan2(d.y, length);
    angles.vz = 0;
    rot.SetRot(&angles);
    d.Set(0, 0, 0x1000);
    Turn(&d, &rot);
    if (isSun == 0)
    {
        *out = (u16)d.x * 2;
    }
    light = points[0];
    for (s32 i = 0; i < COUNT; i++)
    {
        points[i].x = light.x + (-d.x * distances[i] >> 12);
        points[i].y = light.y + (-d.y * distances[i] >> 12);
        points[i].z = light.z + (-d.z * distances[i] >> 12);
    }

    dir.Sub(&view, &eye);
    /* angles that look along the direction */
    length = SquareRoot0(dir.x * dir.x + dir.z * dir.z);
    a.vy = ratan2(dir.x, dir.z);
    a.vx = -ratan2(dir.y, length);
    dir.Sub(&points[0], &eye);
    /* angles that look along the direction */
    length = SquareRoot0(dir.x * dir.x + dir.z * dir.z);
    b.vy = ratan2(dir.x, dir.z);
    b.vx = -ratan2(dir.y, length);
    if (a.vx < 0)
    {
        a.vx += 0x1000;
    }
    if (a.vy < 0)
    {
        a.vy += 0x1000;
    }
    if (b.vx < 0)
    {
        b.vx += 0x1000;
    }
    if (b.vy < 0)
    {
        b.vy += 0x1000;
    }
    a.vx = GetAngleDiff(a.vx, b.vx);
    a.vy = GetAngleDiff(a.vy, b.vy);
    if (a.vx < a.vy)
    {
        a.vx = a.vy;
    }
    if (isSun)
    {
        a.vx <<= 2;
    }
    else
    {
        a.vx <<= 4;
    }
    if (a.vx > 0x400)
    {
        a.vx = 0x400;
    }
    brightness = Cos(a.vx) >> 6;
}

void LensFlare::DrawPart(Vec3* point, SVec* corners, QuadPoly*& poly, s32 no)
{
    PrimXY xy[4];
    Matrix m;
    long z;

    m.SetTrans(point);
    MATRIX* view = (MATRIX*)&D_800C8004->unkC4[8];
    SetView(view);
    func_8004DF6C(view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    func_8002F5D0(0, 0, 0);
    gte_ldv2(&corners[3]);
    gte_rtpt();
    gte_stsxy3c(&xy[1]);
    gte_ldv3(&corners[0], &corners[1], &corners[2]);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&z);
    poly->SetXY(xy);
    poly->SetRGB(r[no] * brightness >> 7, g[no] * brightness >> 7, b[no] * brightness >> 7);
    AddQuad((OrderTable*)&D_800C74D4->world->objects, poly, z * 4, 0);
}

s32 LensFlare::Update()
{
    Step();
    for (s32 i = 0; i < COUNT; i++)
    {
        QuadPoly* poly = &polys[i][GetPrimTable()->buffer & 1];

        DrawPart(&points[i], corners[i], poly, i);
    }
    return 0;
}

inline void MoveView(Vec3* pos)
{
    gte_ldlvl(pos);
    gte_rtirtr();
    gte_mvlvtr();
}
