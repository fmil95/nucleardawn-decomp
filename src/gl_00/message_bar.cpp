#include "gl_00/message_bar.h"
#include "gl_00/print_camera.h"

/* The text goes on at this line after a button */
#define WAIT_FOR_BUTTON(no)       \
    do                            \
    {                             \
        D_800CDEA0->hasNext = 1;  \
        D_800CDEA0->line = (no);  \
    } while (0)

inline void Print(TextLine* line, const char* text, s32 color)
{
    line->func_8003FDFC(text, color);
}

MessageBar::MessageBar(Task* parent) : Task(parent, 0, 2)
{
    waitTime = 7;
    answer = 0;
    message = 0;
    line = 0;
    time = 0;
    unk28 = 0;
    isEvent = 0;
    markerOn = 0;
    markerTime = 0;
    texts = NULL;
    window = NULL;

    SVec2 pos;
    SVec2 clut;
    clut.x = 0x240;
    clut.y = 0x187;
    texts = (TextLine**)malloc3(sizeof(TextLine*) * LINES);
    for (s32 i = 0; i < LINES; i++)
    {
        pos.x = 0x240;
        pos.y = 0x1A0 + i * 16;
        texts[i] = new TextLine(pos.x, pos.y, 15);
        pos.x = -132;
        pos.y = 60 + i * 16;
        texts[i]->func_8003FF90(clut, pos);
        texts[i]->func_8003FDDC();
    }

    Texture icon;
    icon.Load(0x2AF80030);
    texture = icon;
    QuadPoly* poly = marker;
    poly->SetTPage(icon.info->tpage);
    poly->SetClut(icon.info->clut);
    s32 w = icon.GetWidth();
    s32 h = icon.GetHeight();
    SetUV0(poly, icon.info->u, icon.info->v);
    SetUV1(poly, icon.info->u, icon.info->v + h);
    SetUV2(poly, icon.info->u + w, icon.info->v);
    SetUV3(poly, icon.info->u + w, icon.info->v + h);
    poly->SetRGB(128, 128, 128);
    poly->ClearSemiTrans();
    marker[1] = marker[0];
}

void MessageBar::Show()
{
    if (D_800CDEA0->hasNext)
    {
        DrawMarker(-20, 98, 16, 8);
    }
    s16 redraw = D_800CDEA0->redraw;
    s16 newMessage = D_800CDEA0->message;
    s16 newItem = D_800CDEA0->item;
    if (answer != D_800CDEA0->answer || message != newMessage || item != newItem || redraw != 0)
{
        answer = D_800CDEA0->answer;
        message = D_800CDEA0->message;
        item = D_800CDEA0->item;
        D_800CDEA0->redraw = 0;

        s32 colors[2][2] = { { 7, 5 }, { 5, 7 } };

        texts[0]->func_8003FDDC();
        texts[1]->func_8003FDDC();
        const char* const* lines;
        const char* const* name;
        switch (D_800CDEA0->message)
    {
        case 1:
            lines = D_8010E754[27];
            texts[0]->func_8003FDFC(lines[0], 7);
            lines = D_8010E754[28];
            texts[1]->func_8003FDFC(lines[0], colors[answer][0]);
            lines = D_8010E754[29];
            Print(texts[1], lines[0], colors[answer][1]);
            break;
        case 2:
            ShowText();
            break;
        case 3:
            ShowLines(D_8010E754[1]);
            break;
        case 4:
            ShowLines(D_8010E754[23]);
            break;
        case 5:
            ShowDiscard();
            break;
        case 6:
            if (D_800CDEA0->item != 255)
            {
                name = D_8010E7D8[D_800CDEA0->item];
                texts[0]->func_8003FDFC(name[0], 7);
            }
            else
            {
                texts[0]->func_8003FDDC();
                texts[1]->func_8003FDDC();
            }
            break;
        case 7:
            ShowCheck();
            break;
        case 8:
            ShowLines(D_8010E754[3]);
            break;
        case 26:
            ShowLines(D_8010E754[4]);
            break;
        case 9:
            ShowLines(D_8010E754[5]);
            break;
        case 10:
            ShowGive();
            break;
        case 12:
            name = D_8010E7D8[(u16)D_800C5640->func_8001CD34(138) >> 8];
            lines = D_8010E754[22];
            texts[0]->func_8003FDFC(lines[0], 7);
            texts[1]->func_8003FDFC(name[0], 2);
            texts[1]->func_8003FDFC(".", 7);
            break;
        case 13:
            ShowItem();
            break;
        case 14:
            name = D_8010E7D8[D_800CDEA0->item];
            texts[0]->func_8003FDFC(name[0], 2);
            lines = D_8010E754[7];
            texts[1]->func_8003FDFC(lines[0], 7);
            lines = D_8010E754[30];
            texts[1]->func_8003FDFC(lines[0], colors[answer][0]);
            lines = D_8010E754[31];
            Print(texts[1], lines[0], colors[answer][1]);
            break;
        case 15:
            ShowLines(D_8010E754[8]);
            break;
        case 16:
            ShowLines(D_8010E754[25]);
            break;
        case 17:
            ShowLines(D_8010E754[26]);
            break;
        case 18:
            name = D_8010E7D8[D_800CDEA0->item];
            lines = D_8010E754[10];
            texts[0]->func_8003FDFC(lines[0], 7);
            texts[1]->func_8003FDFC(name[0], 7);
            texts[1]->func_8003FDFC(".", 7);
            break;
        case 19:
            name = D_8010E7D8[D_800CDEA0->item];
            lines = D_8010E754[11];
            texts[0]->func_8003FDFC(lines[0], 7);
            texts[1]->func_8003FDFC(name[0], 7);
            texts[1]->func_8003FDFC(".", 7);
            break;
        case 20:
            name = D_8010E7D8[D_800CDEA0->item];
            lines = D_8010E754[0];
            texts[0]->func_8003FDFC(lines[0], 7);
            texts[1]->func_8003FDFC(name[0], 7);
            texts[1]->func_8003FDFC(".", 7);
            break;
        case 21:
            name = D_8010E7D8[D_800CDEA0->item];
            lines = D_8010E754[14];
            texts[0]->func_8003FDFC(lines[0], 7);
            texts[1]->func_8003FDFC(name[0], 7);
            texts[1]->func_8003FDFC(".", 7);
            break;
        case 22:
            lines = D_8010E754[12];
            texts[0]->func_8003FDFC(lines[0], 7);
            texts[1]->func_8003FDFC(lines[1], 7);
            break;
        case 23:
            lines = D_8010E754[15];
            texts[0]->func_8003FDFC(lines[0], 7);
            break;
        case 24:
            ShowLines(D_8010E754[2]);
            break;
        case 25:
            ShowLines(D_8010E754[13]);
            break;
        case 27:
            ShowLines(D_8010E754[6]);
            break;
        case 28:
            ShowLines(D_8010E754[24]);
            break;
        case 29:
            /* "Can not save." */
            texts[0]->func_8003FDFC("\x82\x72\x82\x60\x82\x75\x82\x64\x8F\x6F\x97\x88\x82\xDC\x82\xB9\x82\xF1\x81\x42", 7);
            break;
        case 0:
        default:
            texts[0]->func_8003FDDC();
            texts[1]->func_8003FDDC();
            break;
    }
}
}

/* A page of a file or of a talk; "/c": effect of the screen, "/n": wait for a button, "/s": sound */
void MessageBar::ShowText()
{
    s16 no = 0;
    s16 wait = 0;
    s16 end = 0;
    s32 place;
    const char* text;

    line = D_800CDEA0->line;
    isEvent = D_800CDEA0->isEvent;
    place = D_800CA2E4->func_80064480();
    for (s16 i = 0; i < LINES; i++)
    {
        no = D_800CDEA0->line + i;
        if (isEvent == 0)
        {
            text = D_8010EBC4[D_800CDEA0->text][no];
            if (text != NULL)
            {
                if (strcmp(text, "/n") == 0)
                {
                    wait = 1;
                    break;
                }
                if (strcmp(text, "/s00") == 0)
                {
                    D_800C8000->func_80035C20(0x10);
                    break;
                }
                if (strcmp(text, "/s01") == 0)
                {
                    if (place == 26)
                    {
                        D_800C8000->func_80035C20(0xFC);
                    }
                    else if (place == 13)
                    {
                        D_800C8000->func_80035C20(0x11A);
                    }
                    break;
                }
                SetTextColor(texts[i], 7);
                texts[i]->func_8003FDFC(text, -1);
            }
            else
            {
                end = 1;
                D_800CDEA0->isLast = 1;
                no = line;
            }
        }
        else
        {
            text = D_8010ECD8[D_800CDEA0->text][no];
            if (text != NULL)
            {
                if (strcmp(text, "/c00") == 0)
                {
                    no++;
                    D_800CDEA0->line = no;
                    D_800CDEA0->effect = 0;
                    text = D_8010ECD8[D_800CDEA0->text][no];
                }
                else if (strcmp(text, "/c01") == 0)
                {
                    no++;
                    D_800CDEA0->line = no;
                    D_800CDEA0->effect = 1;
                    text = D_8010ECD8[D_800CDEA0->text][no];
                }
                else if (strcmp(text, "/c02") == 0)
                {
                    no++;
                    D_800CDEA0->line = no;
                    D_800CDEA0->effect = 2;
                    text = D_8010ECD8[D_800CDEA0->text][no];
                }
                else if (strcmp(text, "/c03") == 0)
                {
                    no++;
                    D_800CDEA0->line = no;
                    D_800CDEA0->effect = 3;
                    text = D_8010ECD8[D_800CDEA0->text][no];
                }
                else if (strcmp(text, "/n") == 0)
                {
                    wait = 1;
                    break;
                }
                else if (strcmp(text, "/s00") == 0)
                {
                    D_800C8000->func_80035C20(0x10);
                    break;
                }
                else if (strcmp(text, "/s01") == 0)
                {
                    if (place == 26)
                    {
                        D_800C8000->func_80035C20(0xFC);
                    }
                    else if (place == 13)
                    {
                        D_800C8000->func_80035C20(0x11A);
                    }
                    break;
                }
                SetTextColor(texts[i], 7);
                texts[i]->func_8003FDFC(text, -1);
            }
            else
            {
                end = 1;
                D_800CDEA0->isLast = 1;
                no = line;
            }
        }
    }
    if (!wait && !end)
    {
        if (isEvent == 0)
        {
            text = D_8010EBC4[D_800CDEA0->text][no + 1];
        }
        else
        {
            text = D_8010ECD8[D_800CDEA0->text][no + 1];
        }
        if (text != NULL)
        {
            wait = 1;
        }
        else
        {
            end = 1;
            D_800CDEA0->isLast = 1;
        }
    }
    if (wait)
    {
        D_800CDEA0->hasNext = wait;
        D_800CDEA0->line = no;
    }
}

void MessageBar::ShowDiscard()
{
    s32 colors[2][2] = { { 7, 5 }, { 5, 7 } };

    const char* const* lines;

    texts[0]->func_8003FDFC(D_8010E7D8[(u16)D_800C5640->func_8001CD34(138) >> 8][0], 2);
    lines = D_8010E754[21];
    texts[1]->func_8003FDFC(lines[0], 7);
    lines = D_8010E754[30];
    texts[1]->func_8003FDFC(lines[0], colors[D_800CDEA0->answer][0]);
    lines = D_8010E754[31];
    Print(texts[1], lines[0], colors[D_800CDEA0->answer][1]);
}

void MessageBar::ShowCheck()
{
    s16 no = 0;
    s16 wait = 0;
    s16 end = 0;

    line = D_800CDEA0->line;
    for (s16 i = 0; i < LINES; i++)
    {
        if (D_8010E9D4[D_800CDEA0->item][line + i] != NULL)
        {
            no = line + i;
            const char* text = D_8010E9D4[D_800CDEA0->item][no];
            if (strcmp(text, "/n") == 0)
            {
                wait = 1;
                break;
            }
            SetTextColor(texts[i], 7);
            texts[i]->func_8003FDFC(text, -1);
        }
        else
        {
            end = 1;
            D_800CDEA0->isLast = 1;
        }
    }
    if (!wait && !end)
    {
        if (D_8010E9D4[D_800CDEA0->item][no + 1] != NULL)
        {
            wait = 1;
        }
        else
        {
            end = 1;
            D_800CDEA0->isLast = 1;
        }
    }
    if (wait)
    {
        WAIT_FOR_BUTTON(no);
    }
}

void MessageBar::ShowGive()
{
    s32 colors[2][2] = { { 7, 5 }, { 5, 7 } };
    const char* const* lines = NULL;

    SetTextColor(texts[0], 2);
    switch (D_800CDEA0->item)
    {
    case 46:
        lines = D_8010E754[17];
        break;
    case 47:
        lines = D_8010E754[18];
        break;
    case 54:
    case 57:
        lines = D_8010E754[20];
        break;
    case 55:
    case 58:
        lines = D_8010E754[19];
        break;
    }
    texts[1]->func_8003FDFC(lines[0], 7);
    lines = D_8010E754[16];
    texts[0]->func_8003FDFC(lines[0], 7);
    lines = D_8010E754[30];
    texts[1]->func_8003FDFC(lines[0], colors[D_800CDEA0->answer][0]);
    lines = D_8010E754[31];
    Print(texts[1], lines[0], colors[D_800CDEA0->answer][1]);
}

void MessageBar::DrawMarker(s16 x, s16 y, s16 w, s16 h)
{
    s32 buffer = D_800CDEA0->ot.buffer & 1;
    s32 on = 0;
    PrimXY xy[4];

    if (markerOn == 0)
    {
        if (markerTime == 8)
        {
            markerOn = !markerOn;
            on = 1;
            markerTime = 0;
        }
        else
        {
            markerTime++;
        }
    }
    else
    {
        y += 2;
        on = 1;
        if (markerTime == 4)
        {
            on = 0;
            markerOn = !markerOn;
            markerTime = 0;
        }
        else
        {
            markerTime++;
        }
    }
    s32 left = x - (w >> 1);
    s32 top = y - (h >> 1);
    s32 bottom = y + (h >> 1);
    s32 right = x + (w >> 1);
    xy[0].x = left;
    xy[0].y = top;
    xy[1].x = left;
    xy[1].y = bottom;
    xy[2].x = right;
    xy[2].y = top;
    xy[3].x = right;
    xy[3].y = bottom;
    marker[buffer].SetClut(texture.info->clut + (on << 6));
    marker[buffer].SetXY(xy);
    marker[buffer].Add(D_800CDEA0->ot.GetTag(0));
}

void MessageBar::ShowLines(const char* const* lines)
{
    for (s8 i = 0; i < LINES; i++)
    {
        const char* text = lines[i];
        if (strcmp(text, "") != 0)
        {
            texts[i]->func_8003FDFC(text, -1);
        }
    }
}

void MessageBar::ShowItem()
{
    texts[1]->func_8003FDFC(D_8010E8EC[D_800CDEA0->item][0], 7);
}

s32 MessageBar::Update()
{
    if (waitTime == 0)
    {
        Show();
        texts[0]->func_8003F898(&D_800CDEA0->ot, 0);
        texts[1]->func_8003F898(&D_800CDEA0->ot, 0);
    }
    else
    {
        waitTime--;
    }
    time++;
    return 0;
}

MessageBar::~MessageBar()
{
    if (texts != NULL)
    {
        for (s16 i = 0; i < LINES; i++)
        {
            if (texts[i] != NULL)
            {
                delete texts[i];
            }
        }
        if (texts != NULL)
        {
            free3(texts);
        }
        texts = NULL;
    }
}
