#pragma implementation
#include "main/number_panel.h"

static const SVec2 panelPos = { -80, -96 };

NumberPanel::NumberPanel()
{
    Texture texture;

    texture.Load(0x2AF8001B);
    for (s32 i = 0; i < CLUTS; i++)
    {
        cluts[i] = texture.GetClut(i);
    }

    s16 x = panelPos.x;
    s16 y = panelPos.y;

    for (s32 i = 0; i < COUNT; i++)
    {
        func_8007D4A8(&polys[i][0], x, y, 0x80, &texture, 0);
        polys[i][1] = polys[i][0];
        x += 32;
    }
    frame = 0;
}

void NumberPanel::func_8007D350(s32 minutes10, s32 minutes, s32 seconds10, s32 seconds, s32 time, s32)
{
    s32 digits[COUNT];
    s32 buffer = frame & 1;

    digits[0] = minutes10;
    digits[1] = minutes;
    digits[2] = time < 15 ? COLON : -1;
    digits[3] = seconds10;
    digits[4] = seconds;

    s32 isBright = 1;

    if (minutes10 == 0 && minutes == 0 && seconds10 == 0)
    {
        isBright = time % 2 == 0;
    }

    for (s32 i = 0; i < COUNT; i++)
    {
        if (digits[i] != -1)
        {
            polys[i][buffer].SetClut(cluts[digits[i]]);
            if (isBright)
            {
                polys[i][buffer].SetRGB(0x80, 0x80, 0x80);
            }
            else
            {
                polys[i][buffer].SetRGB(0x40, 0x40, 0x40);
            }
            polys[i][buffer].Add(((OrderTable*)&D_800C8004->objects)->GetTag(0));
        }
    }
    frame++;
}

void NumberPanel::func_8007D4A8(QuadPoly* poly, s16 x, s16 y, u8 light, Texture* texture, s32 no)
{
    no <<= 6; /* one row of palettes for each picture */
    poly->SetTPage(texture->info->tpage | 0x20);
    poly->SetClut(texture->info->clut + no);
    poly->SetRGB(light, light, light);

    s16 w = texture->GetWidth();
    s16 h = texture->GetHeight();
    s32 u = texture->info->u;
    s32 v = texture->info->v;

    poly->SetUV0(u, v);
    poly->SetUV1(u, v + h);
    poly->SetUV2(u + w, v);
    poly->SetUV3(u + w, v + h);
    poly->xy0.Set(x, y);
    poly->xy1.Set(x, y + h);
    poly->xy2.Set(x + w, y);
    poly->xy3.Set(x + w, y + h);
}

NumberPanel::~NumberPanel() {}
