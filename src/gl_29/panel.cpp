#include "gl_29/panel.h"
#include "gl_29/helicopter.h"
#include "gl_29/screen_flash.h"

/* Textures */
s32 D_800E9A08[Panel::COUNT] = {
    0x28020007, 0x28020006, 0x2802000A, 0x2802000B, 0x2802000D, 0x0C020031, 0x2802000E,
};

Panel* D_800E9A24 = NULL;

Panel::Panel(Task* parent, s32 id) : Task(parent, id, 2)
{
    D_800E9A24 = this;

    Texture texture;
    Vec3 pos;

    for (s32 i = 0; i < COUNT; i++)
    {
        s8 u, v;

        texture.Load(D_800E9A08[i]);
        s32 tpage = texture.info->tpage;
        s32 clut = texture.info->clut;
        s32 left = texture.info->u;
        s32 top = texture.info->v;
        u = left;
        v = top;
        s32 w = texture.info->GetWidth() * 4 - 1;
        s16 right = u + w;
        if (right >= 0x100)
        {
            right--;
        }
        s32 h = texture.info->GetHeight() - 1;
        s16 bottom = v + h;
        if (bottom >= 0x100)
        {
            bottom--;
        }
        s8 u1 = right;
        s8 v1 = bottom;
        polys[i][0].SetUV0(u, v);
        polys[i][0].SetUV1(u1, v);
        polys[i][0].SetUV2(u, v1);
        polys[i][0].SetUV3(u1, v1);
        switch (i)
        {
        case 2:
        case 4:
        case 6:
            polys[i][0].SetTPage(tpage);
            polys[i][0].SetSemiTrans();
            break;
        case 0:
        case 1:
            polys[i][0].SetTPage(tpage | 0x60);
            polys[i][0].SetSemiTrans();
            break;
        case 5:
            polys[i][0].SetTPage(tpage | 0x40);
            polys[i][0].SetSemiTrans();
            polys[i][0].SetUV0((u + u1) / 2, (v + v1) / 2);
            polys[i][0].SetUV1((u + u1) / 2, (v + v1) / 2);
            polys[i][0].SetUV2((u + u1) / 2, (v + v1) / 2);
            polys[i][0].SetUV3((u + u1) / 2, (v + v1) / 2);
            break;
        default:
            polys[i][0].SetTPage(tpage);
            break;
        }
        polys[i][0].SetClut(clut);
        polys[i][0].SetRGB(0x80, 0x80, 0x80);
        polys[i][1] = polys[i][0];
    }
    time = 7200;
    endTime = 0;
    finished = 0;
    new ScreenFlash(GetParent(), 4000);
    color.Set(255, 255, 255);
    fade = -1;
    pos.Set(-8000, -6000, 0);
    new Helicopter(GetParent(), 4000, &pos, 0, 0);
    pos.Set(8000, -6000, -0x8800);
    new Helicopter(GetParent(), 4000, &pos, 12, 1);
}

s32 Panel::Update()
{
    if (fade > 0)
    {
        u8 old = color.r;
        color.r += 8;
        if (color.r < old)
        {
            color.r = 255;
        }
        color.g = color.b = color.r;
    }
    else if (fade < 0)
    {
        u8 old = color.r;
        color.r -= 8;
        if (color.r > old)
        {
            color.r = 0;
            fade = 0;
        }
        color.g = color.b = color.r;
    }
    Draw2D();
    time--;
    if (time < 0)
    {
        time = 0;
    }

    s32 minutes = time / 1800;
    s32 seconds = time % 1800 / 30;
    s32 rest = time % 1800 % 30 * 100 / 30;
    if (fade == 0 && D_800C8014 != NULL)
    {
        D_800C8014->func_8003899C(0, -112, -93, 0x323CFF, "%02d:%02d:%02d\n", minutes, seconds, rest);
    }

    s32 no = -1;
    if (!D_800E9920[0].alive)
    {
        no = 0;
    }
    else if (!D_800E9920[1].alive)
    {
        no = 1;
    }
    if (no != -1)
    {
        Vec3 pos;

        if (rand() & 1)
        {
            pos.Set(-8000, -6000, -0x8800);
            new Helicopter(GetParent(), 4000, &pos, 11, no);
        }
        else
        {
            pos.Set(8000, -6000, -0x8800);
            new Helicopter(GetParent(), 4000, &pos, 12, no);
        }
    }
    return 0;
}

inline void SetBox(QuadPoly* poly, s32 left, s32 top, s32 right, s32 bottom)
{
    poly->xy0.Set(left, top);
    poly->xy1.Set(right, top);
    poly->xy2.Set(left, bottom);
    poly->xy3.Set(right, bottom);
}

inline void SetWords(QuadPoly* poly, u32 xy0, u32 xy1, u32 xy2, u32 xy3)
{
    *(u32*)&poly->xy0 = xy0;
    *(u32*)&poly->xy1 = xy1;
    *(u32*)&poly->xy2 = xy2;
    *(u32*)&poly->xy3 = xy3;
}

void Panel::Draw2D()
{
    QuadPoly* poly;

    if (color.r != 0)
    {
        poly = &polys[5][GetScreenTable()->buffer & 1];
        poly->SetRGB(color.r, color.g, color.b);
        SetWords(poly, WIDE_XY(0xFF88FF60), WIDE_XY(0xFF8800A0), WIDE_XY(0x0078FF60), WIDE_XY(0x007800A0));
        poly->Add(GetScreenTable()->GetTag(8));
        if (color.r == 0)
        {
            poly->ClearSemiTrans();
        }
    }

    OrderTable* prims = GetPrimTable();
    OrderTable* table = GetScreenTable();
    poly = &polys[3][prims->buffer & 1];
    SetBox(poly, -21, 59, 19, 91);
    poly->Add(table->GetTag(10));
    poly = &polys[2][prims->buffer & 1];
    SetBox(poly, -28, 56, 28, 112);
    poly->Add(table->GetTag(10));
    poly = &polys[4][prims->buffer & 1];
    SetBox(poly, -120, -98, -40, -74);
    poly->Add(table->GetTag(10));
    poly = &polys[0][prims->buffer & 1];
    SetWords(poly, 0xFF880000, WIDE_XY(0xFF8800A0), 0x00780000, WIDE_XY(0x007800A0));
    poly->Add(table->GetTag(10));
    poly = &polys[1][prims->buffer & 1];
    SetWords(poly, WIDE_XY(0xFF88FF60), 0xFF880000, WIDE_XY(0x0078FF60), 0x00780000);
    poly->Add(table->GetTag(10));
    if (time == 0)
    {
        if (endTime > 150)
        {
            poly = &polys[6][prims->buffer & 1];
            SetBox(poly, -116, 33, 116, 73);
            poly->Add(table->GetTag(10));
        }
        if (endTime == 300)
        {
            fade = 1;
        }
        if (endTime >= 390)
        {
            finished = 1;
        }
        endTime++;
    }
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }
