#pragma implementation "small_font.h"

#include "game.h"
#include "main/draw_screen.h"
#include "prim.h"
#include "main/small_font.h"

struct TextColor
{
    u32 rgb : 24;
    u32 code : 8;
};

SmallFont* D_800C81CC = NULL;

inline TextColor MakeColor(u32 color)
{
    TextColor c;
    c.rgb = color;
    return c;
}

/* Sprite of 8x8 pixels */
class LetterPrim
{
public:
    u32 tag;
    PrimColor color;
    PrimXY xy;
    u16 uv;
    u16 clut;

    void Init(u8 newCode, u32 len)
    {
        tag = (len << 24) | 0xFFFFFF;
        color.code = newCode;
    }
    LetterPrim() { Init(0x74, 3); }
    void* operator new(size_t size, OrderTable* table)
    {
        u8* prim = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(prim + size);
        return prim;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Texture page of the letters */
class LetterPage
{
public:
    u32 tag;
    u32 code;

    LetterPage(s32 tpage, s32 isDithered, s32 isFlag8)
    {
        tag = 0x1FFFFFF;
        code = 0xE1000000 | (tpage & 0x9FF);
        if (isDithered)
        {
            code |= 0x200;
        }
        if (isFlag8)
        {
            code |= 0x4000;
        }
    }
    void* operator new(size_t size, OrderTable* table)
    {
        u8* prim = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(prim + size);
        return prim;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

inline u16 GetPage(u32 mode, u32 x, u32 y) { return (mode << 7) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6); }
inline u16 GetPalette(u32 x, u32 y) { return ((x >> 4) & 0x3F) | (y << 6); }

inline void SetFontUV(SmallFont* font, u8 u, u8 v)
{
    font->u = u;
    font->v = v;
}

SmallFont::SmallFont(u_long* image)
{
    TIM_IMAGE tim;

    D_800C81CC = this;
    OpenTIM(image);
    while (ReadTIM(&tim) == NULL)
    {
    }
    u32 n = tim.mode & 7;
    switch (n)
    {
    case 1:
        mode = n;
        break;
    case 0:
        mode = 0;
        break;
    case 2:
        mode = n;
        break;
    default:
        mode = 0;
        break;
    }
    if (tim.paddr != NULL)
    {
        LoadImage(tim.prect, tim.paddr);
        tpage = GetPage(mode, tim.prect->x, tim.prect->y);
        SetFontUV(this, (tim.prect->x & 0x3F) << (2 - mode), tim.prect->y);
    }
    if (tim.caddr != NULL)
    {
        tim.crect->w = 4;
        LoadImage(tim.crect, tim.caddr);
        clut = GetPalette(tim.crect->x, tim.crect->y);
    }
}

void func_8003EA64(SmallFont* font, OrderTable* table, s32 x, s32 y, u32 color, const char* string)
{
    const s8* text = (const s8*)string;
    RECT rect;
    u32 rgb = color & 0xFFFFFF;
    while (*text != 0)
    {
        if (*text > 0x20 && *text < 0x7F)
        {
            LetterPrim* prim = new (table) LetterPrim;
            prim->xy.Set(x, y);
            *(u32*)&prim->color = rgb | prim->color.code << 24;
            prim->clut = font->clut;
            s8 n = *text - 0x20;
            prim->uv = (font->u + (n & 0x1F) * 8) | (font->v + (n >> 5) * 8) << 8;
            prim->Add(table->GetTag(0));
        }
        x += 8;
        text++;
    }
    LetterPage* page = new (table) LetterPage(font->tpage, D_800C7654->IsDithered(), D_800C7654->IsDrawnOnScreen());
    page->Add(table->GetTag(0));
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/small_font", func_8003EA64);
}

void func_8003EC38(SmallFont* font, OrderTable* table, s32 pri, s32 x, s32 y, u32 color, const char* string)
{
    const s8* text = (const s8*)string;
    RECT rect;
    u32 rgb = color & 0xFFFFFF;
    while (*text != 0)
    {
        if (*text > 0x20 && *text < 0x7F)
        {
            LetterPrim* prim = new (table) LetterPrim;
            prim->xy.Set(x, y);
            *(u32*)&prim->color = rgb | prim->color.code << 24;
            prim->clut = font->clut;
            s8 n = *text - 0x20;
            prim->uv = (font->u + (n & 0x1F) * 8) | (font->v + (n >> 5) * 8) << 8;
            prim->Add(table->GetTag(pri));
        }
        x += 8;
        text++;
    }
    LetterPage* page = new (table) LetterPage(font->tpage, D_800C7654->IsDithered(), D_800C7654->IsDrawnOnScreen());
    page->Add(table->GetTag(pri));
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/small_font", func_8003EC38);
}
