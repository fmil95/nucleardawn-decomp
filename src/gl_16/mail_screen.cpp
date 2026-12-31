#include "gl_16/mail_screen.h"

void MailScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(0x20);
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
            text = D_800E4574;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
            state = 10;
        }
        break;
    }
    case 10:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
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

MailScreen::~MailScreen() {}

MailScreen::MailScreen(s32 type, s32* result) : EventScreen(type, result)
{
    this->type = type;
    this->resultPtr = result;
    count = 0;
    text = NULL;
    state = 0;
}
