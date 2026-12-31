#pragma implementation "message_box.h"
#include "main/message_box.h"
#include "text_tools.h"
#include <strings.h>

extern const char* D_800D039C; /* yes */
extern const char* D_800D03A0; /* no */

static const SVec2 charSize = { 16, 16 };
static const SVec2 textPlace = { 576, 256 }; /* in the video memory */
static const SVec2 boxMargin = { 8, 8 };
static const SVec2 textClut = { 576, 391 };

s32 D_800D03B0 = 0; /* number of boxes */

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

MessageBox::MessageBox(s32 newType, OrderTable* newOt, Task* parent, s32 id) : Task(parent, id, 2)
{
    ot = newOt;
    isClosed = 0;
    type = newType;
    line = 0;
    choice = 0;
    answer = -1;
    text = NULL;
    unk100 = 0;
    state = eHidden;
    time = 0;
    frame = 0;
    boxPos.x = 0;
    boxPos.y = 0;
    boxSize.x = 0;
    boxSize.y = 0;
    pos.x = 0;
    pos.y = 0;
    lineCount = 0;
    lineLength = 0;
    lines = NULL;
    no = ++D_800D03B0;
}

void MessageBox::func_800BEAAC()
{
    SVec2 clut;

    clut.Set(textClut.x, textClut.y);
    lines = (TextLine**)malloc3(lineCount * 4);

    s32 n = 0;
    while (1)
    {
        if (n >= lineCount)
        {
            break;
        }

        SVec2 place;

        place.x = textPlace.x;

        s32 y = charSize.GetY() * n;

        place.y = textPlace.y + y;
        lines[n] = new TextLine(place.x, place.y, lineLength);
        place.x = pos.x;
        place.y = pos.y + y;
        lines[n]->func_8003FF90(clut, place);
        lines[n]->func_8003FDDC();
        n++;
    }
}

inline MessageBox::~MessageBox()
{
    func_800BF9E4();
    D_800D03B0--;
}

inline void MessageBox::func_800BF9E4()
{
    if (lines != NULL)
    {
        for (s32 i = 0; i < lineCount; i++)
        {
            delete lines[i];
        }
        delete lines;
        lines = NULL;
        lineCount = 0;
    }
}

inline void MessageBox::func_800BF9D4()
{
    state = eClose;
    time = 0;
}

void MessageBox::func_800BEC2C(s32 x, s32 y, s32 newCount, s32 newLength, const char* const* newText, s32 newFlags)
{
    choice = 0;
    answer = -1;
    line = 0;
    pos.x = x;
    pos.y = y;
    flags = newFlags;
    text = newText;
    boxPos.x = x - boxMargin.x;
    boxPos.y = y - boxMargin.y;
    boxSize.x = -boxPos.x * 2;
    boxSize.y = newCount * charSize.y + boxMargin.y * 2;
    if (newCount != lineCount || newLength != lineLength)
    {
        func_800BF9E4();
        lineLength = newLength;
        lineCount = newCount;
        func_800BEAAC();
    }

    PrimXY xy[4];
    s16 left = boxPos.x;
    s16 top = boxPos.y;
    s16 right = boxPos.x + boxSize.x;
    s16 bottom = boxPos.y + boxSize.y;

    xy[0].Set(left, top);
    xy[1].Set(left, bottom);
    xy[2].Set(right, top);
    xy[3].Set(right, bottom);
    for (s32 i = 0; i < 2; i++)
    {
        box[i].SetColor0(0, 0, 0);
        box[i].SetColor1(32, 64, 32);
        box[i].SetColor2(0, 0, 0);
        box[i].SetColor3(64, 32, 32);
        box[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        box[i].SetSemiTrans();
        SetDrawTPage(&blend[i], 0, 1, 0x40);
    }

    Texture texture;

    texture.Load(0x2AF80030);

    QuadPoly* poly = &cursor[0];
    s16 w;
    s16 h;

    poly->SetTPage(texture.info->tpage);
    cluts[0] = texture.info->clut;
    cluts[1] = texture.info->clut + 64;
    poly->SetClut(cluts[0]);
    w = texture.GetWidth();
    h = texture.GetHeight();
    poly->SetUV0(texture.info->u, texture.info->v);
    poly->SetUV1(texture.info->u, texture.info->v + h);
    poly->SetUV2(texture.info->u + w, texture.info->v);
    poly->SetUV3(texture.info->u + w, texture.info->v + h);
    poly->SetRGB(128, 128, 128);
    cursor[0].ClearSemiTrans();
    cursor[1] = cursor[0];
    state = eOpen;
    time = 0;
}

void MessageBox::func_800BF0C4()
{
    PadManager* pad = D_800C7634;

    if (no == D_800D03B0)
    {
        for (s32 i = 0; i < lineCount; i++)
        {
            lines[i]->func_8003FDDC();
        }

        s32 isQuestion = 0;
        s32 rows = 0;
        s32 n = 0;
        s32 isEnd = 0;
        s32 isPage = 0;
        s32 isLast = 0;
        s32 last = line;

        while (1)
        {
            if (n >= lineCount)
            {
                break;
            }

            const char* string = text[line + n];

            if (string != NULL)
            {
                last = line + n;
                if (strcmp(string, "/n") == 0)
                {
                    isPage = 1;
                    break;
                }
                if (strcmp(string, "/yesno") == 0)
                {
                    s32 yesColor;
                    s32 noColor;

                    isQuestion = 1;
                    if (pad->pads->trigger & 0x8000)
                    {
                        choice = 0;
                    }
                    if (pad->pads->trigger & 0x2000)
                    {
                        choice = 1;
                    }
                    if (pad->pads->trigger & 0x40)
                    {
                        line = last + 1;
                        if (text[line] == NULL)
                        {
                            isEnd = 1;
                        }
                    }
                    if (choice == 0)
                    {
                        yesColor = 7;
                        noColor = 5;
                    }
                    else
                    {
                        yesColor = 5;
                        noColor = 7;
                    }
                    lines[n]->func_8003FDFC("   ", -1);
                    SetTextColor(lines[n], yesColor);
                    lines[n]->func_8003FDFC(D_800D039C, -1);
                    lines[n]->func_8003FDFC("   ", -1);
                    SetTextColor(lines[n], noColor);
                    lines[n]->func_8003FDFC(D_800D03A0, -1);
                    rows++;
                    break;
                }
                else
                {
                    SetTextColor(lines[n], 7);
                    lines[n]->func_8003FDFC(string, -1);
                    rows++;
                }
            }
            else
            {
                while (1)
                {
                    if (n >= lineCount)
                    {
                        break;
                    }
                    lines[n]->func_8003FDFC(" ", -1);
                    n++;
                }
                isLast = 1;
                break;
            }
            n++;
        }
        if (!isPage && !isLast && !isEnd && !isQuestion && rows == lineCount)
        {
            if (text[last + 1] != NULL)
            {
                isPage = 1;
            }
            else
            {
                isLast = 1;
            }
        }
        if (isPage)
        {
            func_800BF700(pos.x + charSize.x * (lineLength >> 1), pos.y + charSize.y * rows + (charSize.y >> 1) - 4, 16, 8);
            if (pad->pads->trigger & 0x40)
            {
                line = last + 1;
            }
        }
        if (isLast)
        {
            if (pad->pads->trigger & 0x40)
            {
                isEnd = 1;
            }
        }
        if (pad->pads->trigger & 0x20)
        {
            choice = 1;
            isEnd = 1;
        }
        if (isEnd)
        {
            answer = choice;
        }
        if (answer != -1)
        {
            time = 0;
            state++;
        }
        else
        {
            time++;
        }
    }

    s32 i = 0;

    while (1)
    {
        if (i >= lineCount)
        {
            break;
        }
        lines[i]->func_8003F898(ot, 0);
        i++;
    }
    func_800BF5EC(192);
}

void MessageBox::func_800BF5EC(s16 color)
{
    s32 buffer = frame & 1;

    box[buffer].SetColor0(color, color, color);
    box[buffer].SetColor1(color, color, color);
    box[buffer].SetColor2(color, color, color);
    box[buffer].SetColor3(color, color, color);
    box[buffer].Add(ot->GetTag(0));
    blend[buffer].Add(ot->GetTag(0));
}

void MessageBox::func_800BF700(s16 x, s16 y, s16 w, s16 h)
{
    PrimXY xy[4];
    s32 buffer = frame & 1;
    s32 down = 0;
    s32 n;

    if (frame % 12 < 8)
    {
        n = 0;
    }
    else
    {
        down = 2;
        n = 1;
    }
    xy[0].Set(x - (w >> 1), y - (h >> 1) + down);
    xy[1].Set(x - (w >> 1), y + (h >> 1) + down);
    xy[2].Set(x + (w >> 1), y - (h >> 1) + down);
    xy[3].Set(x + (w >> 1), y + (h >> 1) + down);

    cursor[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
    cursor[buffer].SetClut(cluts[n]);
    cursor[buffer].Add(ot->GetTag(0));
}

void MessageBox::func_800BF868(s32 isClosing)
{
    s32 times[2] = { 15, 5 };
    s16 part = (time << 12) / times[isClosing];
    s32 color = part * 224 >> 12;
    s16 shade = color;

    if (isClosing == 1)
    {
        shade = 224 - color;
    }
    func_800BF5EC(shade);
    if (time >= times[isClosing])
    {
        time = 0;
        state++;
    }
    else
    {
        time++;
    }
}

inline s32 MessageBox::Update()
{
    switch (state)
    {
    case eHidden:
        break;
    case eOpen:
        func_800BF868(0);
        break;
    case eTalk:
        func_800BF0C4();
        break;
    case eClose:
        func_800BF868(1);
        break;
    case eEnd:
        state = eHidden;
        time = 0;
        break;
    }
    frame++;
    return isClosed != 0 ? 2 : 0;
}
