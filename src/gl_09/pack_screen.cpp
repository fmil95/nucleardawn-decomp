#include "gl_09/pack_screen.h"

struct Point
{
    s16 x;
    s16 y;
    s16 z;
};

Point D_800E8D00 = { 68, -846, 888 }; /* angles of the pack */

PackScreen::PackScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    PrimXY xy[4];

    this->type = type;
    packPos.x = 194;
    packPos.y = -24;
    this->resultPtr = resultPtr;
    result = 0;
    count = 0;
    text = NULL;
    state = 0;
    isRed = 0;
    unk168 = 0;
    packPos.z = 2752;
    if (this->type == 0)
    {
        packPos.x = 300;
    }
    if (this->type == 2 || this->type == 3)
    {
        isRed = 1;
    }
    xy[0].x = -70;
    xy[0].y = -69;
    xy[1].x = -64;
    xy[1].y = -69;
    xy[2].x = -72;
    xy[2].y = -66;
    xy[3].x = -65;
    xy[3].y = -66;
    lamp[0].xy0.Copy(&xy[0]);
    lamp[0].xy1.Copy(&xy[1]);
    lamp[0].xy2.Copy(&xy[2]);
    lamp[0].xy3.Copy(&xy[3]);
    lamp[0].color.ClearSemiTrans();
    lamp[0].SetRGB(255, 0, 0);
    lamp[1] = lamp[0];
}

void PackScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(34);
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
            state = 20;
        }
        else if (type == 1)
        {
            MessageBox* box = messageBox;
            text = D_800E77BC;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 10;
        }
        else if (type == 2)
        {
            MessageBox* box = messageBox;
            text = D_800E7888;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 10;
        }
        else
        {
            MessageBox* box = messageBox;
            text = D_800E7844;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 10;
        }
        break;
    case 10:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            result = 0;
            if (type == 3)
            {
                if (messageBox->answer == 0)
                {
                    result = 1;
                }
                else if (messageBox->answer == 1)
                {
                    result = 0;
                }
            }
            state = 999;
        }
        break;
    case 20:
        if (packPos.x < 194)
        {
            D_800C8000->func_80035C20(289);
            result = 0;
            state = 999;
        }
        else
        {
            packPos.x -= 3;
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
    DrawLamp();
    if (type == 0 || type == 3)
    {
        DrawPack(&packPos);
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void PackScreen::DrawLamp()
{
    s32 buffer = func_800BE5F8()->buffer & 1;

    if (isRed == 0)
    {
        lamp[buffer].SetRGB(0, 255, 0);
    }
    else
    {
        lamp[buffer].SetRGB(255, 0, 0);
    }
    lamp[buffer].Add(ot->GetTag(0));
}

void PackScreen::DrawPack(Vec3* pos)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, D_800E8D00.y);
    func_8004607C(&m, D_800E8D00.x);
    func_80045FDC(&m, D_800E8D00.z);
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    if (type == 0)
    {
        model.func_80031C04(D_800C7664, 0x2AF80040);
    }
    else
    {
        model.func_80031C04(D_800C7664, 0x2AF80003);
    }
    DrawModel(ot, &model, 0);
}

PackScreen::~PackScreen()
{
}
