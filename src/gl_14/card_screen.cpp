#include "gl_14/card_screen.h"

struct Point
{
    s16 x;
    s16 y;
    s16 z;
};

Point D_800E8F38 = { 40, -19, 1460 };
Point D_800E8F40 = { 1024, 0, 0 };
s8 D_800E8F46 = 0; /* the card is visible */

void CardScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(15);
        picture->func_800BE764(pictureAddr);
        if (type == 0)
        {
            D_800E8F46 = 1;
        }
        else
        {
            D_800E8F46 = 0;
        }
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
            text = D_800E7E58;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            result = 0;
            state = 200;
        }
        else
        {
            MessageBox* box = messageBox;
            text = D_800E7E28;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            result = 0;
            state = 210;
        }
        break;
    case 100:
        if (cardPos.x >= -10)
        {
            cardPos.x -= 2;
        }
        else
        {
            cardPos.z += 15;
            D_800C8000->func_80035C20(349);
            state++;
        }
        break;
    case 101:
        if (count >= 15)
        {
            D_800C8000->func_80035D24(347, (Voice*)D_800C8000->func_80036E4C(0));
            MessageBox* box = messageBox;
            text = D_800E7E94;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            result = 1;
            state = 200;
        }
        break;
    case 200:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 500;
        }
        else if (count > 90)
        {
            messageBox->func_800BF9D4();
            state = 500;
        }
        break;
    case 210:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 500;
        }
        break;
    case 500:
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
    DrawCard(&cardPos, D_800E8F46);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void CardScreen::DrawCard(Vec3* pos, s8 visible)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, D_800E8F40.y);
        func_8004607C(&m, D_800E8F40.x);
        func_80045FDC(&m, D_800E8F40.z);
        m.SetTrans(pos->x, pos->y, pos->z);
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, 0x2AF80041);
        DrawModel(ot, &model, 0);
    }
}

CardScreen::~CardScreen()
{
}

CardScreen::CardScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    cardPos.x = D_800E8F38.x;
    cardPos.y = D_800E8F38.y;
    cardPos.z = D_800E8F38.z;
    result = 0;
}
