#include "gl_09/shade.h"

Shade::Shade(Task* parent, s32 id, s32 newFlag, s32 unused) : Task(parent, id, 2)
{
    flag = newFlag;
    flags = 0;
    count = 0;
    state = 0;
    *(u32*)&polys[0].xy0 = WIDE_XY(0xFF88FF60);
    *(u32*)&polys[0].xy1 = WIDE_XY(0xFF8800A0);
    *(u32*)&polys[0].xy2 = WIDE_XY(0x0078FF60);
    *(u32*)&polys[0].xy3 = WIDE_XY(0x007800A0);
    polys[0].SetSemiTrans();
    polys[1] = polys[0];
    setDrawTPage(&modes[0], 0, 1, getTPage(0, 0, 512, 0));
    setDrawTPage(&modes[1], 0, 1, getTPage(0, 0, 512, 0));
    color.Set(0, 0, 0);
    if (IsShaded())
    {
        state = 1;
        count = 100;
    }
}

s32 Shade::Update()
{
    if (IsStopped())
    {
        return 0;
    }
    s32 isDrawn = 0;
    switch (state)
    {
    case 0:
        count = 0;
        isDrawn = 1;
        if (IsShaded())
        {
            state = 1;
        }
        break;
    case 1:
        if (count >= 2)
        {
            isDrawn = 1;
        }
        if (count >= 3)
        {
            isDrawn = 0;
        }
        if (count >= 4)
        {
            isDrawn = 1;
        }
        if (count >= 14)
        {
            isDrawn = 0;
        }
        count++;
        if (!IsShaded())
        {
            state = 0;
        }
        break;
    }
    if (!isDrawn)
    {
        return 0;
    }
    else
    {
        FlatPoly* poly = &polys[GetScreenTable()->buffer & 1];
        poly->SetRGB(color.r, color.g, color.b);
        OrderTable* table = GetScreenTable();
        poly->Add(table->GetTag(12));
        modes[table->buffer & 1].Add(table->GetTag(12));
        return 0;
    }
    return 0;
}

s32 Shade::IsSet(s32 mask)
{
    return ((flag != 0 ? (s8)D_800C5640->func_8001CD64(flag) : flags) & mask) != 0;
}

s32 Shade::IsShaded() { return IsSet(SHADE); }

s32 Shade::IsStopped() { return IsSet(STOP); }

Shade::~Shade() {}

extern "C" Shade* func_800E4D88(Task* parent, s32 id, s32 flag, s32 unused)
{
    return new Shade(parent, id, flag, unused);
}
