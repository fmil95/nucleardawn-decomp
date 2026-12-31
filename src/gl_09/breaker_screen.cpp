#include "gl_09/breaker_screen.h"

struct Point
{
    s16 x;
    s16 y;
    s16 z;
};

Point D_800E8D08 = { 9, -72, 330 };
Point D_800E8D10 = { 0, 0, 0 };
s16 D_800E8D16 = 0; /* angle of the switch */

void BreakerScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(8);
        picture->func_800BE764(pictureAddr);
        state++;
        /* fallthrough */
    case 1:
        if (type == 0)
        {
            D_800E8D16 = 0x800;
        }
        else
        {
            D_800E8D16 = 0;
        }
        state++;
        break;
    case 2:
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
    case 3:
        if (type == 0)
        {
            text = D_800E78CC;
            state = 100;
        }
        else
        {
            MessageBox* box = messageBox;
            text = D_800E7908;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 102;
        }
        break;
    case 100:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-128, 64, 2, 14, text, 0);
        state++;
        break;
    }
    case 101:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            state = 150;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            result = 0;
            state = 200;
        }
        break;
    case 102:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            result = 2;
            state = 200;
        }
        break;
    case 150:
        D_800E8D16 -= 68;
        if (D_800E8D16 <= 0)
        {
            D_800C8000->func_80035C20(274);
            result = 1;
            state++;
        }
        break;
    case 151:
        if (count >= 15)
        {
            D_800C8000->func_80035D24(273, &voice);
            state++;
        }
        break;
    case 152:
        if (count >= 45)
        {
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
            D_800C8000->func_80036230(&voice);
            picture->data = 0;
            SetScreenResult(this, result);
            state++;
        }
        break;
    }
    }
    DrawSwitch(&switchPos);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void BreakerScreen::DrawSwitch(Vec3* pos)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, D_800E8D10.y);
    func_8004607C(&m, D_800E8D10.x);
    func_80045FDC(&m, D_800E8D10.z);
    func_8004607C(&m, D_800E8D16);
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, 0x100D0022);
    DrawModel(ot, &model, 0);
}

BreakerScreen::~BreakerScreen()
{
}

BreakerScreen::BreakerScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    switchPos.x = D_800E8D08.x;
    switchPos.y = D_800E8D08.y;
    switchPos.z = D_800E8D08.z;
    result = 0;
}
