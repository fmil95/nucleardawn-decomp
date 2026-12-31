#include "gl_12/timer_screen.h"

s8 D_800E16C0 = 0; /* the lamp is on */

TimerScreen::TimerScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    PrimXY xy[4];

    this->type = type;
    this->resultPtr = resultPtr;
    texture.Load(0xC000002);
    tpage = texture.info->tpage;
    clut = texture.info->clut;
    u0 = texture.info->u;
    v0 = texture.info->v;
    s32 w = texture.info->GetWidth() * 4 - 1;
    s16 u = u0 + w;
    if (u >= 256)
    {
        u--;
    }
    s32 h = texture.info->GetHeight() - 1;
    s16 v = v0 + h;
    if (v >= 256)
    {
        v--;
    }
    u1 = u;
    v1 = v;

    xy[0].x = -26;
    xy[0].y = -52;
    xy[1].x = -14;
    xy[1].y = -52;
    xy[2].x = -26;
    xy[2].y = -40;
    xy[3].x = -14;
    xy[3].y = -40;
    for (s32 i = 0; i < 2; i++)
    {
        polys[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        polys[i].ClearSemiTrans();
    }
    lampWait = 1;
    lampFrame = 0;
    result = 0;
}

void TimerScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE164(255);
        func_800BE364(0x15);
        picture->func_800BE764(pictureAddr);
        text = D_800E0E90;
        state++;
        /* fallthrough */
    case 1:
        if (type == 0)
        {
            state++;
        }
        else
        {
            state = 10;
        }
        break;
    case 2:
        func_800BE164(255);
        if (count >= 16)
        {
            D_800C8000->func_80035C20(0x13C);
            state++;
        }
        break;
    case 3:
        func_800BE164(255);
        if (count >= 16)
        {
            D_800C8000->func_80035C20(0x13C);
            state++;
        }
        break;
    case 4:
        func_800BE164(255);
        if (count >= 16)
        {
            D_800C8000->func_80035C20(0x13D);
            state = 10;
        }
        break;
    case 10:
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
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
        state++;
        break;
    }
    case 101:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            D_800C8000->func_80035C20(0x13E);
            D_800E16C0 = 1;
            result = 1;
            state = 200;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            result = 0;
            state = 500;
        }
        break;
    case 200:
        if (count >= 16)
        {
            D_800C8000->func_80035D24(0x13F, (Voice*)D_800C8000->func_80036E4C(0));
            state++;
        }
        break;
    case 201:
        if (count >= 16)
        {
            state++;
        }
        break;
    case 202:
        if (count >= 16)
        {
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
            D_800E16C0 = 0;
        }
        break;
    }
    }
    DrawLamp(D_800E16C0);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void TimerScreen::DrawLamp(s8 visible)
{
    if (visible)
    {
        if (--lampWait == 0)
        {
            TextureInfo* info = texture.info;
            s32 offset = lampFrame * 64;
            clut = info->clut + offset;
            lampFrame++;
            if (lampFrame == 2)
            {
                lampWait = 2;
            }
            else
            {
                lampWait = 1;
            }
            if (lampFrame >= 3)
            {
                lampFrame = 0;
            }
        }
        s32 buffer = func_800BE5F8()->buffer & 1;
        polys[buffer].SetUV0(u0, v0);
        polys[buffer].SetUV1(u1, v0);
        polys[buffer].SetUV2(u0, v1);
        polys[buffer].SetUV3(u1, v1);
        polys[buffer].SetRGB(255, 0, 0);
        polys[buffer].SetTPage(tpage);
        polys[buffer].SetClut(clut);
        polys[buffer].Add(ot->GetTag(0));
    }
}

TimerScreen::~TimerScreen()
{
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }
