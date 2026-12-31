#include "gl_08/item_screen.h"

struct ShortVec3
{
    s16 x, y, z;
};

ShortVec3 D_800E7C60 = { -28, -8, 1460 };
ShortVec3 D_800E7C68 = { 748, -442, -204 };
ShortVec3 D_800E7C70 = { -9, 11, 560 };
ShortVec3 D_800E7C78 = { 412, 0, 0 };

void ItemScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(4);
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
    {
        text = D_800E753C;
        MessageBox* box = messageBox;
        box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
        state = 100;
        break;
    }
    case 100:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            result = 1;
            state = 200;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            result = 0;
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
    }
    DrawFirst(&mapPos);
    DrawSecond(&cardPos);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void ItemScreen::DrawFirst(Vec3* pos)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, D_800E7C68.y);
    func_8004607C(&m, D_800E7C68.x);
    func_80045FDC(&m, D_800E7C68.z);
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, 0x2AF8001C);
    DrawModel(ot, &model, 16);
}

void ItemScreen::DrawSecond(Vec3* pos)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, D_800E7C78.y);
    func_8004607C(&m, D_800E7C78.x);
    func_80045FDC(&m, D_800E7C78.z);
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, 0x100B0006);
    DrawModel(ot, &model, 0);
}

ItemScreen::~ItemScreen()
{
}

ItemScreen::ItemScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    result = 0;
    mapPos.x = D_800E7C60.x;
    mapPos.y = D_800E7C60.y;
    mapPos.z = D_800E7C60.z;
    cardPos.x = D_800E7C70.x;
    cardPos.y = D_800E7C70.y;
    cardPos.z = D_800E7C70.z;
}
