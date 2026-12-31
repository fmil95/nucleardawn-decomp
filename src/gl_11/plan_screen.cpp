#include "gl_11/plan_screen.h"

static const s32 D_800E4AB0[] = { 0xB, 0xB, 0x28, 0x25, 0x26, 0x24, 0x27 };

void PlanScreen::Step()
{
    s32 oldState = state;
    PadManager* pads = D_800C7634;

    switch (state)
    {
    case 0:
        func_800BE364(D_800E4AB0[D_800C5628]);
        picture->func_800BE764(pictureAddr);
        state = 10;
        func_800BE164(brightness);
        break;
    case 10:
        brightness = 255 - count * 8;
        if (brightness < 0)
        {
            brightness = 0;
        }
        func_800BE164(brightness);
        if (count >= 32)
        {
            state = 50;
        }
        break;
    case 50:
        if (pads->pads->IsTriggered(0x40))
        {
            result = 1;
            state = 999;
        }
        if (pads->pads->IsTriggered(0x20))
        {
            result = -2;
            state = 999;
        }
        break;
    case 999:
        brightness = count * 16;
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
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

PlanScreen::~PlanScreen()
{
}

PlanScreen::PlanScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    result = -2;
    this->type = type;
    this->resultPtr = resultPtr;
    brightness = 255;
}
