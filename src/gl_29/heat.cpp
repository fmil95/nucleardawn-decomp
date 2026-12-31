#include "gl_29/heat.h"

void HeatGauge::DrawFrame()
{
    PrimXY xy[4];

    xy[0].x = xy[2].x = 30;
    xy[0].y = xy[1].y = 70;
    xy[1].x = xy[3].x = 134;
    xy[2].y = xy[3].y = 94;

    OrderTable* table = GetScreenTable();
    QuadPoly* poly = &polys[table->buffer & 1];
    poly->SetXY(xy);
    poly->SetClut(clut);
    poly->Add(table->GetTag(10));
}

void HeatGauge::DrawBar()
{
    PrimXY xy[4];
    s32 n = *level;

    xy[0].x = xy[2].x = 36;
    xy[0].y = xy[1].y = 78;
    xy[2].y = xy[3].y = 83;
    xy[1].x = xy[3].x = (n * 39 >> 12) + 36;

    FlatPoly* poly = &bars[GetScreenTable()->buffer & 1];
    poly->SetRGB(color.r, color.g, color.b);
    poly->SetXY(xy);
    poly->Add(GetScreenTable()->GetTag(10));
}

s32 HeatGauge::Update()
{
    if (*level <= 0x4CC)
    {
        s32 n = D_800CA2E4->frame & 1;
        clut = texture.info->clut + n * 64;
        color.r = 255;
        color.g = 60;
        color.b = 50;
    }
    else
    {
        clut = texture.info->clut;
        color.r = 0;
        color.g = 255;
        color.b = 0;
    }
    DrawFrame();
    DrawBar();
    return 0;
}

HeatGauge::HeatGauge(Task* parent, s32 id, s16* newLevel) : Task(parent, id, 2)
{
    level = newLevel;
    texture.Load(0x2802000F);
    func_800A3B68(&texture, polys, 0, 1, 1, 0, 0);
}
