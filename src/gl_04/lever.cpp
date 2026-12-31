#include "gl_04/lever.h"
#include "gl_04/message.h"

SVECTOR D_800DBD18 = { 0x50, -0x1B8, 0x1568, 0 };

s16 D_800DBD20[2][3] = { { 0xAA, 0x22, 0 }, { 0xAA, 0x22, 0x400 } };

#ifdef PLATFORM_PC
/* The sound and the light of the area, which are inside of the next array */
u8 nd_lever_ambience[4] = { 0x50, 0x50, 0xF0, 0 };
s16 nd_lever_light[6] = { 0x160B, 0, -0x552, 0, -0x1C83, 0x170C };
#endif
s16 D_800DBD2C[] = {
    0, 0, 0x5050, 0xF0, 0x160B, 0, -0x552, 0, -0x1C83, 0x170C, 10, 0, 0,
    -0x7D0, 0x1844, 10, 0, -0x60E, -0xC26, 0, 0, 0,
};

void LeverScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(0x1A);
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
            MessageBox* box = messageBox;
            text = D_800DBA84;
            box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
            state = 100;
        }
        else
        {
            MessageBox* box = messageBox;
            text = D_800DBAB0;
            box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
            state = 200;
        }
        break;
    case 100:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            D_800C8000->func_80035C20(0xD5);
            state++;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            result = 0;
            state = 300;
        }
        break;
    case 101:
        leverAngle += 34;
        if (leverAngle >= 0x400)
        {
            result = 1;
            state = 250;
        }
        break;
    case 200:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            result = 2;
            state = 300;
        }
        break;
    case 250:
        if (count >= 20)
        {
            state = 300;
        }
        break;
    case 300:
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
    DrawLever(&leverPos, &leverRot);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void LeverScreen::DrawLever(Vec3* pos, Vec3* rot)
{
    Resource model;
    Matrix base;
    Matrix m;

    base.Identity();
    func_8004D9D4(&view, &base, 0);
    m.Identity();
    func_8004602C(&m, rot->y);
    func_8004607C(&m, rot->x);
    func_80045FDC(&m, rot->z);
    m.SetTrans(pos->x, pos->y, pos->z);
    func_80045FDC(&m, leverAngle);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, 0x10030005);
    DrawModel(ot, &model, 0);
}

LeverScreen::~LeverScreen()
{
}

LeverScreen::LeverScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    result = 0;
    leverAngle = 0;
    leverPos.x = D_800DBD18.vx;
    leverPos.y = D_800DBD18.vy;
    leverPos.z = D_800DBD18.vz;
    if (type != 2)
    {
        this->type = 0;
        leverRot.x = D_800DBD20[0][0];
        leverRot.y = D_800DBD20[0][1];
        leverRot.z = D_800DBD20[0][2];
    }
    else
    {
        this->type = 1;
        leverRot.x = D_800DBD20[1][0];
        leverRot.y = D_800DBD20[1][1];
        leverRot.z = D_800DBD20[1][2];
    }
}
