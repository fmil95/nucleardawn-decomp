#include "gl_17/spark.h"

Spark::Spark(Task* parent, s32 id) : AnimSprite(parent, id)
{
    size = rand() % 20 + 10;
    timer = 14;
    color = 0x7F;
    scale = 0x1000;
    blend = 0x20;
    x = (rand() - 0x3FFF) % 140;
    y = (rand() - 0x3FFF) % 100;
    polys[0].SetSemiTrans();
    polys[1] = polys[0];
    func_800BFD90(1);
}

void Spark::DrawSpark()
{
    PrimXY xy[4];
    s32 w = (size + rand() % 8) * scale >> 12;
    s32 h = (size + rand() % 8) * scale >> 12;
    QuadPoly* poly = &polys[D_800C8004->table.buffer & 1];

    xy[0].x = xy[2].x = x - w;
    xy[0].y = xy[1].y = y - h;
    xy[1].x = xy[3].x = x + w;
    xy[2].y = xy[3].y = y + h;
    poly->SetXY(xy);
    poly->SetUV0(u0, v0);
    poly->SetUV1(u1, v0);
    poly->SetUV2(u0, v1);
    poly->SetUV3(u1, v1);
    poly->SetTPage(tpage | blend);
    poly->SetClut(clut);
    poly->SetRGB(color, color, color);
    u32* tag = D_800C8004->table.GetTag(10);
    addPrim(tag, poly);
}

s32 Spark::Update()
{
    if (timer-- < 0)
    {
        return 2;
    }
    scale += 800;
    color -= 8;
    if (color < 0)
    {
        color = 0;
    }
    if (timer == 5)
    {
        func_800BFD60(13);
        blend = 0x40;
    }
    func_800BFB04();
    DrawSpark();
    return 0;
}

Spark::~Spark()
{
}
