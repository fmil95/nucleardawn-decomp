#pragma implementation "message_window.h"
#include "common.h"
#include "main/message_window.h"
#include "text_tools.h"
#include "main/save_menu.h"

const char* D_800CE250 = "\202m\202\225\202\203\202\214\202\205\202\201\202\222\202c\202\201\202\227\202\216\201^";

const char* D_800CE254[15] = {
    "\202m\202\205\202\227\201@\202\204\202\201\202\224\202\201",
    "\202b\202\201\202\222\202P\202T",
    "\202b\202\201\202\222\202P\202R",
    "\202b\202\201\202\222\202P\202P",
    "\202b\202\201\202\222\202P\202O",
    "\202b\202\201\202\222\202U",
    "\202b\202\201\202\222\202S",
    "\202b\202\201\202\222\202R",
    "\202b\202\201\202\222\202P",
    "\202e\201D\202s\202\222\202\201\202\211\202\216",
    "\202b\202\210\202\225\202\222\202\203\202\210",
    "\202b\202\201\202\222\202U",
    "\202r\202\203\202\205\202\216\202\201\202\222\202\211\202\217\202r",
    "\202r\202\220\202\205\202\203\202\211\202\201\202\214",
    "\202b\202\201\202\222\202X",
};

/* For the window */
inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

/* The part of the stage that has the lock of the controls */
class Lock
{
public:
    u16 func_800694C0(s32 button); /* pressed */
};

extern s32 D_800C74CC; /* number of the last window */
extern s32 D_800C74D0; /* closed windows */
extern Lock* D_800CA40C;
extern const char* D_800D039C; /* yes */
extern const char* D_800D03A0; /* no */

static const SVec2 charSize = { 16, 16 };
static const SVec2 textPlace = { 576, 256 }; /* in the video memory */
static const SVec2 textClut = { 576, 391 };
static const SVec2 textPos = { -128, 64 };
static const SVec2 boxMargin = { 48, 8 };
static const SVec2 shades[2] = { { 224, 0 }, { 224, 32 } }; /* box, screen */
static const s32 fadeTimes[2] = { 15, 5 };

void MessageWindow::func_800963C4(s32 newMode, s32 newShadeType, const char** newText, s32 newWait, OrderTable* newOt, s32 newPri, s32 newLineCount)
{
    SVec2 clut;

    mode = newMode;
    shadeType = newShadeType;
    flags = 0;
    answer = 0;
    text = newText;
    state = eStart;
    time = 0;
    frame = 0;
    line = 0;
    ot = newOt;
    pri = newPri;
    lineCount = newLineCount;
    clut.Set(textClut.x, textClut.y);

    s32 up = (lineCount - 2) * charSize.GetY();

    pos.x = textPos.x;
    pos.y = textPos.y - up;
    lines = (TextLine**)malloc3(lineCount * 4);

    s32 n = 0;
    while (1)
    {
        if (n >= lineCount)
        {
            break;
        }

        SVec2 place;
        s32 y = charSize.GetY() * n;

        place.x = textPlace.x;
        place.y = textPlace.y + y;
        lines[n] = new TextLine(place.x, place.y, 15);
        place.x = pos.x;
        place.y = pos.y + y;
        lines[n]->func_8003FF90(clut, place);
        n++;
    }

    PrimXY xy[4];
    s16 x = pos.x - boxMargin.x;
    s16 y = pos.y - boxMargin.y;
    s16 right = -x;

    xy[0].Set(x, y);
    xy[1].Set(x, 120);
    xy[2].Set(right, y);
    xy[3].Set(right, 120);
    s32 i = 0;
    while (1)
    {
        if (i >= 2)
        {
            break;
        }
        box[i].SetColor0(0, 0, 0);
        box[i].SetColor1(48, 80, 48);
        box[i].SetColor2(0, 0, 0);
        box[i].SetColor3(48, 80, 48);
        box[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        box[i].SetSemiTrans();
        SetDrawTPage(&blend[i], 0, 1, 0x40);
        i++;
    }
    xy[0].Set(WIDE_X(-160), -120);
    xy[1].Set(WIDE_X(-160), 120);
    xy[2].Set(WIDE_X(160), -120);
    xy[3].Set(WIDE_X(160), 120);
    s32 j = 0;
    while (1)
    {
        if (j >= 2)
        {
            break;
        }
        screen[j].SetXY(xy[0], xy[1], xy[2], xy[3]);
        screen[j].SetSemiTrans();
        j++;
    }

    Texture texture;

    texture.Load(0x2AF80030);
    if (texture.info != NULL)
    {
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
    }
    cursor[0].SetRGB(128, 128, 128);
    cursor[0].ClearSemiTrans();
    cursor[1] = cursor[0];
    wait = newWait;
    waited = 0;
    id = ++D_800C74CC;
    D_800C7634->func_8002E2C4();
}

MessageWindow::~MessageWindow()
{
    if (mode == eLockPlayer)
    {
        D_800CA2E4->unk260->unk1D4 &= ~0x100;
    }
    for (s32 i = 0; i < lineCount; i++)
    {
        delete lines[i];
    }
    if (lines != NULL)
    {
        free3(lines);
    }
    if (D_800C74CC != 0)
    {
        D_800C74D0++;
    }
}

s32 MessageWindow::Update()
{
    s32 result = 0;

    if (D_800C74CC != id)
    {
        return 2;
    }
    if (mode == eLockPlayer)
    {
        D_800CA2E4->unk260->unk1FC = 20;
        if (CanLockPlayer())
        {
            D_800CA2E4->func_80063B0C(-1, 0, 3);
        }
    }
    switch (state)
    {
    case eStart:
        state = eOpen;
        time = 0;
        break;
    case eOpen:
        func_80097530(0);
        break;
    case eTalk:
        func_80096BD8();
        break;
    case eClose:
        func_80097530(1);
        break;
    }
    frame++;
    if (state >= eEnd)
    {
        result = 2;
    }
    return result;
}

void MessageWindow::func_80096BD8()
{
    s32 isEnd = 0;
    PadManager* pad = D_800C7634;
    s32 isYes;
    s32 isNo;
    s32 isOk;
    s32 isCancel;

    if (D_800CA40C != NULL)
    {
        isYes = D_800CA40C->func_800694C0(2) != 0;
        isNo = D_800CA40C->func_800694C0(3) != 0;
        isOk = D_800CA40C->func_800694C0(15) != 0;
        isCancel = D_800CA40C->func_800694C0(16) != 0;
    }
    else
    {
        u32 trigger = pad->pads->trigger;

        isYes = trigger >> 15;
        isNo = trigger >> 13;
        isNo &= 1;
        isOk = trigger >> 6;
        isOk &= 1;
        isCancel = trigger >> 5;
        isCancel &= 1;
    }

    for (s32 j = 0; j < lineCount; j++)
    {
        lines[j]->func_8003FDDC();
    }

    s32 isNext = 0;

    if (mode == eTimed)
    {
        isNext = waited >= wait;
    }
    if (isOk)
    {
        isNext = 1;
    }

    s32 isPage = 0;
    s32 isQuestion = 0;
    s32 rows = 0;
    s32 i = 0;
    s32 last = line;

    while (1)
    {
        if (i >= lineCount)
        {
            break;
        }

        s32 n = i + line;
        const char* string = text[n];

        if (string != NULL)
        {
            last = n;
            if (strcmp(string, "/n") == 0)
            {
                isPage = 1;
                break;
            }
            if (strcmp(string, "/yesno") == 0)
            {
                isQuestion = 1;
                if (isYes)
                {
                    answer = 0;
                }
                if (isNo)
                {
                    answer = 1;
                }
                if (isNext)
                {
                    line = last + 1;
                    break;
                }

                s32 yesColor;
                s32 noColor;

                if (answer == 0)
                {
                    yesColor = 7;
                    noColor = 5;
                }
                else
                {
                    yesColor = 5;
                    noColor = 7;
                }
                lines[i]->func_8003FDFC("   ", -1);
                SetTextColor(lines[i], yesColor);
                lines[i]->func_8003FDFC(D_800D039C, -1);
                lines[i]->func_8003FDFC("   ", -1);
                SetTextColor(lines[i], noColor);
                lines[i]->func_8003FDFC(D_800D03A0, -1);
                rows++;
            }
            else
            {
                SetTextColor(lines[i], 7);
                lines[i]->func_8003FDFC(string, -1);
                rows++;
            }
        }
        else
        {
            while (1)
            {
                if (i >= lineCount)
                {
                    break;
                }
                lines[i]->func_8003FDFC(" ", -1);
                i++;
            }
            break;
        }
        i++;
    }
    if (!isPage && !isQuestion && text[last + 1] != NULL)
    {
        isPage = 1;
    }
    i = 0;
    while (1)
    {
        if (i >= lineCount)
        {
            break;
        }
        lines[i]->func_8003F898(ot, pri);
        i++;
    }
    if (isPage == 1)
    {
        func_800973C8(pos.x + charSize.x * 7, pos.y + charSize.y * rows + (charSize.y >> 1) - 4, 16, 8);
        if (waited < 0x7FFFFFFF)
        {
            waited++;
        }
        if (isNext)
        {
            if (text[last + 1] != NULL)
            {
                line = last + 1;
            }
            waited = 0;
        }
    }
    else if (!isQuestion && !isPage)
    {
        if (waited < 0x7FFFFFFF)
        {
            waited++;
        }
        if (isNext)
        {
            line = last + 1;
        }
    }
    if (text[line] == NULL)
    {
        isEnd = 1;
    }
    if (!(flags & LINE_NOSKIP))
    {
        if (isCancel)
        {
            answer = 1;
            isEnd = 1;
        }
    }
    func_80097194(shades[shadeType].x, shades[shadeType].y);
    if (isEnd == 1)
    {
        time = 0;
        state++;
    }
    else
    {
        time++;
    }
}

void MessageWindow::func_80097194(s16 boxColor, s16 screenColor)
{
    s32 buffer = frame & 1;

    if (boxColor != 0)
    {
        box[buffer].SetColor0(boxColor / 2, boxColor / 2, boxColor / 2);
        box[buffer].SetColor1(boxColor, boxColor, boxColor);
        box[buffer].SetColor2(boxColor / 2, boxColor / 2, boxColor / 2);
        box[buffer].SetColor3(boxColor, boxColor, boxColor);
        box[buffer].Add(ot->GetTag(pri));
    }
    if (screenColor != 0)
    {
        screen[buffer].SetColor0(screenColor, screenColor, screenColor);
        screen[buffer].SetColor1(screenColor, screenColor, screenColor);
        screen[buffer].SetColor2(screenColor, screenColor, screenColor);
        screen[buffer].SetColor3(screenColor, screenColor, screenColor);
        screen[buffer].Add(ot->GetTag(pri));
    }
    if (boxColor != 0 || screenColor != 0)
    {
        blend[buffer].Add(ot->GetTag(pri));
    }
}

void MessageWindow::func_800973C8(s16 x, s16 y, s16 w, s16 h)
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

void MessageWindow::func_80097530(s32 isClosing)
{
    s32 length = fadeTimes[isClosing];
    s16 part = (time << 12) / length;
    s32 boxPart = (shades[shadeType].x * part) >> 12;
    s32 screenPart = (shades[shadeType].y * part) >> 12;
    s16 boxColor = boxPart;
    s16 screenColor = screenPart;

    if (isClosing == 1)
    {
        boxColor = shades[shadeType].x - boxPart;
        screenColor = shades[shadeType].y - screenPart;
    }
    func_80097194(boxColor, screenColor);
    if (time >= length)
    {
        time = 0;
        state++;
    }
    else
    {
        time++;
    }
}

inline MessageWindow::MessageWindow(s32 mode, s32 shadeType, const char** text, s32 wait, OrderTable* ot, s32 pri)
{
    func_80097620(mode, shadeType, text, wait, ot, pri);
}

inline void MessageWindow::func_80097620(s32 mode, s32 shadeType, const char** text, s32 wait, OrderTable* ot, s32 pri)
{
    func_800963C4(mode, shadeType, text, wait, ot, pri, 2);
}
