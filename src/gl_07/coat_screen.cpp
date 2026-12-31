#include "gl_07/coat_screen.h"

void CoatScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(31);
        picture->func_800BE764(pictureAddr);
        D_800C8000->func_80035C20(254);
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
            if (type == 0)
            {
                MessageBox* box = messageBox;
                text = D_800E3F50;
                box->func_800BEC2C(-128, 64, 2, 14, text, 0);
                state = 20;
            }
            else
            {
                MessageBox* box = messageBox;
                text = D_800E3EE8;
                box->func_800BEC2C(-128, 64, 2, 14, text, 0);
                state = 10;
            }
        }
        break;
    }
    case 10:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            switch (type)
            {
            case 1:
                answer = 1;
                break;
            case 2:
                answer = 2;
                break;
            }
            state = 999;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            answer = 0;
            state = 999;
        }
        break;
    case 20:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            answer = 0;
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
            SetScreenResult(this, answer);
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

CoatScreen::~CoatScreen()
{
}

CoatScreen::CoatScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    answer = 0;
    count = 0;
    text = NULL;
    state = 0;
}
