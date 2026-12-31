#pragma implementation
#include "main/caption.h"

const SVec2 D_800189AC = { 16, 16 }; /* size of a line */
const SVec2 D_800189B0 = { 576, 288 }; /* place of the texture */
const SVec2 D_800189B4 = { 16, 8 }; /* border */
const SVec2 D_800189B8 = { 576, 480 }; /* place of the palette */
const CaptionTime D_800189BC = { 15, 10 };

void Caption::func_8008ECBC(s32 newX, s32 newY, s32 newCount, s32 newLength, const char** newLines, s32 newDuration)
{
    s32 i;
    SVec2 texture;
    SVec2 pos;
    SVec2 size;
    SVec2 min;
    SVec2 max;

    x = newX;
    y = newY;
    count = newCount;
    lines = newLines;
    duration = newDuration;
    length = newLength;
    clut.Set(D_800189B8.x, D_800189B8.y);
    min.Set(0x7FFF, 0x7FFF);
    max.Set(-0x8000, -0x8000);
    texts = (TextLine**)malloc3(count * sizeof(TextLine*));
    for (i = 0; i < count; i++)
    {
        pos.Set(newX, newY + D_800189AC.y * i);
        texture.x = D_800189B0.x;
        texture.y = D_800189B0.y + D_800189AC.y * i;
        texts[i] = new TextLine(texture.x, texture.y, length);
        texts[i]->func_8003FF90(clut, pos);
        texts[i]->func_8003FDDC();

        TextLine* text = texts[i];
        text->color = 7;
        text->changed = 2;
        if (flags & eCentered)
        {
            texts[i]->flags |= TextBase::eCentered;
        }
        texts[i]->func_8003FDFC(lines[i], -1);
        size.x = texts[i]->func_8003FD7C();
        size.y = D_800189AC.y * (i + 1);
        if (flags & eCentered)
        {
            pos.x -= (size.x >> 1);
        }
        if (min.x > pos.x)
        {
            min.x = pos.x;
        }
        if (min.y > pos.y)
        {
            min.y = pos.y;
        }
        if (max.x < size.x)
        {
            max.x = size.x;
        }
        if (max.y < size.y)
        {
            max.y = size.y;
        }
    }
    if (flags & eFitText)
    {
        left = min.x - D_800189B4.x;
        top = min.y - D_800189B4.y;
        width = max.x + D_800189B4.x * 2;
        height = max.y + D_800189B4.y * 2;
    }
    else
    {
        left = newX - D_800189B4.x;
        top = newY - D_800189B4.y;
        width = newLength * D_800189AC.x + D_800189B4.x * 2;
        height = newCount * D_800189AC.y + D_800189B4.y * 2;
    }

    PrimXY xy[4];
    s16 x0 = left;
    s16 y0 = top;
    s16 x1 = left + width;
    s16 y1 = top + height;

    xy[0].Set(x0, y0);
    xy[1].Set(x0, y1);
    xy[2].Set(x1, y0);
    xy[3].Set(x1, y1);
    for (s32 j = 0; j < 2; j++)
    {
        polys[j].SetColor0(0, 0, 0);
        polys[j].SetColor1(0x30, 0x50, 0x30);
        polys[j].SetColor2(0, 0, 0);
        polys[j].SetColor3(0x50, 0x30, 0x30);
        polys[j].SetXY(xy);
        polys[j].SetSemiTrans();
        SetDrawTPage(&modes[j], 0, 1, 0x40);
    }
    step = 1;
}

s32 Caption::Update()
{
    if (D_800C74CC != id || state != 0)
    {
        return 2;
    }
    if (!(flags & eForever))
    {
        if (time >= duration + D_800189BC.fadeIn + D_800189BC.fadeOut)
        {
            state = 1;
        }
    }

    s16 scale;
    s16 color;

    if (time < D_800189BC.fadeIn)
    {
        scale = (time << 12) / D_800189BC.fadeIn;
        color = scale * 3 >> 6;
    }
    else if (time < duration + D_800189BC.fadeIn)
    {
        color = 0xC0;
        scale = 0x1000;
    }
    else if (time < duration + D_800189BC.fadeIn + D_800189BC.fadeOut)
    {
        s16 n = (time - (duration + D_800189BC.fadeIn) << 12) / D_800189BC.fadeOut;

        color = 0xC0 - (n * 3 >> 6);
        scale = 0x1000 - n;
    }
    else
    {
        scale = 0;
        color = 0;
    }
    func_8008F47C(scale);
    func_8008F5E4();
    func_8008F34C(color);
    time++;
    return 0;
}

inline void AddMode(u32* tag, DR_TPAGE* mode)
{
    addPrim(tag, mode);
}

void Caption::func_8008F34C(s16 color)
{
    if (!(flags & eNoPanel))
    {
        s32 no = time & 1;

        polys[no].SetColor0(color, color, color);
        polys[no].SetColor1(color, color, color);
        polys[no].SetColor2(color, color, color);
        polys[no].SetColor3(color, color, color);
        polys[no].Add(ot->GetTag(0));

        AddMode(ot->GetTag(0), &modes[no]);
    }
}

void Caption::func_8008F47C(s16 scale)
{
    const u16 source[16] = {0x0000, 0x001F, 0x03E0, 0x03FF, 0x7C00, 0x2108, 0x7FE0, 0x7FFF, 0x8000, 0x801F, 0x83E0, 0x83FF, 0xFC00,
        0xA108, 0xFFE0, 0xFFFF};
    s32 i;

    i = 0;
    do
    {
        u16 c = source[i];
        s32 r = (c & 0x1F) * scale;
        s32 g = (c >> 5 & 0x1F) * scale;
        s32 b = (c >> 10 & 0x1F) * scale;
        s32 r1 = r >> 12 & 0x1F;
        s32 g1 = (g >> 12 & 0x1F) << 5;
        s32 b1 = (b >> 12 & 0x1F) << 10;
        colors[i] = r1 | (b1 | g1) | (c & 0x8000);
        i++;
    } while (i < 16);
    texts[0]->func_8003FDD4(clut, colors, 0);
}

void Caption::func_8008F5E4()
{
    s32 i = 0;

    while (1)
    {
        if (i >= count)
        {
            break;
        }
        texts[i]->func_8003F898(ot, 0);
        i++;
    }
}

void Caption::func_8008F648()
{
    if (texts != NULL)
    {
        for (s32 i = 0; i < count; i++)
        {
            delete texts[i];
        }
        if (texts != NULL)
        {
            free3(texts);
        }
        texts = NULL;
    }
    step = 3;
}

Caption::~Caption()
{
    func_8008F648();
    D_800C74C8 = 0;
    if (D_800C74CC != 0)
    {
        D_800C74D0++;
    }
}

Caption::Caption(s32 newX, s32 newY, s32 newCount, s32 newLength, const char** newLines, s32 newDuration, s32 newFlags, OrderTable* newOt,
Task* parent, u32 taskId)
    : Task(parent, taskId, eEnabled)
{
    id = ++D_800C74CC;
    D_800C74C8 = 1;
    ot = newOt;
    state = 0;
    flags = newFlags;
    step = 0;
    unk30 = 0;
    time = 0;
    func_8008ECBC(newX, newY, newCount, newLength, newLines, newDuration);
}
