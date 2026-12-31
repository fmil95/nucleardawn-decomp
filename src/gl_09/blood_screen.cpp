#include "gl_09/blood_screen.h"

PrimXY D_800E8D18[BloodScreen::COVERS][4] = {
    { { -133, -76 }, { -69, -76 }, { -133, -65 }, { -69, -65 } },
    { { -66, -76 }, { -2, -76 }, { -66, -65 }, { -2, -65 } },
    { { 1, -76 }, { 65, -76 }, { 1, -65 }, { 65, -65 } },
    { { 68, -76 }, { 132, -76 }, { 68, -65 }, { 132, -65 } },
    { { -114, -59 }, { -74, -59 }, { -114, -39 }, { -74, -39 } },
    { { -114, -31 }, { -74, -31 }, { -114, -11 }, { -74, -11 } },
    { { -114, -3 }, { -74, -3 }, { -114, 17 }, { -74, 17 } },
    { { -114, 25 }, { -74, 25 }, { -114, 45 }, { -74, 45 } },
    { { -47, -59 }, { -7, -59 }, { -47, -39 }, { -7, -39 } },
    { { -47, -31 }, { -7, -31 }, { -47, -11 }, { -7, -11 } },
    { { 20, -59 }, { 60, -59 }, { 20, -39 }, { 60, -39 } },
    { { 20, -31 }, { 60, -31 }, { 20, -11 }, { 60, -11 } },
    { { 20, -3 }, { 60, -3 }, { 20, 17 }, { 60, 17 } },
    { { 73, -59 }, { 127, -59 }, { 73, -39 }, { 127, -39 } },
    { { 73, -31 }, { 127, -31 }, { 73, -11 }, { 127, -11 } },
};
PrimXY D_800E8E08[BloodScreen::BUTTONS][4] = {
    { { -128, -56 }, { -120, -56 }, { -128, -42 }, { -120, -42 } },
    { { -128, -28 }, { -120, -28 }, { -128, -14 }, { -120, -14 } },
    { { -128, 0 }, { -120, 0 }, { -128, 14 }, { -120, 14 } },
    { { -128, 28 }, { -120, 28 }, { -128, 42 }, { -120, 42 } },
    { { -61, -56 }, { -53, -56 }, { -61, -42 }, { -53, -42 } },
    { { -61, -28 }, { -53, -28 }, { -61, -14 }, { -53, -14 } },
    { { 7, -53 }, { 13, -53 }, { 7, -45 }, { 13, -45 } },
    { { 7, -25 }, { 13, -25 }, { 7, -17 }, { 13, -17 } },
    { { 7, 3 }, { 13, 3 }, { 7, 11 }, { 13, 11 } },
};

BloodScreen::BloodScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    Texture texture;
    PrimXY xy[4];

    this->type = type;
    this->resultPtr = resultPtr;
    result = 0;
    count = 0;
    text = NULL;
    state = 0;
    oldColumn = 0;
    column = 0;
    typeRow = 0;
    factorRow = 0;
    medicineRow = 0;
    choiceRow = 0;
    oldChoiceRow = 0;
    barState = 0;
    progress = 0;

    xy[0].x = -35;
    xy[0].y = -20;
    xy[1].x = 40;
    xy[1].y = -20;
    xy[2].x = -35;
    xy[2].y = 4;
    xy[3].x = 40;
    xy[3].y = 4;
    doneSign[0].xy0.Copy(&xy[0]);
    doneSign[0].xy1.Copy(&xy[1]);
    doneSign[0].xy2.Copy(&xy[2]);
    doneSign[0].xy3.Copy(&xy[3]);
    QuadPoly* sign = doneSign;
    texture.Load(0x100C000A);
    s32 u = texture.info->u;
    s32 u0 = u;
    s32 v = texture.info->v;
    s32 v0 = v;
    s32 w = texture.info->GetWidth() * 4 - 1;
    s32 u1 = u + w;
    if (u1 >= 256)
    {
        u1--;
    }
    s32 h = texture.info->GetHeight() - 1;
    s32 v1 = v + h;
    if (v1 >= 256)
    {
        v1--;
    }
    sign->ClearSemiTrans();
    s32 u3 = u1;
    s32 v3 = v1;
    sign->SetUV(u0, v0, u3, v0, u0, v3, u3, v3);
    sign->SetRGB(128, 128, 128);
    sign->SetTPage(texture.info->tpage);
    sign->SetClut(texture.info->clut);
    doneSign[1] = doneSign[0];

    s32 i;
    s32 j;
    for (i = 0; i < COVERS; i++)
    {
        for (j = 0; j < 4; j++)
        {
            xy[j].Set(D_800E8D18[i][j].x, D_800E8D18[i][j].y);
        }
        for (j = 0; j < 2; j++)
        {
            covers[i][j].SetRGB(128, 128, 128);
            covers[i][j].SetXY(xy[0], xy[1], xy[2], xy[3]);
            covers[i][j].SetSemiTrans();
            SetDrawTPage(&coverModes[i][j], 0, 1, 64);
        }
        isCovered[i] = 1;
    }
    isCovered[0] = 0;
    isCovered[4] = 0;
    for (i = 0; i < BUTTONS; i++)
    {
        for (j = 0; j < 4; j++)
        {
            xy[j].Set(D_800E8E08[i][j].x, D_800E8E08[i][j].y);
        }
        for (j = 0; j < 2; j++)
        {
            if (i < 6)
            {
                buttons[i][j].SetRGB(0, 180, 180);
            }
            else
            {
                buttons[i][j].SetRGB(180, 40, 60);
            }
            buttons[i][j].SetXY(xy[0], xy[1], xy[2], xy[3]);
            buttons[i][j].color.ClearSemiTrans();
        }
        isOn[i] = 0;
    }
    xy[0].Set(-41, 62);
    xy[1].Set(-40, 62);
    xy[2].Set(-41, 70);
    xy[3].Set(-40, 70);
    for (j = 0; j < 2; j++)
    {
        bar[j].SetRGB(100, 150, 0);
        bar[j].SetXY(xy[0], xy[1], xy[2], xy[3]);
        bar[j].color.ClearSemiTrans();
    }
}

inline s32 IsPressed(PadManager* pad, s32 key) { return pad->pads[0].trigger & key; }

void BloodScreen::Step()
{
    s32 oldState = state;
    s32 i;
    s32 chosen;
    PadManager* pad = D_800C7634;

    switch (state)
    {
    case 0:
        func_800BE364(33);
        picture->func_800BE764(pictureAddr);
        state++;
        /* fallthrough */
    case 1:
    {
        s16 brightness = 255 - count * 16;
        if (brightness < 0)
        {
            brightness = 0;
        }
        func_800BE164(brightness);
        if (count >= 16)
        {
            MessageBox* box = messageBox;
            text = D_800E7934;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 100;
        }
        break;
    }
    case 10:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            result = 0;
            state = 100;
        }
        break;
    case 100:
    {
        for (i = 0; i < COVERS; i++)
        {
            isCovered[i] = 1;
        }
        switch (column)
        {
        case 0:
            if (IsPressed(pad, 0x2000))
            {
                for (i = 0, chosen = 0; i < TYPES; i++)
                {
                    if (isOn[i] != 0)
                    {
                        chosen++;
                    }
                }
                if (chosen != 0)
                {
                    column++;
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x1000))
            {
                if (--typeRow < 0)
                {
                    typeRow = 0;
                }
                else
                {
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x4000))
            {
                if (++typeRow > 3)
                {
                    typeRow = 3;
                }
                else
                {
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x40))
            {
                for (i = 0; i < TYPES; i++)
                {
                    isOn[i] = 0;
                }
                isOn[typeRow] = 1;
                column++;
                D_800C8000->func_80035C20(292);
            }
            else if (IsPressed(pad, 0x20))
            {
                column = 4;
            }
            isCovered[4 + typeRow] = 0;
            break;
        case 1:
            if (IsPressed(pad, 0x2000))
            {
                for (i = 4, chosen = 0; i < 6; i++)
                {
                    if (isOn[i] != 0)
                    {
                        chosen++;
                    }
                }
                if (chosen != 0)
                {
                    column++;
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x8000))
            {
                column--;
                D_800C8000->func_80035C20(291);
            }
            else if (IsPressed(pad, 0x1000))
            {
                if (--factorRow < 0)
                {
                    factorRow = 0;
                }
                else
                {
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x4000))
            {
                if (++factorRow > 1)
                {
                    factorRow = 1;
                }
                else
                {
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x40))
            {
                for (i = 4; i < 6; i++)
                {
                    isOn[i] = 0;
                }
                isOn[4 + factorRow] = 1;
                column++;
                D_800C8000->func_80035C20(292);
            }
            else if (IsPressed(pad, 0x20))
            {
                column = 4;
            }
            isCovered[8 + factorRow] = 0;
            break;
        case 2:
            if (IsPressed(pad, 0x2000))
            {
                D_800C8000->func_80035C20(291);
                column++;
            }
            else if (IsPressed(pad, 0x8000))
            {
                D_800C8000->func_80035C20(291);
                column--;
            }
            else if (IsPressed(pad, 0x1000))
            {
                if (--medicineRow < 0)
                {
                    medicineRow = 0;
                }
                else
                {
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x4000))
            {
                if (++medicineRow > 2)
                {
                    medicineRow = 2;
                }
                else
                {
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x40))
            {
                if (isOn[6 + medicineRow] == 0)
                {
                    isOn[6 + medicineRow] = 1;
                }
                else
                {
                    isOn[6 + medicineRow] = 0;
                }
                D_800C8000->func_80035C20(292);
            }
            else if (IsPressed(pad, 0x20))
            {
                column = 4;
            }
            isCovered[10 + medicineRow] = 0;
            break;
        case 3:
            if (IsPressed(pad, 0x8000))
            {
                column--;
                D_800C8000->func_80035C20(291);
            }
            else if (IsPressed(pad, 0x1000))
            {
                if (--choiceRow < 0)
                {
                    choiceRow = 0;
                }
                else
                {
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x4000))
            {
                if (++choiceRow > 1)
                {
                    choiceRow = 1;
                }
                else
                {
                    D_800C8000->func_80035C20(291);
                }
            }
            else if (IsPressed(pad, 0x40))
            {
                D_800C8000->func_80035C20(292);
                if (choiceRow == 0)
                {
                    for (i = 0; i < COVERS; i++)
                    {
                        isCovered[i] = 1;
                    }
                    for (i = 0; i < BUTTONS; i++)
                    {
                        isOn[i] = 0;
                    }
                    column = 0;
                    typeRow = 0;
                    factorRow = 0;
                    medicineRow = 0;
                    choiceRow = 0;
                }
                else
                {
                    if (isOn[1] != 0 && isOn[4] != 0 && isOn[6] == 0 && isOn[7] != 0 && isOn[8] != 0)
                    {
                        result = 1;
                    }
                    else
                    {
                        result = 2;
                    }
                    messageBox->func_800BF9D4();
                    state = 120;
                    barState = 1;
                    D_800C8000->func_80035C20(290);
                }
            }
            else if (IsPressed(pad, 0x20))
            {
                column = 4;
            }
            isCovered[13 + choiceRow] = 0;
            break;
        case 4:
            state = 110;
            break;
        }
        if (oldColumn != column)
        {
            messageBox->func_800BF9D4();
            if (column == 0)
            {
                text = D_800E7934;
            }
            else if (column == 1)
            {
                text = D_800E7960;
            }
            else if (column == 2)
            {
                text = D_800E7988;
            }
            else if (column == 3)
            {
                if (choiceRow == 0)
                {
                    text = D_800E79B8;
                }
                else
                {
                    text = D_800E79DC;
                }
            }
            else if (column == 4)
            {
                text = D_800E7A38;
            }
            MessageBox* box = messageBox;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
        }
        else if (oldChoiceRow != choiceRow && state != 120)
        {
            if (choiceRow == 0)
            {
                text = D_800E79B8;
            }
            else
            {
                text = D_800E79DC;
            }
            MessageBox* box = messageBox;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
        }
        isCovered[column] = 0;
        oldColumn = column;
        oldChoiceRow = choiceRow;
        break;
    }
    case 110:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            if (messageBox->answer == 0)
            {
                state = 200;
                MessageBox* box = messageBox;
                text = D_800E7A5C;
                box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            }
            else
            {
                state = 100;
                column = 0;
            }
        }
        break;
    case 120:
        if (progress > 450)
        {
            state = 200;
            barState = 2;
            D_800C8000->func_80035C20(293);
            MessageBox* box = messageBox;
            text = D_800E7A10;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
        }
        else
        {
            progress++;
        }
        break;
    case 200:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 999;
        }
        break;
    case 999:
    {
        s16 brightness = count * 16;
        if (brightness >= 256)
        {
            brightness = 255;
        }
        func_800BE164(brightness);
        if (count >= 17)
        {
            picture->data = 0;
            SetScreenResult(this, result);
            state++;
        }
        break;
    }
    }
    DrawCovers();
    DrawButtons();
    DrawBar();
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void BloodScreen::DrawButtons()
{
    s32 buffer = func_800BE5F8()->buffer & 1;

    for (s32 i = 0; i < BUTTONS; i++)
    {
        if (isOn[i] != 0)
        {
            buttons[i][buffer].Add(ot->GetTag(5));
        }
    }
}

void BloodScreen::DrawCovers()
{
    s32 buffer = func_800BE5F8()->buffer & 1;

    for (s32 i = 0; i < COVERS; i++)
    {
        if (isCovered[i] != 0)
        {
            covers[i][buffer].Add(ot->GetTag(5));
            coverModes[i][buffer].Add(ot->GetTag(5));
        }
    }
}

inline void DrawText(OrderTable* ot, s32 pri, s32 x, s32 y, s32 color, const char* text)
{
    func_8003EC38(D_800C81CC, ot, pri, x, y, color, text);
}

void BloodScreen::DrawBar()
{
#ifdef PLATFORM_PC
    char number[32];
#else
    char* number; /* never set */
#endif
    s32 buffer = func_800BE5F8()->buffer & 1;
    s32 max = 300;

    if (barState == 1)
    {
        PrimXY xy[4];

        xy[0].Set(-41, 62);
        xy[1].Set(progress * 84 / max - 40, 62);
        xy[2].Set(-41, 70);
        xy[3].Set(progress * 84 / max - 40, 70);
        bar[0].xy0.Copy(&xy[0]);
        bar[0].xy1.Copy(&xy[1]);
        bar[0].xy2.Copy(&xy[2]);
        bar[0].xy3.Copy(&xy[3]);
        bar[1].xy0.Copy(&xy[0]);
        bar[1].xy1.Copy(&xy[1]);
        bar[1].xy2.Copy(&xy[2]);
        bar[1].xy3.Copy(&xy[3]);
    }
    else if (barState == 2)
    {
        doneSign[buffer].Add(ot->GetTag(0));
    }
    bar[buffer].Add(ot->GetTag(5));

    sprintf(number, "%3d", progress * 667 / (max * 10));
    DrawText(ot, 10, 88, 62, 0x649600, number);
}

BloodScreen::~BloodScreen()
{
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/gl_09/nonmatchings/gl_09/blood_screen", __11BloodScreeniPi);
}
