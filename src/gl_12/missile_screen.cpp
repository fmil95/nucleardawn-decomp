#include "gl_12/missile_screen.h"

struct ShortVec3
{
    s16 x, y, z;
};

ShortVec3 D_800E1698[MissileScreen::COUNT] = {
    { -309, 520, 2048 }, { 279, 517, 1877 }, { 20, 39, 1688 },
};
ShortVec3 D_800E16AC[MissileScreen::COUNT] = { { 0, 0xAC, 0 }, { 0, 0x112, 0 }, { 0, 0xCE, 0 } };

s8 D_800E16BE = 0; /* number of the part */

MissileScreen::MissileScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    for (s8 i = 0; i < COUNT; i++)
    {
        pos[i].x = D_800E1698[i].x;
        pos[i].y = D_800E1698[i].y;
        pos[i].z = D_800E1698[i].z;
        rot[i].x = D_800E16AC[i].x;
        rot[i].y = D_800E16AC[i].y;
        rot[i].z = D_800E16AC[i].z;
    }
    fallY = 0;
    fallAngle = 0;
    falling = 0;
    result = 0;
}

void MissileScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(0x16);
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
            state = 100;
        }
        break;
    }
    case 100:
        if (count >= 10)
        {
            falling = 1;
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
    for (s8 i = 0; i < COUNT; i++)
    {
        DrawPart(&pos[i], &rot[i]);
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void MissileScreen::DrawPart(Vec3* pos, Vec3* rot)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, rot->y);
    func_8004607C(&m, rot->x);
    func_80045FDC(&m, rot->z);
    m.SetTrans(pos->x, pos->y, pos->z);
    if (falling)
    {
        if (D_800E16BE == 2)
        {
            func_8004607C(&m, fallAngle);
            m.SetTrans(pos->x, fallY, pos->z);
            fallY += 30;
            if (fallY > 200)
            {
                state = 200;
            }
            if (fallY < 800)
            {
                fallAngle += 34;
            }
        }
    }
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, 0x10130000);
    s32 pri = 20;
    if (D_800E16BE != 0)
    {
        pri = 0;
        if (D_800E16BE == 1)
        {
            pri = 10;
        }
    }
    DrawModel(ot, &model, pri);
    D_800E16BE++;
    if (D_800E16BE >= COUNT)
    {
        D_800E16BE = 0;
    }
}

MissileScreen::~MissileScreen()
{
}
