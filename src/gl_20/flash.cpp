#include "gl_20/flash.h"
#include "main/event_screen.h"
#include "gte_ext.h"

extern "C" void func_8002F5D0(s32 r, s32 g, s32 b);

inline void LoadVertex0(s32 xy, s32 z);
inline void LoadVertex1(s32 xy, s32 z);
inline void LoadVertex2(s32 xy, s32 z);

inline s32 Pack(s32 x, s32 y) { return (x & 0xFFFF) | y << 16; }

Flash::Flash(Task* parent, s32 id, Vec3* newPos, s32 newArea) : AnimSprite(parent, id)
{
    polys[0].SetSemiTrans();
    polys[0].SetRGB(0x7F, 0x7F, 0x7F);
    polys[1] = polys[0];
    pos = newPos;
    scale = 10000;
    time = 5;
    area = newArea;
    func_800BFD90(0x16);
}

void Flash::Draw3D()
{
    PrimXY xy[4];
    Matrix m;
    Matrix view;
    long z;

    m.SetTrans(pos);
    D_800CA2E4->func_80064580(&m, &view, area);
    SetView((MATRIX*)&D_800C8004->unkC4[8]);
    func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], *(Vec3*)view.t);
    func_8002FBF8(&view);
    func_8002F5D0(0, 0, 0);
    LoadVertex2(Pack(corners[3].x * scale >> 12, corners[3].y * scale >> 12), 0);
    gte_rtpt();
    gte_stsxy3c(&xy[1]);
    LoadVertex0(Pack(corners[0].x * scale >> 12, corners[0].y * scale >> 12), 0);
    LoadVertex1(Pack(corners[1].x * scale >> 12, corners[1].y * scale >> 12), 0);
    LoadVertex2(Pack(corners[2].x * scale >> 12, corners[2].y * scale >> 12), 0);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&z);

    OrderTable* table = GetPrimTable();
    QuadPoly* poly = &polys[table->buffer & 1];
    poly->SetXY(xy);
    if (changed != 0)
    {
        if (changed != 2)
        {
            if (buffer == (table->buffer & 1))
            {
                goto add;
            }
        }
        else
        {
            buffer = GetPrimTable()->buffer % 2;
        }
        poly->SetUV0(u0, v0);
        poly->SetUV1(u1, v0);
        poly->SetUV2(u0, v1);
        poly->SetUV3(u1, v1);
        poly->SetTPage(tpage | 0x20);
        poly->SetClut(clut);
        changed--;
    }
add:
    AddQuad((OrderTable*)&D_800C74D4->world->objects, poly, z * 4, 0);
}

s32 Flash::Update()
{
    if (time-- < 0)
    {
        return 2;
    }
    else
    {
        func_800BFB04();
        Draw3D();
        return 0;
    }
}

inline void LoadVertex2(s32 xy, s32 z)
{
    gte_ldVXY2(xy);
    gte_ldVZ2(z);
}

inline void LoadVertex1(s32 xy, s32 z)
{
    gte_ldVXY1(xy);
    gte_ldVZ1(z);
}

inline void LoadVertex0(s32 xy, s32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}
