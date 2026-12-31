#include "gl_13/photo_screen.h"

void PhotoScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        if (type == 0)
        {
            func_800BE364(20);
        }
        else if (type == 2)
        {
            func_800BE364(29);
        }
        else
        {
            func_800BE364(19);
        }
        picture->func_800BE764(pictureAddr);
        state++;
        /* fallthrough */
    case 1:
        if (type == 0)
        {
            s16 brightness = 255 - count * 16;
            if (brightness < 0)
            {
                brightness = 0;
            }
            func_800BE164(brightness);
            if (count >= 16)
            {
                text = D_800E3810;
                state = 100;
            }
        }
        else
        {
            func_800BE164(255);
            if (count == 100)
            {
                D_800C8000->func_80035C20(325);
                D_800C8000->func_80035D24(326, &voice);
                state++;
            }
            else if (count == 80 || count == 60)
            {
                D_800C8000->func_80035C20(325);
            }
        }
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
            if (type == 2)
            {
                text = D_8001B5F0;
            }
            else if (type == 1)
            {
                text = D_800E3854;
            }
            else if (type == 3)
            {
                text = D_800E38B0;
            }
            state = 100;
        }
        break;
    }
    case 100:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-128, 64, 2, 14, text, 0);
        state++;
        break;
    }
    case 101:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            if (type != 0)
            {
                D_800C8000->func_80035C20(325);
                D_800C8000->func_80036230(&voice);
            }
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
            SetScreenResult(this, 0);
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

PhotoScreen::~PhotoScreen()
{
}

PhotoScreen::PhotoScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
}
