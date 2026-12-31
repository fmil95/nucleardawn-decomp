#include "gl_28/roll.h"

static const SVec2 D_800E3B30 = { 16, 16 };        /* character size */
static const SVec2 D_800E3B34 = { 0x240, 0x100 };  /* texture position */
static const SVec2 D_800E3B38 = { 0x240, 0x187 };  /* clut position */
static const SVec2 D_800E3B3C = { 0, 0xB0 };
static const SVec2 D_800E3B40 = { 0x140, 0x40 };   /* size of the text area */
static const SVec2 D_800E3B44 = { -0x78, -0x20 };  /* position of the text */
static const s16 D_800E3B48[2][2] = { { 0xA0, 0 }, { 0x10, 0x20 } };
static const s32 D_800E3B50[2] = { 15, 5 };        /* fade in and out time */

TextRoll::TextRoll(s32 a, s32 colorNo, const char** lines, s32 duration, Task* parent, s32 id)
    : Task(parent, id, 2),
      viewport(1, D_800E3B3C.x, D_800E3B3C.y, D_800E3B3C.x, D_800E3B3C.y + 240, D_800E3B40.x, D_800E3B40.y),
      ot(0, 0x80, 10, 0x10, 0x100)
{
    viewport.SetMode(2);
    viewport.SetColor(0x20, 0x80, 0x80);
    viewport.SetPri(2);
    Init(a, colorNo, lines, duration);
}

void TextRoll::Init(s32 a, s32 ncolorNo, const char** nlines, s32 nduration)
{
    unk28 = a;
    colorNo = ncolorNo;
    lines = nlines;
    state = 0;
    timer = 0;
    frame = 0;
    duration = nduration - D_800E3B50[0] - D_800E3B50[1];
    if (duration <= 0)
    {
        duration = 1;
    }
    lineCount = 0;
    for (const char** p = lines; *p != NULL; p++)
    {
        lineCount++;
    }
    speed = ((lineCount + 1) * (D_800E3B30.GetY() + 4) << 12) / duration;
    scroll = 0;

    SVec2 v[4];
    SVec2 clut;
    clut.Set(D_800E3B38.x, D_800E3B38.y);
    texts = (TextLine**)malloc3(sizeof(TextLine*) * 5);
    for (s32 i = 0; i < 5; i++)
    {
        s32 height = D_800E3B30.GetY();
        SVec2 pos;
        pos.x = D_800E3B34.x;
        pos.y = D_800E3B34.y + height * i;
        texts[i] = new TextLine(pos.x, pos.y, 15);
        pos.x = D_800E3B44.x;
        pos.y = D_800E3B44.y + (height + 4) * i;
        texts[i]->func_8003FF90(clut, pos);
    }

    {
        s16 left = WIDE_X(-(D_800E3B40.x / 2));
        s16 top = -(D_800E3B40.y / 2);
        s16 right = left + WIDE_W(D_800E3B40.x);
        s16 end = top + D_800E3B40.y;
        SetRect(v[0], v[1], v[2], v[3], left, top, right, end);
        for (s32 i = 0; i < 2; i++)
        {
            shade[i].SetXY(v[0], v[1], v[2], v[3]);
            shade[i].SetSemiTrans();
            SetDrawTPage(&fadeMode[i], 0, 1, 0x40);
        }
    }
    {
        s16 left = WIDE_X(-(D_800E3B40.x / 2));
        s16 top = -(D_800E3B40.y / 2);
        s16 right = left + WIDE_W(D_800E3B40.x);
        s16 end = top + D_800E3B30.y;
        SetRect(v[0], v[1], v[2], v[3], left, top, right, end);
        for (s32 i = 0; i < 2; i++)
        {
            edges[0][i].SetXY(v[0], v[1], v[2], v[3]);
            edges[0][i].SetSemiTrans();
            SetDrawTPage(&edgeMode[0][i], 0, 1, 0x40);
        }
    }
    {
        s16 left = WIDE_X(-(D_800E3B40.x / 2));
        s16 bottom = D_800E3B40.y / 2;
        s16 right = left + WIDE_W(D_800E3B40.x);
        s16 end = D_800E3B30.y * 2 - bottom;
        SetRect(v[0], v[1], v[2], v[3], left, bottom, right, end);
        for (s32 i = 0; i < 2; i++)
        {
            edges[1][i].SetXY(v[0], v[1], v[2], v[3]);
            edges[1][i].SetSemiTrans();
            SetDrawTPage(&edgeMode[1][i], 0, 1, 0x40);
        }
    }
    {
        v[0].Set(WIDE_X(-160), -120);
        v[1].Set(WIDE_X(-160), 120);
        v[2].Set(WIDE_X(160), -120);
        v[3].Set(WIDE_X(160), 120);
        for (s32 i = 0; i < 2; i++)
        {
            fade[i].SetXY(v[0], v[1], v[2], v[3]);
            fade[i].SetSemiTrans();
        }
    }
}

inline void DrawLine(TextLine* line, OrderTable* ot) { line->func_8003F898(ot, 1); }

void TextRoll::Scroll()
{
    s32 done = 0;
    s32 i;

    for (i = 0; i < 5; i++)
    {
        texts[i]->func_8003FDDC();
    }

    s32 top = scroll / (D_800E3B30.GetY() + 4) >> 12;
    s32 y = -((scroll >> 12) % (D_800E3B30.GetY() + 4));
    for (i = 0; i < 5; i++)
    {
        s32 no = top + i;
        if (no < lineCount)
        {
            if (lines[no] != NULL)
            {
                const char* text = lines[no];
                SetTextPos(texts[i], D_800E3B44.x, D_800E3B44.y + y);
                if (strcmp(text, "/n") != 0)
                {
                    s32 level = y + 8;
                    if (level < 0)
                    {
                        level = 0;
                    }
                    else if (level >= 16)
                    {
                        level = 15;
                    }
                    SetTextColor(texts[i], 15);
                    texts[i]->brightness = level * 256 + 256;
                    texts[i]->func_8003FDFC(text, -1);
                }
            }
        }
        y += 4 + D_800E3B30.GetY();
    }
    for (i = 0; i < 5; i++)
    {
        DrawLine(texts[i], &ot);
    }
    scroll += speed;
    DrawFade(D_800E3B48[colorNo][0], D_800E3B48[colorNo][1]);
    if (top >= lineCount + 1)
    {
        done = 1;
    }
    if (done == 1)
    {
        state++;
        timer = 0;
    }
    else
    {
        timer++;
    }
}

void TextRoll::DrawFade(s16 shadeLevel, s16 fadeLevel)
{
    s32 buffer = frame & 1;

    if (shadeLevel != 0)
    {
        shade[buffer].SetColor0(0, 0, 0);
        shade[buffer].SetColor1(shadeLevel, shadeLevel, shadeLevel);
        shade[buffer].SetColor2(0, 0, 0);
        shade[buffer].SetColor3(shadeLevel, shadeLevel, shadeLevel);
        ot.Add(1, &shade[buffer]);
    }
    if (fadeLevel != 0)
    {
        fade[buffer].SetColor0(fadeLevel, fadeLevel, fadeLevel);
        fade[buffer].SetColor1(fadeLevel, fadeLevel, fadeLevel);
        fade[buffer].SetColor2(fadeLevel, fadeLevel, fadeLevel);
        fade[buffer].SetColor3(fadeLevel, fadeLevel, fadeLevel);
        ot.Add(1, &fade[buffer]);
    }
    if (shadeLevel != 0 || fadeLevel != 0)
    {
        ot.Add(1, &fadeMode[buffer]);
    }
}

void TextRoll::Fade(s32 out)
{
    s32 length = D_800E3B50[out];
    s16 rate = (timer << 12) / length;
    s16 shadeLevel = D_800E3B48[colorNo][0] * rate >> 12;
    s16 fadeLevel = D_800E3B48[colorNo][1] * rate >> 12;

    if (out == 1)
    {
        shadeLevel = D_800E3B48[colorNo][0] - shadeLevel;
        fadeLevel = D_800E3B48[colorNo][1] - fadeLevel;
    }
    DrawFade(shadeLevel, fadeLevel);
    if (timer >= length)
    {
        state++;
        timer = 0;
    }
    else
    {
        timer++;
    }
}

s32 TextRoll::Update()
{
    s32 result = 0;

    switch (state)
    {
    case 0:
        state = 1;
        break;
    case 1:
        Fade(0);
        break;
    case 2:
        Scroll();
        break;
    case 3:
        Fade(1);
        break;
    }
    if (state < 3 && (D_800C7634->pads[0].trigger & 0x800))
    {
        state = 3;
    }
    frame++;
    if (state >= 4)
    {
        result = 2;
    }
    return result;
}

TextRoll::~TextRoll()
{
    for (s32 i = 0; i < 5; i++)
    {
        delete texts[i];
    }
    if (texts != NULL)
    {
        free3(texts);
    }
}
