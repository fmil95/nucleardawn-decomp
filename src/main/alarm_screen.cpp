#pragma implementation
#include "main/alarm_screen.h"
#include "prim.h"

AlarmScreen::AlarmScreen(Task* parent, u32 id, s32 newFlag) : Task(parent, id, eEnabled)
{
    *(u32*)&polys[0].xy0 = WIDE_XY(0xFF88FF60);
    *(u32*)&polys[0].xy1 = WIDE_XY(0xFF8800A0);
    *(u32*)&polys[0].xy2 = WIDE_XY(0x0078FF60);
    *(u32*)&polys[0].xy3 = WIDE_XY(0x007800A0);
    polys[0].SetSemiTrans();
    polys[1] = polys[0];
    setDrawTPage(&modes[0], 0, 1, 8);
    setDrawTPage(&modes[1], 0, 1, 8);
    color.Set(0, 0, 0);
    angle = 0;
    flag = newFlag;
}

s32 AlarmScreen::Update()
{
    if (flag != 0 && D_800C5640->func_8001CD64(flag) == 3)
    {
        return 2;
    }
    angle += 0x40;

    s32 red = (Sin(angle) >> 6) + 0x80;

    if (red == 0x100)
    {
        red = 0xFF;
    }
    color.r = red;

    FlatPoly* poly = &polys[GetScreenTable()->buffer & 1];

    poly->SetRGB(color.r, color.g, color.b);

    OrderTable* table = GetScreenTable();

    poly->Add(table->GetTag(12));
    modes[table->buffer & 1].Add(table->GetTag(12));
    return 0;
}

AlarmScreen::~AlarmScreen() {}

extern "C" AlarmScreen* func_800B9A14(Task* parent, u32 id, s32 flag)
{
    return new AlarmScreen(parent, id, flag);
}
