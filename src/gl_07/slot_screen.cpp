#include "gl_07/slot_screen.h"

void SlotScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        if (type == 0)
        {
            func_800BE364(5);
            picture->func_800BE764(pictureAddr);
            text = D_800E3D1C;
        }
        else if (type == 1)
        {
            func_800BE364(5);
            picture->func_800BE764(pictureAddr);
            text = D_800E3D94;
        }
        else if (type == 2)
        {
            func_800BE364(6);
            picture->func_800BE764(pictureAddr);
            text = D_800E3D1C;
        }
        else if (type == 3)
        {
            func_800BE364(6);
            picture->func_800BE764(pictureAddr);
            text = D_800E3D94;
        }
        else if (type == 4)
        {
            func_800BE364(5);
            picture->func_800BE764(pictureAddr);
            text = D_800E3DC0;
        }
        else if (type == 5)
        {
            func_800BE364(5);
            picture->func_800BE764(pictureAddr);
            text = D_800E3D40;
        }
        else if (type == 6)
        {
            func_800BE364(6);
            picture->func_800BE764(pictureAddr);
            text = D_800E3DC0;
        }
        else if (type == 7)
        {
            func_800BE364(6);
            picture->func_800BE764(pictureAddr);
            text = D_800E3D40;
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
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-128, 64, 2, 14, text, 0);
        if (type == 5 || type == 7)
        {
            state++;
        }
        else
        {
            state = 100;
        }
        break;
    }
    case 3:
        if (count > 16)
        {
            D_800C8000->func_80035C20(10);
            state = 100;
        }
        break;
    case 100:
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
            state++;
        }
        break;
    }
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

SlotScreen::~SlotScreen()
{
}

SlotScreen::SlotScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
}
