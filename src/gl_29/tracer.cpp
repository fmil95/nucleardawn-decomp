#include "gl_29/tracer.h"
#include "main/event_screen.h"
#include "gte_ext.h"

inline void LoadVertex(s32 xy, s32 z);

inline void Apply(Rotation* m, Vec3* v) { func_80070270((VECTOR*)v, (MATRIX*)m, (VECTOR*)v); }

Tracer::Tracer(Task* parent, s32 id, Rotation view, s32 side) : Task(parent, id, 2)
{
    Texture texture;
    Vec3 v;

    texture.func_8002F074(D_800C765C, 0x28020003);
    func_800A3B68(&texture, polys, 0x1FE0, 1, 1, 0, 0);
    shape[0].Set(-8, -200);
    shape[1].Set(8, -200);
    shape[2].Set(-8, 0);
    shape[3].Set(8, 0);
    rot.Copy(view);
    func_8004607C((MATRIX*)&rot, 0x42B);
    do
    {
    v.Set(side == 0 ? 0x3A3 : -0x3A3, 0x4D, 0x11B8);
    } while (0);
    Apply(&view, &v);
    pos.x = (v.x * 400 >> 12) + 200;
    pos.y = (v.y * 400 >> 12) - 960;
    pos.z = (v.z * 400 >> 12) - 2800;
    step.Set(0, 0, 0x1000);
    if (side != 0)
    {
        func_8004602C((MATRIX*)&view, 0x4D);
    }
    else
    {
        func_8004602C((MATRIX*)&view, -0x4D);
    }
    func_8004607C((MATRIX*)&view, 0x37);
    func_80070270((VECTOR*)&step, (MATRIX*)&view, (VECTOR*)&step);
    step.x = step.x * 100 >> 12;
    step.y = step.y * 100 >> 12;
    step.z = step.z * 100 >> 12;
    time = 0;
}

void Tracer::Draw3D()
{
    PrimXY xy[4];
    Matrix m;
    Matrix view;

    ((Rotation*)&m)->Copy(&rot);
    m.SetTrans(&pos);
    D_800CA2E4->func_80064580(&m, &view, 7);
    SetView((MATRIX*)&D_800C8004->unkC4[8]);
    func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], *(Vec3*)view.t);
    func_8002FBF8(&view);
    for (s32 i = 0; i < 4; i++)
    {
        s32 vertex = (u16)shape[i].x | shape[i].y << 16;
        LoadVertex(vertex, 0);
        gte_rtpt();
        gte_stsxy0(&xy[i]);
    }

    QuadPoly* poly = &polys[GetPrimTable()->buffer & 1];
    poly->SetXY(xy);
    AddQuad((OrderTable*)&D_800C74D4->world->objects, poly, 150, 0);
}

s32 Tracer::Update()
{
    if (time >= 6)
    {
        return 2;
    }
    else
    {
        time++;
        pos.x += step.x;
        pos.y += step.y;
        pos.z += step.z;
        Draw3D();
        return 0;
    }
}

inline void LoadVertex(s32 xy, s32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

INCLUDE_ASM("../asm/gl_29/nonmatchings/gl_29/tracer", __6TracerP4TaskiG8Rotationi);
