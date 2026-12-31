#pragma implementation
#include "main/lamp.h"
#include "main/main_program.h"
#include "gte_ext.h"
#include "main/flag_table.h"
#include "main/texture_poly.h"

#include <inline_c.h>

inline void LoadV0(u32 xy, s32 z);
inline void LoadV1(u32 xy, s32 z);
inline void LoadV2(u32 xy, s32 z);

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

void Lamp::DrawLight(s32)
{
    PrimXY xy[4];
    Matrix m;
    long otz;

    FindArea();
    func_80045694(&m, 0, 0x3DE, 0);
    m.SetTrans(&pos);
    if (D_800CA2E4->unk74 != 0)
    {
        if (D_800CA2E4->func_80067A00(0, (Vec3*)m.t))
        {
            hidden = 0;
        }
        else
        {
            hidden = -1;
        }
    }
    if (hidden < 0)
    {
        return;
    }

    s32 order = D_800CA2E4->func_800677C0(0, area, &m, 200, 0);
    if (order < 0)
    {
        return;
    }
    if (type != eCone)
    {
        s32 y = -370;

        for (s32 i = 0; i < 2; i++)
        {
            LoadV2(((scroll + y + 250) & 0xFFFF) | (160 << 16), 0);
            gte_rtpt();
            gte_stsxy3c(&xy[1]);
            LoadV0(((y + scroll) & 0xFFFF) | (-20 << 16), 0);
            LoadV1(((scroll + y + 250) & 0xFFFF) | (-20 << 16), 0);
            LoadV2(((y + scroll) & 0xFFFF) | (160 << 16), 0);
            gte_rtpt();
            gte_stsxy3c(&xy[0]);

            TrailPoly* poly = &walls[i][D_800C8004->back.buffer & 1];
            poly->SetXY((s32*)xy);
            u32* tag = D_800C74D4->world->back.GetTag(0);
            addPrim(tag, poly);
            y += 250;
        }
    }

    s32 isOn = 0;
    if (type != eWalls && rand() > 1000)
    {
        isOn = D_800C5640->func_8001CD64(0x857) == 0;
    }
    if (isOn)
    {
        for (s32 i = 0; i < 4; i++)
        {
            u16 y = i * 50 + 10;
            s32 y2 = i * 50 + 210;

            LoadV2((-135 & 0xFFFF) | (y << 16), -10);
            gte_rtpt();
            gte_stsxy3c(&xy[1]);
            LoadV0(((x + 135) & 0xFFFF) | (y2 << 16), 390);
            LoadV1((85 & 0xFFFF) | (y << 16), -10);
            LoadV2(((x - 135) & 0xFFFF) | (y2 << 16), 390);
            gte_rtpt();
            gte_stsxy3c(&xy[0]);
            gte_avsz3();
            gte_stszotz(&otz);

            GradPoly* poly = &cone[i][GetPrimTable()->buffer & 1];
            poly->SetXY(xy);
            AddAt((OrderTable*)&D_800C74D4->world->objects, poly, otz << 2, order);
            AddAt((OrderTable*)&D_800C74D4->world->objects, &modes[i][GetPrimTable()->buffer & 1], otz << 2, order);
        }
    }
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/lamp", DrawLight__4Lampi); }

Lamp::Lamp(Task* parent, u32 id, Vec3* newPos, s8 newType) : Task(parent, id, eEnabled)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        setDrawTPage(&modes[i][0], 0, 1, 0x28);
        setDrawTPage(&modes[i][1], 0, 1, 0x28);
        cone[i][0].SetColor0(0, 0, 0);
        cone[i][0].SetColor1(20, 20, 1);
        cone[i][0].SetColor2(0, 0, 0);
        cone[i][0].SetColor3(20, 20, 1);
        cone[i][0].SetSemiTrans();
        cone[i][1] = cone[i][0];
    }

    Texture texture;
    texture.Load(0xC000000);
    for (i = 0; i < 2; i++)
    {
        func_800A3B68(&texture, walls[i], 0x1FE0, 1, 1, 0, 0);
        for (s32 j = 0; j < 2; j++)
        {
            TextureInfo* info = texture.info;

            walls[i][j].SetClut(info->clut + (D_800C5640->func_8001CD64(0x857) << 6));
        }
    }
    x = 0;
    scroll = 0;
    pos = *newPos;
    rot.Set(0x3DE, 0x7BC, 0);
    type = newType;
    area = -1;
    FindArea();
    angle = -180;
    speed = 0;
    hidden = 0;
}

s32 Lamp::Update()
{
    speed += -angle >> 6;
    angle += speed;
    x = angle >> 2;
    scroll += 55;
    if (scroll > 250)
    {
        scroll = 0;
    }
    DrawLight(0);
    return 0;
}

Lamp* func_800AA62C(Task* parent, u32 id, u16 no, s32 type)
{
    LampPlace places[] = {
        { -1200, -680, 3040 },
        { -1200, -680, 1040 },
        { -1200, -680, -1040 },
        { -1200, -680, -3040 },
        { 1200, -680, 3040 },
        { 1200, -680, 1040 },
        { 1200, -680, -1040 },
        { 1200, -680, -3040 },
        { -1200, -680, 3060 },
        { -1200, -680, 1040 },
        { -1200, -700, -680 },
        { -1200, -700, -2840 },
        { 1200, -680, 3040 },
        { 1200, -680, 984 },
        { 1200, -680, -680 },
        { 1200, -680, -2840 },
        { -1120, -680, 3040 },
        { -1120, -680, 1040 },
        { -1120, -680, -1040 },
        { -1120, -680, -3040 },
        { 1200, -700, 1000 },
        { 1200, -700, -1080 },
        { 1200, -700, -3079 },
        { 1200, -680, -1080 },
        { 1200, -680, -3079 },
        { 1200, -700, 1140 },
        { -1200, -700, -980 },
        { -1200, -700, -3040 },
        { 1200, -700, -968 },
        { 1200, -712, -3127 },
        { -1200, -648, 3060 },
        { -1200, -648, 1040 },
        { -1200, -648, -1040 },
        { -1200, -648, -3040 },
        { 1200, -660, 3079 },
        { 1200, -660, 1060 },
        { 1200, -660, -1040 },
        { 1200, -660, -3040 },
    };
    Vec3 pos;

    pos.x = places[no].x;
    pos.y = places[no].y;
    pos.z = places[no].z;
    return new Lamp(parent, id, &pos, type);
}

inline void LoadV0(u32 xy, s32 z) { gte_ldV0(xy, z); }

inline void LoadV1(u32 xy, s32 z) { gte_ldV1(xy, z); }

inline void LoadV2(u32 xy, s32 z) { gte_ldV2(xy, z); }
