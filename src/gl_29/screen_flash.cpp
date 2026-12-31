#include "gl_29/screen_flash.h"

ScreenFlash* D_800E9AB8 = NULL;

ScreenFlash::ScreenFlash(Task* parent, s32 id) : Task(parent, id, 2)
{
    s32 i;

    D_800E9AB8 = this;
    *(u32*)&polys[0].xy0 = WIDE_XY(0xFF88FF60);
    *(u32*)&polys[0].xy1 = WIDE_XY(0xFF8800A0);
    *(u32*)&polys[0].xy2 = WIDE_XY(0x0078FF60);
    *(u32*)&polys[0].xy3 = WIDE_XY(0x007800A0);
    polys[0].SetSemiTrans();
    polys[1] = polys[0];
    for (i = 0; i < 2; i++)
    {
        setlen(&modes[i], 1);
        modes[i].code = 0xE1000228;
    }
    color.Set(25, 25, 25);
    unk60 = 0;
    time = 0;
}

s32 ScreenFlash::Update()
{
    if (time == 0)
    {
        return 0;
    }
    else
    {
        time--;
        FlatPoly* poly = &polys[GetPrimTable()->buffer & 1];
        poly->SetRGB(color.r, color.g, color.b);
        poly->Add(GetScreenTable()->GetTag(10));
        modes[GetPrimTable()->buffer & 1].Add(GetScreenTable()->GetTag(10));
        return 0;
    }
}

ScreenFlash::~ScreenFlash() {}
