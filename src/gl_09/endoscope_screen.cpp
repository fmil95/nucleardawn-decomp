#include "gl_09/endoscope_screen.h"

void EndoscopeScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(35);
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
        if (count == 10)
        {
            D_800C8000->func_80035C20(288);
        }
        if (count >= 16)
        {
            MessageBox* box = messageBox;
            text = D_800E7A80;
            box->func_800BEC2C(-128, 64, 2, 14, text, 0);
            state = 10;
        }
        break;
    }
    case 10:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            result = 0;
            state = 999;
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
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

EndoscopeScreen::~EndoscopeScreen()
{
}

EndoscopeScreen::EndoscopeScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    count = 0;
    text = NULL;
    state = 0;
}
