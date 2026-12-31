#include "gl_07/safe_screen.h"

struct Point
{
    s16 x;
    s16 y;
    s16 z;
};

Point D_800E48F8 = { 28, 50, 2600 };
Point D_800E4900 = { 4, -1258, 1326 };
s8 D_800E4906 = 0; /* the disk is visible */

void SafeScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        if (type == 1)
        {
            D_800E4906 = 0;
        }
        else if (type == 0)
        {
            D_800E4906 = 1;
        }
        else if (type == 2)
        {
            D_800E4906 = 2;
        }
        func_800BE364(7);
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
        if (type == 1)
        {
            MessageBox* box = messageBox;
            text = D_800E3E38;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            answer = 2;
            state = 150;
        }
        else if (freeItems == 0 || type == 2)
        {
            MessageBox* box = messageBox;
            text = D_800E3E70;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            answer = 0;
            state = 150;
        }
        else
        {
            MessageBox* box = messageBox;
            text = D_800E3DE0;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 100;
        }
        break;
    case 100:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            answer = 1;
            state = 200;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            answer = 0;
            state = 200;
        }
        break;
    case 150:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 200;
        }
        break;
    case 200:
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
            SetScreenResult(this, answer);
            state++;
        }
        break;
    }
    }
    DrawDisk(&diskPos, D_800E4906);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void SafeScreen::DrawDisk(Vec3* pos, s8 visible)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, D_800E4900.y);
        func_8004607C(&m, D_800E4900.x);
        func_80045FDC(&m, D_800E4900.z);
        m.SetTrans(pos->x, pos->y, pos->z);
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, 0x2AF8000E);
        DrawModel(ot, &model, 0);
    }
}

SafeScreen::~SafeScreen()
{
}

SafeScreen::SafeScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    s16 i;
    s16* items;

    this->type = type;
    this->resultPtr = resultPtr;
    diskPos.x = D_800E48F8.x;
    diskPos.y = D_800E48F8.y;
    diskPos.z = D_800E48F8.z;
    answer = 0;
    freeItems = 0;
    if (D_800C5640->func_8001CD64(53) == 0)
    {
        items = (s16*)D_800C5640->func_8001CE44(140);
    }
    else
    {
        items = (s16*)D_800C5640->func_8001CE44(676);
    }
    for (i = 0; i < 8; i++)
    {
        if ((items[i] & 0xFF00) == 0xFF00)
        {
            freeItems++;
        }
    }
}
