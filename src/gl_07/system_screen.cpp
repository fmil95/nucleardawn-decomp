#include "gl_07/system_screen.h"

u32 D_800E4908[15] = {
    0x10090033, 0x10090034, 0x10090035, 0x10090036, 0x10090037, 0x10090038, 0x10090039, 0x1009003A,
    0x1009003B, 0x1009003C, 0x1009003D, 0x1009003E, 0x1009003F, 0x10090040, 0x10090041,
};
u32 D_800E4944[1] = { 0x1009004C }; /* model of the cursor */
s16 D_800E4948[3] = { -126, 110, 349 }; /* place of the cursor */
PrimXY D_800E4950[3] = { { -53, 63 }, { 8, 63 }, { 69, 63 } };
s32 D_800E495C = 255; /* color of the cursor */
s32 D_800E4960 = 255;
s32 D_800E4964 = 200;
s32 D_800E4968 = 0; /* the third button is visible */
s32 D_800E496C = 0; /* a button is selected */
s32 D_800E4970 = 0;

SystemScreen::SystemScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    s32 i;

    this->type = type;
    this->resultPtr = resultPtr;
    pagePos.x = 122;
    pagePos.y = -110;
    pagePos.z = 1260;
    cursorPos.x = -126;
    cursorPos.y = 284;
    cursorPos.z = 1081;
    result = 0;
    selected = 0;
    lastSelected = 0;
    cursor = 0;
    unk250 = 0;
    unk252 = 0;
    polys[CURSOR][0].SetColor0(0, 200, 255);
    polys[CURSOR][0].SetColor1(0, 200, 255);
    polys[CURSOR][0].SetColor2(0, 200, 255);
    polys[CURSOR][0].SetColor3(0, 200, 255);
    polys[SELECTED][0].SetColor0(255, 255, 150);
    polys[SELECTED][0].SetColor1(255, 255, 150);
    polys[SELECTED][0].SetColor2(255, 255, 150);
    polys[SELECTED][0].SetColor3(255, 255, 150);
    polys[FADE][0].SetXY(-38, -70, 92, -70, -38, 20, 92, 20);
    polys[FADE][0].SetColor0(255, 255, 255);
    polys[FADE][0].SetColor1(255, 255, 255);
    polys[FADE][0].SetColor2(255, 255, 255);
    polys[FADE][0].SetColor3(255, 255, 255);
    for (i = 0; i < 3; i++)
    {
        polys[i][0].SetSemiTrans();
        polys[i][1] = polys[i][0];
        SetDrawTPage(&modes[0], 0, 1, 0x40);
        SetDrawTPage(&modes[1], 0, 1, 0x40);
    }
}

void SystemScreen::Step()
{
    PadManager* pad = D_800C7634;
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(17);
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
            state = 10;
        }
        break;
    }
    case 10:
        if (FadeIn() != 0)
        {
            DrawPage(&pagePos, D_800E4908[0]);
            DrawPage(&pagePos, D_800E4908[1]);
            DrawPage(&pagePos, D_800E4908[2]);
        }
        else
        {
            state = 100;
        }
        break;
    case 100:
        DrawPage(&pagePos, D_800E4908[0]);
        DrawPage(&pagePos, D_800E4908[1]);
        DrawPage(&pagePos, D_800E4908[2]);
        if (pad->pads->trigger & 0x8000)
        {
            cursor--;
            if (cursor < 0)
            {
                cursor = 0;
            }
        }
        if (pad->pads->trigger & 0x2000)
        {
            cursor++;
            if (cursor > 1)
            {
                cursor = 1;
            }
        }
        if (pad->pads->trigger & 0x40)
        {
            selected = cursor;
            D_800E496C = 1;
            D_800C8000->func_80035C20(11);
            state++;
        }
        break;
    case 101:
        if (cursor == 0)
        {
            state = 200;
        }
        else if (cursor == 1)
        {
            D_800E496C = 0;
            D_800E4968 = 0;
            state = 900;
        }
        else
        {
            state = 100;
        }
        break;
    case 200:
        DrawPage(&pagePos, D_800E4908[4]);
        DrawPage(&pagePos, D_800E4908[3]);
        D_800E4968 = 1;
        if (pad->pads->trigger & 0x8000)
        {
            cursor--;
            if (cursor < 0)
            {
                cursor = 0;
            }
        }
        if (pad->pads->trigger & 0x2000)
        {
            cursor++;
            if (cursor > 2)
            {
                cursor = 2;
            }
        }
        if (pad->pads->trigger & 0x40)
        {
            selected = cursor;
            D_800E496C = 1;
            D_800C8000->func_80035C20(11);
            state++;
        }
        break;
    case 201:
        if (cursor == 1)
        {
            D_800E496C = 0;
            D_800E4968 = 0;
            state = 900;
        }
        else if (cursor == 2)
        {
            state = 300;
        }
        else
        {
            state = 200;
        }
        break;
    case 300:
        DrawPage(&pagePos, D_800E4908[4]);
        DrawPage(&pagePos, D_800E4908[5]);
        D_800E4968 = 0;
        if (pad->pads->trigger & 0x8000)
        {
            cursor--;
            if (cursor < 0)
            {
                cursor = 0;
            }
        }
        if (pad->pads->trigger & 0x2000)
        {
            cursor++;
            if (cursor > 2)
            {
                cursor = 2;
            }
        }
        if (pad->pads->trigger & 0x40)
        {
            selected = cursor;
            D_800E496C = 1;
            D_800C8000->func_80035C20(11);
            state++;
        }
        break;
    case 301:
        if (cursor == 1)
        {
            state = 400;
        }
        else
        {
            state = 300;
        }
        break;
    case 400:
        DrawPage(&pagePos, D_800E4908[11]);
        DrawPage(&pagePos, D_800E4908[10]);
        D_800E4968 = 1;
        if (pad->pads->trigger & 0x8000)
        {
            cursor--;
            if (cursor < 0)
            {
                cursor = 0;
            }
        }
        if (pad->pads->trigger & 0x2000)
        {
            cursor++;
            if (cursor > 2)
            {
                cursor = 2;
            }
        }
        if (pad->pads->trigger & 0x40)
        {
            selected = cursor;
            D_800E496C = 1;
            D_800C8000->func_80035C20(11);
            state++;
        }
        break;
    case 401:
        if (cursor == 0)
        {
            state = 300;
        }
        else if (cursor == 2)
        {
            state = 500;
        }
        else
        {
            state = 400;
        }
        break;
    case 500:
        DrawPage(&pagePos, D_800E4908[13]);
        DrawPage(&pagePos, D_800E4908[14]);
        DrawPage(&pagePos, D_800E4908[12]);
        D_800C8000->func_80035C20(246);
        state++;
        break;
    case 501:
        DrawPage(&pagePos, D_800E4908[13]);
        DrawPage(&pagePos, D_800E4908[14]);
        DrawPage(&pagePos, D_800E4908[12]);
        if (count >= 20)
        {
            state = 600;
            result = 1;
        }
        break;
    case 600:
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
            D_800E496C = 0;
            D_800E4968 = 0;
            state++;
        }
        break;
    }
    case 900:
        DrawPage(&pagePos, D_800E4908[9]);
        DrawPage(&pagePos, D_800E4908[8]);
        DrawPage(&pagePos, D_800E4908[7]);
        if (count >= 60)
        {
            state = 100;
        }
        break;
    }
    if (pad->pads->trigger & 0x20)
    {
        if (state < 500)
        {
            result = 0;
            if (state != 600)
            {
                state = 600;
            }
        }
    }
    cursorPos.x = D_800E4948[cursor];
    DrawPage(&cursorPos, D_800E4944[0]);
    DrawCursor(D_800E4968);
    DrawSelected(D_800E496C);
    if (D_800E4970 >= 2)
    {
        D_800E4970 = 0;
        if (D_800E4964 == 0)
        {
            D_800E495C = 255;
            D_800E4960 = 255;
            D_800E4964 = 200;
        }
        else
        {
            D_800E495C = 255;
            D_800E4960 = 160;
            D_800E4964 = 0;
        }
    }
    else
    {
        D_800E4970++;
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void SystemScreen::DrawCursor(s32 visible)
{
    if (visible)
    {
        s32 n = func_800BE5F8()->buffer & 1;
        s32 x = D_800E4950[2].x;
        s32 y = D_800E4950[2].y;

        polys[CURSOR][n].SetXY0(x, y + 1);
        polys[CURSOR][n].SetXY1(x + 40, y + 1);
        polys[CURSOR][n].SetXY2(x, y + 19);
        polys[CURSOR][n].SetXY3(x + 40, y + 19);
        polys[CURSOR][n].Add(ot->GetTag(10));
    }
}

void SystemScreen::DrawSelected(s32 visible)
{
    if (visible)
    {
        if (selected == 2)
        {
            selected = lastSelected;
            return;
        }
        lastSelected = selected;

        s32 n = func_800BE5F8()->buffer & 1;
        s32 x = D_800E4950[selected].x;
        s32 y = D_800E4950[selected].y;

        polys[SELECTED][n].SetXY0(x, y);
        polys[SELECTED][n].SetXY1(x + 40, y);
        polys[SELECTED][n].SetXY2(x, y + 20);
        polys[SELECTED][n].SetXY3(x + 40, y + 20);
        polys[SELECTED][n].Add(ot->GetTag(10));
    }
}

void SystemScreen::DrawFade(s16 brightness)
{
    s32 n = func_800BE5F8()->buffer & 1;

    polys[FADE][n].SetColor0(brightness, brightness, brightness);
    polys[FADE][n].SetColor1(brightness, brightness, brightness);
    polys[FADE][n].SetColor2(brightness, brightness, brightness);
    polys[FADE][n].SetColor3(brightness, brightness, brightness);
    polys[FADE][n].Add(ot->GetTag(10));
    modes[n].Add(ot->GetTag(10));
}

inline void SetColor(ModelData* data, s32 r, s32 g, s32 b)
{
    ((s8*)data->color)[0] = r;
    ((s8*)data->color)[1] = g;
    ((s8*)data->color)[2] = b;
}

inline void SetIdColor(Resource* model, s32 r, s32 g, s32 b)
{
    if (model->materials != 0)
    {
        ((u8*)model->materials)[0] = r;
        ((u8*)model->materials)[1] = g;
        ((u8*)model->materials)[2] = b;
    }
}

void SystemScreen::DrawPage(Vec3* pos, u32 id)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, id);
    if (id == 0x1009004C)
    {
        s32 r = D_800E495C;
        s32 g = D_800E4960;
        s32 b = D_800E4964;
        SetColor(model.GetModel(), r, g, b);
    }
    SetIdColor(&model, D_800E495C, D_800E4960, D_800E4964);
    DrawModel(ot, &model, 0);
}

s16 SystemScreen::FadeIn()
{
    s16 brightness = 255 - count * 16;

    if (brightness < 0)
    {
        brightness = 0;
    }
    DrawFade(brightness);
    return brightness;
}

SystemScreen::~SystemScreen()
{
}

ModelData* Resource::GetModel() { return info; }
