#include "gl_13/plate_screen.h"

struct Point
{
    s16 x;
    s16 y;
    s16 z;
};

Point D_800E49A0 = { 80, 30, 1150 };
Point D_800E49A8 = { 0, -714, -1024 };
s8 D_800E49AE = 0; /* the plate is visible */

void PlateScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(18);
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
            D_800E49AE = 1;
            state = 100;
        }
        else
        {
            MessageBox* box = messageBox;
            text = D_800E38F4;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 102;
        }
        break;
    case 100:
        if (platePos.x == 45)
        {
            text = D_800E3910;
            platePos.z += 20;
            D_800C8000->func_80035C20(333);
            state++;
        }
        platePos.x--;
        break;
    case 101:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-128, 64, 2, 14, text, 0);
        state++;
        break;
    }
    case 102:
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
            SetScreenResult(this, messageBox->answer);
            D_800E49AE = 0;
            state++;
        }
        break;
    }
    }
    DrawPlate(&platePos, D_800E49AE);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void PlateScreen::DrawPlate(Vec3* pos, s8 visible)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, D_800E49A8.y);
        func_8004607C(&m, D_800E49A8.x);
        func_80045FDC(&m, D_800E49A8.z);
        m.SetTrans(pos->x, pos->y, pos->z);
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, 0x2AF8001B);
        DrawModel(ot, &model, 0);
    }
}

PlateScreen::~PlateScreen()
{
}

PlateScreen::PlateScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    platePos.x = D_800E49A0.x;
    platePos.y = D_800E49A0.y;
    platePos.z = D_800E49A0.z;
}
