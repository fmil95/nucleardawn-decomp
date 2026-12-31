#pragma implementation
#include "main/shock_wave.h"
#include "main/main_program.h"
#include "gte_ext.h"
#include "main/texture_poly.h"
#include <inline_c.h>

ShockWaveKind D_800CEF2C[3] = {
    { 6, 1, 30, 20, 254, 198, 64, 100, 0 },
    { 30, 0, 10, 4, 128, 64, 64, 255, 1024 },
    { 30, 0, 70, 3, 160, 64, 64, 255, 0 },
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

void ShockWave::DrawRing()
{
    Matrix m;
    PrimXY xy[4];
    SVec angles;
    long otz;
    s32 outer;
    s32 isFirst;
    u8 red, green, blue;

    if (kind == 0)
    {
        height += 40;
    }
    isFirst = 0;
    outer = -height - (radius << (D_800CA2E4->func_80067B58() ^ 1));

    s32 inner = -(radius << (D_800CA2E4->func_80067B58() ^ 1));

    red = (u8)r * (u8)bright >> 7;
    green = (u8)g * (u8)bright >> 7;
    blue = (u8)b * (u8)bright >> 7;
    if ((D_800CA2E4->unk74 != 0 || pri == -2) && !D_800CA2E4->func_80067B58())
    {
        isFirst = 1;
    }
    if (isFirst)
    {
        pri = 0;
    }
    angles.SetAngles(D_800CEF2C[kind].tilt, 0, 0);
    m.SetTrans(&pos);
    m.SetRot(&angles);
    if (D_800CA2E4->unk74 != 0)
    {
        if (D_800CA2E4->func_80067A00(area, (Vec3*)m.t))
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

    s32 order = D_800CA2E4->func_800677C0(area, pri, &m, 0, 0);
    if (order < 0)
    {
        return;
    }
    
    for (s32 i = 0; i < PARTS; i++)
    {
        gte_ReadRotMatrix(&m);
        m.SetRot(&angles);

        SVec* first = corners;

        gte_SetRotMatrix(&m);
        gte_SetTransMatrix(&m);
        corners[1].vy = outer;
        corners[0].vy = outer;
        corners[3].vy = inner;
        corners[2].vy = inner;
        gte_ldv3(first, &corners[1], &corners[2]);
        gte_rtpt();
        gte_stsxy3c(&xy[0]);
        gte_avsz3();
        gte_stszotz(&otz);

        /* The points are the right side of this part and the left side of the next one */
        s32 next = i + 1;
        OrderTable* table = (OrderTable*)&D_800C8004->objects;
        QuadPoly* poly = &polys[i][table->buffer & 1];

        poly->xy1.Copy(&xy[0]);
        poly->xy3.Copy(&xy[2]);
        if (next >= PARTS)
        {
            next = 0;
        }

        s32 side = table->buffer & 1;

        poly = &polys[next][side];
        poly->xy0.Copy(&xy[0]);
        poly->xy2.Copy(&xy[2]);
        poly->SetClut(clut);
        poly->color.r = red;
        poly->color.g = green;
        poly->color.b = blue;
        AddAt((OrderTable*)&D_800C74D4->world->objects, poly, otz << 2, order);
        angles.vz += 0xAA;
    }
}
void ShockWave::Start(s32 newArea, Vec3* newPos, s32 newKind)
{
    s8 textures[2] = { 0x47, 0x46 };

    kind = newKind;
    step = 1;
    area = newArea;
    r = D_800CEF2C[kind].r;
    g = D_800CEF2C[kind].g;
    b = D_800CEF2C[kind].b;
    texture.Load(textures[D_800CEF2C[kind].texture] + 0xC020000);
    for (s32 i = 0; i < PARTS; i++)
    {
        func_800A3B68(&texture, (TrailPoly*)polys[i], 32, 1, 1, 0, 0);
    }
    height = D_800CEF2C[kind].height;
    radius = 0;
    growth = D_800CEF2C[kind].growth << (D_800CA2E4->func_80067B58() ^ 1);
    bright = 127;
    corners[0].SetAngles(0, -height, 0);
    corners[1].SetAngles(0, -height, 0);
    corners[2].Set(0, 0, 0);
    corners[3].Set(0, 0, 0);
    pos.Set(newPos->x, newPos->y, newPos->z);
    pictureTime = 1;
    picture = 0;
    time = (s8)D_800CEF2C[kind].time;
    visible = 0;
}

s32 ShockWave::Update()
{
    if (--time == -1)
    {
        return 2;
    }
    bright -= D_800CEF2C[kind].fade;
    if (bright < 0)
    {
        bright = 0;
    }
    radius += growth;
    if (--pictureTime == 0)
    {
        step = 2;

        s32 firstClut = texture.GetClut();

        pictureTime = step;
        clut = firstClut + (picture << 6);
        picture++;
        if (picture >= 16)
        {
            picture = 15;
            pictureTime = -1;
        }
    }
    DrawRing();
    return 0;
}

ShockWave::ShockWave(Task* parent, u32 id, s32 newArea, Vec3* newPos, s32 newKind, s32 newPri) : Task(parent, id, eEnabled)
{
    pri = newPri;
    Start(newArea, newPos, newKind);
}

ShockWave::ShockWave(Task* parent, u32 id, s32 newArea, Vec3* newPos, s32 newKind) : Task(parent, id, eEnabled)
{
    pri = -2;
    if (!D_800CA2E4->func_80067B58())
    {
        pri = 0;
    }
    Start(newArea, newPos, newKind);
}
