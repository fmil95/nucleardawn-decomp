#include "gl_27/wire.h"

u32 D_800E9EF0[18] =
{
    0x28010007, 0x28010008, 0x28010000, 0x28010001, 0x28010002, 0x28010003,
    0x28010004, 0x28010005, 0x2AF80035, 0x2AF80036, 0x2AF80037, 0x2AF80038,
    0x2AF80039, 0x2AF8003A, 0x2AF8003B, 0x2AF8003C, 0x2AF8003D, 0x2AF8003E,
};

s16 D_800E9F38[18][3] =
{
    { -157, 80, 660 },
    { -157, 80, 660 },
    { -575, 126, 1570 },
    { -575, 126, 1570 },
    { -362, 126, 1570 },
    { -362, 126, 1570 },
    { -156, 126, 1570 },
    { -156, 126, 1570 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
    { 0, -920, 6000 },
};

s16 D_800E9FA4[2][3] =
{
    { -782, 0, 0 },
    { -782, 0, 0 },
};

s16 D_800E9FB0[3][2] = { { 840, 1120 }, { 1560, 1840 }, { 2320, 2600 } };
s16 D_800E9FBC[3][2] = { { -249, -782 }, { -157, -782 }, { -69, -782 } };
const char* const* D_800E9FC8[3] = { D_800E948C, D_800E94BC, D_800E94EC };
s32 D_800E9FD4 = 0;
u16 D_800E9FD8 = 30;

WireScreen::WireScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    s32 i;

    this->type = type;
    this->resultPtr = resultPtr;
    result = 0;
    selected = 1;
    lastSelected = 1;
    for (i = 0; i < 18; i++)
    {
        positions[i].x = D_800E9F38[i][0];
        positions[i].y = D_800E9F38[i][1];
        positions[i].z = D_800E9F38[i][2];
        visible[i] = 1;
    }
    for (i = 0; i < 2; i++)
    {
        angles[i].x = D_800E9FA4[i][0];
        angles[i].y = D_800E9FA4[i][1];
        angles[i].z = D_800E9FA4[i][2];
    }
    for (i = 2; i < 18; i++)
    {
        angles[i].x = 0;
        angles[i].y = 0;
        angles[i].z = 0;
    }
    timeLeft = 900;
    visible[1] = 0;
    visible[3] = 0;
    visible[5] = 0;
    visible[7] = 0;
    reelSpeed = 50;
    reelTime = rand() % 60 + 30;
    next[0] = rand() % 3 * 48;
    stopped = 0;
    next[1] = rand() % 3 * 48;
    next[2] = rand() % 3 * 48;
    next[3] = rand() % 3 * 48;
    chances[0] = 33;
    chances[1] = 33;
    chances[2] = 33;
    reel.Load(0x28010000);
    reelTPage = reel.info->tpage;
    reelClut = reel.info->clut;
    reelU = reel.info->u;
    reelV = reel.info->v;
    reelStart = reelV;
    for (i = 0; i < 2; i++)
    {
        reelPoly[i].SetXY0(44, 9);
        reelPoly[i].SetXY1(108, 9);
        reelPoly[i].SetXY2(44, 56);
        reelPoly[i].SetXY3(108, 56);
        reelPoly[i].SetColor0(255, 255, 255);
        reelPoly[i].SetColor1(255, 255, 255);
        reelPoly[i].SetColor2(255, 255, 255);
        reelPoly[i].SetColor3(255, 255, 255);
        reelPoly[i].SetSemiTrans();
        SetDrawTPage(&reelMode[i], 0, 1, 0x40);
    }
    ScreenXY corners[4];
    corners[0].Set(-160, -120);
    corners[1].Set(-160, 120);
    corners[2].Set(160, -120);
    corners[3].Set(160, 120);
    for (s32 j = 0; j < 2; j++)
    {
        fadePoly[j].SetColor0(0, 0, 0);
        fadePoly[j].SetColor1(0, 0, 0);
        fadePoly[j].SetColor2(0, 0, 0);
        fadePoly[j].SetColor3(0, 0, 0);
        fadePoly[j].SetXY(corners[0], corners[1], corners[2], corners[3]);
        fadePoly[j].SetSemiTrans();
        SetDrawTPage(&fadeMode[j], 0, 1, 0x20);
    }
}

inline void ShowText(MessageBox* box, const char* const* const& text) { box->func_800BEC2C(-128, 64, 2, 14, text, 0); }

void WireScreen::Step()
{
    s16 brightness = 0;
    s32 oldState = state;
    PadManager* pad = D_800C7634;
    s32 wires = 3;

    switch (state)
    {
    case 0:
        func_800BE364(13);
        picture->func_800BE764(pictureAddr);
        state++;
        /* fallthrough */
    case 1:
        brightness = 255 - count * 16;
        if (brightness < 0)
        {
            brightness = 0;
        }
        func_800BE164(brightness);
        if (count >= 16)
        {
            state++;
        }
        break;
    case 2:
        ShowText(messageBox, text = D_800E9448);
        state++;
        break;
    case 3:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            ShowText(messageBox, text = D_800E9510);
            state++;
        }
        break;
    case 4:
        if (messageBox->answer != -1)
        {
            if (messageBox->answer == 0)
            {
                messageBox->func_800BF9D4();
                state = 2;
            }
            else if (messageBox->answer == 1)
            {
                messageBox->func_800BF9D4();
                ShowText(messageBox, text = D_800E94BC);
                D_800E9FD4 = -1;
                state = 100;
            }
        }
        else if (pad->pads[0].trigger & 0x20)
        {
            messageBox->func_800BF9D4();
            ShowText(messageBox, text = D_800E9510);
        }
        break;
    case 100:
        if (pad->pads[0].trigger & 0x8000)
        {
            if (--selected < 0)
            {
                selected = 0;
            }
            goto moved;
        }
        if (pad->pads[0].trigger & 0x2000)
        {
            if (++selected >= wires)
            {
                selected = 2;
            }
        moved:
            if (lastSelected == selected)
            {
                break;
            }
            positions[0].x = D_800E9FBC[selected][0];
            messageBox->func_800BF9D4();
            if (visible[selected * 2 + 2])
            {
                ShowText(messageBox, text = D_800E9FC8[selected]);
            }
        }
        else if (pad->pads[0].trigger & 0x40)
        {
            messageBox->func_800BF9D4();
            D_800C8000->func_80035C20(0x1A5);
            D_800C8978->func_80040210(0);
            visible[0] = 0;
            visible[1] = 1;
            positions[1].x = positions[0].x;
            if (stopped)
            {
                if (visible[selected * 2 + 3] == 0)
                {
                    if (selected == reelV / 48)
                    {
                        visible[selected * 2 + 2] = 0;
                        visible[selected * 2 + 3] = 1;
                        if (visible[2] == 0 && visible[4] == 0 && visible[6] == 0)
                        {
                            state = 200;
                            result = 1;
                        }
                        else
                        {
                            DrawFade(255);
                            state = 105;
                        }
                    }
                    else
                    {
                        state = 210;
                        result = 0;
                    }
                }
                else
                {
                    state = 120;
                }
            }
            else if (visible[selected * 2 + 3])
            {
                state = 120;
            }
            else
            {
                state = 210;
                result = 0;
            }
        }
        lastSelected = selected;
        break;
    case 105:
        if (count >= 7)
        {
            state = 110;
        }
        DrawFade(255);
        break;
    case 110:
        if (count >= 16)
        {
            visible[0] = 1;
            visible[1] = 0;
            state = 100;
        }
        break;
    case 120:
        if (count >= 6)
        {
            visible[0] = 1;
            visible[1] = 0;
            state = 100;
        }
        break;
    case 200:
        brightness = count * 16;
        if (brightness >= 256)
        {
            brightness = 255;
        }
        func_800BE164(brightness);
        if (count >= 17)
        {
            D_800E9FD4 = 0;
            state++;
        }
        break;
    case 201:
        func_800BE164(255);
        if (count >= 90)
        {
            picture->data = 0;
            SetScreenResult(this, result);
            state++;
        }
        break;
    case 210:
        D_800C8978->func_80040210(3);
        brightness = count * 16;
        if (brightness >= 256)
        {
            brightness = 255;
        }
        DrawFade(brightness);
        if (count >= 17)
        {
            picture->data = 0;
            D_800E9FD4 = 0;
            SetScreenResult(this, result);
            state++;
        }
        break;
    }

    for (s8 i = 0; i < 8; i++)
    {
        DrawPart(D_800E9EF0[i], &positions[i], &angles[i], visible[i], 0);
    }

    s32 step = D_800E9FD4;
    timeLeft += step;
    if (timeLeft < 0)
    {
        timeLeft = 0;
    }
    s32 clock[3];
    clock[0] = timeLeft / 1800;
    clock[1] = timeLeft % 1800 / 30;
    clock[2] = timeLeft % 1800 % 30 * 100 / 30;
    for (s32 i = 0; i < 3; i++)
    {
        s32 digits[2];
        Vec3 pos;

        digits[1] = clock[i];
        digits[0] = digits[1] / 10 + 8;
        digits[1] = digits[1] % 10 + 8;
        for (s32 j = 0; j < 2; j++)
        {
            pos.x = D_800E9FB0[i][j];
            pos.y = positions[8].y;
            pos.z = positions[8].z;
            DrawPart(D_800E9EF0[digits[j]], &pos, &angles[8], 1, 1);
        }
    }
    if (D_800E9FD4)
    {
        DrawReel(brightness);
    }
    if (timeLeft == 0)
    {
        state = 210;
        result = 0;
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void WireScreen::DrawPart(u32 id, Vec3* pos, Vec3* angle, s8 visible, s8 red)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, angle->y);
        func_8004607C(&m, angle->x);
        func_80045FDC(&m, angle->z);
        m.SetTrans(pos->x, pos->y, pos->z);
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, id);
        if (red)
        {
            ModelData* data = model.GetModel();
            ((CVECTOR*)data->color)->r = 255;
            ((CVECTOR*)data->color)->g = 0;
            ((CVECTOR*)data->color)->b = 0;
        }
        DrawModel(ot, &model, 0);
    }
}

void WireScreen::DrawReel(s16 brightness)
{
    s32 n = func_800BE5F8()->buffer & 1;

    reelPoly[n].SetUV0(reelU, reelV);
    reelPoly[n].SetUV1(reelU + 64, reelV);
    reelPoly[n].SetUV2(reelU, reelV + 48);
    reelPoly[n].SetUV3(reelU + 64, reelV + 48);
    reelPoly[n].SetColor0(brightness, brightness, brightness);
    reelPoly[n].SetColor1(32, 64, 32);
    reelPoly[n].SetColor2(brightness, brightness, brightness);
    reelPoly[n].SetColor3(64, 32, 32);
    reelPoly[n].SetTPage(reelTPage);
    reelPoly[n].SetClut(reelClut);
    reelPoly[n].Add(ot->GetTag(10));
    reelMode[n].Add(ot->GetTag(10));

    u32 cut = 0;
    reelV -= reelSpeed * 4096 / 10800;
    if (reelV < 0)
    {
        reelV = 144 - reelSpeed * 4096 / 10800;
    }
    if (reelSpeed > reelTime && reelV < next[0] + 48)
    {
        reelSpeed -= reelSpeed * 4096 / 10800;
    }
    if (reelSpeed < 3)
    {
        reelSpeed = 3;
        if (next[0] == reelV)
        {
            reelSpeed = 0;
        }
    }
    if (reelSpeed == 0)
    {
        stopped = 1;
        if (D_800E9FD8 == 30)
        {
            D_800C8000->func_80035C20(0x1A4);
        }
        if (--D_800E9FD8 == 0)
        {
            s32 time = 30 / (visible[2] + visible[4] + visible[6]);
            reelTime = time + rand() % 60 + 10;
            reelSpeed = 50;
            D_800E9FD8 = 30;
            stopped = 0;
            reelStart = reelV;
            if (visible[2] == 0)
            {
                cut += 1;
            }
            if (visible[4] == 0)
            {
                cut += 2;
            }
            if (visible[6] == 0)
            {
                cut += 4;
            }
            switch (cut)
            {
            case 1:
                chances[0] = 10;
                chances[1] = 45;
                chances[2] = 45;
                break;
            case 2:
                chances[0] = 45;
                chances[1] = 10;
                chances[2] = 45;
                break;
            case 3:
                chances[0] = 0;
                chances[1] = 0;
                chances[2] = 100;
                break;
            case 4:
                chances[0] = 45;
                chances[1] = 45;
                chances[2] = 10;
                break;
            case 5:
                chances[0] = 0;
                chances[1] = 100;
                chances[2] = 0;
                break;
            case 6:
                chances[0] = 100;
                chances[1] = 0;
                chances[2] = 0;
                break;
            case 0:
            case 7:
                chances[0] = 33;
                chances[1] = 34;
                chances[2] = 33;
                break;
            }
            next[3] = next[2];
            next[2] = next[1];
            next[1] = next[0];
            next[0] = rand() % 100;
            if (next[0] <= chances[0])
            {
                next[0] = 0;
            }
            else if (next[0] <= chances[0] + chances[1])
            {
                next[0] = 48;
            }
            else if (next[0] <= chances[0] + chances[1] + chances[2])
            {
                next[0] = 96;
            }
            else
            {
                next[0] = rand() % 3 * 48;
            }
        }
    }
    else if (reelTime != 0)
    {
        reelTime--;
    }
}

void WireScreen::DrawFade(s16 brightness)
{
    s32 n = func_800BE5F8()->buffer & 1;

    fadePoly[n].SetColor0(brightness, brightness, brightness);
    fadePoly[n].SetColor1(brightness, brightness, brightness);
    fadePoly[n].SetColor2(brightness, brightness, brightness);
    fadePoly[n].SetColor3(brightness, brightness, brightness);
    fadePoly[n].Add(ot->GetTag(0));
    fadeMode[n].Add(ot->GetTag(0));
}

WireScreen::~WireScreen()
{
}

ModelData* Resource::GetModel() { return info; }

/* The compiled code has oldState and the address of the models in each other's register */
INCLUDE_ASM("../asm/gl_27/nonmatchings/gl_27/wire", Step__10WireScreen);
