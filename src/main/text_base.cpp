#pragma implementation "text_base.h"

#include "game.h"
#include "prim.h"
#include "main/text_base.h"

PrimUV D_800C88E4 = { 0, 0 }; /* place of the font in its page */
u16 D_800C88E8[4] = { 0, 0, 0, 0 }; /* palettes: each one shows another bit plane */
u16 D_800C88F0 = 0; /* texture page */
u16 D_800C88F2 = 0; /* color mode */
s16 D_800C88F4 = 0; /* letters in a column */
s16 D_800C88F6 = 0; /* letters in a row */
FontLetter* D_800C88F8 = NULL;
FontInfo* D_800C88FC = NULL;

void func_8003F240(FontInfo* info, FontLetter* letters, u_long* image)
{
    TIM_IMAGE tim;

    D_800C88FC = info;
    D_800C88F8 = letters;
    D_800C88F6 = 256 / info->width;
    D_800C88F4 = 256 / info->height;
    OpenTIM(image);
    while (ReadTIM(&tim) == NULL)
    {
    }
    u32 mode = tim.mode & 7;
    switch (mode)
    {
    case 1:
        D_800C88F2 = mode;
        break;
    case 0:
        D_800C88F2 = 0;
        break;
    case 2:
        D_800C88F2 = mode;
        break;
    default:
        D_800C88F2 = 0;
        break;
    }
    if (tim.paddr != NULL)
    {
        LoadImage(tim.prect, tim.paddr);
        D_800C88F0 = ((tim.prect->y & 0x100) >> 4) | ((tim.prect->x & 0x3C0) >> 6) | ((tim.prect->y & 0x200) << 2);
        D_800C88E4.Set(tim.prect->x, tim.prect->y);
    }
    if (tim.caddr != NULL)
    {
        LoadImage(tim.crect, tim.caddr);
        D_800C88E8[0] = getClut(tim.crect->x, tim.crect->y);
        D_800C88E8[1] = getClut(tim.crect->x, tim.crect->y + 1);
        D_800C88E8[2] = getClut(tim.crect->x, tim.crect->y + 2);
        D_800C88E8[3] = getClut(tim.crect->x, tim.crect->y + 3);
    }
}

TextBase::TextBase(s16 x, s16 y)
{
    s32 count;
    unk18 = 16;
    max = count = MAX_LETTERS;
    color = 7;
    length = 0;
    buffer = 0;
    changed = 0;
    flags = 0;
    brightness = 0x700;
    letters = NULL;
    letters = (TextLetter*)malloc3(MAX_LETTERS * sizeof(TextLetter));
    for (s32 i = 0; i < 2; i++)
    {
        polys[i] = new QuadPoly[count];
        shadows[i] = new QuadPoly[count];
        for (s32 n = 0; n < count; n++)
        {
            polys[i][n].ClearSemiTrans();
            polys[i][n].SetTPage(D_800C88F0);
            shadows[i][n].ClearSemiTrans();
            shadows[i][n].SetTPage(D_800C88F0);
        }
    }
}

void TextBase::func_8003F5B0()
{
    if (changed > 0)
    {
        if (changed == 2)
        {
            if (flags & eCentered)
            {
                drawPos.x = pos.x - (func_8003FD7C() >> 1);
            }
        }
        for (s32 i = 0; i < length; i++)
        {
            if (changed == 2)
            {
                func_8003FAC4(letters[i].no, letters[i].color, &polys[buffer][i], &shadows[buffer][i]);
            }
            else
            {
                polys[buffer][i] = polys[(s8)(buffer ^ 1)][i];
                shadows[buffer][i] = shadows[(s8)(buffer ^ 1)][i];
            }
        }
        changed--;
    }
}

inline void AddPoly(QuadPoly* poly, OrderTable* ot, s32 pri)
{
    u32* tag = ot->GetTag(pri);
    poly->Add(tag);
}

void TextBase::func_8003F898(OrderTable* ot, s32 pri)
{
    func_8003F5B0();
    for (s32 i = 0; i < length; i++)
    {
        AddPoly(&polys[buffer][i], ot, pri);
        AddPoly(&shadows[buffer][i], ot, pri);
    }
    buffer ^= 1;
}

s32 TextBase::func_8003F9C8(u8 code)
{
    FontLetter* font = D_800C88F8;
    s32 old = -1;
    s32 last = D_800C88FC->count - 1;
    s32 first = 0;
    s32 mid = last / 2;

    if (font[last].code < code || code < font[0].code)
    {
        return -1;
    }
    while (1)
    {
        if (font[mid].code == code) break;
        if (font[last].code == code) { mid = last; break; }
        if (font[first].code == code) { mid = first; break; }
        if (font[mid].code < code)
        {
            first = mid;
        }
        else
        {
            last = mid;
        }
        mid = first + (last - first) / 2;
        if (mid == old)
        {
            mid = -1;
            break;
        }
        old = mid;
    }
    return mid;
}

void TextBase::func_8003FAC4(s32 letter, s32 color, QuadPoly* poly, QuadPoly* shadow)
{
    FontLetter* font = D_800C88F8;
    s32 slant = 0;
    s32 plane = letter & 3;

    if (flags & eSlanted)
    {
        slant = D_800C88FC->width / 4;
        drawPos.x += slant;
    }
    FontInfo* info = D_800C88FC;
    s32 n = letter >> 2;
    s32 v = n / D_800C88F6;
    s32 u = n % D_800C88F6;
    s32 x = drawPos.x;
    s32 y = drawPos.y;
    s32 x1 = x + (D_800C88FC->width - 1);
    s32 y1 = y + (D_800C88FC->height - 1);

    poly->SetXY(x + slant, y, x - slant, y1, x1 + slant, y, x1 - slant, y1);
    shadow->SetXY(x + slant + 1, y + 1, x + 1 - slant, y1 + 1, x1 + slant + 1, y + 1, x1 + 1 - slant, y1 + 1);

    v *= D_800C88FC->height;
    v += (u8)D_800C88E4.v;
    u = u * D_800C88FC->width;
    s32 v1 = v + D_800C88FC->height - 1;
    s32 u1 = u + D_800C88FC->width - 1;
    poly->uv0.v = v;
    poly->uv1.v = v1;
    poly->uv2.v = v;
    poly->uv3.v = v1;
    poly->uv0.u = u;
    poly->uv1.u = u;
    poly->uv2.u = u1;
    poly->uv3.u = u1;
    poly->SetClut(D_800C88E8[plane]);
    shadow->SetUV(u, v, u, v1, u1, v, u1, v1);
    shadow->SetClut(D_800C88E8[plane]);
    poly->SetRGB(D_8001429C[color][0] * brightness >> 12, D_8001429C[color][1] * brightness >> 12,
                 D_8001429C[color][2] * brightness >> 12);
    shadow->SetRGB(0, 0, 0);
    drawPos.x += font[letter].width + 2;
    if (flags & eSlanted)
    {
        drawPos.x += slant;
    }
}
