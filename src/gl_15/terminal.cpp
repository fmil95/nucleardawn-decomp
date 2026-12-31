#include "gl_15/terminal.h"

extern const char* const D_8001B4F8[];

/* Letters of the keys */
s8 D_800E9968[4][12] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 11 },
    { 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 },
    { 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35 },
    { 36, 37, 38, 38, 38, 38, 38, 38, 38, 38, 38, 38 },
};
s8 D_800E9998[5] = { 1, 2, 29, 0, 1 }; /* room 12T01 */
const char* const* D_800E99A0 = D_8001B4F8;
const char* D_800E99A4[12] = {
    "SECURITY/SYS/CODE", "12R01......CLOSE", "12R02......OPEN", "12R03......OPEN", "12R04......OPEN", "ENTER ROOM NO.",
    "..............",    "12R01......OPEN",  "ALREADY OPEN",    "ERROR",           "ROOM NUMBER UNKNOWN", NULL,
};
const char* D_800E99D4 = "> * * * * * ";
const char* D_800E99D8[2] = { "_", " " };

TerminalScreen::TerminalScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    s32 i;

    this->type = type;
    this->resultPtr = resultPtr;
    font = D_800C81CC;
    polys[FADE][0].SetXY(-58, -70, -58, -34, 60, -70, 60, -34);
    polys[CURSOR][0].SetColor0(255, 255, 150);
    polys[CURSOR][0].SetColor1(255, 255, 150);
    polys[CURSOR][0].SetColor2(255, 255, 150);
    polys[CURSOR][0].SetColor3(255, 255, 150);
    for (i = 0; i < 2; i++)
    {
        polys[i][0].SetSemiTrans();
        polys[i][1] = polys[i][0];
        SetDrawTPage(&modes[i][0], 0, 1, 0x40);
        SetDrawTPage(&modes[i][1], 0, 1, 0x40);
    }
    brightness = 255;
    result = -2;
    col = 1;
    row = 3;
    SetColor(BLACK);
    length = 0;
    digits[0] = 0;
    digits[1] = 0;
    digits[2] = 0;
    digits[3] = 0;
    digits[4] = 0;
    Clear();
    table = new TextTable(D_800C7654->priority - 2, 4000, 16, 40, 128);
}


inline void ShowText(MessageBox* box, const char* const* text)
{
    box->func_800BEC2C(-128, 64, 2, 15, text, 0);
}

void TerminalScreen::Step()
{
    PadManager* pad = D_800C7634;
    s32 oldState;
    s32 moved;
    s32 color;
    s32 lastColor;
    s32 i;

    lastButtons = buttons;
    buttons = pad->pads->held;
    pressed = (lastButtons & buttons) ^ buttons;
    oldState = state;
    moved = 0;
    if (lastButtons == buttons)
    {
        holdTime++;
    }
    else
    {
        holdTime = 0;
    }
    if (holdTime >= 8 && !((holdTime - 7) & 1))
    {
        pressed = buttons;
    }
    switch (state)
    {
    case 0:
        func_800BE364(16);
        picture->func_800BE764(pictureAddr);
        state = 5;
        func_800BE164(brightness);
        break;
    case 5:
        func_800BE164(brightness);
        if (count == 1)
        {
            D_800C8000->func_80035C20(0x165);
        }
        if (count == 110)
        {
            D_800C8000->func_80035C20(0x166);
            state = 10;
        }
        break;
    case 10:
        brightness = 255 - count * 8;
        if (brightness < 0)
        {
            brightness = 0;
        }
        func_800BE164(brightness);
        if (count >= 32)
        {
            state = 50;
        }
        break;
    case 50:
        if (count > 0)
        {
            WriteLine(D_800E99A4[0], 0, 25);
        }
        if (count > 6)
        {
            WriteLine(D_800E99A4[1], 1, 25);
        }
        if (count > 7)
        {
            WriteLine(D_800E99A4[2], 2, 25);
        }
        if (count > 8)
        {
            WriteLine(D_800E99A4[3], 3, 25);
        }
        if (count > 9)
        {
            WriteLine(D_800E99A4[4], 4, 25);
        }
        if (count > 10)
        {
            WriteLine(D_800E99A4[5], 5, 25);
        }
        if (count > 10)
        {
            state = 100;
        }
        break;
    case 100:
        if (pressed & 0x1000)
        {
            if (row == 3 && col >= 2)
            {
                row = 2;
                col = 10;
                moved = 1;
            }
            else
            {
                row--;
                if (row < 0)
                {
                    row = 0;
                }
                else
                {
                    moved = 1;
                }
            }
        }
        if (pressed & 0x4000)
        {
            if (!(col == 2 && row == 3))
            {
                row++;
                if (row > 3)
                {
                    row = 3;
                }
                else
                {
                    moved = 1;
                }
                if (row == 3)
                {
                    if (col >= 2)
                    {
                        if (col < 6)
                        {
                            col = 1;
                        }
                        else
                        {
                            col = 2;
                        }
                    }
                }
            }
        }
        if (pressed & 0x8000)
        {
            col--;
            if (col < 0)
            {
                col = 0;
            }
            else
            {
                moved = 1;
            }
        }
        if (pressed & 0x2000)
        {
            if (row != 3 || col < 2)
            {
                col++;
                if (col > 11)
                {
                    col = 11;
                }
                else
                {
                    moved = 1;
                }
            }
        }
        if (row == 3 && col >= 2)
        {
            col = 2;
        }
        if (moved == 1)
        {
            D_800C8000->func_80035C20(0x167);
        }
        if (pad->pads->IsTriggered(0x40))
        {
            if (col == 2 && row == 3)
            {
                D_800C8000->func_80035C20(0x168);
                state = 110;
            }
            else if (col >= 11 && row == 0)
            {
                length--;
                if (length < 0)
                {
                    length = 0;
                }
                digits[length] = 0;
                D_800C8000->func_80035C20(0x168);
            }
            else if (col == 0 && row == 0)
            {
                D_800C8000->func_80035C20(12);
                result = -3;
                state = 999;
            }
            else
            {
                digits[length] = D_800E9968[row][col];
                length++;
                if (length > 5)
                {
                    length = 5;
                    D_800C8000->func_80035C20(0x168);
                }
                else
                {
                    D_800C8000->func_80035C20(0x168);
                }
                if (length == 5)
                {
                    row = 3;
                    col = 2;
                }
            }
        }
        ClearLine(6);
        {
            char* text = (char*)">           ";
            for (s32 k = 0; k < length; k++)
            {
                s32 digit = digits[k];
                if (digit >= 10)
                {
                    digit += 'A' - 12;
                }
                else
                {
                    digit += '0';
                }
                text[k * 2 + 2] = digit;
            }
            WriteLine(text, 6, length * 2 + 2);
        }
        if (length < 5)
        {
            if ((count >> 3) & 1)
            {
                Write(D_800E99D8[0], length * 2 + 2, 6, 1);
            }
            else
            {
                Write(D_800E99D8[1], length * 2 + 2, 6, 1);
            }
        }
        break;
    case 110:
        result = 1;
        for (i = 0; i < 5; i++)
        {
            if (digits[i] != D_800E9998[i])
            {
                result = -2;
            }
        }
        if (result == 1)
        {
            state = 185;
        }
        else
        {
            s32 wrong;
            Clear();
            wrong = 0;
            for (i = 0; i < 4; i++)
            {
                if (digits[i] != D_800E9998[i])
                {
                    wrong = 1;
                }
            }
            if (!wrong && digits[4] >= 2 && digits[4] < 5)
            {
                state = 170;
            }
            else
            {
                state = 180;
            }
        }
        break;
    case 170:
        if (count == 0)
        {
            D_800C8000->func_80035C20(12);
        }
        WriteLine(D_800E99A4[0], 0, 25);
        if (count > 0)
        {
            WriteLine(D_800E99A4[1], 1, 25);
        }
        if (count > 1)
        {
            WriteLine(D_800E99A4[2], 2, 25);
        }
        if (count > 2)
        {
            WriteLine(D_800E99A4[3], 3, 25);
        }
        if (count > 3)
        {
            WriteLine(D_800E99A4[4], 4, 25);
        }
        if (count > 4)
        {
            WriteLine(D_800E99A4[8], 5, 25);
        }
        if (count > 45)
        {
            Clear();
            length = 0;
            state = 50;
            digits[0] = 0;
            digits[1] = 0;
            digits[2] = 0;
            digits[3] = 0;
            digits[4] = 0;
        }
        break;
    case 180:
        if (count == 0)
        {
            D_800C8000->func_80035C20(12);
        }
        WriteLine(D_800E99A4[0], 0, 25);
        if (count > 0)
        {
            WriteLine(D_800E99A4[1], 1, 25);
        }
        if (count > 1)
        {
            WriteLine(D_800E99A4[2], 2, 25);
        }
        if (count > 2)
        {
            WriteLine(D_800E99A4[3], 3, 25);
        }
        if (count > 3)
        {
            WriteLine(D_800E99A4[4], 4, 25);
        }
        if (count > 4)
        {
            WriteLine(D_800E99A4[9], 5, 25);
        }
        if (count > 5)
        {
            WriteLine(D_800E99A4[10], 6, 25);
        }
        if (count > 45)
        {
            Clear();
            length = 0;
            state = 50;
            digits[0] = 0;
            digits[1] = 0;
            digits[2] = 0;
            digits[3] = 0;
            digits[4] = 0;
        }
        break;
    case 185:
        WriteLine(D_800E99A4[6], 7, count / 10);
        if (strlen(D_800E99A4[6]) == count / 10)
        {
            Clear();
            state = 190;
            D_800C8000->func_80035C20(0x169);
        }
        break;
    case 190:
        if (count > 0)
        {
            WriteLine(D_800E99A4[0], 0, 25);
        }
        if (count > 1)
        {
            WriteLine(D_800E99A4[7], 1, 25);
        }
        if (count > 2)
        {
            WriteLine(D_800E99A4[2], 2, 25);
        }
        if (count > 3)
        {
            WriteLine(D_800E99A4[3], 3, 25);
        }
        if (count > 4)
        {
            WriteLine(D_800E99A4[4], 4, 25);
        }
        if (count > 10)
        {
            ShowText(messageBox, D_800E99A0);
            state = 998;
        }
        break;
    case 998:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 999;
        }
        break;
    case 999:
        brightness = count * 16;
        if (brightness > 255)
        {
            brightness = 255;
        }
        func_800BE164(brightness);
        if (count > 16)
        {
            picture->data = 0;
            SetScreenResult(this, result);
            state++;
        }
        break;
    }
    func_8003EA64(D_800C81CC, table, -120, -88, 0xFFFFFF, lines[0]);
    if (strcmp(lines[1], D_800E99A4[1]) == 0)
    {
        color = 0x60A0;
    }
    else
    {
        color = 0xA000;
    }
    func_8003EA64(D_800C81CC, table, -120, -76, color, lines[1]);
    func_8003EA64(D_800C81CC, table, -120, -64, 0xA000, lines[2]);
    func_8003EA64(D_800C81CC, table, -120, -52, 0xA000, lines[3]);
    func_8003EA64(D_800C81CC, table, -120, -40, 0xA000, lines[4]);
    if (strcmp(lines[5], D_800E99A4[9]) == 0)
    {
        goto blink;
    }
    if (strcmp(lines[5], D_800E99A4[8]) == 0)
    {
    blink:
        lastColor = (count & 7) < 6 ? 0xC0 : 0;
    }
    else
    {
        lastColor = 0xFFFFFF;
    }
    func_8003EA64(D_800C81CC, table, -120, -28, lastColor, lines[5]);
    func_8003EA64(D_800C81CC, table, -120, -16, 0xFFFFFF, lines[6]);
    func_8003EA64(D_800C81CC, table, -120, -4, 0xFFFFFF, lines[7]);
    if (state >= 10 && state <= 100 && pad->pads->IsTriggered(0x20))
    {
        result = -3;
        D_800C8000->func_80035C20(12);
        state = 999;
    }
    DrawKey();
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void TerminalScreen::DrawKey()
{
    s32 n = func_800BE5F8()->buffer & 1;
    s32 x;
    s32 y;
    s32 i;

    polys[FADE][n].SetColor0(r, g, b);
    polys[FADE][n].SetColor1(r, g, b);
    polys[FADE][n].SetColor2(r, g, b);
    polys[FADE][n].SetColor3(r, g, b);
    x = col * 19 - 105;
    y = row * 19 + 25;
    if (row == 3 && col >= 2)
    {
        x = 85;
        y = 82;
        polys[CURSOR][n].SetXY0(x, y);
        polys[CURSOR][n].SetXY1(x, y + 18);
        polys[CURSOR][n].SetXY2(x + 37, y);
        polys[CURSOR][n].SetXY3(x + 37, y + 18);
    }
    else
    {
        polys[CURSOR][n].SetXY0(x, y);
        polys[CURSOR][n].SetXY1(x, y + 18);
        polys[CURSOR][n].SetXY2(x + 18, y);
        polys[CURSOR][n].SetXY3(x + 18, y + 18);
    }
    for (i = 0; i < 2; i++)
    {
        if (i == 0 && r == 0 && g == 0 && b == 0)
        {
            continue;
        }
        polys[i][n].Add(ot->GetTag(10));
    }
}

void TerminalScreen::Write(const char* string, s32 col, s32 row, s32 n)
{
    const s8* text = (const s8*)string;

    if (n > 25 - col)
    {
        n = 25 - col;
    }
    if (n > 0)
    {
        while (*text != 0 && n-- > 0)
        {
            lines[row][col++] = *text++;
        }
    }
}

void TerminalScreen::WriteLine(const char* string, s32 row, s32 n)
{
    const s8* text = (const s8*)string;
    s32 i;

    if (n > 25)
    {
        n = 25;
    }
    i = 0;
    while (*text != 0 && n-- > 0)
    {
        lines[row][i++] = *text++;
    }
}

void TerminalScreen::ClearLine(s32 row)
{
    for (s32 i = 0; i < 26; i++)
    {
        lines[row][i] = 0;
    }
}

void TerminalScreen::Clear()
{
    for (s32 row = 0; row < 12; row++)
    {
        for (s32 i = 0; i < 26; i++)
        {
            lines[row][i] = 0;
        }
    }
}

void TerminalScreen::SetColor(s32 kind)
{
    if (kind == BLACK)
    {
        r = 0;
        g = 0;
        b = 0;
    }
    else if (kind == GREEN)
    {
        r = 0;
        g = 255;
        b = 150;
    }
    else if (kind == RED)
    {
        r = 255;
        g = 0;
        b = 0;
    }
}

TerminalScreen::~TerminalScreen()
{
    if (table != NULL)
    {
        delete table;
    }
    D_800C81CC = font;
}
