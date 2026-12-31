#include "gl_29/muzzle_flash.h"

MuzzleFlare::MuzzleFlare(Task* parent, s32 id, s8 newSide) : AnimSprite(parent, id)
{
    polys[0].SetSemiTrans();
    polys[0].SetRGB(0x7F, 0x7F, 0x7F);
    polys[1] = polys[0];
    side = newSide;
    s32 pos = 69;
    if (newSide == 0)
    {
        pos = -69;
    }
    x = pos;
    y = 7;
    time = 3;
    func_800BFD90(0x12);
}

void MuzzleFlare::Draw2D()
{
    PrimXY xy[4];

    xy[0].y = xy[1].y = y - 32;
    xy[2].y = xy[3].y = y + 32;
    if (side != 0)
    {
        xy[0].x = xy[2].x = x - 32;
        xy[1].x = xy[3].x = x + 32;
    }
    else
    {
        xy[0].x = xy[2].x = x + 32;
        xy[1].x = xy[3].x = x - 32;
    }

    OrderTable* table = GetPrimTable();
    QuadPoly* poly = &polys[table->buffer & 1];
    poly->SetXY(xy);
    if (changed != 0)
    {
        if (changed != 2)
        {
            if (buffer == (table->buffer & 1))
            {
                goto add;
            }
        }
        else
        {
            buffer = GetPrimTable()->buffer % 2;
        }
        poly->SetUV0(u0, v0);
        poly->SetUV1(u1, v0);
        poly->SetUV2(u0, v1);
        poly->SetUV3(u1, v1);
        poly->SetTPage(tpage | 0x20);
        poly->SetClut(clut);
        changed--;
    }
add:
    poly->Add(((OrderTable*)&D_800C74D4->world->objects)->GetTag(150));
}

s32 MuzzleFlare::Update()
{
    if (time-- < 0)
    {
        return 2;
    }
    else
    {
        func_800BFB04();
        Draw2D();
        return 0;
    }
}
