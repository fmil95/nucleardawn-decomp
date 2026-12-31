#pragma implementation
#include "main/wall_lamp.h"
#include "main/main_program.h"
#include "gte_ext.h"
#include "main/flag_table.h"
#include "main/texture_poly.h"

#include <inline_c.h>

struct WallLampKind
{
    u8 color : 2;
    u8 size : 1;
    u8 unused : 1;
    u8 mode : 2;
    u8 side : 2;
};

struct WallLampPlace
{
    s16 x, y, z;
    WallLampKind kind;
};

struct LampSize
{
    s16 width; /* half */
    s16 height;
};


extern "C" void func_8002F5D0(s32 x, s32 y, s32 z);

u8 D_800CEDA4[4][3] = { { 128, 0, 0 }, { 0, 128, 0 }, { 128, 50, 0 }, { 128, 128, 128 } }; /* colors */

inline void LoadVertex(SVec* v) { gte_ldv2(v); }
inline void LoadVertices(SVec* a, SVec* b, SVec* c) { gte_ldv3(a, b, c); }

WallLamp* func_800AAE00(Task* parent, u32 id, u16 no, u32 flag)
{
    WallLampPlace places[] = {
        { 1100, -1216, -3547, { 0, 1, 0, 0, 1 } },
        { 256, -1108, -2560, { 3, 1, 0, 2, 0 } },
        { 360, -1076, -2404, { 3, 1, 0, 2, 0 } },
        { 436, -1072, -2580, { 3, 1, 0, 2, 0 } },
        { 492, -1072, -2684, { 3, 1, 0, 2, 0 } },
        { 96, -1092, -2276, { 2, 1, 0, 2, 0 } },
        { -28, -1092, -2276, { 2, 1, 0, 2, 0 } },
        { -20, -1384, -2408, { 2, 1, 0, 2, 0 } },
        { 60, -1384, -2408, { 2, 1, 0, 2, 0 } },
        { 128, -1480, -2708, { 2, 1, 0, 2, 0 } },
        { -68, -1480, -2744, { 2, 1, 0, 2, 0 } },
        { -524, -1044, -2656, { 1, 1, 0, 2, 0 } },
        { -488, -1044, -2588, { 1, 1, 0, 2, 0 } },
        { 380, -1504, -2680, { 1, 1, 0, 2, 0 } },
        { 420, -1504, -2680, { 1, 1, 0, 2, 0 } },
        { -300, -1552, -2836, { 2, 1, 0, 2, 0 } },
        { -380, -1528, -2752, { 2, 1, 0, 2, 0 } },
        { -300, -1472, -2600, { 2, 1, 0, 2, 0 } },
        { -176, -1080, -2280, { 2, 0, 0, 1, 0 } },
        { -528, -240, 2000, { 0, 1, 0, 2, 3 } },
        { -528, -240, 1120, { 0, 1, 0, 2, 3 } },
        { -528, -240, 440, { 0, 1, 0, 2, 3 } },
        { -528, -240, -440, { 0, 1, 0, 2, 3 } },
        { -528, -240, -1120, { 0, 1, 0, 2, 3 } },
        { -528, -240, -2000, { 0, 1, 0, 2, 3 } },
        { 528, -240, 2000, { 0, 1, 0, 2, 1 } },
        { 528, -240, 1120, { 0, 1, 0, 2, 1 } },
        { 528, -240, 440, { 0, 1, 0, 2, 1 } },
        { 528, -240, -440, { 0, 1, 0, 2, 1 } },
        { 528, -240, -1120, { 0, 1, 0, 2, 1 } },
        { 528, -240, -2000, { 0, 1, 0, 2, 1 } },
        { -496, -620, 7120, { 0, 0, 0, 0, 0 } },
        { -432, -608, 7000, { 0, 0, 0, 0, 0 } },
        { 720, -400, 304, { 0, 0, 0, 0, 1 } },
        { 152, -640, 528, { 2, 0, 0, 1, 0 } },
        { -360, -720, -3160, { 0, 0, 0, 0, 1 } },
        { 196, -280, 919, { 0, 0, 0, 3, 2 } },
        { 380, -580, 7000, { 0, 0, 0, 0, 0 } },
        { 332, -652, -3911, { 0, 0, 0, 0, 2 } },
        { 136, -720, -5400, { 0, 0, 0, 0, 2 } },
        { -480, -760, 500, { 0, 1, 0, 2, 1 } },
        { -480, -760, -4600, { 0, 1, 0, 2, 1 } },
        { -400, -732, -1408, { 0, 0, 0, 0, 1 } },
        { -360, -676, -5220, { 0, 0, 0, 0, 3 } },
        { 352, -640, 4744, { 0, 0, 0, 0, 0 } },
        { 76, -623, -1688, { 0, 0, 0, 0, 0 } },
        { -444, -596, -6959, { 0, 0, 0, 0, 2 } },
        { 304, -640, 4744, { 0, 0, 0, 0, 0 } },
        { -396, -584, -7012, { 0, 0, 0, 0, 2 } },
        { -312, -672, -3432, { 0, 0, 0, 0, 1 } },
        { 1000, -1060, 6759, { 0, 1, 0, 2, 1 } },
        { -1019, -1080, -704, { 0, 1, 0, 2, 3 } },
        { -916, -1340, -4960, { 0, 1, 0, 2, 3 } },
        { 320, -628, 3960, { 0, 0, 0, 0, 0 } },
        { -480, -608, 7000, { 0, 0, 0, 0, 0 } },
        { -292, -640, -5508, { 0, 0, 0, 0, 0 } },
        { 1188, -640, 4000, { 0, 0, 0, 0, 1 } },
        { -400, -720, -5240, { 0, 0, 0, 0, 0 } },
    };
    Vec3 pos;
    WallLampPlace* place = &places[no];
    WallLampKind* kind = &place->kind;
    s32 flickers = no >= 1 && no <= 18;

    pos.x = place->x;
    pos.y = place->y;
    pos.z = place->z;
    return new WallLamp(parent, id, &pos, kind->side, kind->mode, kind->size, kind->color, flag,
                        flickers);
}

void WallLamp::DrawGlow(s32)
{
    DVECTOR xy[4];
    Matrix m;
    long otz;
    long facing;
    s8 shown = 0;

    isTurned = 0;
    isOff = 0;
    if (flag != 0 && (D_800C5640->func_8001CD64(flag) & 1))
    {
        if (flickers)
        {
            if (rand() > 0x1000)
            {
                isOff = 0;
            }
            else
            {
                isOff = 1;
            }
        }
        switch (mode)
        {
        case BY_FLAG:
            shown = 1;
            break;
        case BY_FLAG_2:
            shown = 2;
            break;
        case TURNING:
            shown = color;
            isTurned = 1;
            break;
        }
    }
    else
    {
        switch (mode)
        {
        case BY_FLAG:
            shown = 0;
            break;
        case BY_FLAG_2:
        case TURNING:
            isOff = 1;
            break;
        }
    }
    if (isOff)
    {
        return;
    }
    if (D_800CA2E4->unk74 != 0 || area == -1)
    {
        FindArea();
    }
    m.SetRot(&rot);
    m.SetTrans(&pos);

    s32 offset = 100;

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

    s32 order = D_800CA2E4->func_800677C0(0, area, &m, offset, 0);
    if (order < 0)
    {
        return;
    }
    if (isTurned)
    {
        func_8002F5D0(0, 0, 0);
    }
    LoadVertex(&corners[3]);
    gte_rtpt();
    gte_stsxy3c(&xy[1]);
    LoadVertices(&corners[0], &corners[1], &corners[2]);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&otz);
    gte_nclip();
    gte_stopz(&facing);
    if (facing < 0)
    {
        return;
    }

    TrailPoly* poly = &polys[((OrderTable*)&D_800C8004->objects)->buffer & 1];
    poly->SetXY((s32*)xy);
    if (changed)
    {
        poly->SetClut(clut);
        changed--;
    }
    poly->SetRGB(D_800CEDA4[shown][0] * brightness >> 7, D_800CEDA4[shown][1] * brightness >> 7,
                 D_800CEDA4[shown][2] * brightness >> 7);
    poly->SetTPage((poly->tpage & 0xFF9F) | 0x20);
    poly->color.SetSemiTrans();

    OrderTable* table = (OrderTable*)&D_800C74D4->world->objects;
    s32 n = table->func_80046ACC(otz << 2);
    if (n >= 0)
    {
        n += order;
        if (n >= 0 && n < table->unk24)
        {
            u32* tag = table->GetTag(n);

            addPrim(tag, poly);
        }
    }
}
WallLamp::WallLamp(Task* parent, u32 id, Vec3* newPos, s8 newSide, s8 newMode, s8 size, s8 newColor, u32 newFlag,
                   s8 newFlickers)
    : Task(parent, id, eEnabled)
{
    LampSize sizes[] = { { 55, 42 }, { 40, 40 } };
    s8 pictures[] = { 1, 2 };
    s16 angles[] = { 0, 990, 1980, 2970 };
    s16 tilt;

    color = newColor;
    flickers = newFlickers;
    side = newSide;
    mode = newMode;
    flag = newFlag;
    texture.Load(0xC000000 + pictures[size]);
    func_800A3B68(&texture, polys, 0x20, 1, 1, 0, 0);
    tilt = 0;

    s32 w = sizes[size].width;
    s32 h = sizes[size].height;
    corners[0].Set(-w, -h, 0);
    corners[1].Set(w, -h, 0);
    corners[2].Set(-w, h, 0);
    corners[3].Set(w, h, 0);
    brightness = 0x80;
    if (mode == TILTED)
    {
        tilt = -495;
        mode = BY_FLAG;
    }
    pos = *newPos;
    rot.SetAngles(tilt, angles[side], 0);
    area = -1;
    FindArea();
    time = 1;
    frame = 0;
    hidden = 0;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/wall_lamp", Update__8WallLamp); }
s32 WallLamp::Update()
{
    time--;
    if (time == 0)
    {
        changed = 2;
        clut = texture.GetClut(frame);
        frame++;
        if (frame == 2)
        {
            time = 2;
        }
        else
        {
            time = 1;
        }
        if (frame >= 3)
        {
            frame = 0;
        }
    }
    DrawGlow(0);
    return 0;
}
