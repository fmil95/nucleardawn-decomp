#include "gl_17/container_screen.h"

SVECTOR D_800DE110 = { 160, -230, 1700, 0 };
SVECTOR D_800DE118 = { -0x22, -0x462, -0x154, 0 };

void ContainerScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(0x18);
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
        if (count >= 10)
        {
            falling = 1;
            D_800C8000->func_80035C20(0x17C);
            state++;
        }
        break;
    case 3:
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
    DrawContainer(&pos);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void ContainerScreen::DrawContainer(Vec3* pos)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, D_800DE118.vy);
        func_8004607C(&m, D_800DE118.vx);
        func_80045FDC(&m, D_800DE118.vz);
        m.SetTrans(pos->x, pos->y, pos->z);
        if (falling)
        {
            func_8004607C(&m, angle);
            angle -= 0x66;
            fallX -= speed;
            m.SetTrans(fallX, fallY, pos->z);
            if (fallX <= 100)
            {
                fallY = fallX * fallX / 400;
            }
            if (fallY >= 130)
            {
                func_80045FDC(&m, -0x400);
                speed = 30;
            }
            if (fallX < -0x469)
            {
                fallX = 160;
                fallY = -230;
                state = 200;
                visible = 0;
                falling = 0;
            }
        }
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, 0x101F001A);
        DrawModel(ot, &model, 0);
    }
}

ContainerScreen::~ContainerScreen()
{
}

ContainerScreen::ContainerScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    result = 0;
    pos.x = D_800DE110.vx;
    pos.y = D_800DE110.vy;
    pos.z = D_800DE110.vz;
    angle = 0;
    fallX = 0;
    fallY = 0;
    speed = 20;
    falling = 0;
    visible = 1;
}
