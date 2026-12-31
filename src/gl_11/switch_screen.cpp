#include "gl_11/switch_screen.h"

struct ShortVec3
{
    s16 x, y, z;
};

ShortVec3 D_800E5DD8 = { -39, -12, 392 };
ShortVec3 D_800E5DE0 = { 578, -68, 0 };
s16 D_800E5DE6 = 0; /* angle of the lever */

void SwitchScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(9);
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
            text = D_800E4F24;
            state = 100;
        }
        else
        {
            text = D_800E4FA0;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
            result = 2;
            state = 102;
        }
        break;
    case 100:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
        state++;
        break;
    }
    case 101:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            result = 1;
            state = 300;
        }
        if (messageBox->answer == 1)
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
            SetScreenResult(this, result);
            state++;
        }
        break;
    }
    case 300:
        D_800E5DE6 -= 34;
        if (count == 13)
        {
            D_800C8000->func_80035C20(0x134);
        }
        if (D_800E5DE6 < -900)
        {
            state++;
        }
        break;
    case 301:
        state++;
        break;
    case 302:
        if (count >= 15)
        {
            text = D_800E4F6C;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
            state++;
        }
        break;
    case 303:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 200;
        }
        break;
    }
    DrawLever(&pos);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void SwitchScreen::DrawLever(Vec3* pos)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, D_800E5DE0.y);
    func_8004607C(&m, D_800E5DE0.x);
    func_80045FDC(&m, D_800E5DE0.z);
    m.SetTrans(pos->x, pos->y, pos->z);
    func_8004607C(&m, D_800E5DE6);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, 0x10100029);
    DrawModel(ot, &model, 0);
}

SwitchScreen::~SwitchScreen()
{
}

SwitchScreen::SwitchScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    pos.x = D_800E5DD8.x;
    pos.y = D_800E5DD8.y;
    pos.z = D_800E5DD8.z;
    if (this->type == 0)
    {
        D_800E5DE6 = 0;
    }
    else
    {
        D_800E5DE6 = -850;
    }
    result = 0;
}
