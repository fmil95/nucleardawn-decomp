#include "gl_05/device_screen.h"

struct ShortVec3
{
    s16 x, y, z;
};

u32 D_800E3BF8[DeviceScreen::COUNT] = { 0x28000026, 0x28000027, 0x28000028 };
ShortVec3 D_800E3C04[DeviceScreen::COUNT] = { { 393, 104, 956 }, { -40, 0, 840 }, { 640, 170, 892 } };
ShortVec3 D_800E3C18[DeviceScreen::COUNT] = { { 850, 0, 0 }, { 0, 0, 0 }, { 204, -476, -578 } };

DeviceScreen::DeviceScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    s32 i;

    this->type = type;
    this->resultPtr = resultPtr;
    result = 0;
    brightening = 0;
    for (i = 0; i < COUNT; i++)
    {
        positions[i].x = D_800E3C04[i].x;
        positions[i].y = D_800E3C04[i].y;
        positions[i].z = D_800E3C04[i].z;
        angles[i].x = D_800E3C18[i].x;
        angles[i].y = D_800E3C18[i].y;
        angles[i].z = D_800E3C18[i].z;
        visible[i] = 1;
    }
    if (this->type != 1)
    {
        visible[1] = 0;
    }
    lidAngle = 0;
    coverX = 892;
    coverAngle = 0;
    for (i = 0; i < 2; i++)
    {
        markPoly[i].SetXY0(-80, -10);
        markPoly[i].SetXY1(65, -10);
        markPoly[i].SetXY2(-80, 10);
        markPoly[i].SetXY3(65, 10);
        markPoly[i].SetColor0(255, 255, 255);
        markPoly[i].SetColor1(255, 255, 255);
        markPoly[i].SetColor2(255, 255, 255);
        markPoly[i].SetColor3(255, 255, 255);
        markPoly[i].SetSemiTrans();
        SetDrawTPage(&markMode[i], 0, 1, 0x40);
    }
}

void DeviceScreen::Step()
{
    s32 oldState = state;
    s32 i;

    switch (state)
    {
    case 0:
        func_800BE364(0x1B);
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
            state++;
        }
        break;
    }
    case 2:
        if (type == 0)
        {
            state = 100;
        }
        else if (type == 1)
        {
            MessageBox* box = messageBox;
            text = (const char**)D_800E31BC;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 200;
        }
        else
        {
            MessageBox* box = messageBox;
            text = (const char**)D_800E3190;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 300;
        }
        break;
    case 100:
        lidAngle -= 34;
        if (lidAngle < -1000)
        {
            state = 110;
        }
        break;
    case 110:
        coverX -= 40;
        if (coverX < 460)
        {
            state = 120;
        }
        break;
    case 120:
        coverAngle -= 34;
        if (coverAngle < -660)
        {
            state = 900;
            result = 1;
        }
        break;
    case 200:
        if (brightening == 0)
        {
            s16 brightness = count * 16;
            if (brightness >= 256)
            {
                brightness = 255;
            }
            DrawMark(brightness);
            if (count >= 17)
            {
                brightening = 1;
                count = 0;
            }
        }
        else
        {
            s16 brightness = 255 - count * 16;
            if (brightness < 0)
            {
                brightness = 0;
            }
            DrawMark(brightness);
            if (count >= 16)
            {
                brightening = 0;
                count = 0;
            }
        }
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 900;
            result = 2;
        }
        break;
    case 300:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 900;
            result = 0;
        }
        break;
    case 900:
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
    for (i = 0; i < COUNT; i++)
    {
        DrawPart(D_800E3BF8[i], &positions[i], &angles[i], visible[i]);
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void DeviceScreen::DrawPart(u32 id, Vec3* pos, Vec3* angle, s32 visible)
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
        if (id == 0x28000026)
        {
            func_8004607C(&m, lidAngle);
        }
        if (id == 0x28000028)
        {
            m.SetTrans(coverX, pos->y, pos->z);
            func_8004607C(&m, coverAngle);
        }
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, id);
        DrawModel(ot, &model, 0);
    }
}

void DeviceScreen::DrawMark(s16 brightness)
{
    s32 n = func_800BE5F8()->buffer & 1;

    markPoly[n].SetColor0(brightness, brightness, brightness);
    markPoly[n].SetColor1(brightness, brightness, brightness);
    markPoly[n].SetColor2(brightness, brightness, brightness);
    markPoly[n].SetColor3(brightness, brightness, brightness);
    markPoly[n].Add(ot->GetTag(10));
    markMode[n].Add(ot->GetTag(10));
}

DeviceScreen::~DeviceScreen()
{
}
