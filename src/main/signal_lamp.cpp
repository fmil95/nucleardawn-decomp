#pragma implementation
#include "main/signal_lamp.h"
#include "main/main_program.h"
#include "gte_ext.h"
#include "main/flag_table.h"
#include "main/texture_poly.h"

#include <inline_c.h>

extern "C" void func_8002F5D0(s32 x, s32 y, s32 z);

inline void LoadVertex(SVec* v) { gte_ldv2(v); }
inline void LoadVertices(SVec* a, SVec* b, SVec* c) { gte_ldv3(a, b, c); }

SignalLamp::SignalLamp(Task* parent, u32 id, s32 newArea, s8 newType, u32 newFlag, s16* newAngle)
    : Task(parent, id, eEnabled)
{
    area = newArea;
    type = newType;
    flag = newFlag;
    angle = newAngle;
    place = -1;

    Texture texture;
    s16 size;
    if (type >= 2)
    {
        texture.Load(0xC01001D);

        LampPlace places[] = {
        { -212, -10, 3360 },
        { 212, -10, 3360 },
        { -288, -4, 3360 },
        { 288, -4, 3360 },
        };
        pos.x = places[type - 2].x;
        pos.y = places[type - 2].y;
        pos.z = places[type - 2].z;
        size = 100;
    }
    else
    {
        texture.Load(0xC020031);
        size = 60;
    }
    func_800A3B68(&texture, polys, 0x20, 1, 1, 0, 0);
    corners[0].Set(-size, -size, 0);
    corners[1].Set(size, -size, 0);
    corners[2].Set(-size, size, 0);
    corners[3].Set(size, size, 0);
}

void SignalLamp::DrawGlow()
{
    DVECTOR xy[4];
    Matrix m;
    LampPlace places[] = {
        { -300, -803, 2692 },
        { 348, -803, -2648 },
        { -300, -803, 2692 },
        { 348, -803, -2648 },
    };
    long otz;

    if (type < 2)
    {
        s8 no = type + D_800C5640->func_8001CBD8(flag, 0) * 2;

        if (no != place)
        {
            pos.x = places[no].x;
            pos.y = places[no].y;
            pos.z = places[no].z;
        }
        place = no;
    }
    m.SetTrans(&pos);
    D_800CA2E4->func_80059BC0(area, 0, &m, 0, 0, 1);
    if (type < 2)
    {
        func_8002F5D0(0, 0, 0);
    }
    else
    {
        func_8002F5D0(0, 0, *angle);
    }
    LoadVertex(&corners[3]);
    gte_rtpt();
    gte_stsxy3c(&xy[1]);
    LoadVertices(&corners[0], &corners[1], &corners[2]);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&otz);

    TrailPoly* poly = &polys[((OrderTable*)&D_800C8004->objects)->buffer & 1];
    poly->SetXY((s32*)xy);
    if (type < 2)
    {
        if (D_800C5640->func_8001CBD8(flag, 0) == 0)
        {
            poly->SetRGB(0x80, 0, 0);
        }
        else
        {
            poly->SetRGB(0, 0x80, 0);
        }
    }
    else if (type >= 4)
    {
        poly->SetRGB(0x80, 0x50, 0x40);
    }
    else
    {
        poly->SetRGB(0x60, 0x60, 0x60);
    }

    OrderTable* table = (OrderTable*)&D_800C74D4->world->objects;
    s32 n = table->func_80046ACC(otz << 2);
    if (n >= 0)
    {
        n -= 10;
        if (n >= 0 && n < table->unk24)
        {
            u32* tag = table->GetTag(n);

            addPrim(tag, poly);
        }
    }
}

s32 SignalLamp::Update()
{
    DrawGlow();
    return 0;
}
