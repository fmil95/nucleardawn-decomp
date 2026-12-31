#include "main/locator.h"
#include "main/event_screen.h"
#include "gte_ext.h"

/* names of the areas */
const s8* D_800CE93C[50] = {
    (const s8*)"   ",
    (const s8*)"13",
    (const s8*)"13",
    (const s8*)"11",
    (const s8*)"10",
    (const s8*)"10",
    (const s8*)"11",
    (const s8*)"  ",
    (const s8*)"12",
    (const s8*)"12",
    (const s8*)"08",
    (const s8*)"08",
    (const s8*)"06",
    (const s8*)"06",
    (const s8*)"05",
    (const s8*)"05",
    (const s8*)"01",
    (const s8*)"02",
    (const s8*)"03",
    (const s8*)"04",
    (const s8*)"07",
    (const s8*)"07",
    (const s8*)"09",
    (const s8*)"09",
    (const s8*)"  ",
    (const s8*)"04",
    (const s8*)"04",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"03",
    (const s8*)"03",
    (const s8*)"02",
    (const s8*)"02",
    (const s8*)"01",
    (const s8*)"  ",
    (const s8*)"15",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
    (const s8*)"  ",
};

/* the same by position */
const s8* D_800CEA04[20] = {
    (const s8*)"01",
    (const s8*)"02",
    (const s8*)"03",
    (const s8*)"04",
    (const s8*)"05",
    (const s8*)"06",
    (const s8*)"07",
    (const s8*)"08",
    (const s8*)"09",
    (const s8*)"10",
    (const s8*)"11",
    (const s8*)"12",
    (const s8*)"13",
    (const s8*)"14",
    (const s8*)"15",
    (const s8*)"16",
    (const s8*)"D01",
    (const s8*)"D02",
    (const s8*)"D03",
    (const s8*)"D04",
};

void func_800A3B68(Texture* texture, QuadPoly* polys, s32 clut, s32, s32, s32, s32); /* set the picture of both buffers */

inline void LoadV0(u32 xy, s32 z);
inline void SetViewAt(MATRIX* m, s32 z)
{
    m->t[2] = z;
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
}
inline void SetTrans(Matrix* m, const Vec3* v) { m->SetTrans(v->x, v->y, v->z); }

Locator::Locator(Task* parent, s32 id, s32 newFlag) : Task(parent, id, 2)
{
    flag = newFlag;
    bar[0].SetSemiTrans();
    bar[1] = bar[0];
    for (s32 i = 0; i < 2; i++)
    {
        setDrawTPage(&modes[i], 0, 1, 8);
    }
    texture.Load(0x2AF8002E);
    func_800A3B68(&texture, picture, 32, 0, 0, 0, 0);
    arrow[0].x = 0;
    arrow[0].y = -1160;
    arrow[1].x = 0;
    arrow[1].y = -1160;
    arrow[2].x = -760;
    arrow[2].y = 760;
    arrow[3].x = 760;
    arrow[3].y = 760;
    places[PICTURE].x = -144;
    places[PICTURE].y = -42;
    widths[PICTURE] = 16;
    heights[PICTURE] = 64;
    places[BAR].x = -148;
    places[BAR].y = -37;
    widths[BAR] = 25;
    heights[BAR] = 63;
}

inline void SetDebugTable(OrderTable* table, s32 pri) { D_800C8014->func_800397D0(table, pri); }

void Locator::DrawAll()
{
    PrimXY xy[4];
    Matrix m;
    Matrix out;
    FlatPoly* poly;

    s32 angle = D_800CA2E4->unk260->rot.vy;
    Matrix* p = &m;
    func_80045694(p, 0, 0, angle);
    if (D_800CA2E4->func_80067B58())
    {
        out.t[0] = pos[0].x * 2;
        out.t[2] = pos[0].z * 2;
    }
    else
    {
        SetTrans(&m, &pos[0]);
        D_800CA2E4->func_80064580(&m, &out, areas[0]);
    }
    m.t[0] = 0;
    m.t[1] = 0;
    out.t[2] = -out.t[2];
    SetViewAt(&m, 32000);
    s32 h;
    gte_getH(h);
    gte_SetGeomScreen(160);
    for (s32 i = 0; i < 4; i++)
    {
        s32 y = arrow[i].y << 16;
        LoadV0((u16)arrow[i].x | y, 0);
        gte_rtpt();
        gte_stsxy0(&xy[i]);
    }
    gte_SetGeomScreen(h);

    s32 range = 310;
    if (D_800CA2E4->func_80064480() >= 16 && D_800CA2E4->func_80064480() < 20)
    {
        range = 180;
    }
    s32 x = out.t[0] / 140 - 136;
    s32 y = out.t[2] / range - 74;
#ifdef PLATFORM_PC
    x += SIDE_X(-136) + 136;
#endif
    xy[0].x += x;
    xy[1].x += x;
    xy[2].x += x;
    xy[3].x += x;
    xy[0].y += y;
    xy[1].y += y;
    xy[2].y += y;
    xy[3].y += y;
    poly = &arrows[0][D_800C8004->table.buffer & 1];
    poly->SetXY(xy);
    poly->SetRGB(255, 255, 0);
    poly->Add(D_800C8004->table.GetTag(10));

    for (s32 i = 0; i < 2; i++)
    {
        xy[0].x = xy[2].x = SIDE_X(places[i].x);
        xy[0].y = xy[1].y = places[i].y - (s8)heights[i];
        xy[1].x = xy[3].x = SIDE_X(places[i].x) + (s8)widths[i];
        xy[2].y = xy[3].y = places[i].y;
        if (i <= PICTURE)
        {
            QuadPoly* poly = &picture[D_800C8004->table.buffer & 1];
            s32 n = D_800C5640->func_8001CD34(flag) != 0;
            poly->SetPicture(xy, texture.GetClut(n));
            poly->Add(D_800C8004->table.GetTag(10));
        }
        else
        {
            poly = &bar[D_800C8004->table.buffer & 1];
            if (D_800C5640->func_8001CD34(flag))
            {
                poly->SetRGB(60, 0, 0);
            }
            else
            {
                poly->SetRGB(0, 60, 0);
            }
            poly->SetXY(xy);
            OrderTable* table = &D_800C8004->table;
            poly->Add(table->GetTag(10));
            modes[table->buffer & 1].Add(table->GetTag(10));
        }
    }

    const s8* name;
    if (D_800CA2E4->func_80067B58())
    {
        s32 no = D_800CA2E4->unk260->collider.GetOwner();
        name = D_800CEA04[no];
        if ((D_800CA2E4->func_800643C8() == 37 || D_800CA2E4->func_800643C8() == 38) && (no == 17 || no == 18))
        {
            name = D_800CE93C[0];
        }
    }
    else
    {
        name = D_800CE93C[D_800CA2E4->func_80064480()];
    }
    SetDebugTable(&D_800C8004->table, 10);
    s32 left = SIDE_X(-143);
    if (name[2] != 0)
    {
        left = SIDE_X(-147);
    }
    if (D_800C8014 != NULL)
    {
        D_800C8014->func_8003899C(0, left, -46, 0xFF00, "%s", name);
    }
    D_800C8014->func_800397E4(&D_800C8004->table);
}

s32 Locator::Update()
{
    if (D_800C5640->func_8001CD64(0x856) == 0)
    {
        s8 count = 0;
        ColliderBase* first = (ColliderBase*)D_800CB61C->colliders->child;
        ColliderBase* collider = first;

        if (first != NULL)
        {
            do
            {
                if (collider->flags & 1)
                {
                    areas[count] = collider->GetOwner();
                    *(count + pos) = collider->GetPos();
                    count++;
                }
                if (count > 0)
                {
                    break;
                }
                collider = (ColliderBase*)collider->prev;
            } while (collider != first);
        }
        DrawAll();
    }
    return 0;
}

inline void LoadV0(u32 xy, s32 z) { gte_ldV0(xy, z); }
