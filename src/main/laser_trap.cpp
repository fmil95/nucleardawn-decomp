#include "main/laser_trap.h"
#include "main/enemy.h"
#include "gte_ext.h"
#include <libgte.h>
#include <libgpu.h>
#include <inline_c.h>

inline void DebugPrint(s32 x, s32 color, const char* format, ...);

LaserTrap::LaserTrap(Vec3* from, s16 newAngle) : Task(D_800CA2E4->unk48, 15, 2)
{
    model.Load(0xC020000);
    mask = 0;
    weapon = 39;
    from->y = -550;
    ends[0].Set(from);
    pos.Set(from);
    angle = newAngle;
    isActive = 1;
    func_800C47C4();
}

void LaserTrap::func_800C47C4()
{
    time = 0;
    isActive = 1;

    Vec3 from = ends[0];
    Vec3 to;
    to.x = Sin(angle) + ends[0].x;
    to.z = Cos(angle) + ends[0].z;
    to.y = ends[0].y;
    if (D_800CB61C->func_8007669C(0, &from, &to, &hit, (ColliderBase*)mask, 1) != NULL)
    {
        to.Set(&hit.pos);
    }
    else
    {
        DebugPrint(64, 255, "LaserTrap Setting Error!!\n");
    }
    ends[1] = to;
    beam.x = to.x - ends[0].x;
    beam.z = to.z - ends[0].z;
    beam.y = 0;
    floorEnds[0] = ends[0];
    floorEnds[1] = ends[1];
    floorEnds[0].y = -2;
    floorEnds[1].y = -2;

    for (s32 i = 0; i < 2; i++)
    {
        polys[i].SetSemiTrans();
        polys[i].SetColor0(50, 30, 30);
        polys[i].SetColor1(50, 30, 30);
        polys[i].SetColor3(50, 30, 30);
        polys[i].SetColor2(50, 30, 30);
        floorPolys[i].SetSemiTrans();
        floorPolys[i].SetColor0(30, 20, 20);
        floorPolys[i].SetColor1(30, 20, 20);
        floorPolys[i].SetColor3(30, 20, 20);
        floorPolys[i].SetColor2(30, 20, 20);
        setDrawTPage(&modes[i], 0, 1, getTPage(0, 1, 512, 0));
        setDrawTPage(&floorModes[i], 0, 1, getTPage(0, 2, 512, 0));
    }
}

s32 LaserTrap::Update()
{
    time++;

    Vec3 player = D_800CA2E4->unk260->pos;
    Vec3 out;

    if (time < 0)
    {
        DebugPrint(64, 0xFF, "PlayerPos %d %d %d \n", player.x, player.y, player.z);
    }
    else
    {
        DebugPrint(64, 0xFF00, "PlayerPos %d %d %d \n", player.x, player.y, player.z);
    }
    if (time & 1)
    {
        isReflection = 0;
        func_800C4E18(ends, polys, &out, 0);
    }
    else
    {
        isReflection = 1;
        func_800C4E18(floorEnds, floorPolys, &out, 1);
    }
    func_800C4D2C();
    if (time >= 0)
    {
        if (!(time & 4))
        {
            return 0;
        }
        func_800C5320();
        if (isActive == 0)
        {
            Vec3 p;

            new Effect(D_800CA374, 16, pri, 0, 0, 2, p = ends[0]);
            D_800CA2E4->func_80064050(0x224);
            D_800C8978->func_80040210(5);
            return 2;
        }
    }
    return 0;
}

void LaserTrap::func_800C4D2C()
{
    Matrix m;
    SVec scale;

    func_800452A4(&m, 0, 0, 0x400);
    m.SetTrans(&pos);
    scale.vx = 0x800;
    scale.vy = 0x800;
    scale.vz = 0x800;
    func_800460CC(&m, 0x800, 0x800, 0x800);
    pri = 0;
    order = D_800CA2E4->func_80059BC0(0, pri, &m, model.GetModel()->radius, 0, 1);
    model.Draw(&D_800C8004->objects, order);
}

static inline void AddToTable(s32 otz, s32 offset, void* prim)
{
    OrderTable* table = (OrderTable*)&D_800C74D4->world->objects;
    s32 n = table->func_80046ACC(otz << 2);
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

void LaserTrap::func_800C4E18(Vec3* line, PolyG4* poly, Vec3*, s32)
{
    DVECTOR xy[4];
    Matrix m;
    Vec3 middle;
    Vec3 zero;
    long otz;

    middle.Set((line[0].x + line[1].x) >> 1, line[0].y, line[0].z);
    func_800452A4(&m, 0, 0, 0);
    m.SetTrans(&line[0]);
    pri = 0;
    order = D_800CA2E4->func_80059BC0(0, pri, &m, 0, 0, 1);

    SVec* v = (SVec*)PSX_SPAD(0x1F800000);
    poly = &poly[((OrderTable*)&D_800C8004->objects)->buffer & 1];
    zero.Set(0, 0, 0);
    v[0].Set(&zero);
    v[2].Set(&beam);
    v[1].Set(&zero);
    v[3].Set(&beam);
    v[1].vy -= 5;
    gte_ldv3c(v);
    v[3].vy -= 5;
    gte_rtpt_now();
    gte_stsxy3c(&xy[0]);
    gte_stszotz(&otz);
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&xy[3]);

    s32* p = (s32*)xy;
    *(s32*)&poly->x0 = p[0];
    *(s32*)&poly->x1 = p[1];
    *(s32*)&poly->x2 = p[2];
    *(s32*)&poly->x3 = p[3];
    KEEP_XY(poly->x0, p[0]);
    KEEP_XY(poly->x1, p[1]);
    KEEP_XY(poly->x2, p[2]);
    KEEP_XY(poly->x3, p[3]);
    AddToTable(otz, order, poly);

    LineF2* l;
    if (isReflection == 0)
    {
        lines[0].SetSemiTrans();
        l = &lines[0];
        l->SetColor(70, 30, 30);
    }
    else
    {
        floorLines[0].SetSemiTrans();
        l = &floorLines[0];
        l->SetColor(20, 10, 10);
    }
    xy[0].vy--;
    xy[2].vy--;
    *(s32*)&l->x0 = *(s32*)&xy[0];
    *(s32*)&l->x1 = *(s32*)&xy[2];
    AddToTable(otz, order, l);
    if (isReflection == 0)
    {
        AddToTable(otz, order, &modes[0]);
    }
    else
    {
        AddToTable(otz, order, &floorModes[0]);
    }
    DebugPrint(64, 255, "mOffset %d \n", order);
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/laser_trap", func_800C4E18__9LaserTrapP4Vec3P6PolyG4T1i); }

s32 LaserTrap::func_800C5320()
{
    Vec3 player = D_800CA2E4->unk260->pos;
    s32 hits;

    s32 motion = D_800CA2E4->unk260->motion;
    switch (motion)
    {
    case 3:
    case 7:
    case 8:
    case 10:
    case 11:
    case 50:
    case 55:
    case 68:
    case 69:
    case 70:
        hits = 0;
        break;
    default:
        hits = 1;
        break;
    }
    if (ends[0].z < player.z + 100 && player.z - 100 < ends[0].z && ends[0].x < ends[1].x)
    {
        if (player.x < ends[1].x && ends[0].x < player.x)
        {
            hits++;
        }
        else if (player.x < ends[0].x && ends[1].x < player.x)
        {
            hits++;
        }
    }
    if (hits == 2)
    {
        Vec3 p;

        func_800787B8(&D_800CA2E4->unk260->collider.unk30, weapon, p = Vec3(ends[0]), 0, -1, 0, 0x100);
        isActive = 0;
        time = 0;
    }
    return hits;
}

LaserTrap::~LaserTrap()
{
}

void func_800C5534(Vec3* pos, s16 angle)
{
    new LaserTrap(pos, angle);
}

inline void DebugPrint(s32, s32, const char*, ...)
{
}

inline ModelData* Resource::GetModel()
{
    return info;
}
