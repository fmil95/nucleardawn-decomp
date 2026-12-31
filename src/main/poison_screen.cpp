#pragma implementation
#include "main/poison_screen.h"
#include "prim.h"

PoisonColor D_800CF518[4] = { { 0, 96, 0 }, { 128, 128, 0 }, { 255, 255, 255 }, { 255, 255, 255 } };

s32 D_800CF548[12][3] = {
    { 0, 0, -1 },
    { 0, 0, -1 },
    { 0, 0, -1 },
    { 0, 0, -1 },
    { 0, 0, -1 },
    { 0, 0, -1 },
    { 0, 0, -1 },
    { 0, 0, -1 },
    { 0, 0, 0 },
    { 0, 0, -1 },
    { 0, 0, -1 },
    { 0, 0, -1 },
};

static inline void DebugPrint(s32 mask, const char* format, ...);

PoisonScreen::PoisonScreen(Task* parent, u32 id, s32 newFlag, s32 newKind) : Task(parent, id, eEnabled)
{
    kind = newKind;
    count = 0;
    flag = newFlag;
    flags = 1;
    *(u32*)&polys[0].xy0 = WIDE_XY(0xFF88FF60);
    *(u32*)&polys[0].xy1 = WIDE_XY(0xFF8800A0);
    *(u32*)&polys[0].xy2 = WIDE_XY(0x0078FF60);
    *(u32*)&polys[0].xy3 = WIDE_XY(0x007800A0);
    polys[0].SetSemiTrans();
    polys[1] = polys[0];
    setDrawTPage(&modes[0], 0, 1, 8);
    setDrawTPage(&modes[1], 0, 1, 8);
    full.Set(D_800CF518[newKind].r, D_800CF518[newKind].g, D_800CF518[newKind].b);
    if (kind == ePoison)
    {
        color.Set(0, 0, 0);
    }
    else
    {
        color.Copy(full);
    }
}

s32 PoisonScreen::Update()
{
    if (D_800CF548[D_800CA2E4->unk76][kind] == -1)
    {
        return 0;
    }
    if (!func_800B59F8())
    {
        if (kind == ePoison)
        {
            color.Set(0, 0, 0);
        }
        return 0;
    }
    switch (kind)
    {
    case ePoison:
        color.Copy(full);
        if (color.r > full.r)
        {
            color.r = full.r;
        }
        if (color.g > full.g)
        {
            color.g = full.g;
        }
        if (color.b > full.b)
        {
            color.b = full.b;
        }
        DebugPrint(0x20, "Poison %d %d %d \n", color.r, color.g, color.b);
        break;
    case eShort:
        if (count >= 5)
        {
            return 1;
        }
        break;
    }
    count++;

    FlatPoly* poly = &polys[GetScreenTable()->buffer & 1];

    poly->SetRGB(color.r, color.g, color.b);

    OrderTable* table = GetScreenTable();

    poly->Add(table->GetTag(12));
    modes[table->buffer & 1].Add(table->GetTag(12));
    return 0;
}

s32 PoisonScreen::func_800B59F8()
{
    return flag != 0 ? D_800C5640->func_8001CD64(flag) & 1 : flags & 1;
}

PoisonScreen::~PoisonScreen() {}

extern "C" PoisonScreen* func_800B5A94(Task* parent, u32 id, s32 flag, s32 kind)
{
    return new PoisonScreen(parent, id, flag, kind);
}

static inline void DebugPrint(s32 mask, const char* format, ...) {}
